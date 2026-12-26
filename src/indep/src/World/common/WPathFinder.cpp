#include "../../Identifiers/WorldFlags.hpp"
#include "../../world/WRoadNetwork.h"
#include "../../Sim/SimActivity.h"
#include "../../../bware/inc/bSlotPool.hpp"
#include <cstddef>
#include "../../Sim/SimTypes.h"
#include "../../Sim/Simulation.h"
#include "../../misc/Joylog.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../../libs/support/utility/UStandard.h"
#include <cstdint>

class AStarNode : public bTNode<AStarNode>
{
public:
    AStarNode(AStarNode* parent,const WRoadNode* roadNode,int segment,float actualCost,float estimatedCost);
    ~AStarNode();
    static void* operator new(std::size_t size);
    static void operator delete(void* memory);
    float GetActualCost();
    float GetEstimatedCost();
    float GetTotalCost();
    AStarNode* GetParent();
    const WRoadNode* GetRoadNode();
    int GetSegmentIndex();
    const WRoadNode* GetParentRoadNode();
private:
    short parentSlotIndex;
    short nSegmentIndex;
    short roadNodeIndex;
    unsigned short actualCostUnits;
    unsigned short estimatedCostUnits;
};
enum AStarSearchState { ASTAR_SEARCHING=0,ASTAR_FULL_WAY=1,ASTAR_HALF_WAY=2,ASTAR_NO_WAY=3 };
class AStarSearch : public bTNode<AStarSearch>
{
public:
    AStarSearch(WRoadNav* road_nav,const UMath::Vector3* goal_position,const UMath::Vector3* goal_direction,const char* shortcut_allowed);
    virtual ~AStarSearch();
    static void* operator new(std::size_t size);
    static void operator delete(void* memory);
    float Service(float time_limit_ms);
    bool IsActive();
    bool IsFinished();
    WRoadNav* GetRoadNav();
private:
    bool IsGoal(AStarNode* node);
    AStarNode* FindOpenNode(const WRoadNode* road_node,int segment_number);
    AStarNode* FindClosedNode(const WRoadNode* road_node,int segment_number);
    static int AStarCheckFlip(AStarNode* before,AStarNode* after);
    bool Admissible(const WRoadSegment* segment,bool forward,WRoadNav::EPathType path_type);
    AStarSearchState nState;
    AStarNode* pSolution;
    int nServices,nSteps;
    float fSearchTime;
    unsigned int nShortcutCached,nShortcutAllowed;
    const char* pShortcutAllowed;
    WRoadNav* pRoadNav;
    const WRoadNode* pGoalNode;
    int nGoalSegment;
    UMath::Vector3 vGoalPosition;
    bTList<AStarNode> lOpen,lClosed;
};

class AStarSearch;
class PathFinder : public Sim::Activity
{
public:
    PathFinder();
    static Sim::IActivity* Construct(Sim::Param params);
    virtual ~PathFinder();
    virtual bool OnTask(HSIMTASK htask,float elapsed_seconds);
    static PathFinder* Get();
    static void Set(PathFinder* instance);
    void Cancel(WRoadNav* road_nav);
    void Service(float time_limit_ms);
    void ServiceAll();
    AStarSearch* Pending(WRoadNav* road_nav);
    AStarSearch* Submit(WRoadNav* road_nav,const UMath::Vector3* goal_position,const UMath::Vector3* goal_direction,const char* shortcut_allowed);
private:
    HSIMTASK mSimTask;
    friend class WRoadNav;
    static PathFinder* pInstance;
    bTList<AStarSearch> lSearches;
};

SlotPool* AStarNodeSlotPool=0;
SlotPool* AStarSearchSlotPool=0;
#pragma bss_seg(push, ".bss$W05")
PathFinder* PathFinder::pInstance;
#pragma bss_seg(pop)
float pathNodeCostUnit=0.25f;
bool bPathFinderPrints=false;

AStarNode::AStarNode(AStarNode* parent,const WRoadNode* roadNode,int segment,
                     float actualCost,float estimatedCost)
{
    parentSlotIndex=static_cast<short>(parent?AStarNodeSlotPool->GetSlotNumber(parent):-1);
    nSegmentIndex=static_cast<short>(segment);
    roadNodeIndex=roadNode->fIndex;
    actualCostUnits=static_cast<unsigned short>(static_cast<std::int64_t>(
        static_cast<float>(actualCost)/pathNodeCostUnit+0.5f));
    estimatedCostUnits=static_cast<unsigned short>(static_cast<std::int64_t>(
        static_cast<float>(estimatedCost)/pathNodeCostUnit+0.5f));
}
void* AStarNode::operator new(std::size_t size) { return bMalloc(AStarNodeSlotPool); }
float AStarNode::GetActualCost() { return actualCostUnits*pathNodeCostUnit; }
float AStarNode::GetEstimatedCost() { return estimatedCostUnits*pathNodeCostUnit; }
float AStarNode::GetTotalCost()
{
    const float estimated=estimatedCostUnits*pathNodeCostUnit;
    const float actual=actualCostUnits*pathNodeCostUnit;
    return estimated+actual;
}
AStarNode* AStarNode::GetParent()
{
    if (parentSlotIndex>=0) return static_cast<AStarNode*>(AStarNodeSlotPool->GetSlot(parentSlotIndex));
    return 0;
}
const WRoadNode* AStarNode::GetRoadNode() { return WRoadNetwork::Get().GetNode(roadNodeIndex); }
int AStarNode::GetSegmentIndex() { return nSegmentIndex; }

AStarSearch::AStarSearch(WRoadNav* road_nav,const UMath::Vector3* goal_position,
                         const UMath::Vector3* goal_direction,const char* shortcut_allowed)
    : nState(ASTAR_SEARCHING),pSolution(0),nServices(0),nSteps(0),fSearchTime(0.0f),
      pRoadNav(road_nav),vGoalPosition(*goal_position)
{
    WRoadNav goal_nav;
    goal_nav.SetNavType(WRoadNav::kTypeDirection);
    goal_nav.SetPathType(road_nav->GetPathType());
    goal_nav.bRaceFilter=road_nav->GetRaceFilter();
    goal_nav.SetCopFilter(road_nav->GetCopFilter());
    goal_nav.SetTrafficFilter(road_nav->GetTrafficFilter());
    goal_nav.SetDecisionFilter(road_nav->GetDecisionFilter());
    nShortcutCached=0;
    nShortcutAllowed=0;
    pShortcutAllowed=shortcut_allowed;
    unsigned char shortcut=road_nav->GetShortcutNumber();
    if(shortcut!=255) {
        unsigned int mask=1u<<(shortcut&31);
        nShortcutCached=mask;
        nShortcutAllowed=mask;
        if(road_nav->GetPathType()==WRoadNav::kPathRaceRoute
            && shortcut_allowed && !shortcut_allowed[shortcut]) {
            nState=ASTAR_NO_WAY;
            return;
        }
    }
    UMath::Vector3 fake={1.0f,0.0f,0.0f};
    goal_nav.InitAtPoint(*goal_position,goal_direction?*goal_direction:fake,false,0.0f);
    bool race_route=road_nav->GetPathType()==WRoadNav::kPathRaceRoute;
    if(!goal_nav.IsValid()) {
        UMath::Vector2 goal_position_2d={goal_position->z,-goal_position->x};
        UMath::Vector2 goal_direction_2d={0.0f,0.0f};
        if (goal_direction) {
            goal_direction_2d.x=goal_direction->z;
            goal_direction_2d.y=-goal_direction->x;
        }
        (void)goal_position_2d;
        (void)goal_direction_2d;
        nState=ASTAR_NO_WAY;
        return;
    }
    WRoadNetwork& road_network=WRoadNetwork::Get();
    nGoalSegment=goal_nav.GetSegmentInd();
    road_nav->SetPathGoal(static_cast<unsigned short>(nGoalSegment),goal_nav.GetSegmentTime());
    if(road_nav->IsSegmentInCookieTrail(nGoalSegment,false)) {
        nState=ASTAR_FULL_WAY;
        return;
    }
    const WRoadSegment* goal_segment=road_network.GetSegment(nGoalSegment);
    pGoalNode=goal_direction?road_network.GetNode(goal_segment->fNodeIndex[static_cast<int>(goal_nav.GetNodeInd())]):0;
    int current_segment_index=road_nav->GetSegmentInd();
    const WRoadSegment* current_segment=road_network.GetSegment(current_segment_index);
    const WRoadNode* current_road_node=road_network.GetNode(current_segment->fNodeIndex[static_cast<int>(road_nav->GetNodeInd())]);
    float estimated_cost=PcDistanceUMathVector3(current_road_node->fPosition,vGoalPosition);
    lOpen.AddTail(new AStarNode(0,current_road_node,current_segment_index,0.0f,estimated_cost));
    if(!race_route) {
        const WRoadNode* opp_road_node=road_network.GetSegmentOppNode(current_segment_index,current_road_node);
        estimated_cost=PcDistanceUMathVector3(opp_road_node->fPosition,vGoalPosition);
        lOpen.AddSorted(&AStarCheckFlip,new AStarNode(0,opp_road_node,current_segment_index,0.0f,estimated_cost));
    }
}

bool AStarSearch::Admissible(const WRoadSegment* segment,bool forward,WRoadNav::EPathType path_type)
{
    WRoadNetwork& road_network=WRoadNetwork::Get();
    switch(path_type) {
    case WRoadNav::kPathCop:
        return !segment->IsOneWay() || forward;
    case WRoadNav::kPathRacer:
        if(segment->IsShortcut() && !pRoadNav->MakeShortcutDecision(
            road_network.GetSegmentShortcutNumber(segment),&nShortcutCached,&nShortcutAllowed))
            return false;

    case WRoadNav::kPathGPS:
        if(segment->IsOneWay() && !forward) return false;
        if(segment->CrossesBarrier() || segment->CrossesDriveThroughBarrier()) return false;
        return true;
    case WRoadNav::kPathPlayer:
        if(segment->IsShortcut()) {
            unsigned char current_shortcut=pRoadNav->GetShortcutNumber();
            if(road_network.GetSegmentShortcutNumber(segment)!=current_shortcut) return false;
        }
        if(segment->IsOneWay() && !forward) return false;
        if(segment->CrossesBarrier() || segment->CrossesDriveThroughBarrier()) return false;
        return true;
    case WRoadNav::kPathRaceRoute:
        if(segment->IsShortcut() && !pShortcutAllowed[road_network.GetSegmentShortcutNumber(segment)])
            return false;
        if(segment->CrossesBarrier() || segment->CrossesDriveThroughBarrier()) return false;
        if(segment->IsOneWay() && !forward) return false;
        return true;
    default:
        return true;
    }
}

struct _type_set;

float AStarSearch::Service(float time_limit_ms)
{
    ++nServices;
    unsigned int start_ticker=bGetTicker();
    WRoadNav::EPathType path_type=pRoadNav->GetPathType();
    bool race_route=path_type==WRoadNav::kPathRaceRoute;
    int prev_timeout_loops=PATHFINDER_NO_REPLAY_TIMEOUT;
    if(Joylog::IsReplaying())
        prev_timeout_loops=static_cast<int>(Joylog::GetData(32,JOYLOG_CHANNEL_PATHFINDER_TIMEOUT));
    int num_loops=0;
    WRoadNetwork& road_network=WRoadNetwork::Get();
    while(nState==ASTAR_SEARCHING && !lOpen.IsEmpty()) {
        if(Joylog::IsReplaying()) {
            if(num_loops==prev_timeout_loops) break;
        } else if(bGetTickerDifference(start_ticker)>time_limit_ms) {
            break;
        }
        ++num_loops;
        ++nSteps;
        AStarNode* node=lOpen.GetTail();
        node->Remove();
        if(IsGoal(node)) {
            nState=ASTAR_FULL_WAY;
            pSolution=node;
            break;
        }
        const WRoadNode* current_road_node=node->GetRoadNode();
        int num_segments=current_road_node->fNumSegments;
        if(bCountFreeSlots(AStarNodeSlotPool)<num_segments-1) {
            nState=race_route?ASTAR_NO_WAY:ASTAR_HALF_WAY;
            pSolution=race_route?0:node;
            break;
        }
        for(int i=0;i<num_segments;++i) {
            int segment_index=current_road_node->fSegmentIndex[i];
            if(segment_index==node->GetSegmentIndex()) continue;
            const WRoadSegment* current_segment=road_network.GetSegment(node->GetSegmentIndex());
            const WRoadSegment* segment=road_network.GetSegment(segment_index);
            if((current_segment->fFlags&1) && (segment->fFlags&1) && path_type!=WRoadNav::kPathCop)
                continue;
            if(!Admissible(segment,current_road_node->fIndex==segment->fNodeIndex[0],path_type))
                continue;
            float actual_cost=static_cast<float>(static_cast<long double>(segment->nLength)*roadSegmentLengthUnit
                +node->GetActualCost());
            const WRoadNode* next_road_node=road_network.GetNode(segment->fNodeIndex[0]);
            const WRoadNode* other_road_node=road_network.GetNode(segment->fNodeIndex[1]);
            if(current_road_node==next_road_node) next_road_node=other_road_node;
            AStarNode* already_open=FindOpenNode(next_road_node,segment_index);
            if(already_open && already_open->GetActualCost()<=actual_cost) continue;
            AStarNode* already_closed=FindClosedNode(next_road_node,segment_index);
            if(already_closed && already_closed->GetActualCost()<=actual_cost) continue;
            if(already_open) { already_open->Remove();delete already_open; }
            if(already_closed) { already_closed->Remove();delete already_closed; }
            float estimated_cost=PcDistanceUMathVector3(next_road_node->fPosition,vGoalPosition);
            lOpen.AddSorted(&AStarCheckFlip,new AStarNode(node,next_road_node,segment_index,actual_cost,estimated_cost));
        }
        lClosed.AddHead(node);
    }
    if(nState==ASTAR_SEARCHING && lOpen.IsEmpty()) {
        nState=ASTAR_NO_WAY;
        pSolution=0;
    }
    if(nState>ASTAR_SEARCHING) {
        int num_segments=0;
        for(AStarNode* node=pSolution;node;node=node->GetParent()) ++num_segments;
        AStarNode* node=pSolution;
        while(node && num_segments>pRoadNav->GetMaxPathSegments()) {
            node=node->GetParent();
            --num_segments;
        }
        bool race_route_bogus=race_route;
        if(num_segments>0) {
            pRoadNav->SetNavType(WRoadNav::kTypePath);
            race_route_bogus=false;
            if(pRoadNav->GetSegmentInd()==nGoalSegment) {
                const UMath::Vector3& position=pRoadNav->GetPosition();
                const UMath::Vector3& forward=pRoadNav->GetForwardVector();
                const long double direction_dot=
                    ((static_cast<long double>(vGoalPosition.z)-position.z)*forward.z
                    +(static_cast<long double>(vGoalPosition.y)-position.y)*forward.y)
                    +(static_cast<long double>(vGoalPosition.x)-position.x)*forward.x;
                if(direction_dot<0.0f) {
                    race_route_bogus=race_route;
                    pRoadNav->Reverse();
                }
            }
        }
        pRoadNav->SetNumPathSegments(num_segments);
        unsigned short* segments=pRoadNav->GetPathSegments();
        while(node && num_segments>0) {
            int segment_index=node->GetSegmentIndex();
            segments[--num_segments]=static_cast<unsigned short>(segment_index);
            if(segment_index==pRoadNav->GetSegmentInd()) {
                const WRoadSegment* segment=road_network.GetSegment(segment_index);
                const WRoadNode* current_road_node=road_network.GetNode(segment->fNodeIndex[static_cast<int>(pRoadNav->GetNodeInd())]);
                if(node->GetRoadNode()!=current_road_node) {
                    race_route_bogus=race_route;
                    pRoadNav->Reverse();
                }
            }
            node=node->GetParent();
        }
        num_segments=pRoadNav->GetNumPathSegments();
        if(pRoadNav->GetPathType()==WRoadNav::kPathGPS && nState!=ASTAR_FULL_WAY)
            pRoadNav->SetNumPathSegments(0);
        if(race_route) {
            UTL::Std::set<unsigned short,_type_set> segment_set;
            for(int i=0;i<num_segments;++i) segment_set.insert(pRoadNav->GetPathSegment(i));
            if(segment_set.size()<static_cast<unsigned int>(num_segments)) race_route_bogus=true;
        }
        if(race_route_bogus) {
            UMath::Vector2 goal_position_2d={vGoalPosition.z,-vGoalPosition.x};
            const UMath::Vector3& position=pRoadNav->GetPosition();
            UMath::Vector2 current_position_2d={position.z,-position.x};
            (void)goal_position_2d;
            (void)current_position_2d;
            pRoadNav->SetNavType(WRoadNav::kTypeDirection);
            pRoadNav->SetNumPathSegments(0);
            nState=ASTAR_NO_WAY;
            pSolution=0;
        }
        if(bPathFinderPrints) bGetTickerDifference(start_ticker);
    }
    float elapsed_ms=bGetTickerDifference(start_ticker);
    if(Joylog::IsCapturing()) Joylog::AddData(num_loops,32,JOYLOG_CHANNEL_PATHFINDER_TIMEOUT);
    if(Joylog::IsCapturing()) Joylog::AddData(elapsed_ms,JOYLOG_CHANNEL_PATHFINDER_TIMEOUT);
    else if(Joylog::IsReplaying()) elapsed_ms=Joylog::GetData(JOYLOG_CHANNEL_PATHFINDER_TIMEOUT);
    fSearchTime=static_cast<float>(static_cast<long double>(elapsed_ms)+fSearchTime);
    return elapsed_ms;
}

AStarNode::~AStarNode() {}
void AStarNode::operator delete(void* memory) { bFree(AStarNodeSlotPool,memory); }
void* AStarSearch::operator new(std::size_t size) { return bMalloc(AStarSearchSlotPool); }
void AStarSearch::operator delete(void* memory) { bFree(AStarSearchSlotPool,memory); }
AStarSearch::~AStarSearch() { delete pSolution; }
bool AStarSearch::IsActive() { return nState==ASTAR_SEARCHING; }
bool AStarSearch::IsFinished() { return nState>ASTAR_SEARCHING; }
WRoadNav* AStarSearch::GetRoadNav() { return pRoadNav; }
bool AStarSearch::IsGoal(AStarNode* node)
{
    return nGoalSegment==node->GetSegmentIndex()&&(!pGoalNode||pGoalNode==node->GetRoadNode());
}
AStarNode* AStarSearch::FindOpenNode(const WRoadNode* road_node,int segment_number)
{
    for(AStarNode* node=lOpen.GetHead();node!=lOpen.EndOfList();node=node->GetNext())
        if(node->GetRoadNode()==road_node&&node->GetSegmentIndex()==segment_number)return node;
    return 0;
}
AStarNode* AStarSearch::FindClosedNode(const WRoadNode* road_node,int segment_number)
{
    for(AStarNode* node=lClosed.GetHead();node!=lClosed.EndOfList();node=node->GetNext())
        if(node->GetRoadNode()==road_node&&node->GetSegmentIndex()==segment_number)return node;
    return 0;
}
int AStarSearch::AStarCheckFlip(AStarNode* before,AStarNode* after)
{
    float first=before->GetTotalCost();
    float second=after->GetTotalCost();
    return first<=second;
}
PathFinder* PathFinder::Get() { return pInstance; }
void PathFinder::Set(PathFinder* instance) { pInstance=instance; }
PathFinder::~PathFinder()
{
    lSearches.DeleteAllElements();
    bDeleteSlotPool(AStarSearchSlotPool);
    bDeleteSlotPool(AStarNodeSlotPool);
    AStarSearchSlotPool=0;
    AStarNodeSlotPool=0;
    RemoveTask(mSimTask);
    Set(0);
}
void PathFinder::Cancel(WRoadNav* road_nav)
{
    for(AStarSearch* search=lSearches.GetHead();search!=lSearches.EndOfList();)
    {
        AStarSearch* next=search->GetNext();
        if (road_nav==search->GetRoadNav())
        {
            delete static_cast<AStarSearch*>(search->Remove());
        }
        search=next;
    }
}
AStarSearch* PathFinder::Pending(WRoadNav* road_nav)
{
    for(AStarSearch* search=lSearches.GetHead();search!=lSearches.EndOfList();search=search->GetNext())
        if(road_nav==search->GetRoadNav())return search;
    return 0;
}
AStarSearch* PathFinder::Submit(WRoadNav* road_nav,const UMath::Vector3* goal_position,const UMath::Vector3* goal_direction,const char* shortcut_allowed)
{
    Cancel(road_nav);
    if(!bIsSlotPoolFull(AStarSearchSlotPool)&&bCountFreeSlots(AStarNodeSlotPool)>1)
    {
        AStarSearch* search=new AStarSearch(road_nav,goal_position,goal_direction,shortcut_allowed);
        lSearches.AddTail(search);
        return search;
    }
    return 0;
}
void PathFinder::Service(float time_limit_ms)
{
    float elapsed_ms=0.0f;
    while(!lSearches.IsEmpty()&&elapsed_ms<time_limit_ms)
    {
        AStarSearch* search=lSearches.GetHead();
        elapsed_ms+=search->Service(time_limit_ms-elapsed_ms);
        if(search->IsFinished())
        {
            delete static_cast<AStarSearch*>(search->Remove());
        }
    }
}
void PathFinder::ServiceAll()
{
    while(!lSearches.IsEmpty())Service(1000.0f);
}
bool PathFinder::OnTask(HSIMTASK htask,float elapsed_seconds)
{
    if (htask==mSimTask) {
        Service(1.0f);
        return true;
    }
    return false;
}

PathFinder::PathFinder() : Sim::Activity(0)
{
    AStarNodeSlotPool=bNewSlotPool(20,3072,"AStarNodeSlotPool",0);
    AStarSearchSlotPool=bNewSlotPool(84,16,"AStarSearchSlotPool",0);
    mSimTask=AddTask(UCrc32("AIVehicle"),1.0f,0.0f,Sim::TASK_FRAME_VARIABLE);
    Sim::ProfileTask(mSimTask,"PathFinder");
}

Sim::IActivity* PathFinder::Construct(Sim::Param params )
{
    if(!pInstance) pInstance=new PathFinder;
    return pInstance;
}

Sim::IActivity::Prototype _PathFinder(UCrc32("PathFinder"),&PathFinder::Construct);

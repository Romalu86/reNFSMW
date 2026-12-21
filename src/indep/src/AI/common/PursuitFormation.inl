#include "../../world/WRoadNetwork.h"
#include "../AIMath.h"
#include <cstdlib>
#include "../../interfaces/simables/IRigidBody.h"
#include "../../../bware/inc/bMath.hpp"
#include <cmath>

class FollowFormation : public PursuitFormation {
public:
    FollowFormation(int num_targets);
};
class StaggerFollowFormation : public PursuitFormation {
public:
    StaggerFollowFormation(int num_targets);
};
class HerdFormation : public PursuitFormation {
public:
    HerdFormation(int num_targets);
    void Update(float dT,IPursuit* pursuit) ;
};

static_assert(sizeof(PursuitFormation)==32 && sizeof(HerdFormation)==32 && sizeof(PitFormation)==32 &&
              sizeof(FollowFormation)==32 && sizeof(StaggerFollowFormation)==32,"Formation allocation size");
static_assert(sizeof(BoxInFormation)==40 && sizeof(RollingBlockFormation)==40,"Formation timing fields");
static_assert(sizeof(AIPursuit::FormationTarget)==28 && sizeof(CopAndAngle)==12,"Formation list element sizes");

unsigned int PursuitFormation::GetMaxCops() { return mMaxCops; }

void PursuitFormation::AddTargetOffset(const UMath::Vector3& offset,int minimumTargets,UCrc32 goal,const UMath::Vector3& inPosition)
{
    mTargetOffsets.push_back(TargetOffset(offset,inPosition,minimumTargets,goal));
}

BoxInFormation::BoxInFormation(int,IPursuit* pursuit)
{
    ISimable* simable=pursuit->GetTarget()->GetSimable();
    IPerpetrator* perp=simable ? simable->PcQueryInterface<IPerpetrator>() : 0;
    Attrib::Gen::pursuitlevels* level=perp ? perp->GetPursuitLevelAttrib() : 0;
    tightness=level ? level->BoxinTightness() : 0.5f;
    finishertime=level ? level->BoxinDuration() : 2.0f;
    const float scale=static_cast<float>(0.7f-static_cast<long double>(tightness)*0.5f);
    {
        const UMath::Vector3 targetOffset={0,0,14};
        const UMath::Vector3 inPositionOffset={0,0,static_cast<float>(2.0L-static_cast<long double>(tightness)*5.0f)};
        AddTargetOffset(targetOffset,1,UCrc32("AIGoalRam"),inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={-3.5f,0,0};
        const UMath::Vector3 inPositionOffset={-3.5f*scale,0,0};
        AddTargetOffset(targetOffset,2,UCrc32("AIGoalRam"),inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={3.5f,0,0};
        const UMath::Vector3 inPositionOffset={3.5f*scale,0,0};
        AddTargetOffset(targetOffset,2,UCrc32("AIGoalRam"),inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={0,0,-7.5f};
        const UMath::Vector3 inPositionOffset={0,0,-7.5f*scale};
        AddTargetOffset(targetOffset,4,UCrc32("AIGoalRam"),inPositionOffset);
    }
    SetMaxCops(4);
    SetMinFinisherCops(2);
    SetHasFinisher(true);
}

RollingBlockFormation::RollingBlockFormation(int,IPursuit* pursuit)
{
    ISimable* simable=pursuit->GetTarget()->GetSimable();
    IPerpetrator* perp=simable ? simable->PcQueryInterface<IPerpetrator>() : 0;
    Attrib::Gen::pursuitlevels* level=perp ? perp->GetPursuitLevelAttrib() : 0;
    tightness=level ? level->RollingBlockTightness() : 0.5f;
    finishertime=level ? level->RollingBlockDuration() : 2.0f;
    const float scale=static_cast<float>(1.0f-static_cast<long double>(tightness)*0.8f);
    static const int minimumTargets[num_positions]={1,2,2,3,3};
    for(int i=0;i<num_positions;++i) {
        UMath::Vector3 offset;
        getPosition(i,1.0f,offset);
        {
            const UMath::Vector3 inPositionOffset={offset.x*scale,offset.y*scale,static_cast<float>(2.0L-static_cast<long double>(tightness)*5.0f)};
            AddTargetOffset(offset,minimumTargets[i],UCrc32("AIGoalRam"),inPositionOffset);
        }
    }
    SetMaxCops(4);
    SetMinFinisherCops(2);
    SetHasFinisher(true);
}

FollowFormation::FollowFormation(int)
{
    {
        const UMath::Vector3 targetOffset={0,0,-13};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,1,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={3.5f,0,-13};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,2,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={-3.5f,0,-13};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,2,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={0,0,-17};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,3,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={3.5f,0,-17};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,4,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={-3.5f,0,-17};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,4,UCrc32::kNull,inPositionOffset);
    }
    SetMaxCops(6);
    SetHasFinisher(false);
}

StaggerFollowFormation::StaggerFollowFormation(int)
{
    {
        const UMath::Vector3 targetOffset={0,0,-13};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,1,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={0,0,13};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,1,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={3.5f,0,-13};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,2,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={-3.5f,0,13};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,2,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={-3.5f,0,-13};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,3,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={3.5f,0,13};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,3,UCrc32::kNull,inPositionOffset);
    }
    SetMaxCops(6);
    SetHasFinisher(false);
}

PitFormation::PitFormation(int)
{
    {
        const UMath::Vector3 targetOffset={4,0,-2.7f};
        const UMath::Vector3 inPositionOffset={-10,0,-2.7f};
        AddTargetOffset(targetOffset,1,UCrc32("AIGoalPit"),inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={-4,0,-2.7f};
        const UMath::Vector3 inPositionOffset={10,0,-2.7f};
        AddTargetOffset(targetOffset,1,UCrc32("AIGoalPit"),inPositionOffset);
    }
    SetMaxCops(1);
    SetHasFinisher(true);
}

HerdFormation::HerdFormation(int)
{
    {
        const UMath::Vector3 targetOffset={-3,0,0};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,1,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={-3,0,5};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,2,UCrc32::kNull,inPositionOffset);
    }
    {
        const UMath::Vector3 targetOffset={-3,0,-5};
        const UMath::Vector3 inPositionOffset={};
        AddTargetOffset(targetOffset,3,UCrc32::kNull,inPositionOffset);
    }
    SetMaxCops(3);
    SetHasFinisher(false);
}

void HerdFormation::Update(float,IPursuit* pursuit)
{
    AITarget* target=pursuit->GetTarget();
    if(!target || !target->GetSimable()) return;
    IVehicleAI* ai=target->GetSimable()->PcQueryInterface<IVehicleAI>();
    if(!ai || !ai->GetDriveToNav()) return;
    WRoadNav nav;
    const UMath::Vector3& position=target->GetPosition();
    const UMath::Vector3 forward=target->GetDirection();
    nav.InitAtPoint(position,forward,true,0.0f);
    const UMath::Vector3 center=nav.GetPosition();
    UMath::Vector3 road=nav.GetForwardVector();
    PcNormalizeUMathVector3InPlace(road);
    const UMath::Vector3 side={road.z,road.y,-road.x};
    const long double dx=static_cast<long double>(position.x)-center.x;
    const long double dy=static_cast<long double>(position.y)-center.y;
    const long double dz=static_cast<long double>(position.z)-center.z;
    const float across=static_cast<float>((dz*side.z+dy*side.y)+dx*side.x);
    WRoadNetwork& roads=WRoadNetwork::Get();
    const WRoadProfile* profile=roads.GetSegmentProfile(*roads.GetSegment(nav.GetSegmentInd()),nav.GetNodeInd());
    if(!profile || profile->fNumZones==0) return;
    UMath::Vector3 segmentForward;
    roads.GetSegmentForwardVector(nav.GetSegmentInd(),segmentForward);
    const bool inverted=PcDotUMathVector3(forward,segmentForward)<0.0f;
    float outer=0.0f;
    int lanes=profile->GetNumLanes(true,inverted);
    for(int i=0;i<lanes;++i) {
        if(profile->GetLaneType(i,inverted)==1) {
            float offset=profile->GetLaneOffset(i,inverted);
            if(offset>outer) outer=offset;
        }
    }
    float distance=static_cast<float>(static_cast<long double>(across)-outer+2.0f);
    if(distance>3.0f) distance=3.0f;
    if(distance<1.0f) distance=1.0f;
    for(TargetOffsetList::iterator offset=mTargetOffsets.begin(); offset!=mTargetOffsets.end(); ++offset) offset->mOffset.x=-distance;
}

void AIPursuit::InitFormation(int numCops)
{
    delete mFormation;
    switch(mActiveFormation) {
    case PIT: mFormation=new PitFormation(numCops); break;
    case BOX_IN: mFormation=new BoxInFormation(numCops,this); break;
    case ROLLING_BLOCK: mFormation=new RollingBlockFormation(numCops,this); break;
    case FOLLOW:
    case HELI_PURSUIT: mFormation=new FollowFormation(numCops); break;
    case HERD: mFormation=new HerdFormation(numCops); break;
    case STAGGER_FOLLOW: mFormation=new StaggerFollowFormation(numCops); break;
    }
}

AIPursuit::FormationTarget::FormationTarget(const UMath::Vector3& offset,const UMath::Vector3& inPosition,const UCrc32& goal)
    : Offset(offset), InPositionOffset(inPosition), Goal(goal) {}

struct _type_AIPursuitEvenOutOffsetsSourceOffsets;

void AIPursuit::EvenOutOffsets(Vector3List& positions,FormationTargetList& targets)
{
    UTL::Std::vector<const PursuitFormation::TargetOffset*,_type_AIPursuitEvenOutOffsetsSourceOffsets> source;
    source.reserve(mFormation->GetTargetOffsets().size());
    PursuitFormation::TargetOffsetList& offsets=mFormation->GetTargetOffsets();
    for(PursuitFormation::TargetOffsetList::iterator offset=offsets.begin();offset!=offsets.end();++offset) source.push_back(&*offset);
    while(positions.size()>targets.size() && targets.size()<mFormation->GetMaxCops()) {
        UTL::Std::vector<const PursuitFormation::TargetOffset*,_type_AIPursuitEvenOutOffsetsSourceOffsets>::iterator best=source.end();
        int minimum=0;
        float distance=0.0f;
        for(UTL::Std::vector<const PursuitFormation::TargetOffset*,_type_AIPursuitEvenOutOffsetsSourceOffsets>::iterator it=source.begin();it!=source.end();++it) {
            if(!*it || (best!=source.end() && (*it)->mMinTargets>minimum)) continue;
            float sum=0.0f;
            const UMath::Vector3& offset=(*it)->mOffset;
            for(Vector3List::iterator posIt=positions.begin(), posEnd=positions.end();posIt!=posEnd;++posIt) {
                const UMath::Vector3& pos=*posIt;
                const long double x=static_cast<long double>(pos.x)-offset.x;
                const long double y=static_cast<long double>(pos.y)-offset.y;
                const long double z=static_cast<long double>(pos.z)-offset.z;
                sum+=rsqrt(static_cast<float>((z*z+y*y)+x*x));
            }
            if(best!=source.end() && sum>distance) continue;
            best=it;
            distance=sum;
            minimum=(*it)->mMinTargets;
        }
        if(best==source.end()) break;
        targets.push_back(FormationTarget((*best)->mOffset,(*best)->mInPositionOffset,(*best)->mInPositionGoal));
        *best=0;
    }
}

void AIPursuit::AssignCopOffset(int index,Pursuers& cops,const UMath::Vector3& offset,const UMath::Vector3& inPosition,const UCrc32& goal,bool information)
{
    if(index>=static_cast<int>(cops.size())) return;
    IPursuitAI* cop=cops[index];
    cop->SetInPositionOffset(inPosition);
    cop->SetPursuitOffset(offset);
    cop->SetInFormation(information);
    cop->SetInPositionGoal(goal);
}

struct _type_AIPursuitAssignClosestOffsetsDistances;
struct _type_AIPursuitAssignClosestOffsetsMaximums;
void AIPursuit::AssignClosestOffsets(Vector3List& positions,Pursuers& cops,FormationTargetList& targets,bool information)
{
    const int count=static_cast<int>(positions.size());
    const int slots=static_cast<int>(targets.size());
    UTL::Std::vector<float,_type_AIPursuitAssignClosestOffsetsDistances> distances;
    UTL::Std::vector<float,_type_AIPursuitAssignClosestOffsetsMaximums> maximums;
    distances.reserve(count*slots);
    maximums.reserve(count);
    for(Vector3List::iterator positionIt=positions.begin(), positionEnd=positions.end();positionIt!=positionEnd;++positionIt) {
        UMath::Vector3 position=*positionIt;
        position.z*=0.25f;
        float maximum=0.0f;
        for(FormationTargetList::iterator targetIt=targets.begin(), targetEnd=targets.end();targetIt!=targetEnd;++targetIt) {
            const FormationTarget& target=*targetIt;
            const long double x=static_cast<long double>(position.x)-target.Offset.x;
            const long double z=position.z-static_cast<long double>(target.Offset.z)*0.25f;
            const float distance=rsqrt(static_cast<float>(z*z+x*x));
            distances.push_back(distance);
            if(distance>maximum) maximum=distance;
        }
        maximums.push_back(maximum);
    }
    for(int pass=0;pass<slots;++pass) {
        float largest=0.0f;
        int row=-1;
        for(int i=0;i<count;++i)
            if(maximums[i]!=-1.0f && maximums[i]>largest) { largest=maximums[i]; row=i; }
        if(row<0) continue;
        int slot=0;
        while(slot<slots && distances[row*slots+slot]!=largest) ++slot;
        if(slot==slots) continue;
        float closest=100000.0f;
        int chosen=-1;
        for(int i=0;i<count;++i) {
            float distance=distances[i*slots+slot];
            if(distance!=-1.0f && maximums[i]!=-1.0f && distance<closest) { closest=distance; chosen=i; }
        }
        if(chosen<0) continue;
        const FormationTarget& target=targets[slot];
        AssignCopOffset(chosen,cops,target.Offset,target.InPositionOffset,target.Goal,information);
        maximums[chosen]=-1.0f;
        for(int i=0;i<count;++i) {
            distances[i*slots+slot]=-1.0f;
            if(maximums[i]<0.0f) continue;
            float maximum=0.0f;
            for(int j=0;j<slots;++j)
                if(distances[i*slots+j]>maximum) maximum=distances[i*slots+j];
            maximums[i]=maximum;
        }
    }
}

static const UCrc32 kPullOverGoal("AIGoalPullOver");

CopAndAngle::CopAndAngle(IPursuitAI* pursuer,float phase,float range)
    : cop(pursuer),angle(phase),distance(range) {}

static int CopAndAngleDistanceSortPredicate(const void* l,const void* r)
{
    return static_cast<const CopAndAngle*>(l)->distance>
           static_cast<const CopAndAngle*>(r)->distance ? 1 : -1;
}

void AIPursuit::AssignCopsInCircle(CopAndAngle* cops,int count,float radius,const UMath::Vector3&,const UMath::Vector3&)
{
    std::qsort(cops,count,sizeof(CopAndAngle),CopAndAngleSortPredicate);
    int start=0;
    float smallest=4.0f;
    for(int i=0;i<count;++i) {
        float phase=std::fabs(cops[i].angle);
        if(phase<smallest) {
            smallest=phase;
            start=i;
        }
    }
    const float step=static_cast<float>(6.2831852/count);
    for(int i=0;i<count;++i) {
        const long double angle=static_cast<long double>(i)*step;
        CopAndAngle& slot=cops[(start+i)%count];
        UMath::Vector3 position={static_cast<float>(std::sin(angle)*radius),0.0f,static_cast<float>(std::cos(angle)*radius)};
        slot.cop->SetInPositionOffset(position);
        slot.cop->SetInPositionGoal(kPullOverGoal);
        slot.cop->DoInPositionGoal();
    }
}

struct _type_AIPursuitSetupCollapseCopAngles;
bool AIPursuit::SetupCollapse(const Pursuers& cops,int max_inner,float inner_radius,float outer_radius)
{
    if(inner_radius<3.0f) inner_radius=3.0f;
    if(outer_radius<inner_radius+1.0f) outer_radius=inner_radius+1.0f;
    UTL::Std::vector<CopAndAngle,_type_AIPursuitSetupCollapseCopAngles> angles;
    angles.reserve(cops.size());
    AITarget* target=GetTarget();
    UMath::Vector3 front=target->GetSpeed()<1.38888896f ? target->GetDirection() : target->GetLinearVelocity();
    PcNormalizeUMathVector3InPlace(front);
    UMath::Vector3 side={front.z,0.0f,-front.x};
    PcNormalizeUMathVector3InPlace(side);
    const UMath::Vector3 origin=target->GetPosition();
    const UCrc32 flee("AIGoalFleePursuit");
    for(Pursuers::const_iterator copIt=cops.begin(), copEnd=cops.end();copIt!=copEnd;++copIt) {
        IPursuitAI* cop=*copIt;
        IVehicleAI* ai=cop->PcQueryInterface<IVehicleAI>();
        if(!ai) continue;
        const UMath::Vector3& current=mTarget->GetPosition();
        const UMath::Vector3& car=ai->GetVehicle()->GetPosition();
        const long double x=static_cast<long double>(car.x)-current.x;
        const long double y=static_cast<long double>(car.y)-current.y;
        const long double z=static_cast<long double>(car.z)-current.z;
        if(rsqrt(static_cast<float>((z*z+y*y)+x*x))>60.0f || !ai->GetDrivableToTargetPos() || cop->GetSupportGoal()!=UCrc32::kNull ||
           ai->GetGoalName()==flee || ai->GetVehicle()->GetVehicleClass()==VehicleClass::CHOPPER) continue;
        const UMath::Vector3& position=ai->GetVehicle()->GetPosition();
        const UMath::Vector3 delta={position.x-origin.x,position.y-origin.y,position.z-origin.z};
        const float distance=PcMagnitudeUMathVector3(delta);
        const float forward=PcDotUMathVector3(front,delta);
        const float lateral=PcDotUMathVector3(side,delta);
        angles.push_back(CopAndAngle(cop,AI::Math::PcPursuitDirectionPhase(forward,lateral),distance));
    }
    if(angles.empty()) return false;
    int count=static_cast<int>(angles.size());
    int outer=0;
    if(count>max_inner) {
        std::qsort(&angles.front(),count,sizeof(CopAndAngle),CopAndAngleDistanceSortPredicate);
        outer=count-max_inner;
        AssignCopsInCircle(&angles.front(),outer,outer_radius,front,side);
        count=max_inner;
    }
    AssignCopsInCircle(&angles.front()+outer,count,inner_radius,front,side);
    return true;
}

void AIPursuit::UpdateOutOfFormationOffsets()
{
    ISimable* target=mTarget->GetSimable();
    IRigidBody* body=target ? target->PcQueryInterface<IRigidBody>() : 0;
    Pursuers cops;
    Vector3List positions;
    cops.reserve(mIVehicleList.size());
    positions.reserve(mIVehicleList.size());
    for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
        IVehicle* vehicle=*vehicleIt;
        if(vehicle->GetVehicleClass()==VehicleClass::CHOPPER) continue;
        IPursuitAI* cop=vehicle->PcQueryInterface<IPursuitAI>();
        if(!cop || cop->GetInFormation() || IsSupportVehicle(vehicle)) continue;
        UMath::Vector3 relative=vehicle->GetSimable()->GetPosition();
        const UMath::Vector3& origin=mTarget->GetPosition();
        relative.x-=origin.x;
        relative.y-=origin.y;
        relative.z-=origin.z;
        if(body) body->ConvertWorldToLocal(relative,false);
        cop->SetInPosition(false);
        cops.push_back(cop);
        positions.push_back(relative);
    }
    if(cops.empty()) return;
    FormationTargetList offsets;
    offsets.reserve(cops.size());
    for(int i=0;i<static_cast<int>(cops.size());++i) {
        const float x=3.5f*(((i/2+1)%3)-1);
        const float z=(25.0f+5.0f*(i/6))*(1-2*(i%2));
        const UMath::Vector3 targetOffset={x,0,z};
        offsets.push_back(FormationTarget(targetOffset,UMath::Vector3::kZero,UCrc32::kNull));
    }
    AssignClosestOffsets(positions,cops,offsets,false);
}

void AIPursuit::UpdateFormation(float dT)
{
    if(!mTarget->IsValid() || !mTarget->GetSimable()) return;
    IVehicleAI* ai=mTarget->GetSimable()->PcQueryInterface<IVehicleAI>();
    if(!ai || !mTarget->GetSimable()) return;
    IRigidBody* body=mTarget->GetSimable()->PcQueryInterface<IRigidBody>();
    if(!body) return;
    mFormation->Update(dT,this);
    Pursuers cops;
    Vector3List positions;
    cops.reserve(mIVehicleList.size());
    positions.reserve(mIVehicleList.size());
    const float range=PcDistanceUMathVector3(mTarget->GetPosition(),ai->GetCurrentRoad()->GetPosition())+60.0f;
    for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
        IVehicle* vehicle=*vehicleIt;
        IPursuitAI* cop=vehicle->PcQueryInterface<IPursuitAI>();
        if(!cop || IsSupportVehicle(vehicle)) continue;
        const bool chopper=vehicle->GetVehicleClass()==VehicleClass::CHOPPER;
        UMath::Vector3 relative=vehicle->GetSimable()->GetPosition();
        const UMath::Vector3& origin=mTarget->GetPosition();
        relative.x-=origin.x;
        relative.y-=origin.y;
        relative.z-=origin.z;
        cop->SetInFormation(false);
        if(chopper) {
            if(!mIsPerpBusted && !mIsPursuitBailed) AssignChopperGoal(cop);
            continue;
        }
        if(!vehicle->GetAIVehiclePtr()->GetDrivableToTargetPos() || PcMagnitudeUMathVector3(relative)>range) continue;
        body->ConvertWorldToLocal(relative,false);
        cops.push_back(cop);
        positions.push_back(relative);
    }
    FormationTargetList offsets;
    offsets.reserve(mFormation->GetTargetOffsets().size());
    EvenOutOffsets(positions,offsets);
    if(!positions.empty() && !offsets.empty()) AssignClosestOffsets(positions,cops,offsets,true);
    UpdateOutOfFormationOffsets();

    int inFormation=0;
    unsigned int inPosition=0;
    float totalDistance=0.0f;
    for(unsigned int i=0;i<cops.size();++i) {
        IPursuitAI* cop=cops[i];
        if(cop->GetInFormation()) {
            ++inFormation;
            const UMath::Vector3& offset=cop->GetPursuitOffset();
            const long double x=static_cast<long double>(offset.x)-positions[i].x;
            const long double z=static_cast<long double>(offset.z)-positions[i].z;
            const float distance=rsqrt(static_cast<float>(x*x+z*z));
            if(distance<4.0f) {
                totalDistance+=distance;
                cop->SetInPosition(true);
                ++inPosition;
                continue;
            }
        }
        cop->SetInPosition(false);
    }

    Attrib::Gen::pursuitlevels* level=0;
    if(ISimable* simable=mTarget->GetSimable()) {
        if(IPerpetrator* perp=simable->PcQueryInterface<IPerpetrator>()) level=perp->GetPursuitLevelAttrib();
    }
    float collapseSpeed=level->CollapseSpeed()*0.27777779f;
    if(mIsAJerk) collapseSpeed=34.72222519f;
    if(mBreakerTimer>=0.0f && mFormation->GetFinisherTime()>mBreakerTimer && !mIsPerpBusted && !mIsPursuitBailed) {
        mBreakerTimer+=dT;
        return;
    }
    if(level && mTarget->GetSpeed()<collapseSpeed && inFormation>0 && !mIsPerpBusted && mIsPerpInSight && !mIsPursuitBailed) {
        float outer=level->CollapseOuterRadius();
        int inner=level->CollapseInnerRadius();
        mCollapseActive=SetupCollapse(cops,level->MaxCopsCollapsing(),static_cast<float>(inner),outer);
        if(mCollapseActive && mGroundSupportRequest.mSupportRequestStatus==GroundSupportRequest::ACTIVE && mGroundSupportRequest.mHeavySupport) {
            for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
                IVehicle* vehicle=*vehicleIt;
                if(IsSupportVehicle(vehicle)) {
                    if(IPursuitAI* cop=vehicle->PcQueryInterface<IPursuitAI>()) cop->StartFlee();
                }
            }
            mGroundSupportRequest.Reset();
        }
        return;
    }
    if(!mIsPerpBusted && (mBreakerTimer>=0.0f || mCollapseActive)) {
        mInFormationTimer=0.0f;
        mBreakerTimer=-1.0f;
        mCollapseActive=false;
        for(Pursuers::iterator copIt=cops.begin(), copEnd=cops.end();copIt!=copEnd;++copIt) {
            IPursuitAI* cop=*copIt;
            if(!cop) continue;
            cop->SetInPositionGoal(UCrc32::kNull);
            cop->StartPursuit(mTarget,0);
        }
        for(IVehicle** vehicleIt=mIVehicleList.begin();vehicleIt!=mIVehicleList.end();++vehicleIt) {
            IVehicle* vehicle=*vehicleIt;
            IPursuitAI* cop=vehicle->PcQueryInterface<IPursuitAI>();
            if(!cop) continue;
            const UCrc32 goal=vehicle->GetAIVehiclePtr()->GetGoalName();
            if(goal==cop->GetInPositionGoal() || goal==kPullOverGoal) {
                cop->SetInPositionGoal(UCrc32::kNull);
                cop->StartPursuit(mTarget,0);
            }
        }
        return;
    }
    if(mFormation->GetHasFinisher() && inPosition && !mCollapseActive && !mIsPerpBusted && !mIsPursuitBailed) {
        const float average=totalDistance/inPosition;
        const long double tolerance=4.0L*mFormation->GetFinisherTolerance();
        const float delta=PcClampScalar(static_cast<float>((tolerance+tolerance-average)/tolerance),-1.0f,1.0f);
        mInFormationTimer=static_cast<float>(static_cast<long double>(delta)*dT+mInFormationTimer);
        if(mInFormationTimer<0.0f) mInFormationTimer=0.0f;
        if(mFormation->GetTimeToFinisher()<=mInFormationTimer) {
            if(inPosition>=mFormation->GetMinFinisherCops()) {
                mBreakerTimer=0.0f;
                for(Pursuers::iterator copIt=cops.begin(), copEnd=cops.end();copIt!=copEnd;++copIt) {
                    IPursuitAI* cop=*copIt;
                    if(cop && cop->GetInFormation() && cop->GetInPositionGoal()!=UCrc32::kNull)
                        cop->DoInPositionGoal();
                }
            } else {
                mInFormationTimer=mFormation->GetTimeToFinisher()-0.01f;
            }
        }
    } else {
        mInFormationTimer=0.0f;
    }
}

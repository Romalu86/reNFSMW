#define WROADNETWORK_NATIVE_SCALE_STORAGE
#include "../../world/WRoadNetwork.h"
#undef WROADNETWORK_NATIVE_SCALE_STORAGE
#include "../WWorld.h"
#include "../../Sim/SimSubSystem.h"
#include "WGrid.h"
#include "../../world/TrackPath.hpp"
#include "../../../libs/support/utility/UTLFastVector.h"
#include "../../../bware/inc/bList.hpp"
#include "../../Sim/SimActivity.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GMarker.h"
#include "../../AI/AIVehicle.h"
#include "../../interfaces/IBody.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/IArticulatedVehicle.h"
#include "../../AI/AITarget.h"
#include "../../../bware/inc/bMath.hpp"
#include "../../../bware/inc/bware.hpp"
#include <cmath>

namespace VehicleClass { extern const UCrc32 TRACTOR,TRAILER; }
extern "C" float rsqrt(float);
const WRoadSegment* GetAttachedDirectionalSegment(const WRoadNode*,short);

// Original SEGMENT_SET debug type: set<short int, _type_set>.
struct _type_set;

// Same original CPP-local declaration as WPathFinder.cpp; native84-byte object.
class AStarSearch;
class PathFinder : public Sim::Activity
{
public:
    PathFinder();
    static Sim::IActivity* Construct(Sim::Param params);
    virtual ~PathFinder();
    virtual bool OnTask(HSIMTASK,float);
    static PathFinder* Get();
    static void Set(PathFinder*);
    void Cancel(WRoadNav*);
    void Service(float);
    void ServiceAll();
    AStarSearch* Pending(WRoadNav*);
    AStarSearch* Submit(WRoadNav*,const UMath::Vector3*,const UMath::Vector3*,const char*);
private:
    HSIMTASK mSimTask;
    friend class WRoadNav;
    static PathFinder* pInstance;
    bTList<AStarSearch> lSearches;
};


#pragma bss_seg(push, ".bss$7A2")
WRoad* WRoadNetwork::fRoads;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7A3")
WRoadNode* WRoadNetwork::fNodes;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7A4")
WRoadProfile* WRoadNetwork::fProfiles;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7A5")
WRoadSegment* WRoadNetwork::fSegments;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7A6")
WRoadIntersection* WRoadNetwork::fIntersections;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7A7")
unsigned int WRoadNetwork::fNumRoads;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7A8")
unsigned int WRoadNetwork::fNumNodes;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7A9")
unsigned int WRoadNetwork::fNumProfiles;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AA")
unsigned int WRoadNetwork::fNumSegments;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AB")
unsigned int WRoadNetwork::fNumIntersections;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AC")
WRoadProfile WRoadNetwork::fInvalidProfile;
#pragma bss_seg(pop)
bool WRoadNetwork::fValid;
#pragma bss_seg(push, ".bss$7AD")
bool WRoadNetwork::fValidRaceFilter;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AE")
bool WRoadNetwork::fValidTrafficRoads;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AF")
unsigned long WRoadNetwork::fSegmentStamp;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AG")
WRoadNetwork* WRoadNetwork::fgRoadNetwork;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AH")
unsigned int WRoadNetwork::nRoadMemoryUsage;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AI")
unsigned int WRoadNetwork::nNodeMemoryUsage;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AJ")
unsigned int WRoadNetwork::nProfileMemoryUsage;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AK")
unsigned int WRoadNetwork::nSegmentMemoryUsage;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AL")
unsigned int WRoadNetwork::nIntersectionMemoryUsage;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7AM")
unsigned int WRoadNetwork::nTotalMemoryUsage;
#pragma bss_seg(pop)
// Native storage 009B3A14 is zero-filled before the CRT initializer.
#pragma bss_seg(push, ".bss$RN2")
float roadSegmentLengthUnit;
#pragma bss_seg(pop)

// Native CRT entries 008EB064 and 008EB074 point to the two independent
// 11-byte initializers at 0088D520 and 0088D560. These are ordinary C++
// assignments and ordinary linker relocations, not embedded machine code.
extern "C" void __cdecl WRoadNetwork_InitializeScaleDown()
{
    kFloatScaleDown = 100.0f / 8191.0f;
}
extern "C" void __cdecl WRoadNetwork_InitializeLengthUnit()
{
    roadSegmentLengthUnit = 1000.0f / 65535.0f;
}
// Separate real pointer contributions allow the native nonadjacent CRT slots.
#pragma section(".CRT$XCW", read, write)
extern "C" __declspec(allocate(".CRT$XCW"))
void (__cdecl * const WRoadNetwork_CRTScaleDown)() = WRoadNetwork_InitializeScaleDown;
#pragma section(".CRT$XCX", read, write)
extern "C" __declspec(allocate(".CRT$XCX"))
void (__cdecl * const WRoadNetwork_CRTLengthUnit)() = WRoadNetwork_InitializeLengthUnit;
#pragma bss_seg(push, ".bss$7AN")
bool bAiRandomTurns;
#pragma bss_seg(pop)
float navigationApexAngleLimit=3.1415927410125732f;

int SegmentLeftRight(const WRoadSegment* segment,int which_node,bool* sharp)
{
    UMath::Vector2 in,out;
    segment->GetForwardVec(which_node,in);
    segment->GetForwardVec(which_node^1,out);
    if(!which_node)
    {
        out.x=-out.x;
        out.y=-out.y;
        in.x=-in.x;
        in.y=-in.y;
    }
    if(sharp) *sharp=false;
    const float dot=static_cast<float>(in.x*out.x
        +in.y*out.y);
    const float cross=in.y*out.x-in.x*out.y;
    if(dot<0.0f)
    {
        if(sharp && dot<-0.2f) *sharp=true;
        return cross>0.0f?-1:1;
    }
    if(cross>0.5f) return -1;
    if(cross<-0.5f) return 1;
    return 0;
}

float WRoadNav::CookieTrailCurvature(const UMath::Vector3& car_position,
    const UMath::Vector3& car_velocity)
{
    if(!pCookieTrail) return 0.0f;
    float road_curvature=0.0f,apex=0.0f;
    if(pCookieTrail->Count()>2 && bCookieTrail && (nRoadOcclusion || nAvoidableOcclusion)
        && !IsOccludedFromBehind())
    {
        UMath::Vector3 current_to_apex;
        PcSubtractUMathVector3(fOccludedPosition,car_position,current_to_apex);
        current_to_apex.y=0.0f;
        float dist_to_apex=PcNormalizeUMathVector3InPlace(current_to_apex);
        const int apex_cookie_index=ClosestCookieAhead(fApexPosition,0);
        if(dist_to_apex>1.0f && apex_cookie_index>=0)
        {
            const NavCookie& cookie=pCookieTrail->NthOldest(apex_cookie_index);
            const float width=static_cast<float>(std::fabs(static_cast<float>(cookie.RightOffset)-cookie.LeftOffset));
            dist_to_apex=PcScalarMaximum(dist_to_apex,width);
            UMath::Vector3 apex_to_nav;
            PcSubtractUMathVector3(fPosition,fApexPosition,apex_to_nav);
            apex_to_nav.y=0.0f;
            PcNormalizeUMathVector3InPlace(apex_to_nav);
            const float sina=PcClampScalarUpperFirst(static_cast<float>(
                static_cast<float>(current_to_apex.z)*apex_to_nav.x
                -static_cast<float>(apex_to_nav.z)*current_to_apex.x),-1.0f,1.0f);
            apex=PcScalarAbsoluteOrdered(static_cast<float>(std::asin(static_cast<float>(sina))*1.0f));
            const float dot=static_cast<float>(apex_to_nav.z)*current_to_apex.z
                +static_cast<float>(current_to_apex.x)*apex_to_nav.x;
            if(dot<0.0f) apex=static_cast<float>(3.1415927410125732f-static_cast<float>(apex));
            dist_to_apex=PcScalarMaximum(dist_to_apex,1.0f);
            const float limited=PcScalarMinimum(apex,1.5707963705062866f);
            apex=static_cast<float>(std::sin(static_cast<float>(limited)*1.0f)*apex);
            if(nAvoidableOcclusion)
            {
                const float speed=static_cast<float>((static_cast<float>(current_to_apex.z)*car_velocity.z
                    +static_cast<float>(current_to_apex.y)*car_velocity.y)
                    +static_cast<float>(current_to_apex.x)*car_velocity.x);
                const float fraction=PcClampedRangeFraction(static_cast<float>(static_cast<float>(speed)-fOccludingTrailSpeed),0.0f,speed);
                apex=static_cast<float>(static_cast<float>(fraction)*fraction*apex);
            }
            apex=static_cast<float>(static_cast<float>(PcClampScalarUpperFirst(apex,0.0f,navigationApexAngleLimit))/dist_to_apex);
        }
    }
    float distance=0.0f,total_curvature=0.0f;
    float previous_curvature=0.0f;
    const int num_cookies=pCookieTrail->Count();
    for(int i=nCookieIndex;i<num_cookies;++i)
    {
        const NavCookie& cookie=pCookieTrail->NthOldest(i);
        const float raw_curvature=cookie.Curvature;
        float curvature=0.01f;
        if(raw_curvature<0.01f)
            curvature=-0.01f>raw_curvature?-0.01f:raw_curvature;
        if(i>nCookieIndex)
        {
            const float length=cookie.Length;
            const float avg_curvature=(static_cast<float>(curvature)+previous_curvature)*0.5f;
            total_curvature+=avg_curvature*length;
            distance+=length;
        }
        previous_curvature=curvature;
    }
    if(distance>0.0f) road_curvature=static_cast<float>(std::fabs(total_curvature/distance));
    return road_curvature>apex?road_curvature:apex;
}

bool WRoadNav::ChangeDragDecision(int left_right)
{
    const int segment_number=fSegmentInd;
    const WRoadSegment* segment=GetSegment();
    if(!segment->IsDecision()) return false;
    const int from_which_node=fNodeInd^1;
    const WRoadNode* from_node=WRoadNetwork::Get().GetNode(segment->fNodeIndex[from_which_node]);
    UMath::Vector2 ray;
    segment->GetForwardVec(from_which_node^1,ray);
    if(from_which_node==1)
    {
        ray.x=-ray.x;
        ray.y=-ray.y;
    }
    PcNormalizeUMathVector2InPlace(ray);
    float best=0.7f;
    const float sign=left_right<0?1.0f:-1.0f;
    int new_which_node=0;
    const WRoadSegment* new_segment=0;
    for(int i=0;i<from_node->fNumSegments;++i)
    {
        const int index=from_node->fSegmentIndex[i];
        if(index==segment_number) continue;
        const WRoadSegment* candidate=WRoadNetwork::Get().GetSegment(index);
        if(!candidate->IsDecision() || !candidate->IsInRace()) continue;
        const int to_which_node=from_node->fIndex==candidate->fNodeIndex[0]?1:0;
        UMath::Vector2 departing_ray;
        candidate->GetForwardVec(to_which_node,departing_ray);
        if(!to_which_node)
        {
            departing_ray.x=-departing_ray.x;
            departing_ray.y=-departing_ray.y;
        }
        PcNormalizeUMathVector2InPlace(departing_ray);
        const long double cross=(static_cast<float>(departing_ray.y)*ray.x
            -static_cast<float>(departing_ray.x)*ray.y)*sign;
        if(!(cross>=0.0f)) continue;
        const long double dot=static_cast<float>(departing_ray.y)*ray.y
            +static_cast<float>(departing_ray.x)*ray.x;
        if(best<dot)
        {
            best=static_cast<float>(dot);
            new_which_node=to_which_node;
            new_segment=candidate;
        }
    }
    if(!new_segment) return false;
    const int new_segment_number=new_segment->fIndex;
    const bool inverted=(new_which_node==1)^new_segment->IsProfileInverted(new_which_node);
    const WRoadProfile* profile=WRoadNetwork::Get().GetSegmentProfile(*new_segment,new_which_node);
    const int num_lanes=profile->fNumZones;
    const int stop=left_right<0?-1:num_lanes;
    int lane=profile->GetMiddleZone(inverted);
    for(int candidate=left_right<0?num_lanes-1:0;candidate!=stop;candidate+=left_right)
    {
        if(IsDrivable(profile->GetLaneType(candidate,inverted)))
        {
            lane=candidate;
            break;
        }
    }
    const float offset=profile->GetRelativeLaneOffset(lane,inverted);
    fLaneOffset=offset;
    fToLaneOffset=offset;
    fFromLaneOffset=offset;
    fNodeInd=static_cast<char>(new_which_node);
    fSegmentInd=static_cast<short>(new_segment_number);
    SetControlPos(*new_segment,false);
    SetBoundPos(*new_segment,offset,false);
    RebuildSplines(new_segment);
    UMath::Vector3 intersect;
    FindClosestOnSpline(fPosition,intersect,fSegTime,0.1f,new_segment_number);
    EvaluateSplines(new_segment);
    return true;
}

void WRoadNav::ChangeDragLanes(int left_right)
{
    const WRoadSegment* segment=GetSegment();
    const WRoadProfile* profile=WRoadNetwork::Get().GetSegmentProfile(*segment,fNodeInd);
    const bool inverted=(fNodeInd==0)^segment->IsProfileInverted(fNodeInd);
    float current_offset=fLaneOffset;
    if(!left_right && pAIVehicle)
    {
        ISimable* simable=pAIVehicle->GetSimable();
        if(simable)
        {
            const IRigidBody* car=simable->GetRigidBody();
            if(car)
            {
                WRoadNav temp_nav;
                temp_nav.SetRaceFilter(true);
                temp_nav.InitAtPoint(car->GetPosition(),fForwardVector,false,1.0f);
                if(temp_nav.IsValid()) current_offset=temp_nav.GetLaneOffset();
            }
        }
    }
    int lane=profile->GetMiddleZone(inverted);
    while(!IsSelectable(profile->GetLaneType(lane,inverted))) ++lane;
    long double offset_difference=std::fabs(static_cast<long double>(profile->GetRelativeLaneOffset(lane,inverted))-current_offset);
    const int num_lanes=profile->fNumZones;
    for(int i=0;i<num_lanes;++i)
    {
        if(!IsSelectable(profile->GetLaneType(i,inverted))) continue;
        const float difference=static_cast<float>(static_cast<long double>(profile->GetRelativeLaneOffset(i,inverted))-current_offset);
        long double bounded=difference>-offset_difference?difference:-offset_difference;
        if(offset_difference<bounded) bounded=offset_difference;
        if(bounded==difference)
        {
            lane=i;
            offset_difference=std::fabs(static_cast<long double>(difference));
        }
    }
    if(left_right)
    {
        const int original_lane=lane;
        int candidate=lane+left_right;
        bool changed=false;
        while(candidate<num_lanes && candidate>=0)
        {
            const int type=profile->GetLaneType(candidate,inverted);
            if(!IsDrivable(type)) break;
            if(IsSelectable(type))
            {
                lane=candidate;
                changed=lane!=original_lane;
                break;
            }
            candidate+=left_right;
        }
        if(!changed && ChangeDragDecision(left_right)) return;
    }
    ChangeLanes(profile->GetRelativeLaneOffset(lane,inverted),0.0f);
}

void WRoadNav::UpdateOccludedPosition(bool occlude_avoidables)
{
    if(!bCookieTrail) return;
    nRoadOcclusion=0;
    nAvoidableOcclusion=0;
    bOccludedFromBehind=false;
    fOccludingTrailSpeed=0.0f;
    if(!pAIVehicle) return;
    ISimable* simable=pAIVehicle->GetSimable();
    if(!simable) return;
    const IRigidBody* car=simable->GetRigidBody();
    if(!car) return;
    const int num_cookies=pCookieTrail->Count();
    if(num_cookies<=0) return;
    UMath::Vector3 car_forward_3d;
    car->GetForwardVector(car_forward_3d);
    const UMath::Vector3& car_velocity_3d=car->GetLinearVelocity();
    const UMath::Vector3& body_position=car->GetPosition();
    UMath::Vector3 car_position_3d={
        static_cast<float>(static_cast<float>(car_forward_3d.x)*0.0f+body_position.x),
        static_cast<float>(static_cast<float>(car_forward_3d.y)*0.0f+body_position.y),
        static_cast<float>(static_cast<float>(car_forward_3d.z)*0.0f+body_position.z)};
    const bool traffic=fNavType==kTypeTraffic;
    const float look_max=traffic?4.0f:8.0f;
    const float out_bounds=traffic?1.5f:1.0f;
    float look_ahead=2.0f;
    float current_dot=0.0f;
    int n=nCookieIndex;
    for(;n<num_cookies;++n)
    {
        const NavCookie& cookie=pCookieTrail->NthOldest(n);
        const float dx=car_position_3d.x-cookie.Centre.x;
        const float dz=static_cast<float>(car_position_3d.z)-cookie.Centre.z;
        const float dot=dz*cookie.Forward.y+static_cast<float>(dx)*cookie.Forward.x;
        const float stored_dot=static_cast<float>(dot);
        if(dot>=0.0f)
        {
            nCookieIndex=n;
            current_dot=stored_dot;
            const float offset=static_cast<float>(dx)*cookie.Forward.y-dz*cookie.Forward.x;
            const float left_gap=static_cast<float>(cookie.LeftOffset-offset);
            float out_of_bounds=offset-cookie.RightOffset;
            if(!(out_of_bounds>left_gap)) out_of_bounds=left_gap;
            out_of_bounds+=out_bounds;
            if(0.0f>out_of_bounds) out_of_bounds=0.0f;
            look_ahead+=out_of_bounds*2.0f;
            if(look_max<look_ahead) look_ahead=look_max;
        }
        if(-look_ahead>stored_dot) break;
    }
    const NavCookie& current_cookie=pCookieTrail->NthOldest(nCookieIndex);
    const int next_cookie_index=nCookieIndex+1;
    if(next_cookie_index<num_cookies)
    {
        const NavCookie& next_cookie=pCookieTrail->NthOldest(next_cookie_index);
        const float dx=car_position_3d.x-next_cookie.Centre.x;
        const float dz=static_cast<float>(car_position_3d.z)-next_cookie.Centre.z;
        const float sum=std::fabs(dz*current_cookie.Forward.y
            +static_cast<float>(dx)*current_cookie.Forward.x)+current_dot;
        const float current_blend=sum>0.001f?static_cast<float>(1.0f-current_dot/sum):1.0f;
        const float next_blend_wide=1.0f-current_blend;
        const float next_blend=static_cast<float>(next_blend_wide);
        mCurrentCookie.Left.x=static_cast<float>(static_cast<float>(current_blend)*current_cookie.Left.x
            +next_blend_wide*next_cookie.Left.x);
        mCurrentCookie.Left.y=static_cast<float>(next_blend_wide*next_cookie.Left.y
            +static_cast<float>(current_blend)*current_cookie.Left.y);
        mCurrentCookie.Right.x=static_cast<float>(next_blend_wide*next_cookie.Right.x
            +static_cast<float>(current_blend)*current_cookie.Right.x);
        mCurrentCookie.Right.y=static_cast<float>(static_cast<float>(current_blend)*current_cookie.Right.y
            +next_blend_wide*next_cookie.Right.y);
        mCurrentCookie.Forward.x=static_cast<float>(static_cast<float>(current_blend)*current_cookie.Forward.x
            +next_blend_wide*next_cookie.Forward.x);
        mCurrentCookie.Forward.y=static_cast<float>(static_cast<float>(current_blend)*current_cookie.Forward.y
            +next_blend_wide*next_cookie.Forward.y);
        PcNormalizeUMathVector2InPlace(mCurrentCookie.Forward);
        mCurrentCookie.Centre.x=static_cast<float>(static_cast<float>(current_blend)*current_cookie.Centre.x
            +static_cast<float>(next_blend)*next_cookie.Centre.x);
        mCurrentCookie.Centre.y=static_cast<float>(static_cast<float>(next_blend)*next_cookie.Centre.y
            +static_cast<float>(current_blend)*current_cookie.Centre.y);
        mCurrentCookie.Centre.z=static_cast<float>(static_cast<float>(current_blend)*current_cookie.Centre.z
            +static_cast<float>(next_blend)*next_cookie.Centre.z);
        mCurrentCookie.LeftOffset=static_cast<float>((static_cast<float>(next_cookie.LeftOffset)-current_cookie.LeftOffset)
            *current_blend+current_cookie.LeftOffset);
        mCurrentCookie.RightOffset=static_cast<float>((static_cast<float>(next_cookie.RightOffset)-current_cookie.RightOffset)
            *current_blend+current_cookie.RightOffset);
        const int current_segment_number=current_cookie.SegmentNumber;
        const int next_segment_number=next_cookie.SegmentNumber;
        const float current_parameter=static_cast<float>(current_cookie.SegmentParameter)*0.000015259021893143654f;
        const float next_parameter=static_cast<float>(next_cookie.SegmentParameter)*0.000015259021893143654f;
        if(current_segment_number==next_segment_number)
        {
            mCurrentCookie.SegmentNumber=current_segment_number;
            mCurrentCookie.SegmentNodeInd=current_cookie.SegmentNodeInd;
            mCurrentCookie.SetSegmentParameter(static_cast<float>((next_parameter-current_parameter)*current_blend+current_parameter));
        }
        else
        {
            const float next_segment_length=static_cast<float>(WRoadNetwork::Get().GetSegment(next_segment_number)->nLength)*roadSegmentLengthUnit;
            const float current_segment_length=static_cast<float>(WRoadNetwork::Get().GetSegment(current_segment_number)->nLength)*roadSegmentLengthUnit;
            const float current_dist=(current_parameter-1.0f)*current_segment_length;
            const float next_dist=next_parameter*next_segment_length;
            const float distance=(next_dist-current_dist)*current_blend+current_dist;
            if(distance<0.0f)
            {
                mCurrentCookie.SegmentNumber=current_segment_number;
                mCurrentCookie.SegmentNodeInd=current_cookie.SegmentNodeInd;
                mCurrentCookie.SetSegmentParameter(static_cast<float>((distance+current_segment_length)/current_segment_length));
            }
            else
            {
                mCurrentCookie.SegmentNumber=next_segment_number;
                mCurrentCookie.SegmentNodeInd=next_cookie.SegmentNodeInd;
                mCurrentCookie.SetSegmentParameter(static_cast<float>(distance/next_segment_length));
            }
        }
    }
    else
    {
        mCurrentCookie.Forward=current_cookie.Forward;
        mCurrentCookie.LeftOffset=current_cookie.LeftOffset;
        mCurrentCookie.RightOffset=current_cookie.RightOffset;
        mCurrentCookie.SegmentNumber=current_cookie.SegmentNumber;
        mCurrentCookie.SegmentNodeInd=current_cookie.SegmentNodeInd;
        mCurrentCookie.Left.x=static_cast<float>(static_cast<float>(current_dot)*current_cookie.Forward.x+current_cookie.Left.x);
        mCurrentCookie.Left.y=static_cast<float>(static_cast<float>(current_dot)*current_cookie.Forward.y+current_cookie.Left.y);
        mCurrentCookie.Right.x=static_cast<float>(static_cast<float>(current_dot)*current_cookie.Forward.x+current_cookie.Right.x);
        mCurrentCookie.Right.y=static_cast<float>(static_cast<float>(current_dot)*current_cookie.Forward.y+current_cookie.Right.y);
        mCurrentCookie.Centre.x=static_cast<float>(static_cast<float>(current_dot)*current_cookie.Forward.x+current_cookie.Centre.x);
        mCurrentCookie.Centre.z=static_cast<float>(static_cast<float>(current_dot)*current_cookie.Forward.y+current_cookie.Centre.z);
        mCurrentCookie.Centre.y=current_cookie.Centre.y;
    }
    const float dx=car_position_3d.x-mCurrentCookie.Centre.x;
    const float dz=static_cast<float>(car_position_3d.z)-mCurrentCookie.Centre.z;
    const float current_offset=static_cast<float>(static_cast<float>(dx)*mCurrentCookie.Forward.y-dz*mCurrentCookie.Forward.x);
    float out_of_bounds=static_cast<float>(mCurrentCookie.LeftOffset)-current_offset;
    const float right_gap=static_cast<float>(current_offset)-mCurrentCookie.RightOffset;
    const float stored_right_gap=static_cast<float>(right_gap);
    if(right_gap>out_of_bounds) out_of_bounds=stored_right_gap;
    mOutOfBounds=static_cast<float>(out_of_bounds+fVehicleHalfWidth);
    if(n>=num_cookies) return;
    NavCookie cookies[33];
    { const NavCookie initial={}; cookies[num_cookies]=initial; }
    const int first_index=n;
    int last_visible=n,occluding_index=n,left_limit_index=n,right_limit_index=n;
    bVector2* occluder=0;
    bool left_occlusion=false;
    for(int i=n;i<num_cookies;++i) cookies[i]=pCookieTrail->NthOldest(i);
    const bVector2 car_velocity(car_velocity_3d.x, car_velocity_3d.z);
    if(occlude_avoidables)
    {
        const float delta_offset=static_cast<float>(static_cast<float>(car_velocity.x)*mCurrentCookie.Forward.y
            -static_cast<float>(car_velocity.y)*mCurrentCookie.Forward.x);
        HolePunchAvoidables(cookies+n,num_cookies-n,current_offset,delta_offset);
    }
    car_position_3d.x=static_cast<float>(static_cast<float>(car_velocity_3d.x)*0.0f+car_position_3d.x);
    car_position_3d.y=static_cast<float>(static_cast<float>(car_velocity_3d.y)*0.0f+car_position_3d.y);
    car_position_3d.z=static_cast<float>(static_cast<float>(car_velocity_3d.z)*0.0f+car_position_3d.z);
    bInitializeBoundingBox(&vCookieTrailBoxMin,&vCookieTrailBoxMax);
    bVector2 left_limit(0.0f, 0.0f),right_limit(0.0f, 0.0f);
    for(;n<=num_cookies;++n)
    {
        const NavCookie& cookie=cookies[n];
        const bVector2 left(cookie.Left.x, cookie.Left.y);
        const bVector2 right(cookie.Right.x, cookie.Right.y);
        const bVector2 car_to_left(left.x-car_position_3d.x, left.y-car_position_3d.z);
        const bVector2 car_to_right(right.x-car_position_3d.x, right.y-car_position_3d.z);
        if(n<num_cookies)
        {
            bExpandBoundingBox(&vCookieTrailBoxMin,&vCookieTrailBoxMax,&left);
            bExpandBoundingBox(&vCookieTrailBoxMin,&vCookieTrailBoxMax,&right);
        }
        if(n==first_index)
        {
            left_limit=car_to_left;
            right_limit=car_to_right;
        }
        else
        {
            const UMath::Vector3& centre=n==num_cookies?fPosition:cookie.Centre;
            const float centre_dx=centre.x-car_position_3d.x;
            const float centre_dz=static_cast<float>(centre.z)-car_position_3d.z;
            if(n!=num_cookies)
            {
                if(static_cast<float>(car_to_left.y)*left_limit.x
                    -static_cast<float>(left_limit.y)*car_to_left.x<0.0f)
                {
                    left_limit=car_to_left;
                    left_limit_index=n;
                }
                if(static_cast<float>(car_to_right.y)*right_limit.x
                    -static_cast<float>(right_limit.y)*car_to_right.x>0.0f)
                {
                    right_limit=car_to_right;
                    right_limit_index=n;
                }
            }
            if(static_cast<float>(left_limit.y)*centre_dx-centre_dz*left_limit.x<0.0f)
            {
                occluding_index=left_limit_index;
                occluder=&left_limit;
                left_occlusion=true;
            }
            else if(static_cast<float>(right_limit.y)*centre_dx-centre_dz*right_limit.x>0.0f)
            {
                occluding_index=right_limit_index;
                occluder=&right_limit;
                left_occlusion=false;
            }
            else last_visible=n;
        }
        if(static_cast<float>(right_limit.y)*left_limit.x
            -static_cast<float>(left_limit.y)*right_limit.x>0.0f) break;
    }
    if(last_visible<num_cookies && occluder)
    {
        const NavCookie& apex_cookie=cookies[occluding_index];
        const float elevation=apex_cookie.Centre.y-car_position_3d.y;
        fApexPosition.x=static_cast<float>(static_cast<float>(occluder->x)+car_position_3d.x);
        fApexPosition.y=static_cast<float>(static_cast<float>(elevation)+car_position_3d.y);
        fApexPosition.z=static_cast<float>(static_cast<float>(occluder->y)+car_position_3d.z);
        const unsigned int flags=apex_cookie.Flags;
        nRoadOcclusion=(flags&1)?0:(left_occlusion?-1:1);
        nAvoidableOcclusion=(flags&1)?(left_occlusion?-1:1):0;
        bOccludedFromBehind=nAvoidableOcclusion && (flags&2);
        if(bCookieTrail && (nRoadOcclusion || nAvoidableOcclusion))
        {
            const float apex_width=static_cast<float>(std::fabs(static_cast<float>(apex_cookie.RightOffset)-apex_cookie.LeftOffset));
            const bVector2 apex_2d(fApexPosition.x, fApexPosition.z);
            const bVector2 delta(apex_2d.x-car_position_3d.x, apex_2d.y-car_position_3d.z);
            bVector2 apex_to_car,apex_to_nav;
            bNormalize(&apex_to_car,&delta);
            const bVector2 nav_delta(apex_2d.x-fPosition.x, apex_2d.y-fPosition.z);
            bNormalize(&apex_to_nav,&nav_delta);
            const float distance=std::sqrt(static_cast<float>(delta.x)*delta.x
                +static_cast<float>(delta.y)*delta.y);
            const bVector2 desired_delta(static_cast<float>(apex_to_nav.x*distance), static_cast<float>(apex_to_nav.y*distance))
;
            const bVector2 desired_position(desired_delta.x+apex_2d.x, apex_2d.y+desired_delta.y);
            const bVector2 sum(apex_to_car.x+apex_to_nav.x, apex_to_car.y+apex_to_nav.y);
            bVector2 perp;
            bNormalize(&perp,&sum);
            const float projection_wide=(static_cast<float>(desired_position.y)-apex_2d.y)*perp.y
                +(static_cast<float>(desired_position.x)-apex_2d.x)*perp.x;
            float projection=projection_wide<apex_width?static_cast<float>(projection_wide):apex_width;
            if(nAvoidableOcclusion)
            {
                const float closing_speed=static_cast<float>(apex_to_car.x)*car_velocity.x
                    +static_cast<float>(apex_to_car.y)*car_velocity.y;
                const float ratio=PcClampedRangeFraction(static_cast<float>(closing_speed-fOccludingTrailSpeed),
                    0.0f,static_cast<float>(closing_speed+closing_speed));
                const float scaled=(static_cast<float>(ratio)+ratio)*projection;
                projection=static_cast<float>(scaled);
                if(!(scaled<apex_width)) projection=apex_width;
            }
            fOccludedPosition.y=fApexPosition.y;
            fOccludedPosition.x=static_cast<float>(static_cast<float>(perp.x)*projection+fApexPosition.x);
            fOccludedPosition.z=static_cast<float>(static_cast<float>(perp.y)*projection+fApexPosition.z);
        }
        else fOccludedPosition=fPosition;
    }
    if(!nAvoidableOcclusion)
    {
        fOccludingTrailSpeed=0.0f;
        bOccludedFromBehind=false;
    }
}

int WRoadNav::FetchAvoidables(IBody** avoidables,int listsize) const
{
    IVehicleAI* my_ai=pAIVehicle;
    if(!my_ai) return 0;
    IPursuit* my_pursuit=my_ai->GetPursuit();
    IPursuitAI* pursuit_ai=my_ai->PcQueryInterface<IPursuitAI>();
    const bool is_formation_cop=pursuit_ai && pursuit_ai->GetInFormation();
    ISimable* my_pursuit_target=0;
    if(my_pursuit && is_formation_cop)
    {
        AITarget* target=my_pursuit->GetTarget();
        if(target) my_pursuit_target=target->GetSimable();
    }
    IArticulatedVehicle* articulated=my_ai->PcQueryInterface<IArticulatedVehicle>();
    int num_avoidables=0;
    const AvoidableList& avoidable_list=my_ai->GetAvoidableList();
    for(AvoidableList::const_iterator iter=avoidable_list.begin();
        iter!=avoidable_list.end() && num_avoidables<listsize;++iter)
    {
        AIAvoidable* av=*iter;
        if(!av->mUnk) continue;
        IBody* avoidable_body=av->mUnk->PcQueryInterface<IBody>();
        if(!avoidable_body) continue;
        if(articulated)
        {
            IVehicle* trailer=articulated->GetTrailer();
            if(trailer && PcCompareCOMIdentity(avoidable_body,trailer) && articulated->IsHitched())
                continue;
        }
        if(is_formation_cop && my_pursuit)
        {
            IVehicleAI* other_ai=avoidable_body->PcQueryInterface<IVehicleAI>();
            if(other_ai && other_ai->GetPursuit()==my_pursuit)
            {
                if(PcCompareCOMIdentity(my_pursuit_target,other_ai)) continue;
                IPursuitAI* other_pursuit_ai;
                other_ai->PcQueryInterface<IPursuitAI>(&other_pursuit_ai);
                if(other_pursuit_ai && other_pursuit_ai->GetInFormation()) continue;
            }
        }
        avoidables[num_avoidables++]=avoidable_body;
    }
    return num_avoidables;
}

static float TimeToClosestApproach(const UMath::Vector3& p0,const UMath::Vector3& v0,
    const UMath::Vector3& p1,const UMath::Vector3& v1,float* closing_speed)
{
    const UMath::Vector3 p={p0.x-p1.x,p0.y-p1.y,p0.z-p1.z};
    const UMath::Vector3 v={v0.x-v1.x,v0.y-v1.y,v0.z-v1.z};
    UMath::Vector3 dir;
    PcNormalizeUMathVector3Threshold(p,dir);
    *closing_speed=static_cast<float>(-((static_cast<long double>(v.z)*dir.z
        +static_cast<long double>(v.y)*dir.y)+static_cast<long double>(v.x)*dir.x));
    const long double speed_squared=(static_cast<long double>(v.z)*v.z
        +static_cast<long double>(v.y)*v.y)+static_cast<long double>(v.x)*v.x;
    if(speed_squared<0.0001f) return 3.0f;
    const long double dot=(static_cast<long double>(p.z)*v.z
        +static_cast<long double>(p.y)*v.y)+static_cast<long double>(v.x)*p.x;
    return static_cast<float>(dot*(-1.0L/speed_squared));
}

void WRoadNav::HolePunchAvoidables(NavCookie* cookies,int num_cookies,
    float current_offset,float delta_offset)
{
    if(!num_cookies || !pAIVehicle) return;
    IVehicleAI* my_ai=pAIVehicle;
    if(!my_ai) return;
    IBody* avoidables[32];
    const int num_avoidables=FetchAvoidables(avoidables,32);
    if(!num_avoidables) return;
    IRigidBody* rigid_body;
    my_ai->PcQueryInterface(&rigid_body);
    const UMath::Vector3& my_position=rigid_body->GetPosition();
    const int current_cookie=ClosestCookieAhead(my_position,cookies,num_cookies,0);
    if(current_cookie<0) return;
    const NavCookie& my_cookie=cookies[current_cookie];
    const UMath::Vector3& my_velocity=rigid_body->GetLinearVelocity();
    UMath::Vector3 my_right,my_forward,my_dimension;
    rigid_body->GetRightVector(my_right);
    rigid_body->GetForwardVector(my_forward);
    rigid_body->GetDimension(my_dimension);
    const float my_speed=rigid_body->GetSpeed();
    bVector2 nav_forward(fForwardVector.x, fForwardVector.z);
    bNormalize(&nav_forward,&nav_forward);
    int closest_avoidable=num_cookies;
    const bool avoid_trailer_tail=fPathType==kPathRacer || fPathType==kPathPlayer;
    const bool traffic=fNavType==kTypeTraffic;
    const bool drag=GRaceStatus::IsDragRace();
    for(int i=0;i<num_avoidables;++i)
    {
        IBody* avoidable_body=avoidables[i];
        UMath::Matrix4 tranform;
        avoidable_body->GetTransform(tranform);
        UMath::Vector3 avoidable_position={tranform.v3.x,tranform.v3.y,tranform.v3.z};
        const float elevation=static_cast<float>(avoidable_position.y)-my_cookie.Centre.y;
        if(!(elevation>=-5.0f && elevation<=5.0f)) continue;
        UMath::Vector3 avoidable_dimension;
        avoidable_body->GetDimension(avoidable_dimension);
        IVehicle* vehicle;
        avoidable_body->PcQueryInterface(&vehicle);
        bool movable_vehicle=false;
        if(vehicle)
        {
            const int driver=static_cast<int>(vehicle->GetDriverClass());
            movable_vehicle=driver==1 || driver==4;
        }
        if(avoid_trailer_tail && movable_vehicle
            && PcScalarAbsoluteOrdered(static_cast<float>(static_cast<float>(tranform.v0.x)*my_cookie.Forward.x
                +static_cast<float>(tranform.v0.z)*my_cookie.Forward.y))>0.707f
            && vehicle && vehicle->GetVehicleClass()==VehicleClass::TRAILER)
        {
            PcMultiplyAddUMathVector3(reinterpret_cast<const UMath::Vector3&>(tranform.v2),-6.0f,
                avoidable_position,avoidable_position);
            avoidable_dimension.x=1.8f;
            avoidable_dimension.z=1.8f;
        }
        const float dx=static_cast<float>(avoidable_position.x)-my_position.x;
        const float dy=static_cast<float>(avoidable_position.y)-my_position.y;
        const float dz=static_cast<float>(avoidable_position.z)-my_position.z;
        float forward_projection=static_cast<float>(tranform.v2.x)*my_cookie.Forward.x
            +static_cast<float>(tranform.v2.z)*my_cookie.Forward.y;
        if(forward_projection<0.0f) forward_projection=-forward_projection;
        float right_projection=static_cast<float>(tranform.v0.x)*my_cookie.Forward.x
            +static_cast<float>(tranform.v0.z)*my_cookie.Forward.y;
        if(right_projection<0.0f) right_projection=-right_projection;
        const float his_extent=static_cast<float>((right_projection+1.0f)*avoidable_dimension.x
            +forward_projection*avoidable_dimension.z+0.5f);
        const float my_extent=static_cast<float>(static_cast<float>(my_dimension.z)+my_dimension.x+0.5f);
        const float dist_ahead=static_cast<float>(dz*my_cookie.Forward.y+dx*my_cookie.Forward.x);
        float forward_side=(static_cast<float>(tranform.v2.z)*my_right.z
            +static_cast<float>(tranform.v2.y)*my_right.y)+static_cast<float>(tranform.v2.x)*my_right.x;
        if(forward_side<0.0f) forward_side=-forward_side;
        float right_side=(static_cast<float>(tranform.v0.y)*my_right.y
            +static_cast<float>(tranform.v0.z)*my_right.z)+static_cast<float>(tranform.v0.x)*my_right.x;
        if(right_side<0.0f) right_side=-right_side;
        const float extent_side=static_cast<float>(forward_side*avoidable_dimension.z
            +right_side*avoidable_dimension.x+my_dimension.x);
        float side=(static_cast<float>(my_right.z)*dz+static_cast<float>(my_right.x)*dx)
            +static_cast<float>(my_right.y)*dy;
        if(side<0.0f) side=-side;
        const float dist_side=static_cast<float>(side);
        unsigned int cut_flags=0;
        if(!traffic && !(my_speed<20.0f))
        {
            if(static_cast<float>(dist_ahead)-his_extent<=my_extent) cut_flags=2;
        }
        else if(static_cast<float>(dist_ahead)+his_extent<my_extent) cut_flags=2;
        const float sum_extents=static_cast<float>(my_extent)+his_extent;
        const float stored_sum_extents=static_cast<float>(sum_extents);
        if(-sum_extents>dist_ahead) continue;
        if(static_cast<float>(dist_ahead)+his_extent<0.0f && dist_side<extent_side) continue;
        UMath::Vector3 his_velocity;
        avoidable_body->GetLinearVelocity(his_velocity);
        float gap=static_cast<float>(dist_ahead)-stored_sum_extents;
        if(!(gap>0.0f)) gap=0.0f;
        UMath::Vector3 my_nose=my_position;
        const float my_nose_offset=my_extent<gap?my_extent:gap;
        my_nose.x=static_cast<float>(my_nose_offset*my_cookie.Forward.x+my_nose.x);
        my_nose.z=static_cast<float>(my_nose_offset*my_cookie.Forward.y+my_nose.z);
        UMath::Vector3 his_nose=avoidable_position;
        if(his_extent<gap) gap=his_extent;
        his_nose.x=static_cast<float>(static_cast<float>(his_nose.x)-gap*my_cookie.Forward.x);
        his_nose.z=static_cast<float>(static_cast<float>(his_nose.z)-gap*my_cookie.Forward.y);
        float closing_speed=0.0f;
        float approach_time=TimeToClosestApproach(his_nose,his_velocity,my_nose,my_velocity,&closing_speed);
        bool blocked_traffic=false;
        if(!(cut_flags&2))
        {
            if(closing_speed<=0.0f)
            {
                float safe_distahead=stored_sum_extents;
                if(traffic) safe_distahead+=static_cast<float>(my_extent)*2.0L
                    +static_cast<float>(my_speed)*0.5f;
                if(dist_ahead>safe_distahead) continue;
                if(traffic && static_cast<float>(extent_side)+1.0f<dist_side) continue;
            }
            blocked_traffic=traffic;
        }
        if(!blocked_traffic && approach_time>=3.0f) continue;
        const float along_velocity=static_cast<float>(his_velocity.x)*my_cookie.Forward.x
            +static_cast<float>(his_velocity.z)*my_cookie.Forward.y;
        const float stored_along_velocity=static_cast<float>(along_velocity);
        UMath::Vector3 point_of_impact=avoidable_position;
        const float impact_travel=along_velocity*approach_time-stored_sum_extents;
        point_of_impact.x=static_cast<float>(impact_travel*my_cookie.Forward.x+point_of_impact.x);
        point_of_impact.z=static_cast<float>(impact_travel*my_cookie.Forward.y+point_of_impact.z);
        const int closest_cookie=ClosestCookieAhead(point_of_impact,cookies,num_cookies,0);
        if(closest_cookie<=-1) continue;
        const NavCookie& cookie=cookies[closest_cookie];
        UMath::Vector3 right,forward;
        PcScaleUMathVector3(reinterpret_cast<const UMath::Vector3&>(tranform.v0),avoidable_dimension.x,right);
        PcScaleUMathVector3(reinterpret_cast<const UMath::Vector3&>(tranform.v2),avoidable_dimension.z,forward);
        const bVector2 right_diagonal(forward.x-right.x, forward.z-right.z);
        const bVector2 left_diagonal(right.x+forward.x, right.z+forward.z);
        float avoidable_delta_offset=static_cast<float>(static_cast<float>(his_velocity.x)*cookie.Forward.y
            -static_cast<float>(his_velocity.z)*cookie.Forward.x);
        if(closest_cookie<closest_avoidable && dist_ahead>stored_sum_extents)
        {
            closest_avoidable=closest_cookie;
            fOccludingTrailSpeed=stored_along_velocity;
        }
        approach_time=PcClampScalar(approach_time,0.0f,1.0f);
        const float offset_change=static_cast<float>(avoidable_delta_offset)*approach_time;
        avoidable_delta_offset=static_cast<float>(offset_change);
        UMath::Vector3 predicted_position=point_of_impact;
        predicted_position.x=static_cast<float>(offset_change*cookie.Forward.y*0.8f+predicted_position.x);
        predicted_position.z=static_cast<float>(static_cast<float>(predicted_position.z)
            -static_cast<float>(avoidable_delta_offset)*cookie.Forward.x*0.8f);
        const bVector2 cookie_to_avoidable(predicted_position.x-cookie.Centre.x, predicted_position.z-cookie.Centre.z)
;
        const float my_dx=static_cast<float>(my_position.x)-cookie.Centre.x;
        const float my_dz=static_cast<float>(my_position.z)-cookie.Centre.z;
        const float avoidable_ahead=PcClampedRangeFraction(static_cast<float>(
            (static_cast<float>(cookie_to_avoidable.y)*cookie.Forward.y
                +static_cast<float>(cookie_to_avoidable.x)*cookie.Forward.x)
            -(my_dz*cookie.Forward.y+my_dx*cookie.Forward.x)),-6.0f,6.0f);
        const float avoidable_offset=static_cast<float>(static_cast<float>(cookie_to_avoidable.x)*cookie.Forward.y
            -static_cast<float>(cookie_to_avoidable.y)*cookie.Forward.x);
        const float left_width=static_cast<float>(std::fabs(static_cast<float>(left_diagonal.x)*cookie.Forward.y
            -static_cast<float>(left_diagonal.y)*cookie.Forward.x));
        const float right_width=static_cast<float>(std::fabs(static_cast<float>(right_diagonal.x)*cookie.Forward.y
            -static_cast<float>(right_diagonal.y)*cookie.Forward.x));
        const float avoidable_half_width=PcScalarMaximum(right_width,left_width)
            +static_cast<float>(avoidable_delta_offset)*0.19999998807907104f*avoidable_ahead;
        const float turn_offset=(static_cast<float>(nav_forward.x)*cookie.Forward.y
            -static_cast<float>(nav_forward.y)*cookie.Forward.x)*2.0L;
        const float new_current_offset=(static_cast<float>(avoidable_ahead)*approach_time
            *delta_offset*0.2f+current_offset)+turn_offset;
        float hole_punch_safety_margin=static_cast<float>((drag?0.8f:1.0f)*static_cast<float>(avoidable_ahead));
        const float gap_left=static_cast<float>(avoidable_offset)-avoidable_half_width-cookie.LeftOffset;
        const float gap_required=static_cast<float>(hole_punch_safety_margin)+fVehicleHalfWidth;
        hole_punch_safety_margin=static_cast<float>(gap_required);
        const float gap_right=static_cast<float>(cookie.RightOffset)-avoidable_offset-avoidable_half_width;
        const bool fit_right=gap_right>gap_required;
        const bool fit_left=gap_left>gap_required;
        bool pass_left=new_current_offset<avoidable_offset;
        if(fit_left!=fit_right) pass_left=fit_left;
        const float lateral_projection=static_cast<float>(avoidable_half_width+hole_punch_safety_margin);
        for(int j=closest_cookie;j<num_cookies;++j)
        {
            NavCookie& this_cookie=cookies[j];
            if(!CookieCutter(this_cookie,predicted_position,lateral_projection,pass_left,cut_flags)
                && j==closest_cookie) break;
            const float delta_x=static_cast<float>(point_of_impact.x)-this_cookie.Centre.x;
            const float delta_y=static_cast<float>(point_of_impact.y)-this_cookie.Centre.y;
            const float dist_to_tail=delta_y*this_cookie.Forward.y+delta_x*this_cookie.Forward.x
                +static_cast<float>(stored_sum_extents)*2.0L;
            if(dist_to_tail<0.0f) break;
        }
    }
    ClampCookieCentres(cookies,num_cookies);
}

bool WRoadNav::IsOnShortcut()
{
    if(!fValid) return false;
    const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(fSegmentInd);
    if(segment->IsDecision())
        segment=GetAttachedDirectionalSegment(WRoadNetwork::Get().GetNode(segment->fNodeIndex[static_cast<int>(fNodeInd)]),fSegmentInd);
    if (segment && segment->IsShortcut()) return true;
    return false;
}

bool WRoadNav::LaneOffsetOffRoad()
{
    const WRoadProfile* profilePtr[2];
    if(!WRoadNetwork::Get().GetSegmentProfiles(*GetSegment(),profilePtr)) return false;
    const int nodeInd=fNodeInd;
    const WRoadProfile* profile=profilePtr[nodeInd];
    const int leftIndex=nodeInd?0:profile->fNumZones-1;
    const int rightIndex=nodeInd?profile->fNumZones-1:0;
    const long double left=-(static_cast<float>(profile->GetRawLaneWidth(leftIndex))*0.5f
        +profile->GetRawLaneOffset(leftIndex));
    if(!(left<fLaneOffset)) return true;
    const long double right=static_cast<float>(profile->GetRawLaneWidth(rightIndex))*0.5f
        +profile->GetRawLaneOffset(rightIndex);
    return !(right>fLaneOffset);
}

#pragma optimize("y", off)
bool WRoadNav::IsPointInCookieTrail(const UMath::Vector3& position_3d,float margin)
{
    if(!pCookieTrail) return false;
    const bVector2 position(position_3d.x, position_3d.z);
    const bVector2 minimum(vCookieTrailBoxMin.x, vCookieTrailBoxMin.y);
    const bVector2 maximum(vCookieTrailBoxMax.x, vCookieTrailBoxMax.y);
    if(!bBoundingBoxIsInside(&minimum,&maximum,&position,margin)) return false;
    const int closest_cookie=ClosestCookieAhead(position_3d,0,pCookieTrail->Count(),0);
    if(closest_cookie<nCookieIndex) return false;
    const NavCookie& cookie=pCookieTrail->NthOldest(closest_cookie);
    if(PcClampScalar(position_3d.y,cookie.Centre.y-5.0f,cookie.Centre.y+5.0f)!=position_3d.y)
        return false;
    const volatile float dx=position.x-cookie.Centre.x;
    const long double dz=static_cast<float>(position.y)-cookie.Centre.z;
    const float offset=static_cast<float>(static_cast<float>(dx)*cookie.Forward.y-dz*cookie.Forward.x);
    const float min_offset=cookie.LeftOffset-margin;
    const float max_offset=cookie.RightOffset+margin;
    return PcClampScalar(offset,min_offset,max_offset)==offset;
}
#pragma optimize("", on)

void WRoadNav::PullOver()
{
    ClearCookieTrail();
    const int which_node=fNodeInd;
    const WRoadSegment* segment=GetSegment();
    const WRoadProfile* profile=WRoadNetwork::Get().GetSegmentProfile(*segment,which_node);
    const int num_lanes=profile->fNumZones;
    const bool inverted=(!which_node)^segment->IsProfileInverted(which_node);
    int lane=profile->GetLaneNumber(fLaneInd,inverted);
    bool is_barrier=false;
    while(lane<num_lanes-1)
    {
        const int type=profile->GetLaneType(lane+1,inverted);
        if(type==7)
        {
            is_barrier=true;
            break;
        }
        if(type!=1) break;
        ++lane;
    }
    const long double extra=(lane==num_lanes-1 || is_barrier)?-fVehicleHalfWidth:fVehicleHalfWidth;
    const float offset=static_cast<float>((static_cast<long double>(profile->GetLaneWidth(lane,inverted))*0.5f
        +profile->GetLaneOffset(lane,inverted))+extra);
    UMath::Vector3 nav_right={fForwardVector.z,0.0f,-fForwardVector.x};
    const long double length=rsqrt(static_cast<float>((static_cast<long double>(nav_right.z)*nav_right.z
        +static_cast<long double>(nav_right.y)*nav_right.y)+static_cast<long double>(nav_right.x)*nav_right.x));
    long double right_z=nav_right.z;
    if(length!=0.0f)
    {
        const long double scale=1.0L/length;
        nav_right.x=static_cast<float>(nav_right.x*scale);
        nav_right.y=static_cast<float>(nav_right.y*scale);
        right_z*=scale;
    }
    const long double offset_change=static_cast<long double>(offset)-fLaneOffset;
    fPosition.x=static_cast<float>(static_cast<long double>(nav_right.x)*offset_change+fPosition.x);
    fPosition.y=static_cast<float>(static_cast<long double>(nav_right.y)*offset_change+fPosition.y);
    fPosition.z=static_cast<float>(right_z*offset_change+fPosition.z);
}

short WRoadNav::GetNextTraffic(const UMath::Vector3& toVec,float& nextLaneOffset,
    char& nodeInd,bool& useOldStartPos)
{
    WRoadNetwork& network=WRoadNetwork::Get();
    const int which_node=fNodeInd;
    const int segment_number=fSegmentInd;
    const WRoadSegment* segment=network.GetSegment(segment_number);
    const WRoadProfile* profile=network.GetSegmentProfile(*segment,which_node);
    const bool forward=which_node==1;
    const bool inverted=segment->IsProfileInverted(which_node);
    int nth_lane=0,num_traffic_lanes=0;
    const int current_lane=fLaneInd;
    const int lanes=profile->GetNumLanes(forward,inverted);
    for(int i=0;i<lanes;++i)
    {
        const int lane=profile->GetNthLane(i,forward,inverted);
        if(profile->GetLaneType(lane,false)==1)
        {
            if(current_lane==lane) nth_lane=num_traffic_lanes;
            ++num_traffic_lanes;
        }
    }
    const WRoadNode* node=network.GetNode(segment->fNodeIndex[which_node]);
    char newLaneInd=fLaneInd;
    short newSegInd=fSegmentInd;
    const WRoadSegment* checkSegment=GetAttachedDirectionalSegment(node,static_cast<short>(segment_number));
    if(node->fNumSegments<=1) newSegInd=segment->fIndex;
    else if(checkSegment)
    {
        newSegInd=checkSegment->fIndex;
        nodeInd=static_cast<char>(node==network.GetNode(checkSegment->fNodeIndex[0]));
        const bool new_forward=nodeInd==1;
        const bool new_inverted=checkSegment->IsProfileInverted(nodeInd);
        const WRoadProfile* new_profile=network.GetSegmentProfile(*checkSegment,nodeInd);
        newLaneInd=static_cast<char>(new_profile->GetNthTrafficLane(nth_lane,new_forward,new_inverted));
    }
    else if((static_cast<float>(toVec.x)*toVec.x+static_cast<float>(toVec.y)*toVec.y)
        +static_cast<float>(toVec.z)*toVec.z>0.01f)
    {
        float bestDot=-1.0f;
        float check_segment_number=-1.0f;
        for(int onSeg=0;onSeg<node->fNumSegments;++onSeg)
        {
            const unsigned short connected_segment=node->fSegmentIndex[onSeg];
            const WRoadSegment* decision_segment=network.GetSegment(connected_segment);
            if(decision_segment->fIndex==fSegmentInd || !decision_segment->IsTrafficAllowed()) continue;
            const WRoadNode* oppNode=network.GetSegmentOppNode(*decision_segment,node);
            checkSegment=GetAttachedDirectionalSegment(oppNode,-1);
            if(!checkSegment || !checkSegment->IsTrafficAllowed()) continue;
            UMath::Vector3 vec;
            network.GetSegmentForwardVector(*checkSegment,vec);
            if(oppNode!=network.GetNode(checkSegment->fNodeIndex[0]))
            {
                vec.x=-vec.x;
                vec.y=-vec.y;
                vec.z=-vec.z;
            }
            PcNormalizeUMathVector3Threshold(vec,vec);
            const float result=(static_cast<float>(vec.x)*toVec.x
                +static_cast<float>(vec.y)*toVec.y)+static_cast<float>(vec.z)*toVec.z;
            if(result>=bestDot)
            {
                bestDot=static_cast<float>(result);
                newSegInd=static_cast<short>(connected_segment);
                check_segment_number=static_cast<float>(checkSegment->fIndex);
                nodeInd=static_cast<char>(node==network.GetNode(decision_segment->fNodeIndex[0]));
            }
        }
        if(check_segment_number!=-1.0f)
        {
            const WRoadSegment* newSegment=network.GetSegment(newSegInd);
            const bool new_forward=nodeInd==1;
            const int destination_index=newSegment->fNodeIndex[static_cast<int>(nodeInd)];
            const WRoadProfile* new_profile=network.GetSegmentProfile(*newSegment,nodeInd);
            const bool new_inverted=newSegment->IsProfileInverted(nodeInd);
            if(newSegInd==network.GetRightMostTrafficEntrance(destination_index,static_cast<int>(check_segment_number)))
            {
                const int nth_from_curb=num_traffic_lanes-nth_lane-1;
                newLaneInd=static_cast<char>(new_profile->GetNthTrafficLaneFromCurb(nth_from_curb,new_forward,new_inverted));
            }
            else newLaneInd=static_cast<char>(new_profile->GetNthTrafficLane(nth_lane,new_forward,new_inverted));
        }
    }
    else
    {
        struct Candidate
        {
            int Lane,WhichNode,SegmentNumber;
            bool LastResort;
        };
        Candidate candidates[7];
        int num_candidates=0;
        for(int i=0;i<node->fNumSegments;++i)
        {
            const unsigned short new_segment_number=node->fSegmentIndex[i];
            if(new_segment_number==segment_number) continue;
            const WRoadSegment* decision_segment=network.GetSegment(new_segment_number);
            if(!decision_segment->IsTrafficAllowed()) continue;
            const WRoadNode* oppNode=network.GetSegmentOppNode(*decision_segment,node);
            checkSegment=GetAttachedDirectionalSegment(oppNode,-1);
            if(!checkSegment || !checkSegment->IsTrafficAllowed()) continue;
            if(oppNode!=network.GetNode(checkSegment->fNodeIndex[0]) && checkSegment->IsOneWay()) continue;
            const int new_which_node=node->fIndex!=decision_segment->fNodeIndex[1];
            const bool new_forward=new_which_node==1;
            const bool new_inverted=decision_segment->IsProfileInverted(new_which_node);
            const WRoadProfile* new_profile=network.GetSegmentProfile(*decision_segment,new_which_node);
            const int available_lanes=new_profile->GetNumTrafficLanes(new_forward,new_inverted);
            if(!available_lanes) continue;
            Candidate& candidate=candidates[num_candidates];
            if(new_segment_number==network.GetRightMostTrafficEntrance(oppNode->fIndex,checkSegment->fIndex))
            {
                const int nth_from_curb=available_lanes-nth_lane-1;
                candidate.LastResort=nth_from_curb>0;
                candidate.Lane=new_profile->GetNthTrafficLaneFromCurb(nth_from_curb,new_forward,new_inverted);
            }
            else
            {
                candidate.LastResort=false;
                candidate.Lane=new_profile->GetNthTrafficLane(nth_lane,new_forward,new_inverted);
            }
            candidate.WhichNode=new_which_node;
            candidate.SegmentNumber=new_segment_number;
            ++num_candidates;
        }
        if(num_candidates>0)
        {
            int selection=0;
            if(num_candidates>1)
            {
                selection=static_cast<int>(bRandom(num_candidates));
                if(candidates[selection].LastResort) selection=(selection+1)%num_candidates;
            }
            newLaneInd=static_cast<char>(candidates[selection].Lane);
            nodeInd=static_cast<char>(candidates[selection].WhichNode);
            newSegInd=static_cast<short>(candidates[selection].SegmentNumber);
        }
    }
    if(newSegInd!=fSegmentInd)
    {
        if(newLaneInd<0) newLaneInd=0;
        fToLaneInd=newLaneInd;
        fLaneInd=newLaneInd;
        const WRoadSegment* newSegment=network.GetSegment(newSegInd);
        const WRoadNode* opposite=network.GetSegmentOppNode(*newSegment,node);
        nextLaneOffset=network.GetProfile(opposite->fProfileIndex)->GetRawLaneOffset(newLaneInd);
    }
    useOldStartPos=true;
    return newSegInd;
}

short WRoadNav::GetNextOffset(const UMath::Vector3& to,float& nextLaneOffset,
    char& nodeInd,bool& useOldStartPos)
{
    useOldStartPos=true;
    WRoadNetwork& network=WRoadNetwork::Get();
    const WRoadSegment* segment=network.GetSegment(fSegmentInd);
    const WRoadNode* node=network.GetNode(segment->fNodeIndex[static_cast<int>(fNodeInd)]);
    bool end_of_path=false;
    short newSegInd=fSegmentInd;
    if(fNavType==kTypePath)
    {
        bool no_next_segment=!pPathSegments;
        if(pPathSegments)
        {
            int index=0;
            while(index<nPathSegments && pPathSegments[index]!=fSegmentInd) ++index;
            ++index;
            if(index<nPathSegments)
            {
                const unsigned short next_segment=pPathSegments[index];
                const WRoadSegment* next=network.GetSegment(next_segment);
                const WRoadNode* first=network.GetNode(next->fNodeIndex[0]);
                const WRoadNode* second=network.GetNode(next->fNodeIndex[1]);
                const bool match_first=node==first;
                if(!match_first && node!=second)
                {
                    nodeInd^=1;
                    useOldStartPos=false;
                }
                else
                {
                    nodeInd=static_cast<char>(match_first);
                    newSegInd=static_cast<short>(next_segment);
                }
            }
            else
            {
                end_of_path=true;
                no_next_segment=true;
            }
        }
        if(no_next_segment)
        {
            if(fPathType==kPathGPS) return newSegInd;
            fNavType=kTypeDirection;
        }
    }
    if(fNavType==kTypeDirection)
    {
        UMath::Vector3 toVec=to;
        PcNormalizeUMathVector3Threshold(toVec,toVec);
        const WRoadSegment* checkSegment=GetAttachedDirectionalSegment(node,fSegmentInd);
        if(node->fNumSegments<=1)
        {
            nodeInd^=1;
            useOldStartPos=false;
        }
        else if(checkSegment)
        {
            newSegInd=checkSegment->fIndex;
            nodeInd=static_cast<char>(node==network.GetNode(checkSegment->fNodeIndex[0]));
        }
        else if(segment->IsDecision())
        {
            nodeInd^=1;
            useOldStartPos=false;
        }
        else
        {
            unsigned int shortcut_cached=0,shortcut_allowed=0;
            const unsigned char shortcut=GetShortcutNumber();
            if(shortcut!=255)
                shortcut_cached=shortcut_allowed=1u<<(shortcut&31u);
            float closest_to_target=2.0f;
            const float target_dot=bAiRandomTurns?bRandom(1.0f):1.0f;
            for(int i=0;i<node->fNumSegments;++i)
            {
                const unsigned short candidate_index=node->fSegmentIndex[i];
                if(candidate_index==fSegmentInd) continue;
                const WRoadSegment* newRoadSegment=network.GetSegment(candidate_index);
                const bool full_barriers=RespectFullBarriers();
                const bool drive_through_barriers=RespectDriveThroughBarriers();
                float worst_gap_to_target=0.0f;
                float distance=100.0f;
                const WRoadNode* walkRoadNode=node;
                const WRoadSegment* walkRoadSegment=newRoadSegment;
                bool candidate_valid=true;
                for(int w=0;w<20;++w)
                {
                    if((full_barriers || drive_through_barriers)
                        && walkRoadSegment->CrossesBarrier(drive_through_barriers))
                    {
                        candidate_valid=false;
                        break;
                    }
                    const bool walk_segment_forward=walkRoadNode==network.GetNode(walkRoadSegment->fNodeIndex[0]);
                    if((bRaceFilter && (!walkRoadSegment->IsInRace()
                            || walkRoadSegment->RaceRouteForward()!=walk_segment_forward))
                        || (bTrafficFilter && !walkRoadSegment->IsTrafficAllowed())
                        || (bCopFilter && !walkRoadSegment->ShouldCopsConsider()))
                    {
                        candidate_valid=false;
                        break;
                    }
                    if(walkRoadSegment->IsShortcut()
                        && !MakeShortcutDecision(network.GetRoad(walkRoadSegment->fRoadID)->nShortcut,
                            &shortcut_cached,&shortcut_allowed))
                    {
                        candidate_valid=false;
                        break;
                    }
                    UMath::Vector3 vec;
                    network.GetSegmentForwardVector(*walkRoadSegment,vec);
                    if(!walk_segment_forward)
                    {
                        vec.x=-vec.x;
                        vec.y=-vec.y;
                        vec.z=-vec.z;
                    }
                    PcNormalizeUMathVector3Threshold(vec,vec);
                    const float gap=std::fabs(
                        (static_cast<float>(toVec.y)*vec.y+static_cast<float>(toVec.x)*vec.x)
                        +static_cast<float>(toVec.z)*vec.z-target_dot);
                    if(gap>worst_gap_to_target) worst_gap_to_target=static_cast<float>(gap);
                    if(!(worst_gap_to_target<closest_to_target))
                    {
                        candidate_valid=false;
                        break;
                    }
                    distance=static_cast<float>(static_cast<float>(distance)
                        -static_cast<float>(walkRoadSegment->nLength)*roadSegmentLengthUnit);
                    if(w>0 && distance<=0.0f) break;
                    const WRoadNode* oppNode=network.GetSegmentOppNode(*walkRoadSegment,walkRoadNode);
                    checkSegment=GetAttachedDirectionalSegment(oppNode,walkRoadSegment->fIndex);
                    if(!checkSegment)
                    {
                        if(w==0) candidate_valid=false;
                        break;
                    }
                    if(oppNode!=network.GetNode(checkSegment->fNodeIndex[0]) && checkSegment->IsOneWay())
                    {
                        candidate_valid=false;
                        break;
                    }
                    if(end_of_path) break;
                    walkRoadSegment=checkSegment;
                    walkRoadNode=oppNode;
                }
                if(candidate_valid && walkRoadSegment && closest_to_target>worst_gap_to_target)
                {
                    closest_to_target=worst_gap_to_target;
                    newSegInd=static_cast<short>(candidate_index);
                    nodeInd=static_cast<char>(node==network.GetNode(newRoadSegment->fNodeIndex[0]));
                }
            }
            if(newSegInd==fSegmentInd)
            {
                nodeInd^=1;
                useOldStartPos=false;
            }
        }
    }
    nextLaneOffset=SnapToSelectableLane(fLaneOffset,newSegInd,nodeInd);
    return newSegInd;
}

void WRoadNav::SetControlPos(const WRoadSegment& segment,bool startControl)
{
    if(!(segment.fFlags&0x100u)) return;
    const bool which_end=(fNodeInd!=0)^startControl;
    const UMath::Vector3& point=WRoadNetwork::Get().GetNode(segment.fNodeIndex[which_end])->fPosition;
    const UMath::Vector3& opposite=WRoadNetwork::Get().GetNode(segment.fNodeIndex[!which_end])->fPosition;
    UMath::Vector3 handle;
    segment.GetControl(which_end,handle);
    const float dx=static_cast<float>(point.x)-opposite.x;
    const float dy=static_cast<float>(point.y)-opposite.y;
    const float dz=static_cast<float>(point.z)-opposite.z;
    float segment_length=rsqrt(static_cast<float>((dz*dz+dy*dy)+dx*dx));
    if(0.01f>segment_length) segment_length=0.01f;
    const float stored_segment_length=static_cast<float>(segment_length);
    const float nav_dx=static_cast<float>(fStartPos.x)-fEndPos.x;
    const float nav_dy=static_cast<float>(fStartPos.y)-fEndPos.y;
    const float nav_dz=static_cast<float>(fStartPos.z)-fEndPos.z;
    float nav_length=rsqrt(static_cast<float>((nav_dz*nav_dz+nav_dy*nav_dy)+nav_dx*nav_dx));
    if(0.01f>nav_length) nav_length=0.01f;
    const float inverse_length=1.0f/stored_segment_length;
    const float stored_inverse_length=static_cast<float>(inverse_length);
    const float scale=nav_length*inverse_length;
    UMath::Vector3& controlPos=startControl?fStartControl:fEndControl;
    const UMath::Vector3& base=startControl?fStartPos:fEndPos;
    controlPos.x=static_cast<float>(handle.x*scale+base.x);
    controlPos.y=static_cast<float>(handle.y*scale+base.y);
    controlPos.z=static_cast<float>(handle.z*scale+base.z);
    if(!bCookieTrail) return;
    float left_length=PcDistanceUMathVector3(fLeftStartPos,fLeftEndPos);
    if(0.01f>left_length) left_length=0.01f;
    const float left_scale=static_cast<float>(left_length*stored_inverse_length);
    float right_length=PcDistanceUMathVector3(fRightStartPos,fRightEndPos);
    if(0.01f>right_length) right_length=0.01f;
    const float right_scale=right_length*stored_inverse_length;
    UMath::Vector3& left_control=startControl?fLeftStartControl:fLeftEndControl;
    const UMath::Vector3& left_base=startControl?fLeftStartPos:fLeftEndPos;
    left_control.x=static_cast<float>(static_cast<float>(handle.x)*left_scale+left_base.x);
    left_control.y=static_cast<float>(static_cast<float>(handle.y)*left_scale+left_base.y);
    left_control.z=static_cast<float>(static_cast<float>(handle.z)*left_scale+left_base.z);
    UMath::Vector3& right_control=startControl?fRightStartControl:fRightEndControl;
    const UMath::Vector3& right_base=startControl?fRightStartPos:fRightEndPos;
    right_control.x=static_cast<float>(handle.x*right_scale+right_base.x);
    right_control.y=static_cast<float>(handle.y*right_scale+right_base.y);
    right_control.z=static_cast<float>(handle.z*right_scale+right_base.z);
}

void WRoadNav::SetBoundPos(const WRoadSegment& segment,float offset,bool start)
{
    const bool forward=fNodeInd!=0;
    const bool which_end=forward^start;
    const UMath::Vector3& position=WRoadNetwork::Get().GetNode(segment.fNodeIndex[which_end])->fPosition;
    const float sign=forward?1.0f:-1.0f;
    UMath::Vector3 rightVec;
    segment.GetRightVec(which_end,rightVec);
    if(bCookieTrail)
    {
        const float vehicle_half_width=fVehicleHalfWidth;
        float left_offset=static_cast<float>(offset-static_cast<long double>(vehicle_half_width)*0.5f);
        long double right_offset=static_cast<long double>(vehicle_half_width)*0.5f+offset;
        if(fNavType!=kTypeTraffic)
        {
            left_offset=offset-2.0f;
            right_offset=static_cast<long double>(offset)+2.0f;
            const WRoadProfile* profile=WRoadNetwork::Get().GetSegmentProfile(segment,which_end);
            const int num_lanes=profile->fNumZones;
            if(num_lanes>0)
            {
                const bool inverted=(!forward)^segment.IsProfileInverted(fNodeInd);
                int closest_drivable=-1;
                float closest_offset=0.0f;
                for(int lane_index=0;lane_index<num_lanes;++lane_index)
                {
                    if(!IsDrivable(profile->GetLaneType(lane_index,inverted))) continue;
                    const long double lane_offset=profile->GetRelativeLaneOffset(lane_index,inverted);
                    const long double lane_distance=std::fabs(static_cast<long double>(offset)-lane_offset);
                    if(closest_drivable<0 || lane_distance<closest_offset)
                    {
                        closest_offset=static_cast<float>(lane_distance);
                        closest_drivable=lane_index;
                    }
                }
                if(closest_drivable>=0)
                {
                    int left_lane=closest_drivable;
                    int right_lane=closest_drivable;
                    while(left_lane>0 && IsDrivable(profile->GetLaneType(left_lane-1,inverted))) --left_lane;
                    while(right_lane<num_lanes-1 && IsDrivable(profile->GetLaneType(right_lane+1,inverted))) ++right_lane;
                    left_offset=profile->GetRelativeLaneOffset(left_lane,inverted);
                    right_offset=profile->GetRelativeLaneOffset(right_lane,inverted);
                    const float safety_margin=vehicle_half_width+1.5f;
                    left_offset=static_cast<float>((static_cast<long double>(left_offset)
                        -static_cast<long double>(profile->GetLaneWidth(left_lane,inverted))*0.5f)+safety_margin);
                    right_offset=(right_offset+static_cast<long double>(profile->GetLaneWidth(right_lane,inverted))*0.5f)-safety_margin;
                    long double how_unsafe=static_cast<long double>(safety_margin)*2.0f-(right_offset-left_offset);
                    if(0.0f>how_unsafe) how_unsafe=0.0f;
                    how_unsafe*=0.5f;
                    const float stored_how_unsafe=static_cast<float>(how_unsafe);
                    right_offset+=how_unsafe;
                    left_offset-=stored_how_unsafe;
                }
                const float upper=static_cast<float>(right_offset-0.1f);
                long double selected=static_cast<long double>(left_offset)+0.1f;
                if(offset>selected) selected=offset;
                if(upper<selected) selected=upper;
                offset=static_cast<float>(selected);
            }
        }
        UMath::Vector3& left=start?fLeftStartPos:fLeftEndPos;
        const long double left_scale=static_cast<long double>(left_offset)*sign;
        left.x=static_cast<float>(rightVec.x*left_scale+position.x);
        left.y=static_cast<float>(rightVec.y*left_scale+position.y);
        left.z=static_cast<float>(rightVec.z*left_scale+position.z);
        UMath::Vector3& right=start?fRightStartPos:fRightEndPos;
        const long double right_scale=right_offset*sign;
        right.x=static_cast<float>(rightVec.x*right_scale+position.x);
        right.y=static_cast<float>(rightVec.y*right_scale+position.y);
        right.z=static_cast<float>(rightVec.z*right_scale+position.z);
    }
    UMath::Vector3& bound=start?fStartPos:fEndPos;
    const long double scale=static_cast<long double>(sign)*offset;
    bound.x=static_cast<float>(rightVec.x*scale+position.x);
    bound.y=static_cast<float>(rightVec.y*scale+position.y);
    bound.z=static_cast<float>(rightVec.z*scale+position.z);
}

float WRoadNav::SnapToSelectableLane(float input_offset,int segment_no,char node_index)
{
    const bool cop_lane=fLaneType==kLaneCop || fLaneType==kLaneCopReckless;
    const bool drag_lane=fLaneType==kLaneDrag;
    const bool racing_lane=fLaneType==kLaneRacing;
    const bool any_lane=fLaneType==kLaneAny;
    const WRoadSegment& segment=*WRoadNetwork::Get().GetSegment(segment_no);
    const WRoadProfile* profile=WRoadNetwork::Get().GetSegmentProfile(segment,node_index);
    const bool inverted=segment.IsProfileInverted(node_index);
    const bool forward=node_index>0;
    int best_lane=-1;
    bool found_lane=false;
    bool best_backward=false;
    float next_offset=0.0f;
    long double offset_difference=1000.0f;
    const int forward_lanes=profile->GetNumLanes(forward,inverted);
    for(int n=0;n<forward_lanes;++n)
    {
        const int lane=profile->GetNthLane(n,forward,inverted);
        if(!IsSelectable(profile->GetLaneType(lane,false))) continue;
        const long double offset=profile->GetRawLaneOffset(lane);
        const float stored_offset=static_cast<float>(offset);
        const float difference=static_cast<float>(offset-input_offset);
        long double bounded=-offset_difference;
        if(difference>bounded) bounded=difference;
        if(offset_difference<bounded) bounded=offset_difference;
        if(difference==bounded)
        {
            best_lane=lane;
            found_lane=true;
            next_offset=stored_offset;
            offset_difference=std::fabs(static_cast<long double>(difference));
        }
    }
    const bool lane_order_inverted=(!forward)^inverted;
    if(!cop_lane && !any_lane && !racing_lane && !drag_lane && found_lane)
        return next_offset;
    const int backward_lanes=profile->GetNumLanes(!forward,inverted);
    for(int n=0;n<backward_lanes;++n)
    {
        const int lane=profile->GetNthLane(n,!forward,inverted);
        if(!IsSelectable(profile->GetLaneType(lane,false))) continue;
        const long double offset=-static_cast<long double>(profile->GetRawLaneOffset(lane));
        const float stored_offset=static_cast<float>(offset);
        const float difference=static_cast<float>(offset-input_offset);
        long double bounded=-offset_difference;
        if(difference>bounded) bounded=difference;
        if(offset_difference<bounded) bounded=offset_difference;
        if(difference==bounded)
        {
            best_lane=lane;
            best_backward=true;
            next_offset=stored_offset;
            offset_difference=std::fabs(static_cast<long double>(difference));
        }
    }
    if((!cop_lane && !racing_lane) || best_lane<0) return next_offset;
    long double offset=profile->GetRawLaneOffset(best_lane);
    if(best_backward) offset=-offset;
    const long double width=profile->GetRawLaneWidth(best_lane);
    const float difference=static_cast<float>(input_offset-offset);
    const float maximum=static_cast<float>(0.5f*width);
    long double output_offset=-0.5f*width;
    if(difference>output_offset) output_offset=difference;
    if(maximum<output_offset) output_offset=maximum;
    const int logical_lane=profile->GetLaneNumber(best_lane,lane_order_inverted);
    int left_lane=logical_lane,right_lane=logical_lane;
    while(left_lane>0 && IsDrivable(profile->GetLaneType(left_lane-1,lane_order_inverted))) --left_lane;
    while(right_lane<profile->fNumZones-1
        && IsDrivable(profile->GetLaneType(right_lane+1,lane_order_inverted))) ++right_lane;
    const long double right=static_cast<long double>(profile->GetRelativeLaneOffset(right_lane,lane_order_inverted))
        +static_cast<long double>(profile->GetLaneWidth(right_lane,lane_order_inverted))*0.5f;
    const long double left=static_cast<long double>(profile->GetRelativeLaneOffset(left_lane,lane_order_inverted))
        -static_cast<long double>(profile->GetLaneWidth(left_lane,lane_order_inverted))*0.5f;
    const long double margin=static_cast<long double>(fVehicleHalfWidth)+1.5f;
    const float upper=static_cast<float>(right-margin);
    const float lower=static_cast<float>(left+margin);
    output_offset+=offset;
    if(!(output_offset>lower)) output_offset=lower;
    if(upper<output_offset) output_offset=upper;
    return static_cast<float>(output_offset);
}

void WRoadNav::InitLaneOffset(const UMath::Vector3& vehicle_pos)
{
    WRoadNetwork& network=WRoadNetwork::Get();
    const WRoadSegment& segment=*network.GetSegment(fSegmentInd);
    UMath::Vector3 nav_forward;
    PcNormalizeUMathVector3Threshold(fForwardVector,nav_forward);
    UMath::Vector3 nav_to_vehicle={vehicle_pos.x-fPosition.x,
        vehicle_pos.y-fPosition.y,vehicle_pos.z-fPosition.z};
    const float offset=static_cast<float>(static_cast<long double>(nav_forward.z)*nav_to_vehicle.x
        -static_cast<long double>(nav_to_vehicle.z)*nav_forward.x);
    SetBoundPos(segment,offset,false);
    SetBoundPos(segment,offset,true);
    fFromLaneOffset=offset;
    fLaneOffset=offset;
    fToLaneOffset=offset;
    if(fNavType==kTypeTraffic)
    {
        const int end=fNodeInd;
        const bool forward=end==1;
        const bool end_inverted=segment.IsProfileInverted(end);
        const bool start_inverted=segment.IsProfileInverted(end^1);
        const WRoadProfile* end_profile=network.GetSegmentProfile(segment,end);
        const WRoadProfile* start_profile=network.GetSegmentProfile(segment,end^1);
        const int num_start_traffic_lanes=start_profile->GetNumTrafficLanes(forward,start_inverted);
        int num_traffic_lanes=end_profile->GetNumTrafficLanes(forward,end_inverted);
        if(num_start_traffic_lanes<num_traffic_lanes) num_traffic_lanes=num_start_traffic_lanes;
        if(num_traffic_lanes>0)
        {
            bool foundClosest=false;
            float closestDist=0.0f;
            float startOffset=0.0f,endOffset=0.0f;
            for(int i=0;i<num_traffic_lanes;++i)
            {
                const int end_lane=end_profile->GetNthTrafficLaneFromCurb(i,forward^end_inverted);
                const long double end_offset=end_profile->GetRawLaneOffset(end_lane);
                const int start_lane=start_profile->GetNthTrafficLaneFromCurb(i,forward^start_inverted);
                const long double start_offset=start_profile->GetRawLaneOffset(start_lane);
                const long double current_offset=(end_offset-start_offset)*fSegTime+start_offset;
                const float distance=static_cast<float>(std::fabs(static_cast<long double>(offset)-current_offset));
                if(!foundClosest || distance<closestDist)
                {
                    fLaneOffset=static_cast<float>(current_offset);
                    fToLaneOffset=static_cast<float>(current_offset);
                    fFromLaneOffset=static_cast<float>(current_offset);
                    fLaneInd=static_cast<char>(end_lane);
                    fToLaneInd=static_cast<char>(end_lane);
                    closestDist=distance;
                    startOffset=static_cast<float>(start_offset);
                    endOffset=static_cast<float>(end_offset);
                    foundClosest=true;
                }
            }
            SetBoundPos(segment,endOffset,false);
            SetBoundPos(segment,startOffset,true);
        }
    }
    SetControlPos(segment,true);
    SetControlPos(segment,false);
    RebuildSplines(&segment);
    EvaluateSplines(&segment);
}

void WRoadNav::PrivateIncNavPosition(float dist,const UMath::Vector3& to)
{
    for(;;)
    {
        const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(fSegmentInd);
        const long double dx=static_cast<long double>(fStartPos.x)-fEndPos.x;
        const long double dy=static_cast<long double>(fStartPos.y)-fEndPos.y;
        const long double dz=static_cast<long double>(fStartPos.z)-fEndPos.z;
        long double segment_length=rsqrt(static_cast<float>((dz*dz+dy*dy)+dx*dx));
        if(0.01f>segment_length) segment_length=0.01f;
        const float length=static_cast<float>(segment_length);
        const float distFraction=dist/length;
        const float to_magnitude=rsqrt(static_cast<float>(
            (static_cast<long double>(to.x)*to.x+static_cast<long double>(to.y)*to.y)
            +static_cast<long double>(to.z)*to.z));
        if(!(static_cast<long double>(distFraction)+fSegTime<=1.0f))
        {
            short newSegInd=fSegmentInd;
            UpdateLaneChange(static_cast<float>((1.0L-fSegTime)*length));
            float nextLaneOffset=fLaneOffset;
            bool useOldStartPos=false;
            const char old_node_ind=fNodeInd;
            if(fNavType==kTypeDirection && to_magnitude==0.0f)
            {
                UMath::Vector3 endTo;
                segment->GetForwardVec(fNodeInd,endTo);
                if(!fNodeInd)
                {
                    endTo.x=-endTo.x;
                    endTo.y=-endTo.y;
                    endTo.z=-endTo.z;
                }
                newSegInd=GetNextOffset(endTo,nextLaneOffset,fNodeInd,useOldStartPos);
            }
            else if(fNavType==kTypeDirection || fNavType==kTypePath)
                newSegInd=GetNextOffset(to,nextLaneOffset,fNodeInd,useOldStartPos);
            else if(fNavType==kTypeTraffic)
                newSegInd=GetNextTraffic(to,nextLaneOffset,fNodeInd,useOldStartPos);
            if(newSegInd==fSegmentInd && fNodeInd==old_node_ind)
            {
                fDeadEnd=1;
                if(fNavType==kTypeTraffic) return;
            }
            fSegmentInd=newSegInd;
            const WRoadSegment* newSegment=WRoadNetwork::Get().GetSegment(newSegInd);
            if(useOldStartPos)
            {
                fStartPos=fEndPos;
                if(bCookieTrail)
                {
                    fLeftStartPos=fLeftEndPos;
                    fRightStartPos=fRightEndPos;
                }
                SetBoundPos(*newSegment,nextLaneOffset,false);
                fLaneOffset=nextLaneOffset;
                fToLaneOffset=nextLaneOffset;
                fFromLaneOffset=nextLaneOffset;
            }
            else
            {
                const float offset=fLaneOffset;
                SetBoundPos(*newSegment,offset,false);
                SetBoundPos(*newSegment,offset,true);
            }
            SetControlPos(*newSegment,true);
            SetControlPos(*newSegment,false);
            RebuildSplines(newSegment);
            dist=static_cast<float>((static_cast<long double>(distFraction)-(1.0L-fSegTime))*length);
            fPosition=fStartPos;
            fSegTime=0.0f;
            continue;
        }
        const long double interval=static_cast<long double>(distFraction)+fSegTime;
        fSegTime=static_cast<float>(interval);
        if(interval>0.0f)
        {
            if(!(fSegTime<1.0f)) fSegTime=1.0f;
        }
        else fSegTime=0.0f;
        if(UpdateLaneChange(dist))
        {
            const float offset=fLaneOffset;
            SetBoundPos(*segment,offset,false);
            SetBoundPos(*segment,offset,true);
            SetControlPos(*segment,true);
            SetControlPos(*segment,false);
            RebuildSplines(segment);
        }
        EvaluateSplines(segment);
        return;
    }
}

void WRoadNav::MaybeAllocatePathSegments()
{
    if(!pPathSegments) pPathSegments=new unsigned short[510];
}

void WRoadNav::DetermineVehicleHalfWidth()
{
    fVehicleHalfWidth=1.0f;
    if(!pAIVehicle) return;
    IBody* body;
    pAIVehicle->GetOwner()->PcQueryInterface(&body);
    if(body)
    {
        UMath::Vector3 dimension;
        body->GetDimension(dimension);
        fVehicleHalfWidth=dimension.x;
    }
    if(!GRaceStatus::Exists()) return;
    GRaceParameters* parameters=GRaceStatus::Get().GetRaceParameters();
    if(!parameters || parameters->GetRaceType()!=static_cast<GRace::Type>(2)) return;
    IVehicle* vehicle;
    pAIVehicle->GetOwner()->PcQueryInterface(&vehicle);
    if(vehicle && VehicleClass::TRACTOR == vehicle->GetVehicleClass())
        fVehicleHalfWidth+=2.0f;
}

void WRoadNetwork::GetSegmentForwardVector(const WRoadSegment& segment,UMath::Vector3& vector)
{
    const UMath::Vector3& start=fNodes[segment.fNodeIndex[0]].fPosition;
    UMath::Vector3 end=fNodes[segment.fNodeIndex[1]].fPosition;
    end.x-=start.x; end.y-=start.y; end.z-=start.z;
    const UMath::Vector3 delta=end;
    PcNormalizeUMathVector3Threshold(delta,vector);
}

bool WRoadNav::FindClosestOnPath(const UMath::Vector3& position,
    UMath::Vector3* found_position,UMath::Vector3* found_direction,
    unsigned short* found_segment,float* found_interval) const
{
    if(!pPathSegments || nPathSegments<=0) return false;
    WRoadNetwork& network=WRoadNetwork::Get();
    int found_segment_index=-1;
    float min_dist_sq=-1.0f;
    float best_interval=0.0f;
    UMath::Vector3 best_position={};
    for(int i=0;i<nPathSegments;++i)
    {
        const WRoadSegment& segment=*network.GetSegment(pPathSegments[i]);
        UMath::Vector3 intersect;
        const long double interval=network.GetSegmentPointIntersect(segment,position,intersect,true);
        const long double dx=static_cast<long double>(intersect.x)-position.x;
        const long double dy=static_cast<long double>(intersect.y)-position.y;
        const long double dz=static_cast<long double>(intersect.z)-position.z;
        const long double distance=(dx*dx+dy*dy)+dz*dz;
        if(min_dist_sq<0.0f || distance<min_dist_sq)
        {
            min_dist_sq=static_cast<float>(distance);
            best_interval=static_cast<float>(interval);
            best_position=intersect;
            found_segment_index=i;
        }
    }
    if(found_segment_index<0) return false;
    const unsigned short segment_index=pPathSegments[found_segment_index];
    const WRoadSegment& segment=*network.GetSegment(segment_index);
    const WRoadNode& start=*network.GetNode(segment.fNodeIndex[0]);
    const WRoadNode& end=*network.GetNode(segment.fNodeIndex[1]);
    const unsigned short next=found_segment_index<nPathSegments-1?pPathSegments[found_segment_index+1]:0xffffu;
    const unsigned short previous=found_segment_index>0?pPathSegments[found_segment_index-1]:0xffffu;
    USpline roadSpline;
    network.BuildSegmentSpline(segment,roadSpline);
    UMath::Vector4 tangent;
    roadSpline.EvaluateTangent(best_interval,tangent);
    if(found_direction)
    {
        found_direction->x=tangent.x;
        found_direction->y=tangent.y;
        found_direction->z=tangent.z;
        if(start.IsSegment(next) || end.IsSegment(previous))
        {
            found_direction->x=-found_direction->x;
            found_direction->y=-found_direction->y;
            found_direction->z=-found_direction->z;
        }
    }
    if(found_segment) *found_segment=segment_index;
    if(found_position) *found_position=best_position;
    if(found_interval) *found_interval=best_interval;
    return true;
}

void WRoadNav::UpdateCookieTrail(float cookie_gap)
{
    if(!fValid || !bCookieTrail || !pCookieTrail) return;
    const int num_cookies=pCookieTrail->Count();
    float cookie_length=0.0f;
    if(num_cookies)
    {
        const NavCookie& last=pCookieTrail->Newest();
        UMath::Vector3 current_cookie_ray={fPosition.x-last.Centre.x,
            fPosition.y-last.Centre.y,fPosition.z-last.Centre.z};
        cookie_length=PcMagnitudeUMathVector3(current_cookie_ray);
        if(!(cookie_length>=cookie_gap)) return;
        const float dot=static_cast<float>(current_cookie_ray.z)*last.Forward.y
            +static_cast<float>(current_cookie_ray.x)*last.Forward.x;
        if(dot<-0.99f) ClearCookieTrail();
    }
    NavCookie cookie;
    cookie.Length=static_cast<float>(cookie_length);
    cookie.Centre=fPosition;
    cookie.Curvature=fCurvature;
    cookie.Flags=0;
    cookie.SegmentNumber=static_cast<unsigned short>(fSegmentInd)&0x7fffu;
    cookie.SegmentNodeInd=static_cast<unsigned char>(fNodeInd)&1u;
    cookie.SetSegmentParameter(fSegTime);
    { const UMath::Vector2 initial={fLeftPosition.x,fLeftPosition.z}; cookie.Left=initial; }
    { const UMath::Vector2 initial={fRightPosition.x,fRightPosition.z}; cookie.Right=initial; }
    const bVector2 centre_to_left(cookie.Left.x-cookie.Centre.x, cookie.Left.y-cookie.Centre.z);
    const bVector2 centre_to_right(cookie.Right.x-cookie.Centre.x, cookie.Right.y-cookie.Centre.z);
    const bVector2 right(-(centre_to_right.y-centre_to_left.y), centre_to_right.x-centre_to_left.x);
    bVector2 forward;
    bNormalize(&forward,&right);
    { const UMath::Vector2 initial={forward.x,forward.y}; cookie.Forward=initial; }
    cookie.LeftOffset=static_cast<float>(static_cast<float>(forward.y)*centre_to_left.x
        -static_cast<float>(centre_to_left.y)*forward.x);
    cookie.RightOffset=static_cast<float>(static_cast<float>(forward.y)*centre_to_right.x
        -static_cast<float>(centre_to_right.y)*forward.x);
    if(num_cookies==0) mCurrentCookie=cookie;
    if(pCookieTrail->Count()==pCookieTrail->Capacity())
    {
        --nCookieIndex;
        if(nCookieIndex<0) nCookieIndex=0;
    }
    pCookieTrail->AddNew(cookie);
}

bool WRoadNav::MakeShortcutDecision(int shortcut_number,unsigned int* cached,unsigned int* allowed)
{
    if(shortcut_number==255) return true;
    if(fPathType==kPathPlayer) return shortcut_number==GetShortcutNumber();
    if(fPathType!=kPathRacer) return true;
    unsigned int mask=1u<<(static_cast<unsigned int>(shortcut_number)&31u);
    if(cached && (*cached&mask)) return (*allowed&mask)!=0;
    GRaceParameters* race_parameters=GRaceStatus::Get().GetRaceParameters();
    if(!race_parameters) return true;
    float skill=pAIVehicle?pAIVehicle->GetShortcutSkill():0.0f;
    GMarker* marker=race_parameters->GetShortcut(static_cast<unsigned int>(shortcut_number));
    volatile float min_chance=marker->ShortcutMinChance();
    volatile float max_chance=marker->ShortcutMaxChance();
    if(min_chance>1.0f) min_chance*=0.01f;
    if(max_chance>1.0f) max_chance*=0.01f;
    const long double random=bRandom(1.0f);
    bool result=(static_cast<long double>(max_chance)-min_chance)*skill+min_chance>random;
    if(result && allowed) *allowed|=mask;
    if(cached) *cached|=mask;
    return result;
}

static const int drivable_lanes[8]={-8321,2,-8321,-8325,-8321,1026,-8321,-1};
static const int selectable_lanes[8]={1026,2,-8357,1138,-8321,1026,1026,-1};

// The native empty object occupies one byte and has no constructor/destructor
// stores. These implicit lifetime operations receive no authored-body credit.
WRoadNetwork::WRoadNetwork() {}
WRoadNetwork::~WRoadNetwork() {}

// Native00789980..00789BDD.
void WRoadNetwork::Init()
{
    if (fgRoadNetwork)
        return;
    fgRoadNetwork = new WRoadNetwork;
    fValid = false;
    fValidRaceFilter = false;
    fValidTrafficRoads = true;
    fNumRoads = 0;
    fNumIntersections = 0;
    fNumSegments = 0;
    fNumNodes = 0;
    nTotalMemoryUsage = 0;
    nIntersectionMemoryUsage = 0;
    nSegmentMemoryUsage = 0;
    nProfileMemoryUsage = 0;
    nNodeMemoryUsage = 0;
    nRoadMemoryUsage = 0;
    const UGroup* world = WWorld::Get().GetMapGroup();
    if (world)
    {
        const UGroup* network = world->GroupLocateTag(0x524E6770u);
        if (network != WWorld::Get().GetMapGroup()->GroupEnd())
        {
            const WRoadNetworkInfo* info = static_cast<const WRoadNetworkInfo*>(
                network->DataLocateTag(0x524E6864u)->GetDataConst());
            fNumProfiles = info->fNumProfiles;
            fNumNodes = info->fNumNodes;
            fNumSegments = info->fNumSegments;
            fNumIntersections = info->fNumIntersections;
            fNumRoads = info->fNumRoads;
            nIntersectionMemoryUsage = fNumIntersections * sizeof(WRoadIntersection);
            nRoadMemoryUsage = fNumRoads * sizeof(WRoad);
            nNodeMemoryUsage = fNumNodes * sizeof(WRoadNode);
            nProfileMemoryUsage = fNumProfiles * sizeof(WRoadProfile);
            nSegmentMemoryUsage = fNumSegments * sizeof(WRoadSegment);
            nTotalMemoryUsage = nIntersectionMemoryUsage + nSegmentMemoryUsage
                + nProfileMemoryUsage + nNodeMemoryUsage + nRoadMemoryUsage;
            if (!fNumNodes)
            {
                fValid = false;
                return;
            }
            const UData* entry = network->DataLocateTag(0x524E7066u);
            const void* data = entry->GetDataConst();
            if (entry != network->DataEnd())
                fProfiles = const_cast<WRoadProfile*>(static_cast<const WRoadProfile*>(data));
            entry = network->DataLocateTag(0x524E6E64u);
            data = entry->GetDataConst();
            if (entry != network->DataEnd())
                fNodes = const_cast<WRoadNode*>(static_cast<const WRoadNode*>(data));
            entry = network->DataLocateTag(0x524E7367u);
            data = entry->GetDataConst();
            if (entry != network->DataEnd())
                fSegments = const_cast<WRoadSegment*>(static_cast<const WRoadSegment*>(data));
            entry = network->DataLocateTag(0x524E7264u);
            data = entry->GetDataConst();
            if (entry != network->DataEnd())
                fRoads = const_cast<WRoad*>(static_cast<const WRoad*>(data));
            fValid = true;
        }
    }
    fgRoadNetwork->ResolveBarriers();
    fgRoadNetwork->ResolveShortcuts();
    fgRoadNetwork->ResetRaceSegments();
}

// Native0076D770..0076D793.
void WRoadNetwork::Shutdown()
{
    if (fgRoadNetwork)
    {
        delete fgRoadNetwork;
        fgRoadNetwork = 0;
    }
}

// Original global01921484; native initialized storage905CF8 and CRT88D580.
Sim::SubSystem _Physics_System_WRoadNetwork(
    "WRoadNetwork", &WRoadNetwork::Init, &WRoadNetwork::Shutdown);

void WRoadNetwork::ResetRaceSegments()
{
    fValidRaceFilter=false;
    for(int i=0;i<static_cast<int>(fNumSegments);++i)
    {
        fSegments[i].fFlags&=~0x8000;
        fSegments[i].fFlags&=~4;
    }
}
void WRoadNetwork::FlagSegmentRaceDirection(int first,int second)
{
    WRoadSegment* a=&fSegments[first];
    WRoadSegment* b=&fSegments[second];
    if(a->fNodeIndex[0]==b->fNodeIndex[0]||a->fNodeIndex[0]==b->fNodeIndex[1])a->fFlags&=~4;
    else a->fFlags|=4;
    if(b->fNodeIndex[0]==a->fNodeIndex[0]||b->fNodeIndex[0]==a->fNodeIndex[1])b->fFlags|=4;
    else b->fFlags&=~4;
}
void WRoadNetwork::AddRaceSegments(WRoadNav* nav)
{
    if(nav->GetNavType()!=WRoadNav::kTypePath)return;
    int count=nav->GetNumPathSegments();
    for(int i=0;i<count;++i)
    {
        fSegments[nav->GetPathSegment(i)].fFlags|=0x8000;
        if(i<count-1)FlagSegmentRaceDirection(nav->GetPathSegment(i),nav->GetPathSegment(i+1));
    }
}
void WRoadNetwork::ResetShortcuts()
{
    for(unsigned int i=0;i<fNumSegments;++i)fSegments[i].SetShortcut(false);
    for(unsigned int i=0;i<fNumRoads;++i)fRoads[i].nShortcut=255;
}

// Native005DBC90..005DBC9C.

// Native00788890..007889CE. A valid shortcut marker supplies its road directly;
// the -1 road check belongs only to the subsequent segment-marking loop.
void WRoadNetwork::ResolveShortcuts()
{
    ResetShortcuts();
    if (!GRaceStatus::Exists())
        return;
    GRaceParameters* race_parameters = GRaceStatus::Get().GetRaceParameters();
    if (!race_parameters)
        return;

    WRoadNav nav;
    nav.SetDecisionFilter(true);
    nav.SetNavType(WRoadNav::kTypeDirection);
    const int num_shortcuts = static_cast<int>(race_parameters->GetNumShortcuts());
    for (int i = 0; i < num_shortcuts; ++i)
    {
        GMarker* marker = race_parameters->GetShortcut(i);
        if (marker)
        {
            nav.InitAtPoint(marker->GetPosition(), marker->GetDirection(), true, 1.0f);
            if (nav.IsValid())
                fRoads[fSegments[nav.GetSegmentInd()].fRoadID].nShortcut =
                    static_cast<unsigned char>(i);
        }
    }
    for (unsigned int i = 0; i < fNumSegments; ++i)
    {
        const short road_number = fSegments[i].fRoadID;
        if (road_number != -1 && fRoads[road_number].nShortcut != 255)
            fSegments[i].fFlags |= 0x80;
    }
}
__declspec(noinline) void WRoadNetwork::ResetBarriers()
{
    for(unsigned int i=0;i<fNumSegments;++i)
    {
        WRoadSegment& segment=fSegments[i];
        segment.SetCrossesDriveThroughBarrier(false);
        segment.SetCrossesBarrier(false);
    }
}


// Native007889D0..00788F2D. The four exemptions, FastVector node list and
// short-valued SEGMENT_SET are independently named in the original scope.
void WRoadNetwork::ResolveBarriers()
{
    ResetBarriers();
    short exempted_roads[4] = {-1, -1, -1, -1};
    int num_exemptions = 0;
    if (GRaceStatus::Exists())
    {
        WRoadNav nav;
        nav.SetDecisionFilter(true);
        nav.SetNavType(WRoadNav::kTypeDirection);
        GRaceParameters* race_parameters = GRaceStatus::Get().GetRaceParameters();
        if (race_parameters)
        {
            num_exemptions = static_cast<int>(race_parameters->GetNumBarrierExemptions());
            for (int i = 0; i < num_exemptions; ++i)
            {
                GMarker* exemption = race_parameters->GetBarrierExemption(i);
                nav.InitAtPoint(exemption->GetPosition(), exemption->GetDirection(), true, 1.0f);
                if (nav.IsValid())
                    exempted_roads[i] = fSegments[nav.GetSegmentInd()].fRoadID;
            }
        }
        else
        {
            const UMath::Vector3 position = {-2511.0f, 147.8f, 1783.0f};
            const UMath::Vector3 direction = {-0.7f, 0.0f, 0.7f};
            nav.InitAtPoint(position, direction, true, 1.0f);
            if (nav.IsValid())
            {
                exempted_roads[0] = fSegments[nav.GetSegmentInd()].fRoadID;
                num_exemptions = 1;
            }
        }
    }
    const int num_barriers = TheTrackPathManager.GetNumBarriers();
    WGrid& grid = WGrid::Get();
    for (int barrier_number = 0; barrier_number < num_barriers; ++barrier_number)
    {
        TrackPathBarrier* barrier = TheTrackPathManager.GetBarrier(barrier_number);
        if (!barrier->Enabled)
            continue;
        UMath::Vector4 barrier_points[2];
        { const UMath::Vector4 initial={-barrier->Points[0].y, 0.0f, barrier->Points[0].x, 1.0f}; barrier_points[0]=initial; }
        { const UMath::Vector4 initial={-barrier->Points[1].y, 0.0f, barrier->Points[1].x, 1.0f}; barrier_points[1]=initial; }
        UTL::FastVector<unsigned int, 16> node_list;
        grid.FindNodes(barrier_points, node_list);
        typedef UTL::Std::set<short, _type_set> SEGMENT_SET;
        SEGMENT_SET segment_set;
        for (const unsigned int* iter = node_list.begin(); iter != node_list.end(); ++iter)
        {
            WGridNode* grid_node = grid.fNodes[*iter];
            if (grid_node)
            {
                const unsigned int numSegments = grid_node->GetElemTypeCount(WGrid_kRoadSegment);
                for (unsigned int i = 0; i < numSegments; ++i)
                    segment_set.insert(static_cast<short>(grid_node->GetElemType(i, WGrid_kRoadSegment)));
            }
        }
        for (SEGMENT_SET::iterator it = segment_set.begin(); it != segment_set.end(); ++it)
        {
            WRoadSegment* segment = &fSegments[*it];
            if (SegmentCrossesBarrier(segment, barrier))
            {
                const short road_number = segment->fRoadID;
                bool exempt = false;
                if (num_exemptions > 0 && road_number != -1)
                    for (int j = 0; j < num_exemptions; ++j)
                        exempt |= road_number == exempted_roads[j];
                if (!exempt)
                {
                    if (barrier->PlayerBarrier)
                        segment->SetCrossesDriveThroughBarrier(true);
                    else
                        segment->SetCrossesBarrier(true);
                }
            }
        }
    }
}

// Native0076D7A0..0076D8FA retains the rounded comparison operand in the
// original ceil sequence and samples both ends of the road spline.
bool WRoadNetwork::SegmentCrossesBarrier(WRoadSegment* segment, TrackPathBarrier* barrier)
{
    USpline spline;
    BuildSegmentSpline(*segment, spline);
    const double pieces = static_cast<double>(segment->nLength)
        * roadSegmentLengthUnit * 0.1f;
    const volatile float comparisonPieces = static_cast<float>(pieces);
    int num_pieces = static_cast<int>(pieces);
    if (static_cast<float>(num_pieces) < comparisonPieces)
        ++num_pieces;
    if (num_pieces <= 4)
        num_pieces = 4;
    const float inc = 1.0f / num_pieces;
    bVector2 points[2];
    for (int i = 0; i <= num_pieces; ++i)
    {
        UMath::Vector4 v4;
        spline.EvaluateSpline(static_cast<float>(i * inc), v4);
        const int which_point = i & 1;
        points[which_point].y = -v4.x;
        points[which_point].x = v4.z;
        if (i > 0 && DoLinesIntersect(barrier->Points[0], barrier->Points[1],
                                     points[which_point], points[which_point ^ 1]))
            return true;
    }
    return false;
}

// PC007749C0..00774C4B. The candidate-road inversion deliberately reads the
// original onto-segment flags, as in this native build.
int WRoadNetwork::GetRightMostTrafficEntrance(int node_number,int onto_segment)
{
    int ret=-1;
    const WRoadNode* node=GetNode(node_number);
    int num_segments=node->fNumSegments;
    if (num_segments<=2) return ret;
    const WRoadSegment* segment=GetSegment(onto_segment);
    int which_node=node_number!=segment->fNodeIndex[0];
    bool inverted=segment->IsProfileInverted(which_node);
    bool forward=which_node==0;
    const WRoadProfile* profile=GetProfile(node->fProfileIndex);
    if (profile->GetNumTrafficLanes(forward,inverted)<=0) return ret;
    UMath::Vector2 onto_forward;
    segment->GetForwardVec(which_node,onto_forward);
    if (!forward) {
        onto_forward.x=static_cast<float>(static_cast<float>(onto_forward.x)*-1.0f);
        onto_forward.y=static_cast<float>(static_cast<float>(onto_forward.y)*-1.0f);
    }
    float best_cross=0.0f;
    bool first=true;
    UMath::Vector2 best_vector={};
    for (int i=0;i<num_segments;++i) {
        int segment_number=node->fSegmentIndex[i];
        if (segment_number==onto_segment) continue;
        const WRoadNode* from_node=GetSegmentOppNode(segment_number,node);
        int from_which_node=node_number!=fSegments[segment_number].fNodeIndex[1];
        bool from_inverted=segment->IsProfileInverted(from_which_node);
        const WRoadProfile* from_profile=GetProfile(from_node->fProfileIndex);
        if (from_profile->GetNumTrafficLanes(from_which_node==0,from_inverted)==0) continue;
        UMath::Vector3 vector_3d;
        vector_3d.x=static_cast<float>(static_cast<float>(from_node->fPosition.x)-node->fPosition.x);
        vector_3d.y=static_cast<float>(static_cast<float>(from_node->fPosition.y)-node->fPosition.y);
        vector_3d.z=static_cast<float>(static_cast<float>(from_node->fPosition.z)-node->fPosition.z);
        UMath::Vector2 vector;
        vector.x=vector_3d.x;
        vector.y=vector_3d.z;
        float cross=static_cast<float>(static_cast<float>(vector.x)*onto_forward.y
                                      -static_cast<float>(vector.y)*onto_forward.x);
        bool is_best=first;
        if (!first) {
            float old_cross=static_cast<float>(vector.y)*best_vector.x
                                 -static_cast<float>(best_vector.y)*vector.x;
            bool right_of_onto=cross>=0.0f;
            bool right_of_best=old_cross>=0.0f;
            is_best=best_cross<0.0f ? (right_of_onto || right_of_best)
                                   : (right_of_onto && right_of_best);
        }
        if (is_best) {
            first=false;
            best_cross=cross;
            best_vector=vector;
            ret=segment_number;
        }
    }
    return ret;
}
void WRoadNetwork::GetSegmentNodes(const WRoadSegment& segment,const WRoadNode** nodes)
{ nodes[0]=&fNodes[segment.fNodeIndex[0]];nodes[1]=&fNodes[segment.fNodeIndex[1]]; }
const WRoadProfile* WRoadNetwork::GetSegmentProfile(const WRoadSegment& segment,int nodeIndex)
{
    const WRoadNode* node=&fNodes[segment.fNodeIndex[nodeIndex]];
    if(node&&node->fProfileIndex>=0)return &fProfiles[node->fProfileIndex];
    return &fInvalidProfile;
}
bool WRoadNetwork::GetSegmentProfiles(const WRoadSegment& segment,const WRoadProfile** profiles)
{
    const WRoadNode* a=&fNodes[segment.fNodeIndex[0]];
    const WRoadNode* b=&fNodes[segment.fNodeIndex[1]];
    if(a&&b&&a->fProfileIndex>=0&&b->fProfileIndex>=0)
    { profiles[0]=&fProfiles[a->fProfileIndex];profiles[1]=&fProfiles[b->fProfileIndex];return true; }
    profiles[0]=&fInvalidProfile;profiles[1]=&fInvalidProfile;return false;
}
bool WRoadNetwork::GetSegmentTrafficLaneRightSide(const WRoadSegment& segment,int lane)
{
    const WRoadProfile* profiles[2];
    Get().GetSegmentProfiles(segment,profiles);
    return lane>=profiles[0]->fMiddleZone;
}
void WRoadNetwork::GetSegmentEndVecs(const WRoadSegment& segment,UMath::Vector3& start,UMath::Vector3& end)
{ segment.GetEndRightVec(end);segment.GetStartRightVec(start); }
void WRoadNetwork::GetSegmentEndVecs(int index,UMath::Vector3& start,UMath::Vector3& end)
{ Get().GetSegmentEndVecs(fSegments[index],start,end); }
void WRoadNetwork::GetSegmentEndPoints(const WRoadSegment& segment,UMath::Vector3& start,UMath::Vector3& end)
{
    const WRoadNode* nodes[2];
    GetSegmentNodes(segment,nodes);
    start=nodes[0]->fPosition;
    end=nodes[1]->fPosition;
}
void WRoadNetwork::GetSegmentEndPoints(int index,UMath::Vector3& start,UMath::Vector3& end)
{
    const WRoadSegment& segment=fSegments[index];
    const WRoadNode* nodes[2];
    GetSegmentNodes(segment,nodes);
    start=nodes[0]->fPosition;
    end=nodes[1]->fPosition;
}
void WRoadNetwork::GetSegmentEndPoints(const WRoadSegment& segment,float offset,UMath::Vector3& start,UMath::Vector3& end)
{
    UMath::Vector3 startVec,endVec;
    GetSegmentEndVecs(segment,startVec,endVec);
    startVec.x*=offset;startVec.y*=offset;startVec.z*=offset;
    UMath::Vector3 a=fNodes[segment.fNodeIndex[0]].fPosition;
    UMath::Vector3 b=fNodes[segment.fNodeIndex[1]].fPosition;
    start.x=a.x+startVec.x;start.y=a.y+startVec.y;start.z=a.z+startVec.z;
    endVec.x*=offset;endVec.y*=offset;endVec.z*=offset;
    end.x=b.x+endVec.x;end.y=b.y+endVec.y;end.z=b.z+endVec.z;
}
float WRoadNetwork::GetSegmentLength(const WRoadSegment& segment) { return static_cast<float>(segment.nLength)*roadSegmentLengthUnit; }
float WRoadNetwork::GetSegmentLength(int index) { return static_cast<float>(fSegments[index].nLength)*roadSegmentLengthUnit; }
const WRoadNode* WRoadNetwork::GetSegmentOppNode(const WRoadSegment& segment,const WRoadNode* node)
{
    const WRoadNode* nodes[2];
    GetSegmentNodes(segment,nodes);
    return node==nodes[0] ? nodes[1] : nodes[0];
}
const WRoadNode* WRoadNetwork::GetSegmentOppNode(int index,const WRoadNode* node)
{
    const WRoadSegment& segment=fSegments[index];
    const WRoadNode* nodes[2];
    GetSegmentNodes(segment,nodes);
    return node==nodes[0] ? nodes[1] : nodes[0];
}
void WRoadNetwork::BuildSegmentSpline(const WRoadSegment& segment,USpline& spline)
{
    UMath::Vector3 endControl,startControl;
    segment.GetEndControl(endControl);segment.GetStartControl(startControl);
    const UMath::Vector3& end=fNodes[segment.fNodeIndex[1]].fPosition;
    const UMath::Vector3& start=fNodes[segment.fNodeIndex[0]].fPosition;
    endControl.x=end.x+endControl.x;endControl.y=end.y+endControl.y;endControl.z=end.z+endControl.z;
    startControl.x=start.x+startControl.x;startControl.y=start.y+startControl.y;startControl.z=start.z+startControl.z;
    spline.BuildSplineEx(start,startControl,end,endControl);
}
void WRoadNetwork::GetPointOnSegment(const UMath::Vector3& start,const UMath::Vector3& end,const WRoadSegment& segment,float t,UMath::Vector3& point)
{
    if(segment.fFlags&0x100)GetSegmentCurveStep(start,end,segment,t,point);
    else
    { point.x=(end.x-start.x)*t+start.x;point.y=(end.y-start.y)*t+start.y;point.z=(end.z-start.z)*t+start.z; }
}
unsigned char WRoadNetwork::GetSegmentShortcutNumber(const WRoadSegment* segment)
{
    if (segment->IsShortcut()) {
        const int road = segment->fRoadID;
        if (road != -1)
            return fRoads[road].nShortcut;
    }
    return 255;
}
int WRoadProfile::GetNumTrafficLanes(bool forward) const
{
    int count=0,num=GetNumLanes(forward);
    for(int i=0;i<num;++i)if(GetLaneType(i,!forward)==1)++count;
    return count;
}
#pragma optimize("s", on)
int WRoadProfile::GetNthTrafficLane(int n,bool forward) const
{
    int count=0,num=GetNumLanes(forward),result=GetMiddleZone(!forward);
    for(int i=0;i<num;++i)
    {
        int lane=GetNthLane(i,forward);
        if(GetLaneType(lane,false)==1)
        { result=lane;if(count++==n)return lane; }
    }
    return result;
}
#pragma optimize("", on)
int WRoadProfile::GetNthTrafficLaneFromCurb(int n,bool forward) const
{
    int count=0,num=GetNumLanes(forward),result=GetMiddleZone(!forward);
    for(int i=num-1;i>=0;--i)
    {
        int lane=GetNthLane(i,forward);
        if(GetLaneType(lane,false)==1)
        { result=lane;if(count++==n)return lane; }
    }
    return result;
}
void WRoadNav::SetCookieTrail(CookieTrail<NavCookie,32>* cookies)
{ pCookieTrail=cookies;bCookieTrail=cookies!=0; }
void WRoadNav::SetCookieTrail(bool b)
{
    if (b && !pCookieTrail)
        pCookieTrail=::new (__FILE__,__LINE__) CookieTrail<NavCookie,32>;
    bCookieTrail=b;
}
void WRoadNav::SetPathType(EPathType type) { fPathType=type; }
bool WRoadNav::IsPathSegment(unsigned short segment) const
{
    if(pPathSegments&&nPathSegments>0)
        for(int i=0;i<nPathSegments;++i)if(segment==pPathSegments[i])return true;
    return false;
}
bool WRoadNav::OnPath() const
{
    if(fNavType!=kTypePath||!fValid||!pPathSegments||nPathSegments<=0)return false;
    const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(fSegmentInd);
    const WRoadNode* node=WRoadNetwork::Get().GetNode(segment->fNodeIndex[static_cast<int>(fNodeInd)]);
    int i=0;
    for(;i<nPathSegments;++i)if(fSegmentInd==pPathSegments[i])break;
    ++i;
    if(i>=nPathSegments)return false;
    const WRoadSegment* next=WRoadNetwork::Get().GetSegment(pPathSegments[i]);
    return node==WRoadNetwork::Get().GetNode(next->fNodeIndex[0])||node==WRoadNetwork::Get().GetNode(next->fNodeIndex[1]);
}
unsigned char WRoadNav::FirstShortcutInPath()
{
    if(fNavType==kTypePath)
        for(int i=0;i<nPathSegments;++i)
        {
            const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(pPathSegments[i]);
            if(segment->IsShortcut())return WRoadNetwork::Get().GetRoad(segment->fRoadID)->nShortcut;
        }
    return 255;
}
void WRoadNav::RebuildSplines(const WRoadSegment* segment)
{
    if(segment->fFlags&0x100)
    {
        fRoadSpline.BuildSplineEx(fStartPos,fStartControl,fEndPos,fEndControl);
        if(bCookieTrail)
        {
            fLeftSpline.BuildSplineEx(fLeftStartPos,fLeftStartControl,fLeftEndPos,fLeftEndControl);
            fRightSpline.BuildSplineEx(fRightStartPos,fRightStartControl,fRightEndPos,fRightEndControl);
        }
    }
}
bool WRoadNav::IsOnLegalRoad()
{
    if (!GetRaceFilter()) return false;
    if (!fValid) return false;
    const WRoadSegment* segment=GetSegment();
    return segment->IsInRace()&&(((segment->fFlags&4)!=0)^(fNodeInd==1));
}
bool WRoadNav::IsDrivable(int lane) const
{ return (static_cast<unsigned int>(drivable_lanes[fLaneType])&(1u<<lane))!=0; }
bool WRoadNav::IsSelectable(int lane) const
{ return (static_cast<unsigned int>(selectable_lanes[fLaneType])&(1u<<lane))!=0; }

bool WRoadNav::ShiftLane(int direction)
{
    if (!fValid)
        return false;
    const WRoadSegment* segment = GetSegment();
    const WRoadProfile* profile = WRoadNetwork::Get().GetSegmentProfile(*segment, fNodeInd);
    bool inverted = segment->IsProfileInverted(fNodeInd) ^ (fNodeInd == 0);
    int lane = 0;
    for (int index = 0; index < profile->fNumZones - 1; ++index)
    {
        float edge = static_cast<float>(profile->GetLaneWidth(index, inverted)) * 0.5f
                         + profile->GetRelativeLaneOffset(index, inverted);
        if (fLaneOffset > edge)
            ++lane;
    }
    for (;;)
    {
        lane += direction > 0 ? 1 : -1;
        if (lane < 0 || lane >= profile->fNumZones)
            return false;
        if (!IsSelectable(profile->GetLaneType(lane, inverted)))
            continue;
        float offset = profile->GetRelativeLaneOffset(lane, inverted);
        float width = profile->GetLaneWidth(lane, inverted);
        float distance = static_cast<float>(offset) - fLaneOffset;
        if (distance < 0.0f)
            distance = -distance;
        if (distance < width * 0.5f)
            return false;
        ChangeLanes(offset, 0.0f);
        return true;
    }
}

bool WRoadNav::UpdateLaneChange(float distance)
{
    if(fLaneChangeDist<=0.0f)return false;
    fLaneChangeInc+=distance;
    float laneChangeLerp=fLaneChangeInc/fLaneChangeDist;
    if(laneChangeLerp<1.0f)fLaneOffset=(fToLaneOffset-fFromLaneOffset)*laneChangeLerp+fFromLaneOffset;
    else
    {
        const float offset=fToLaneOffset;
        fLaneChangeDist=0.0f;
        fLaneOffset=offset;
        fLaneChangeInc=0.0f;
        fFromLaneOffset=offset;
    }
    return true;
}
unsigned int WRoadNav::GetRoadSpeechId()
{
    unsigned short segment=static_cast<unsigned short>(fSegmentInd);
    if(segment>=static_cast<unsigned short>(WRoadNetwork::Get().GetNumSegments()))return 0;
    short road=WRoadNetwork::Get().GetSegment(segment)->fRoadID;
    if (road<0) return 0;
    if (road>=static_cast<short>(WRoadNetwork::Get().GetNumRoads())) return 0;
    return WRoadNetwork::Get().GetRoad(road)->nSpeechId;
}
bool WRoadNav::IsSegmentInPath(int segment)
{
    if(fNavType==kTypePath)
        for(int i=0;i<nPathSegments;++i)if(segment==pPathSegments[i])return true;
    return false;
}
const WRoadSegment* GetAttachedDirectionalSegment(const WRoadNode* node,short skip)
{
    for(int i=0;i<node->fNumSegments;++i)
    {
        const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(node->fSegmentIndex[i]);
        if(skip!=segment->fIndex&&!segment->IsDecision())return segment;
    }
    return 0;
}
void WRoadNav::ClearCookieTrail()
{ if(pCookieTrail)pCookieTrail->Clear();nCookieIndex=0; }
void WRoadNav::Reset()
{
    fValid=false;ClearCookieTrail();DetermineVehicleHalfWidth();
    fPosition.x=0.0f;fPosition.y=0.0f;fPosition.z=0.0f;
    fForwardVector.x=0.0f;fForwardVector.y=0.0f;fForwardVector.z=0.0f;
    fStartPos.x=0.0f;fStartPos.y=0.0f;fStartPos.z=0.0f;
    fEndPos.x=0.0f;fEndPos.y=0.0f;fEndPos.z=0.0f;
    fStartControl.x=0.0f;fStartControl.y=0.0f;fStartControl.z=0.0f;
    fEndControl.x=0.0f;fEndControl.y=0.0f;fEndControl.z=0.0f;
    fNavType=kTypeNone;fPathType=kPathNone;fLaneType=kLaneRacing;
    nPathSegments=0;bCrossedPathGoal=false;nPathGoalSegment=65535;
    fNodeInd=0;fSegmentInd=0;fSegTime=0.0f;fCurvature=0.0f;
    fDeadEnd=0;fLaneInd=0;fFromLaneInd=0;fToLaneInd=0;
    fLaneOffset=0.0f;fFromLaneOffset=0.0f;fToLaneOffset=0.0f;
    fLaneChangeDist=0.0f;fLaneChangeInc=0.0f;mOutOfBounds=0.0f;
}
WRoadNav::WRoadNav()
{
    pAIVehicle=0;bRaceFilter=false;bTrafficFilter=false;bCopFilter=false;bDecisionFilter=false;
    pCookieTrail=0;bCookieTrail=false;pPathSegments=0;
    nRoadOcclusion=0;nAvoidableOcclusion=0;bOccludedFromBehind=false;fOccludingTrailSpeed=0.0f;
    Reset();
}
void WRoadNav::ClampCookieCentres(NavCookie* cookies,int count)
{
    for(int i=0;i<count;++i)
    {
        NavCookie& cookie=cookies[i];
        if(cookie.Flags&1)
        {
            cookie.Centre.x=(cookie.Left.x+cookie.Right.x)*0.5f;
            cookie.Centre.z=(cookie.Left.y+cookie.Right.y)*0.5f;
            cookie.RightOffset=(cookie.RightOffset-cookie.LeftOffset)*0.5f;
            cookie.LeftOffset=-cookie.RightOffset;
        }
    }
}

void WRoadNav::CancelPathFinding()
{
    PathFinder* finder=PathFinder::pInstance;
    if(finder) finder->Cancel(this);
    if(fNavType==kTypePath)fNavType=kTypeDirection;
}
#pragma optimize("s", on)
bool WRoadNav::FindingPath()
{
    return PathFinder::Get()&&PathFinder::Get()->Pending(this)!=0;
}
#pragma optimize("", on)
bool WRoadNav::FindPathNow(const UMath::Vector3* position,const UMath::Vector3* direction,char* shortcuts)
{
    if(!FindPath(position,direction,shortcuts))return false;
    PathFinder::Get()->ServiceAll();
    return nPathSegments>0;
}

int WRoadNetwork::GetSegmentBetweenNodes(const WRoadNode* first,const WRoadNode* second)
{
    for(int i=0;i<first->fNumSegments;++i)
    {
        unsigned short index=first->fSegmentIndex[i];
        const WRoadSegment& segment=fSegments[index];
        const WRoadNode* opposite=&fNodes[segment.fNodeIndex[0]];
        if(opposite==first)opposite=&fNodes[segment.fNodeIndex[1]];
        if(opposite==second)return index;
    }
    return -1;
}
void WRoadNetwork::GetSegmentForwardVector(int index,UMath::Vector3& vector)
{
    Get().GetSegmentForwardVector(fSegments[index],vector);
}
#pragma optimize("s", on)
void WRoadNetwork::GetSegmentCurveStep(const UMath::Vector3& start,const UMath::Vector3& end,const WRoadSegment& segment,float u,UMath::Vector3& point)
{
    static USpline roadSpline;
    UMath::Vector3 end_control,start_control;
    segment.GetEndControl(end_control);
    segment.GetStartControl(start_control);
    end_control.x=end.x+end_control.x;
    end_control.y=end.y+end_control.y;
    end_control.z=end.z+end_control.z;
    start_control.x=start.x+start_control.x;
    start_control.y=start.y+start_control.y;
    start_control.z=start.z+start_control.z;
    roadSpline.BuildSplineEx(start,start_control,end,end_control);
    UMath::Vector4 tempPos;
    roadSpline.EvaluateSpline(u,tempPos);
    point.x=tempPos.x;point.y=tempPos.y;point.z=tempPos.z;
}
#pragma optimize("", on)
void WRoadNetwork::GetSegmentCurveStep(const WRoadSegment& segment,float u,UMath::Vector3& point)
{
    const WRoadNode* nodes[2];
    GetSegmentNodes(segment,nodes);
    GetSegmentCurveStep(nodes[0]->fPosition,nodes[1]->fPosition,segment,u,point);
}
void WRoadNetwork::GetSegmentCurveStep(int index,float u,UMath::Vector3& point)
{
    const WRoadSegment& segment=fSegments[index];
    const WRoadNode* nodes[2];
    GetSegmentNodes(segment,nodes);
    GetSegmentCurveStep(nodes[0]->fPosition,nodes[1]->fPosition,segment,u,point);
}
void WRoadNetwork::GetPointOnSegment(const WRoadSegment& segment,float u,UMath::Vector3& point)
{
    if(u>1.0f)u=1.0f;
    else if(u<0.0f)u=0.0f;
    UMath::Vector3 start,end;
    GetSegmentEndPoints(segment,start,end);
    if((segment.fFlags&0x100)!=0)GetSegmentCurveStep(start,end,segment,u,point);
    else
    {
        point.x=(end.x-start.x)*u+start.x;
        point.y=(end.y-start.y)*u+start.y;
        point.z=(end.z-start.z)*u+start.z;
    }
}
void WRoadNetwork::GetPointOnSegmentDist(const WRoadSegment& segment,float distance,UMath::Vector3& point)
{
    float length=static_cast<float>(segment.nLength)*roadSegmentLengthUnit;
    if(distance>length)distance=length;
    if(distance<0.0f)distance=0.0f;
    Get().GetPointOnSegment(segment,distance/length,point);
}
void WRoadNetwork::GetPointAndVecOnSegment(const WRoadSegment& segment,float d,UMath::Vector3& point,UMath::Vector3& vec)
{
    GetPointOnSegment(segment,d,point);
    if((segment.fFlags&0x100)!=0)
    {
        static USpline roadSpline;
        Get().BuildSegmentSpline(segment,roadSpline);
        UMath::Vector4 tangent;
        roadSpline.EvaluateTangent(d,tangent);
        vec.x=tangent.x;vec.y=tangent.y;vec.z=tangent.z;
    }
    else Get().GetSegmentForwardVector(segment,vec);
}
void WRoadNetwork::GetPointAndVecOnSegment(const UMath::Vector3& start,const UMath::Vector3& end,const WRoadSegment& segment,float d,UMath::Vector3& point,UMath::Vector3& vec)
{
    GetPointOnSegment(start,end,segment,d,point);
    if((segment.fFlags&0x100)!=0)
    {
        static USpline roadSpline;
        Get().BuildSegmentSpline(segment,roadSpline);
        UMath::Vector4 tangent;
        roadSpline.EvaluateTangent(d,tangent);
        vec.x=tangent.x;vec.y=tangent.y;vec.z=tangent.z;
    }
    else Get().GetSegmentForwardVector(segment,vec);
}
float WRoadNetwork::GetSegmentPointIntersect(const WRoadSegment& segment,const UMath::Vector3& point,UMath::Vector3& intersection,bool clamp)
{
    UMath::Vector3 start=fNodes[segment.fNodeIndex[0]].fPosition;
    UMath::Vector3 end=fNodes[segment.fNodeIndex[1]].fPosition;
    return GetLinePointIntersect(start,end,point,intersection,clamp);
}
float WRoadNetwork::GetSegmentPointIntersect(int index,const UMath::Vector3& point,UMath::Vector3& intersection,bool clamp)
{
    return GetSegmentPointIntersect(fSegments[index],point,intersection,clamp);
}
void WRoadNav::SnapToSelectableLane()
{
    ChangeLanes(SnapToSelectableLane(fLaneOffset,fSegmentInd,fNodeInd),0.0f);
}
void WRoadNav::Reverse()
{
    if(GetRaceFilter()&&!IsOnLegalRoad()&&(fPathType==kPathRacer||fPathType==kPathPlayer))return;
    fSegTime=1.0f-fSegTime;
    fNodeInd^=1;
    const WRoadSegment* segment=GetSegment();
    float offset=fLaneOffset;
    SetBoundPos(*segment,offset,false);
    SetBoundPos(*segment,offset,true);
    SetControlPos(*segment,true);
    SetControlPos(*segment,false);
    RebuildSplines(segment);
    EvaluateSplines(segment);
    ClearCookieTrail();
    UpdateCookieTrail(3.0f);
}
void WRoadNav::ChangeLanes(float new_lane_offset,float dist)
{
    if(dist>0.0f)
    {
        const float old_lane_offset=fToLaneOffset;
        fLaneOffset=old_lane_offset;
        fFromLaneOffset=old_lane_offset;
        fToLaneOffset=new_lane_offset;
        fLaneChangeDist=dist;
        fLaneChangeInc=0.0f;
        return;
    }
    if(fLaneOffset==new_lane_offset)return;
    fLaneOffset=new_lane_offset;
    fToLaneOffset=new_lane_offset;
    fFromLaneOffset=new_lane_offset;
    fLaneChangeDist=0.0f;
    const WRoadSegment* segment=GetSegment();
    // PC lane-table index6 has no established original enum spelling.
    if((segment->fFlags&1)&&static_cast<int>(fLaneType)!=6)
    {
        SetBoundPos(*segment,new_lane_offset,false);
        SetControlPos(*segment,false);
    }
    else
    {
        SetBoundPos(*segment,new_lane_offset,false);
        SetBoundPos(*segment,new_lane_offset,true);
        SetControlPos(*segment,true);
        SetControlPos(*segment,false);
    }
    RebuildSplines(segment);
    EvaluateSplines(segment);
}
#pragma optimize("y", off)
void WRoadNav::EvaluateSplines(const WRoadSegment* segment)
{
    if((segment->fFlags&0x100)!=0)
    {
        UMath::Vector4 temporary;
        fRoadSpline.EvaluateSpline(fSegTime,temporary);
        fPosition.x=temporary.x;fPosition.y=temporary.y;fPosition.z=temporary.z;
        fRoadSpline.EvaluateTangent(fSegTime,temporary);
        fForwardVector.x=temporary.x;fForwardVector.y=temporary.y;fForwardVector.z=temporary.z;
        fCurvature=fRoadSpline.EvaluateCurvatureXZ(fSegTime);
        if(bCookieTrail)
        {
            UMath::Vector4 left,right;
            fLeftSpline.EvaluateSpline(fSegTime,left);
            fRightSpline.EvaluateSpline(fSegTime,right);
            fLeftPosition.x=left.x;fLeftPosition.y=left.y;fLeftPosition.z=left.z;
            fRightPosition.x=right.x;fRightPosition.y=right.y;fRightPosition.z=right.z;
        }
    }
    else
    {
        fCurvature=0.0f;
        fForwardVector.x=fEndPos.x-fStartPos.x;
        fForwardVector.y=fEndPos.y-fStartPos.y;
        fForwardVector.z=fEndPos.z-fStartPos.z;
        WRoadNetwork::Get().GetPointOnSegment(fStartPos,fEndPos,*segment,fSegTime,fPosition);
        if(bCookieTrail)
        {
            WRoadNetwork::Get().GetPointOnSegment(fLeftStartPos,fLeftEndPos,*segment,fSegTime,fLeftPosition);
            WRoadNetwork::Get().GetPointOnSegment(fRightStartPos,fRightEndPos,*segment,fSegTime,fRightPosition);
        }
    }
}
#pragma optimize("", on)

// Original WRoadLaneWeights type, local to this existing consumer source until
// its exact original header placement is established. All64 named bytes are PC.
class WRoadLaneWeights
{
public:
    WRoadLaneWeights();
    void Reset();
    void WeighLanes(float,float,float);
    float GetMaxWeight(float,float) const;
    float FindOpenWindow(float,float,float,float&) const;
    void DrawValidate(int,const UMath::Vector3&,const UMath::Vector3&);
private:
    unsigned char mLaneWeights[64];
};
WRoadLaneWeights::WRoadLaneWeights() { Reset(); }
void WRoadLaneWeights::Reset()
{
    for(int i=0;i<64;++i)mLaneWeights[i]=0;
}
void WRoadLaneWeights::WeighLanes(float first,float last,float weight)
{
    float begin=UMath::Ceil(first-0.5f);
    float end=UMath::Floor(last+0.5f);
    if(weight<1.0f)
    {
        if(weight<0.0f)weight=0.0f;
    }
    else weight=1.0f;
    unsigned char value=static_cast<unsigned char>(static_cast<int>(weight*255.0f));
    int a=static_cast<int>(begin)+32;
    if(a<0)a=0;else if(a>63)a=63;
    int b=static_cast<int>(end)+32;
    if(b<a)b=a;else if(b>63)b=63;
    if(a<0)a=0;
    if(b>63)b=63;
    for(int i=a;i<=b;++i)mLaneWeights[i]=mLaneWeights[i]>value?mLaneWeights[i]:value;
}
float WRoadLaneWeights::GetMaxWeight(float first,float last) const
{
    float begin=UMath::Ceil(first-0.5f);
    float end=UMath::Floor(last+0.5f);
    int a=static_cast<int>(begin)+32;
    if(a<0)a=0;else if(a>63)a=63;
    int b=static_cast<int>(end)+32;
    if(b<a)b=a;else if(b>63)b=63;
    unsigned char weight=0;
    for(int i=a;i<=b;++i)if(mLaneWeights[i]>weight)weight=mLaneWeights[i];
    return static_cast<float>(weight)*(1.0f/255.0f);
}
float WRoadLaneWeights::FindOpenWindow(float centre,float width,float limit,float& offset) const
{
    float half=width*0.5f;
    float begin=UMath::Ceil(centre-half-0.5f);
    float end=UMath::Floor(centre+half+0.5f);
    int a=static_cast<int>(begin)+32;
    if(a<0)a=0;else if(a>63)a=63;
    int b=static_cast<int>(end)+32;
    if(b<a)b=a;else if(b>63)b=63;
    offset=0.0f;
    if(limit<0.0f)
    {
        int count=0;
        for(int i=b;i>=a&&static_cast<float>(count)>limit;--i)
        {
            if(mLaneWeights[i]==0)++count;
            else
            {
                a-=count;
                if(a<0)a=0;else if(a>63)a=63;
                b-=count;
                if(b<a)b=a;else if(b>63)b=63;
                offset=-static_cast<float>(count);
                break;
            }
        }
        while(a>0&&offset-1.0f>limit&&mLaneWeights[b]!=0)
        { --b;offset-=1.0f;--a; }
    }
    else if(limit>0.0f)
    {
        int count=0;
        for(int i=a;i<=b&&static_cast<float>(count)<limit;++i)
        {
            if(mLaneWeights[i]==0)++count;
            else
            {
                a+=count;
                if(a<0)a=0;else if(a>63)a=63;
                b+=count;
                if(b<a)b=a;else if(b>63)b=63;
                offset=static_cast<float>(count);
                break;
            }
        }
        while(b<63&&offset+1.0f<limit&&mLaneWeights[a]!=0)
        { ++b;offset+=1.0f;++a; }
    }
    unsigned char weight=0;
    for(int i=a;i<=b;++i)if(mLaneWeights[i]>=weight)weight=mLaneWeights[i];
    return static_cast<float>(weight)*(1.0f/255.0f);
}
unsigned char WRoadNav::GetShortcutNumber()
{
    if(!fValid)return 255;
    const WRoadSegment* segment=GetSegment();
    if(segment->IsDecision())
    {
        const WRoadNode* nodes[2];
        WRoadNetwork::Get().GetSegmentNodes(*segment,nodes);
        segment=GetAttachedDirectionalSegment(nodes[static_cast<int>(fNodeInd)],fSegmentInd);
        if(!segment||!segment->IsShortcut())
            segment=GetAttachedDirectionalSegment(nodes[fNodeInd^1],fSegmentInd);
    }
    if(segment&&segment->IsShortcut()&&segment->fRoadID!=-1)
        return WRoadNetwork::Get().GetRoad(segment->fRoadID)->nShortcut;
    return 255;
}
bool WRoadNav::IsSegmentInCookieTrail(int segment,bool wholeTrail)
{
    if(pCookieTrail)
    {
        int count=pCookieTrail->Count();
        for(int i=wholeTrail?0:nCookieIndex;i<count;++i)
            if(segment==pCookieTrail->NthOldest(i).SegmentNumber)return true;
    }
    return false;
}

float WRoadNetwork::GetSegmentProfileOffset(const WRoadSegment& segment,int lane,float t)
{
    const WRoadProfile* profiles[2];
    Get().GetSegmentProfiles(segment,profiles);
    float start=profiles[0]->GetRawLaneOffset(lane);
    float end=profiles[1]->GetRawLaneOffset(lane);
    return (end-start)*t+start;
}
float WRoadNetwork::GetSegmentProfileWidth(const WRoadSegment& segment,int lane,float t)
{
    const WRoadProfile* profiles[2];
    Get().GetSegmentProfiles(segment,profiles);
    float start=profiles[0]->GetRawLaneWidth(lane);
    float end=profiles[1]->GetRawLaneWidth(lane);
    return (end-start)*t+start;
}
int WRoadNetwork::GetSegmentTrafficLaneFirstRight(const WRoadSegment& segment,int nodeIndex)
{
    bool inverted=segment.IsProfileInverted(nodeIndex);
    const WRoadNode* node=&fNodes[segment.fNodeIndex[nodeIndex]];
    const WRoadProfile* profile=&fInvalidProfile;
    if(node&&node->fProfileIndex>=0)profile=&fProfiles[node->fProfileIndex];
    bool forward=inverted^(nodeIndex!=0);
    int count=profile->GetNumLanes(forward);
    for(int i=0;i<count;++i)
    {
        int lane=profile->GetNthLane(i,forward);
        if(profile->GetLaneType(lane,false)==1)return lane;
    }
    return -1;
}
int WRoadNetwork::GetSegmentTrafficLaneRightmost(const WRoadSegment& segment,int nodeIndex)
{
    bool inverted=segment.IsProfileInverted(nodeIndex);
    const WRoadNode* node=&fNodes[segment.fNodeIndex[nodeIndex]];
    const WRoadProfile* profile=&fInvalidProfile;
    if(node&&node->fProfileIndex>=0)profile=&fProfiles[node->fProfileIndex];
    bool forward=inverted^(nodeIndex!=0);
    int result=-1;
    int count=profile->GetNumLanes(forward);
    for(int i=0;i<count;++i)
    {
        int lane=profile->GetNthLane(i,forward);
        if(profile->GetLaneType(lane,false)==1)result=lane;
    }
    return result;
}
int WRoadNetwork::GetSegmentNumTrafficLanesRight(const WRoadSegment& segment,int nodeIndex)
{
    bool inverted=segment.IsProfileInverted(nodeIndex);
    const WRoadNode* node=&fNodes[segment.fNodeIndex[nodeIndex]];
    const WRoadProfile* profile=&fInvalidProfile;
    if(node&&node->fProfileIndex>=0)profile=&fProfiles[node->fProfileIndex];
    bool forward=inverted^(nodeIndex!=0);
    int result=0;
    int count=profile->GetNumLanes(forward);
    for(int i=0;i<count;++i)
        if(profile->GetLaneType(profile->GetNthLane(i,forward),false)==1)++result;
    return result;
}
int WRoadNetwork::GetSegmentNumTrafficLanesLeft(const WRoadSegment& segment,int nodeIndex)
{
    bool inverted=segment.IsProfileInverted(nodeIndex);
    const WRoadNode* node=&fNodes[segment.fNodeIndex[nodeIndex]];
    const WRoadProfile* profile=&fInvalidProfile;
    if(node&&node->fProfileIndex>=0)profile=&fProfiles[node->fProfileIndex];
    bool forward=inverted^(nodeIndex==0);
    int result=0;
    int count=profile->GetNumLanes(forward);
    for(int i=0;i<count;++i)
        if(profile->GetLaneType(profile->GetNthLane(i,forward),false)==1)++result;
    return result;
}
int WRoadNetwork::GetSegmentTrafficLaneInd(const WRoadSegment& segment,int nth)
{
    const WRoadProfile* profiles[2];
    Get().GetSegmentProfiles(segment,profiles);
    const int count = profiles[0]->fNumZones;
    int lane = nth;
    for (int i = 0; i < count; ++i)
    {
        if(profiles[0]->GetLaneType(i,false)==1)
        {
            if(lane<=0)return i;
            --lane;
        }
    }
    return 0;
}
int WRoadNetwork::GetSegmentNumTrafficLanes(const WRoadSegment& segment)
{
    const WRoadProfile* profiles[2];
    Get().GetSegmentProfiles(segment,profiles);
    int first=0,second=0;
    for(int i=0;i<profiles[0]->fNumZones;++i)if(profiles[0]->GetLaneType(i,false)==1)++first;
    for(int i=0;i<profiles[1]->fNumZones;++i)if(profiles[1]->GetLaneType(i,false)==1)++second;
    return first>second?first:second;
}
void WRoadNav::SetStartEndControls(const WRoadSegment& segment)
{
    SetControlPos(segment,true);
    SetControlPos(segment,false);
}
void WRoadNav::SetStartEndPos(const WRoadSegment& segment,float start,float end)
{
    SetBoundPos(segment,end,false);
    SetBoundPos(segment,start,true);
}
bool WRoadNetwork::WillCrossBarrier(int segmentIndex,int nodeIndex,bool player)
{
    float length=0.0f;
    int count=0;
    do
    {
        const WRoadSegment& segment=fSegments[segmentIndex];
        if(segment.CrossesBarrier(player))return true;
        unsigned short nodeNumber=segment.fNodeIndex[nodeIndex];
        const WRoadNode* node=&fNodes[nodeNumber];
        ++count;
        length+=static_cast<float>(segment.nLength)*roadSegmentLengthUnit;
        for(int i=0;i<node->fNumSegments;++i)
        {
            int next=node->fSegmentIndex[i];
            if(next==segmentIndex)continue;
            const WRoadSegment& nextSegment=fSegments[next];
            if(count>1&&nextSegment.IsDecision())return false;
            nodeIndex=nodeNumber!=nextSegment.fNodeIndex[1];
            segmentIndex=next;
            break;
        }
    }
    while(length<100.0f&&count<20);
    return false;
}


void WRoadNav::InitAtPoint(const UMath::Vector3& pos,const UMath::Vector3& dir,bool forceCenterLane,float dirWeight)
{
    float segment_parameter;
    int segment_number=FindClosestSegmentInd(pos,dir,dirWeight,fPosition,segment_parameter);
    if(segment_number==-1)
    {
        fSegmentInd=0;
        fValid=false;
        return;
    }
    InitAtSegment(static_cast<short>(segment_number),segment_parameter,pos,dir,forceCenterLane);
}
void WRoadNav::ResetCookieTrail()
{
    ClearCookieTrail();
    UpdateCookieTrail(3.0f);
}
void WRoadNav::InitFromOtherNav(WRoadNav* other_nav,bool flip_direction)
{
    if(other_nav==this)return;
    fSegmentInd=other_nav->GetSegmentInd();
    fNodeInd=other_nav->GetNodeInd();
    fSegTime=other_nav->GetSegmentTime();
    SetLaneInd(other_nav->GetLaneInd());
    const float lane_offset=other_nav->GetLaneOffset();
    SetLaneOffset(lane_offset);
    fValid=other_nav->fValid;
    if(flip_direction)
    {
        fNodeInd^=1;
        fSegTime=1.0f-fSegTime;
    }
    const WRoadSegment* segment=GetSegment();
    SetBoundPos(*segment,lane_offset,false);
    SetBoundPos(*segment,lane_offset,true);
    SetControlPos(*segment,true);
    SetControlPos(*segment,false);
    RebuildSplines(segment);
    EvaluateSplines(segment);
    ResetCookieTrail();
}
bool WRoadNav::FindPath(const UMath::Vector3* goal_position,const UMath::Vector3* goal_direction,char* shortcut_allowed)
{
    PathFinder* pathfinder=PathFinder::pInstance;
    if(pathfinder)
    {
        // Original own method, inlined at PC 00788F3E..00788F5B.
        // The nested allocating operator remains declaration-only and pending.
        MaybeAllocatePathSegments();
        AStarSearch* search=pathfinder->Pending(this);
        if(!search)search=pathfinder->Submit(this,goal_position,goal_direction,shortcut_allowed);
        return search!=0;
    }
    return false;
}


void WRoadNav::SetVehicle(AIVehicle* ai_vehicle)
{
    pAIVehicle=ai_vehicle;
    DetermineVehicleHalfWidth();
}
float WRoadNav::SnapToSelectableLane(float offset)
{
    return SnapToSelectableLane(offset,fSegmentInd,fNodeInd);
}
void WRoadNav::InitAtPath(const UMath::Vector3& position,bool forceCenterLane)
{
    UMath::Vector3 found_position,found_direction;
    float found_interval=0.0f;
    unsigned short found_segment;
    if(!FindClosestOnPath(position,&found_position,&found_direction,&found_segment,&found_interval))
    {
        fSegmentInd=0;
        fValid=false;
        return;
    }
    InitAtSegment(static_cast<short>(found_segment),found_interval,found_position,found_direction,forceCenterLane);
}
int WRoadNav::ClosestCookieAhead(const UMath::Vector3& position,NavCookie* interpolated_cookie)
{
    return ClosestCookieAhead(position,0,pCookieTrail->Count(),interpolated_cookie);
}
#pragma optimize("s", on)
int WRoadNav::ClosestCookieAhead(const UMath::Vector3& position,NavCookie* cookies,int num_cookies,NavCookie* interpolated_cookie )
{
    int ret=-1;
    float closest=-1.0f;
    if(num_cookies>0)
    {
        UMath::Vector2 car_position;
        car_position.x=position.x;car_position.y=position.z;
        float previous_dot=0.0f;
        for(int n=0;n<num_cookies;++n)
        {
            const NavCookie& cookie=cookies?cookies[n]:pCookieTrail->NthOldest(n);
            UMath::Vector2 cookie_to_car;
            cookie_to_car.x=car_position.x-cookie.Centre.x;
            cookie_to_car.y=car_position.y-cookie.Centre.z;
            const long double current_dot=static_cast<long double>(cookie_to_car.y)*cookie.Forward.y
                +static_cast<long double>(cookie_to_car.x)*cookie.Forward.x;
            const long double distance_squared=static_cast<long double>(cookie_to_car.x)*cookie_to_car.x
                +static_cast<long double>(cookie_to_car.y)*cookie_to_car.y;
            if(n==0)
            {
                if(current_dot<0.0L) { closest=static_cast<float>(distance_squared);ret=0; }
            }
            else if(current_dot*previous_dot<0.0L&&(ret<0||distance_squared<closest))
            {
                closest=static_cast<float>(distance_squared);ret=n;
            }
            previous_dot=static_cast<float>(current_dot);
        }
    }
    return ret;
}
#pragma optimize("", on)
void WRoadNav::IncNavPosition(float dist,const UMath::Vector3& to,float max_lookahead)
{
    if(!fValid)return;
    float cookie_gap=3.0f;
    if(max_lookahead>0.0f)
    {
        max_lookahead*=0.0384615398943424224853515625f;
        if(!(max_lookahead<3.0f))cookie_gap=3.0f;
        else cookie_gap=max_lookahead<1.0f?1.0f:max_lookahead;
    }
    if(bCookieTrail&&pCookieTrail)
    {
        const float step_limit=cookie_gap*1.1f;
        while(dist>0.0f)
        {
            const float incdist=step_limit<dist?step_limit:dist;
            PrivateIncNavPosition(incdist,to);
            UpdateCookieTrail(cookie_gap);
            dist-=incdist;
        }
    }
    else PrivateIncNavPosition(dist,to);
}


bool WRoadNav::CanTrafficSpawn()
{
    if(!fValid)return false;
    const WRoadSegment* segment=GetSegment();
    const int which_node=fNodeInd;
    if(segment->IsDecision()||!segment->IsTrafficAllowed()||(segment->IsOneWay()&&which_node==0))return false;
    const bool forward=which_node==1;
    const bool inverted=segment->IsProfileInverted(which_node);
    const WRoadProfile* profile=WRoadNetwork::Get().GetSegmentProfile(*segment,which_node);
    const int num_traffic_lanes=profile->GetNumTrafficLanes(forward,inverted);
    if(!num_traffic_lanes)return false;
    const int random_lane=profile->GetNthTrafficLane(bRandom(num_traffic_lanes),forward,inverted);
    ChangeLanes(profile->GetLaneOffset(random_lane,false),0.0f);
    const bool valid=fValid;
    SetLaneInd(static_cast<char>(random_lane));
    return valid;
}
void WRoadNav::InitAtSegment(short segInd,float timeStep,const UMath::Vector3& pos,const UMath::Vector3& dir,bool forceCenterLane)
{
    fSegmentInd=segInd;
    fValid=true;
    fDeadEnd=0;
    const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(segInd);
    UMath::Vector3 segmentForwardVector;
    WRoadNetwork::Get().GetSegmentForwardVector(*segment,segmentForwardVector);
    bool backward=(static_cast<float>(segmentForwardVector.z)*dir.z
        +static_cast<float>(segmentForwardVector.y)*dir.y
        +static_cast<float>(segmentForwardVector.x)*dir.x)<0.0f;
    if(bRaceFilter)backward=(segment->fFlags&4)==0;
    if(backward)
    {
        fNodeInd=0;
        fForwardVector.x=segmentForwardVector.x*-1.0f;
        fForwardVector.y=segmentForwardVector.y*-1.0f;
        fForwardVector.z=segmentForwardVector.z*-1.0f;
        const float result=1.0f-timeStep;
        fSegTime=static_cast<float>(result<0.0f?-result:result);
        fStartPos=WRoadNetwork::Get().GetNode(segment->fNodeIndex[1])->fPosition;
        fEndPos=WRoadNetwork::Get().GetNode(segment->fNodeIndex[0])->fPosition;
    }
    else
    {
        fNodeInd=1;
        fForwardVector=segmentForwardVector;
        fSegTime=timeStep;
        fStartPos=WRoadNetwork::Get().GetNode(segment->fNodeIndex[0])->fPosition;
        fEndPos=WRoadNetwork::Get().GetNode(segment->fNodeIndex[1])->fPosition;
    }
    SetLaneOffset(0.0f);
    SetBoundPos(*segment,0.0f,false);
    SetBoundPos(*segment,0.0f,true);
    SetControlPos(*segment,true);
    SetControlPos(*segment,false);
    RebuildSplines(segment);
    EvaluateSplines(segment);
    if(!forceCenterLane)InitLaneOffset(pos);
    ResetCookieTrail();
}
void WRoadNav::InitAtSegment(short segInd,char laneInd,float timeStep)
{
    fSegmentInd=segInd;
    fValid=true;
    fDeadEnd=0;
    const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(segInd);
    UMath::Vector3 vec;
    WRoadNetwork::Get().GetSegmentForwardVector(*segment,vec);
    const WRoadProfile* profiles[2];
    WRoadNetwork::Get().GetSegmentProfiles(*segment,profiles);
    if(laneInd<profiles[0]->fMiddleZone&&!segment->IsOneWay())
    {
        fNodeInd=0;
        fForwardVector.x=-vec.x;fForwardVector.y=-vec.y;fForwardVector.z=-vec.z;
        fSegTime=static_cast<float>(std::fabs(1.0L-timeStep));
    }
    else
    {
        fForwardVector=vec;
        fNodeInd=1;
        fSegTime=timeStep;
    }
    fStartPos=WRoadNetwork::Get().GetNode(segment->fNodeIndex[fNodeInd==0])->fPosition;
    fEndPos=WRoadNetwork::Get().GetNode(segment->fNodeIndex[static_cast<int>(fNodeInd)])->fPosition;
    SetLaneInd(laneInd);
    SetLaneOffset(0.0f);
    const WRoadNode* nodePtr[2];
    nodePtr[0]=WRoadNetwork::Get().GetNode(segment->fNodeIndex[0]);
    nodePtr[1]=WRoadNetwork::Get().GetNode(segment->fNodeIndex[1]);
    const float startOffset=WRoadNetwork::Get().GetProfile(nodePtr[fNodeInd==0]->fProfileIndex)->GetLaneOffset(laneInd,false);
    const long double endOffset=WRoadNetwork::Get().GetProfile(nodePtr[static_cast<int>(fNodeInd)]->fProfileIndex)->GetLaneOffset(laneInd,false);
    const float laneOffset=static_cast<float>((endOffset-startOffset)*fSegTime+startOffset);
    SetLaneOffset(laneOffset);
    SetBoundPos(*segment,static_cast<float>(endOffset),false);
    SetBoundPos(*segment,startOffset,true);
    SetControlPos(*segment,true);
    SetControlPos(*segment,false);
    RebuildSplines(segment);
    EvaluateSplines(segment);
    ResetCookieTrail();
}
float WRoadNav::GetPathDistanceRemaining()
{
    float distance=0.0f;
    if(fNavType==kTypePath&&pPathSegments)
    {
        bool accumulate=false;
        for(int i=0;i<nPathSegments;++i)
        {
            float min_param=0.0f,max_param=1.0f;
            const unsigned short segment_number=pPathSegments[i];
            if(segment_number==fSegmentInd) { min_param=fSegTime;accumulate=true; }
            bool break_out=false;
            if(segment_number==nPathGoalSegment) { max_param=fPathGoalParam;break_out=true; }
            if(accumulate)
            {
                float coef=static_cast<float>(max_param)-min_param;
                if(0.0f>coef)coef=0.0f;
                const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(segment_number);
                float segment_length = coef * (static_cast<float>(segment->nLength) * roadSegmentLengthUnit);
                if(segment->IsShortcut())
                {
                    const long double scale=WRoadNetwork::Get().GetRoad(segment->fRoadID)->GetScale();
                    segment_length=static_cast<float>(scale*segment_length);
                }
                distance+=segment_length;
            }
            if(break_out)break;
        }
    }
    return static_cast<float>(distance);
}

#include <new>

// PC 0076E220; ordinary member destruction invokes the three USpline dtors.
WRoadNav::~WRoadNav()
{
    if(PathFinder::Get()) PathFinder::Get()->Cancel(this);
    delete pCookieTrail;
    if(pPathSegments) ::operator delete(pPathSegments);
}

// PC 00765CC0; preserve the x87 extended comparisons and explicit float spills.
bool WRoadNav::CookieCutter(NavCookie& cookie,const UMath::Vector3& centre,float projection,bool pass_left,unsigned int cut_flags)
{
    float right_offset=cookie.RightOffset;
    float left_offset=cookie.LeftOffset;
    float l=static_cast<float>(
        (static_cast<float>(centre.x)-cookie.Centre.x)*cookie.Forward.y-
        (static_cast<float>(centre.z)-cookie.Centre.z)*cookie.Forward.x);
    float a=static_cast<float>(static_cast<float>(right_offset)+projection);
    float clampedOffset=static_cast<float>(left_offset)-projection;
    if(l>clampedOffset) clampedOffset=l;
    if(a<clampedOffset) clampedOffset=a;
    if(!(l==clampedOffset)) return false;

    cookie.Flags|=cut_flags|1u;
    bVector2 cookie_centre;
    cookie_centre.x=cookie.Centre.x;
    cookie_centre.y=cookie.Centre.z;
    bVector2 cookie_right;
    cookie_right.x=cookie.Forward.y;
    cookie_right.y=-cookie.Forward.x;
    float minimum_width=fNavType==kTypeTraffic ? 0.1f : 1.0f;
    if(pass_left) {
        float f=static_cast<float>(static_cast<float>(l)-projection);
        right_offset=static_cast<float>(minimum_width)+left_offset>f
            ? static_cast<float>(static_cast<float>(minimum_width)+left_offset) : f;
        bScaleAdd(reinterpret_cast<bVector2*>(&cookie.Right),&cookie_centre,&cookie_right,right_offset);
        cookie.RightOffset=right_offset;
    } else {
        float f=static_cast<float>(static_cast<float>(l)+projection);
        left_offset=static_cast<float>(right_offset)-minimum_width<f
            ? static_cast<float>(static_cast<float>(right_offset)-minimum_width) : f;
        bScaleAdd(reinterpret_cast<bVector2*>(&cookie.Left),&cookie_centre,&cookie_right,left_offset);
        cookie.LeftOffset=left_offset;
    }
    return true;
}

extern "C" float rsqrt(float);

// PC 0077BCD0. The native candidate-time positivity test precedes the
// float rounding used by its upper bound; accepted distances store float.
#pragma optimize("y", off)
float WRoadNav::FindClosestOnSpline(const UMath::Vector3& point,UMath::Vector3& intersectPoint,float& timeStep,float incStep,int segInd)
{
    const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(segInd);
    WRoadNetwork& road=WRoadNetwork::Get();
    UMath::Vector3 pointToIntersect;
    pointToIntersect.x=intersectPoint.x-point.x;
    pointToIntersect.y=intersectPoint.y-point.y;
    pointToIntersect.z=intersectPoint.z-point.z;
    float result = static_cast<float>(segment->nLength) * roadSegmentLengthUnit;
    if(result<1.0f) result=1.0f;
    float timeStepInc=static_cast<float>(static_cast<float>(incStep)/result);
    UMath::Vector3 segmentForwardVec;
    road.GetSegmentForwardVector(*road.GetSegment(segment->fIndex),segmentForwardVec);
    result=(static_cast<float>(segmentForwardVec.z)*pointToIntersect.z+
            static_cast<float>(segmentForwardVec.x)*pointToIntersect.x)+
            static_cast<float>(segmentForwardVec.y)*pointToIntersect.y;
    if(result>0.0f) timeStepInc=-timeStepInc;
    float distanceX=static_cast<float>(intersectPoint.x)-point.x;
    float distanceY=static_cast<float>(intersectPoint.y)-point.y;
    float distanceZ=static_cast<float>(intersectPoint.z)-point.z;
    float currDistance=rsqrt(static_cast<float>((distanceZ*distanceZ+distanceY*distanceY)+distanceX*distanceX));
    float nextTimeStepWide=static_cast<float>(timeStepInc)+timeStep;
    float newTimeStep=static_cast<float>(nextTimeStepWide);
    while(nextTimeStepWide>0.0f && newTimeStep<1.0f) {
        UMath::Vector3 newIntersectPoint;
        road.GetPointOnSegment(*segment,newTimeStep,newIntersectPoint);
        distanceX=static_cast<float>(newIntersectPoint.x)-point.x;
        distanceY=static_cast<float>(newIntersectPoint.y)-point.y;
        distanceZ=static_cast<float>(newIntersectPoint.z)-point.z;
        result=rsqrt(static_cast<float>((distanceZ*distanceZ+distanceY*distanceY)+distanceX*distanceX));
        if(result>currDistance) break;
        currDistance=static_cast<float>(result);
        nextTimeStepWide=static_cast<float>(newTimeStep)+timeStepInc;
        const float acceptedTimeStep=newTimeStep;
        intersectPoint=newIntersectPoint;
        newTimeStep=static_cast<float>(nextTimeStepWide);
        timeStep=acceptedTimeStep;
    }
    return currDistance;
}
#pragma optimize("", on)

// PC 0077BEB0. The PC segment flag0x100 selects the two spline refinements.
void WRoadNav::InitAtSegment(short segInd,const UMath::Vector3& pos,const UMath::Vector3& dir,bool forceCenterLane)
{
    const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(segInd);
    WRoadNetwork& road=WRoadNetwork::Get();
    float timeStep=road.GetSegmentPointIntersect(*segment,pos,fPosition,true);
    if((segment->fFlags&0x100)!=0) {
        road.GetPointOnSegment(*segment,timeStep,fPosition);
        FindClosestOnSpline(pos,fPosition,timeStep,1.0f,segment->fIndex);
        FindClosestOnSpline(pos,fPosition,timeStep,0.25f,segment->fIndex);
    }
    InitAtSegment(segInd,timeStep,pos,dir,forceCenterLane);
}


// Native0076DF10..0076E0C6. The native routine normalizes the line direction
// again before constructing an unclamped result; that operation is retained.
float WRoadNetwork::GetLinePointIntersect(const UMath::Vector3& start,
    const UMath::Vector3& end, const UMath::Vector3& pt,
    UMath::Vector3& intersect, bool checkBound)
{
    UMath::Vector3 direction;
    direction.x = end.x - start.x;
    direction.y = end.y - start.y;
    direction.z = end.z - start.z;
    PcNormalizeUMathVector3Threshold(direction, direction);
    UMath::Vector3 offset;
    offset.x = pt.x - start.x;
    const float offsetY = static_cast<float>(pt.y) - start.y;
    offset.y = static_cast<float>(offsetY);
    static_cast<volatile float&>(offset.z) = pt.z - start.z;
    const float pointDistance = rsqrt(static_cast<float>(
        (static_cast<const volatile float&>(offset.z) * static_cast<const volatile float&>(offset.z) + offsetY * offsetY)
        + static_cast<float>(offset.x) * offset.x));
    PcNormalizeUMathVector3Threshold(offset, offset);
    const float projection = static_cast<float>(
        ((static_cast<float>(offset.x) * direction.x
          + static_cast<float>(offset.z) * direction.z)
          + static_cast<float>(offset.y) * direction.y) * pointDistance);
    const float dx = static_cast<float>(start.x) - end.x;
    const float dy = static_cast<float>(start.y) - end.y;
    const float dz = static_cast<float>(start.z) - end.z;
    const float length = rsqrt(static_cast<float>((dz * dz + dy * dy) + dx * dx));
    if (checkBound)
    {
        if (projection >= length)
        {
            intersect = end;
            return 1.0f;
        }
        if (projection <= 0.0f)
        {
            intersect = start;
            return 0.0f;
        }
    }
    PcNormalizeUMathVector3Threshold(direction, direction);
    const volatile float z = static_cast<float>(static_cast<float>(direction.z) * projection);
    intersect.x = static_cast<float>(static_cast<float>(direction.x) * projection + start.x);
    intersect.y = static_cast<float>(static_cast<float>(direction.y) * projection + start.y);
    intersect.z = z + start.z;
    return projection / length;
}

// Native00785A00..007862C7. Native candidates are deduplicated as signed
// short indices; direction weighting also removes the road's lateral width
// before scoring. No added clamp or fallback changes the native filters.
int WRoadNav::FindClosestSegmentInd(const UMath::Vector3& point,
    const UMath::Vector3& dir, float dirWeight, UMath::Vector3& closestPoint, float& time)
{
    WGrid& grid = WGrid::Get();
    WRoadNetwork& road = WRoadNetwork::Get();
    short segInd = -1;
    bool found = false;
    float foundScore = 20000.0f;
    UTL::FastVector<unsigned int, 16> node_indices;
    node_indices.reserve(64);
    WGrid::Get().FindNodes(point, 32.0f, node_indices);
    UMath::Vector3 ndir = dir;
    PcNormalizeUMathVector3InPlace(ndir);
    typedef UTL::Std::set<short, _type_set> SEGMENT_SET;
    SEGMENT_SET segment_set;
    for (const unsigned int* iter = node_indices.begin(); iter != node_indices.end(); ++iter)
    {
        WGridNode* grid_node = grid.fNodes[*iter];
        if (grid_node)
        {
            const unsigned int numSegments = grid_node->GetElemTypeCount(WGrid_kRoadSegment);
            for (unsigned int i = 0; i < numSegments; ++i)
                segment_set.insert(static_cast<short>(grid_node->GetElemType(i, WGrid_kRoadSegment)));
        }
    }
    for (SEGMENT_SET::iterator it = segment_set.begin(); it != segment_set.end(); ++it)
    {
        const short index = *it;
        if (index >= static_cast<int>(road.GetNumSegments()))
            continue;
        const WRoadSegment* segment = road.GetSegment(index);
        if (bDecisionFilter && segment->IsDecision())
            continue;
        if (bRaceFilter && !segment->IsInRace())
            continue;
        if (bTrafficFilter && !segment->IsTrafficAllowed())
            continue;
        if (bCopFilter && !segment->ShouldCopsConsider())
            continue;
        const UMath::Vector3 start = road.GetNode(segment->fNodeIndex[0])->fPosition;
        const UMath::Vector3 end = road.GetNode(segment->fNodeIndex[1])->fPosition;
        UMath::Vector3 intersectPoint;
        float timeStep = WRoadNetwork::Get().GetLinePointIntersect(
            start, end, point, intersectPoint, true);
        long double currScore;
        if ((segment->fFlags & 0x100) != 0)
        {
            WRoadNetwork::Get().GetPointOnSegment(*segment, timeStep, intersectPoint);
            FindClosestOnSpline(point, intersectPoint, timeStep, 1.0f, segment->fIndex);
            currScore = FindClosestOnSpline(point, intersectPoint, timeStep, 0.25f, segment->fIndex);
        }
        else
        {
            const long double dx = static_cast<long double>(point.x) - intersectPoint.x;
            const long double dy = static_cast<long double>(point.y) - intersectPoint.y;
            const long double dz = static_cast<long double>(point.z) - intersectPoint.z;
            currScore = rsqrt(static_cast<float>((dx * dx + dz * dz) + dy * dy));
        }
        if (dirWeight > 0.0f)
        {
            UMath::Vector3 intersectDir;
            road.GetPointAndVecOnSegment(*segment, timeStep, intersectPoint, intersectDir);
            UMath::Vector3 intersectRight = {intersectDir.z, 0.0f, -intersectDir.x};
            PcNormalizeUMathVector3InPlace(intersectRight);
            UMath::Vector3 offset;
            offset.x = point.x - intersectPoint.x;
            offset.y = point.y - intersectPoint.y;
            offset.z = point.z - intersectPoint.z;
            const long double retainedSideDistance =
                (static_cast<long double>(offset.x) * intersectRight.x
                + static_cast<long double>(offset.z) * intersectRight.z)
                + static_cast<long double>(offset.y) * intersectRight.y;
            const float sideDistance = static_cast<float>(retainedSideDistance);
            float rightedge[2], leftedge[2];
            for (int i = 0; i < 2; ++i)
            {
                const bool inverted = segment->IsProfileInverted(i);
                const WRoadProfile* profile = road.GetSegmentProfile(*segment, i);
                leftedge[i] = static_cast<float>(
                    static_cast<long double>(profile->GetRelativeLaneOffset(0, inverted))
                    - static_cast<long double>(profile->GetLaneWidth(0, inverted)) * 0.5f);
                const int last = profile->fNumZones - 1;
                rightedge[i] = static_cast<float>(
                    static_cast<long double>(profile->GetRelativeLaneOffset(last, inverted))
                    + static_cast<long double>(profile->GetLaneWidth(last, inverted)) * 0.5f);
            }
            const float right = static_cast<float>(
                (static_cast<long double>(rightedge[1]) - rightedge[0]) * timeStep + rightedge[0]);
            const float left = static_cast<float>(
                (static_cast<long double>(leftedge[1]) - leftedge[0]) * timeStep + leftedge[0]);
            long double outsideDistance = 0.0L;
            if (sideDistance > right)
                outsideDistance = static_cast<long double>(sideDistance) - right;
            else if (sideDistance < left)
                outsideDistance = static_cast<long double>(sideDistance) - left;
            const long double adjustment = outsideDistance - retainedSideDistance;
            const long double dx = adjustment * intersectRight.x + offset.x;
            const long double dy = adjustment * intersectRight.y + offset.y;
            const long double dz = adjustment * intersectRight.z + offset.z;
            const float currDistance = rsqrt(static_cast<float>((dx * dx + dz * dz) + dy * dy));
            const UMath::Vector3 segmentStart = road.GetNode(segment->fNodeIndex[0])->fPosition;
            const UMath::Vector3 segmentEnd = road.GetNode(segment->fNodeIndex[1])->fPosition;
            UMath::Vector3 segdir;
            segdir.x = segmentEnd.x - segmentStart.x;
            segdir.y = segmentEnd.y - segmentStart.y;
            segdir.z = segmentEnd.z - segmentStart.z;
            const float length = rsqrt(static_cast<float>(
                (static_cast<long double>(segdir.z) * segdir.z
                + static_cast<long double>(segdir.y) * segdir.y)
                + static_cast<long double>(segdir.x) * segdir.x));
            long double directionZ = segdir.z;
            if (length != 0.0f)
            {
                const long double inverse = 1.0L / length;
                segdir.x = static_cast<float>(segdir.x * inverse);
                segdir.y = static_cast<float>(segdir.y * inverse);
                directionZ = segdir.z * inverse;
            }
            long double dot = (directionZ * ndir.z
                + static_cast<long double>(ndir.y) * segdir.y)
                + static_cast<long double>(ndir.x) * segdir.x;
            if (!segment->IsOneWay() && dot < 0.0L)
                dot = -dot;
            currScore = ((1.0L - dot) * 10.0f) * dirWeight + currDistance;
        }
        if (!found || currScore < foundScore)
        {
            foundScore = static_cast<float>(currScore);
            closestPoint = intersectPoint;
            segInd = index;
            time = timeStep;
            found = true;
        }
    }
    return segInd;
}

// Complete native vehicle behavior chain; current typed code/data owners only.
#include "../../AI/VehicleBehaviorBindings.hpp"

bool WRoadNav::HasTrafficRoadAccess() const
{
    if (!fValid) return false;
    const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(fSegmentInd);
    if (segment->IsDecision())
        segment=GetAttachedDirectionalSegment(WRoadNetwork::Get().GetNode(segment->fNodeIndex[static_cast<int>(fNodeInd)]),fSegmentInd);
    return segment && segment->IsTrafficAllowed();
}

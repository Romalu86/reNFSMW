#include "../../Physics/Behavior.h"
#include "../AIAction.h"
#include "../AITarget.h"
#include "../../Debug/Debugable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/IHelicopter.h"
#include "../../physics/PhysicsInfo.hpp"
#include "../../misc/Hermes.h"
#include <cmath>

// PC 00407900 | PS2 GetSpeedLimitForCurvature__Ffff
float GetSpeedLimitForCurvature(float friction,float curvature,float top_speed)
{
    float side_force=static_cast<float>(friction)*9.8f;
    float min_denominator=side_force/(static_cast<float>(top_speed)*top_speed);
    float a=std::fabs(curvature);
    if(!(min_denominator>a))min_denominator=a;
    return static_cast<float>(std::sqrt(side_force/min_denominator));
}

// PC 00407940 | PS2 GetSpeedLimit__Fffff
float GetSpeedLimit(float curvature,float f0,float f1,float top_speed)
{
    float g=9.8f;
    float gf1=static_cast<float>(f1)*g;
    float f=std::fabs(curvature);
    float numerator=std::sqrt(gf1*gf1+static_cast<float>(f)*f0*39.2f)+gf1;
    float b=top_speed;
    if(0.1f>b)b=0.1f;
    f=f+f;
    float result=numerator/b;
    if(!(result>f))result=f;
    return static_cast<float>(numerator/result);
}
class IArticulatedVehicle; class IEngine; class ICheater;
class MSetTrafficSpeed; class MJackKnife;
namespace Attrib { namespace Gen { class pursuitlevels; } }

// The two PC additions below are bounded by the native constructor/consumers.
// Their descriptive spellings are provisional; no unnamed filling is used.
class AIActionRace : public AIAction, public Debugable {
  public:
    typedef AIAction Base;

    AIActionRace(AIActionParams *params, float score);
    ~AIActionRace();

    static AIAction *Construct(AIActionParams *params);

    
    bool CanBeAttempted(float dT);

    bool IsFinished() ;

    void BeginAction(float dT);
    void FinishAction(float dT);
    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

    
    bool OnTask(HSIMTASK hTask, float dT);

    virtual void OnDebugDraw();

  private:
    void CheckOffPath(float dT);
    float GetPotentialNOS(float speed, bool was_on, float skill) const;
    bool UseNOSForSpeedTrap(float speed,float skill,float duration,bool was_on) const;
    float GetPotentialAcceleration(const float speed, const float skill, bool using_nos, bool drag) const;
    float GetPotentialSpeed(const float curvature, const float skill, bool drag) const;
    float UpdateNavPos(float lookAheadDistance, const UMath::Vector3 &direction);
    void ComputePotentials();

    IRigidBody *mIRigidBody;                     
    IEngine *mIEngine;                           
    IInput *mIInput;                             
    ICheater *mCheater;                          
    float fSpeedLimit;                           
    float fPotentialSpeed;                       
    float fDriveSpeed;                           
    bool bIsPursuitMode;                         
    bool bDontSeekAhead;                         
    bool bIsFleeMode;                            
    bool mTurnAroundActive;                      
    UMath::Vector3 mLastFindPosition;            
    IPerpetrator* mPerpetrator; // PC+74: original IPerpetrator identity/query and virtual consumer.

    float mLastAccel;                              
    float mLastSpeed;                              
    Physics::Info::Performance mPerformanceBias; 
    float mNosCapability;                        
    float mUsableNOS;                            
    float mNitrousCapacity; // PC+94: Physics::Info::NosCapacity output and NOS-duration scale.

    float mStartGrip;                            
    float mEndGrip;                              
    float mTopSpeed;                               
    float mUnstageTimer;                           
    float mNOSTimer;                           
    HSIMTASK mResetTask;                         
};


bool AIActionRace::IsFinished()
{
    return false;
}


void AIActionRace::OnDebugDraw()
{

}


bool AIActionRace::OnTask(HSIMTASK hTask, float dT)
{
    if (hTask == mResetTask) {
        CheckOffPath(dT);
        return true;
    }
    return false;
}

#include "../../world/WRoadNetwork.h"

void AIActionRace::FinishAction(float dT )
{
    WRoadNav* road_nav = GetAI()->GetDriveToNav();
    if (road_nav) road_nav->SetLaneType(WRoadNav::kLaneRacing);
    if (mResetTask) {
        RemoveTask(mResetTask);
        mResetTask = 0;
    }
}

AIActionRace::~AIActionRace()
{
    if(mResetTask) {
        RemoveTask(mResetTask);
        mResetTask=0;
    }
}

bool AIActionRace::CanBeAttempted(float dT )
{
    if (!mIRigidBody) return false;
    if (!GetAI()) return false;
    if (!GetVehicle()) return false;
    if (!mIEngine) return false;
    if (!mIInput) return false;
    WRoadNav road_nav;
    UMath::Vector3 forward;
    mIRigidBody->GetForwardVector(forward);
    road_nav.SetNavType(WRoadNav::kTypeDirection);
    road_nav.InitAtPoint(mIRigidBody->GetPosition(),forward,true,1.0f);
    return road_nav.IsValid();
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/Iengine.h"
void AIActionRace::OnBehaviorChange(const UCrc32& mechanic)
{
    const unsigned int key=mechanic.GetValue();
    if(BEHAVIOR_MECHANIC_INPUT.GetHash32()==key)
    {
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    }
    else if(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()==key)
    {
        GetOwner()->PcQueryInterface<IRigidBody>(&mIRigidBody);
    }
    else if(BEHAVIOR_MECHANIC_ENGINE.GetHash32()==key)
    {
        GetOwner()->PcQueryInterface<IEngine>(&mIEngine);
    }
}

#include "../../interfaces/simables/ICheater.h"

AIActionRace::AIActionRace(AIActionParams* params,float score)
    : AIAction(params,score)
{
    static_assert(sizeof(AIActionRace)==176,"Native complete racing action extent");
    static_assert(offsetof(AIActionRace,mPerpetrator)==0x74,"Native perpetrator field");
    static_assert(offsetof(AIActionRace,mPerformanceBias)==0x80,"Native performance bias");
    static_assert(offsetof(AIActionRace,mNitrousCapacity)==0x94,"Native nitrous capacity");
    static_assert(offsetof(AIActionRace,mResetTask)==0xAC,"Native reset task");
    fSpeedLimit=0.0f;fPotentialSpeed=0.0f;fDriveSpeed=0.0f;
    bIsPursuitMode=false;bDontSeekAhead=false;
    // The first potential calculation runs before BeginAction selects a goal.
    bIsFleeMode=false;
    mLastFindPosition.x=0.0f;mLastFindPosition.y=-100000000.0f;mLastFindPosition.z=0.0f;
    mLastAccel=0.0f;mLastSpeed=0.0f;
    mNosCapability=0.0f;mUsableNOS=1.0f;mNitrousCapacity=0.0f;
    mStartGrip=0.0f;mEndGrip=0.0f;mTopSpeed=0.0f;
    mUnstageTimer=0.0f;mNOSTimer=0.0f;mResetTask=0;
    mIRigidBody=params->mOwner->GetRigidBody();
    mIEngine=params->mOwner->PcQueryInterface<IEngine>();
    mIInput=params->mOwner->PcQueryInterface<IInput>();
    mCheater=params->mOwner->PcQueryInterface<ICheater>();
    mPerpetrator=params->mOwner->PcQueryInterface<IPerpetrator>();
    mTurnAroundActive=false;
    ComputePotentials();
}

// Whole native0042EF20..0042EF84; the observed factory score is zero.
AIAction* AIActionRace::Construct(AIActionParams* params)
{
    return new AIActionRace(params,0.0f);
}

// Original own global0075773C; registration/initializer effects earn0 author credit.
AIAction::Prototype _AIActionRace(UCrc32("AIActionRace"),AIActionRace::Construct);

#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GRaceDatabase.h"
#include "../../Gameplay/GTrigger.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simentities/IOnlinePlayer.h"
#include "../../Sim/Simulation.h"
#include "../../world/ExtrapolatedCar.hpp"
#include "../../Generated/attribsys/classes/pvehicle.h"
#include "../../Generated/attribsys/classes/chassis.h"
#include "../../Generated/attribsys/classes/tires.h"
#include "../../Generated/attribsys/classes/rigidbodyspecs.h"
#include "../../Generated/attribsys/classes/nos.h"
#include "../../Misc/Table.hpp"
#include "../../../bware/inc/bMath.hpp"
#include <new>
extern "C" float rsqrt(float);

float PcDistanceSquaredUMathVector3(const UMath::Vector3&,const UMath::Vector3&);
void PcScaleUMathVector3(const UMath::Vector3&,float,UMath::Vector3&);
void PcSubtractUMathVector3(const UMath::Vector3&,const UMath::Vector3&,UMath::Vector3&);
float PcDistanceUMathVector3(const UMath::Vector3&,const UMath::Vector3&);
float PcMagnitudeUMathVector3(const UMath::Vector3&);
float PcNormalizeUMathVector3InPlace(UMath::Vector3&);

float aAiNavLookAheadData[2]={30.0f,100.0f};
Table AiNavLookAheadTable(aAiNavLookAheadData,2,0.0f,100.0f);

void AIActionRace::CheckOffPath(float)
{
    WRoadNav* road=GetAI()->GetDriveToNav();
    if(!road) return;
    const IRigidBody* body=GetOwner()->GetRigidBody();
    if(!body) return;
    UMath::Vector3 heading;GetVehicle()->ComputeHeading(&heading);
    const float speed=body->GetSpeed();
    if(bIsPursuitMode) return;
    const float previousBounds=road->GetOutOfBounds();
    if(!(previousBounds>2.0f)) return;
    bool reset=false;
    {
        WRoadNavWithCookies nav;
        nav.SetNavType(WRoadNav::kTypeDirection);
        nav.SetPathType(road->GetPathType());
        nav.SetLaneType(road->GetLaneType());
        nav.SetRaceFilter(road->GetRaceFilter());
        nav.SetTrafficFilter(road->GetTrafficFilter());
        nav.SetDecisionFilter(road->GetDecisionFilter());
        nav.InitAtPoint(body->GetPosition(),heading,false,1.0f);
        if(nav.IsValid()) {
            const int segment=nav.GetSegmentInd();
            if(!nav.GetSegment()->IsDecision() && !road->IsSegmentInCookieTrail(segment,false) && !road->IsSegmentInPath(segment)) {
                nav.UpdateOccludedPosition(false);
                reset=nav.GetOutOfBounds()<previousBounds;
            }
        }
    }
    if(reset) {
        GetAI()->ResetDriveToNav(SELECT_VALID_LANE);
        road->SetNavType(WRoadNav::kTypeDirection);
        road->IncNavPosition(AiNavLookAheadTable.GetValue(speed),heading,0.0f);
        road->UpdateOccludedPosition(true);
    }
}

#include "AIActionDriveMath.h"
#include "../../Gameplay/GCharacter.h"
#include "../../Generated/AttribSys/classes/aivehicle.h"
#include "../../Sim/SimTypes.h"

float PcClampedRangeFraction(float,float,float);

namespace {
struct RacingGrip {
    float initial,finalGrip;
    bool valid;

    explicit RacingGrip(IVehicle* vehicle) : initial(0.0f),finalGrip(0.0f),valid(false)
    {
        IVehicleAI* ai=vehicle->PcQueryInterface<IVehicleAI>();
        if (!ai) return;
        const Attrib::Gen::pvehicle attributes(vehicle->GetVehicleAttributes());
        const Attrib::Gen::chassis chassis(attributes.chassis(0),0,0);
        const Attrib::Gen::tires tires(attributes.tires(0),0,0);
        const Attrib::Gen::rigidbodyspecs body(attributes.rigidbodyspecs(),0,0);
        const AxlePair& grip=tires.STATIC_GRIP();
        initial=grip.Front<grip.Rear ? grip.Front : grip.Rear;
        const float gravity=body.GRAVITY();
        const float force=Physics::Info::AerodynamicDownforce(chassis,ai->GetTopSpeed());
        finalGrip=initial*((gravity-force/attributes.MASS())/gravity);
        valid=true;
    }
};

struct RacingNitrous {
    float boost,capacity;
    explicit RacingNitrous(IVehicle* vehicle)
    {
        const Attrib::Gen::nos nos(vehicle->GetVehicleAttributes().nos(0),0,0);
        boost=Physics::Info::NosBoost(nos,vehicle->GetTunings())-1.0f;
        if (!(boost>0.0f)) boost=0.0f;
        capacity=Physics::Info::NosCapacity(nos,vehicle->GetTunings());
    }
};
}

#pragma optimize("y", off)
void AIActionRace::ComputePotentials()
{
    const IVehicle::List& players=IVehicle::GetList(VEHICLE_PLAYERS);
    if (!GRaceStatus::Exists() || !GRaceStatus::Get().GetRaceParameters() ||
        GRaceStatus::Get().GetRaceContext()!=GRace::kRaceContext_Career) {
        mPerformanceBias.Default();
    } else {
        float minimum=0.0f;
        GRacerInfo* racer=mPerpetrator ? mPerpetrator->GetRacerInfo() : 0;
        if (racer && racer->GetGameCharacter())
            minimum=racer->GetGameCharacter()->MinimumAIPerformance();
        bool valid=false;
        Physics::Info::Performance best;
        for (IVehicle* const* it=players.begin();it!=players.end();++it) {
            Physics::Info::Performance current;
            if (!(*it)->GetPerformance(current)) continue;
            if (current.TopSpeed>best.TopSpeed) best.TopSpeed=current.TopSpeed;
            if (current.Handling>best.Handling) best.Handling=current.Handling;
            if (current.Acceleration>best.Acceleration) best.Acceleration=current.Acceleration;
            valid=true;
        }
        if (valid) {
            mPerformanceBias.Acceleration=PcClampedRangeFraction(minimum,best.Acceleration,1.0f);
            mPerformanceBias.Handling=PcClampedRangeFraction(minimum,best.Handling,1.0f);
            mPerformanceBias.TopSpeed=PcClampedRangeFraction(minimum,best.TopSpeed,1.0f);
        }
    }
    const RacingGrip grip(GetVehicle());
    RacingGrip lowest=grip;
    for (IVehicle* const* it=players.begin();it!=players.end();++it) {
        const RacingGrip candidate(*it);
        if (!candidate.valid) continue;
        if (candidate.initial<lowest.initial) lowest.initial=candidate.initial;
        if (candidate.finalGrip<lowest.finalGrip) lowest.finalGrip=candidate.finalGrip;
    }
    mStartGrip=lowest.initial+(grip.initial-lowest.initial)*mPerformanceBias.Handling;
    mEndGrip=lowest.finalGrip+(grip.finalGrip-lowest.finalGrip)*mPerformanceBias.Handling;

    const RacingNitrous nitrous(GetVehicle());
    RacingNitrous available=nitrous;
    for (IVehicle* const* it=players.begin();it!=players.end();++it) {
        const RacingNitrous candidate(*it);
        if (candidate.boost<available.boost) available.boost=candidate.boost;
        if (candidate.capacity<available.capacity) available.capacity=candidate.capacity;
    }
    mNosCapability=available.boost+(nitrous.boost-available.boost)*mPerformanceBias.Acceleration;
    if (bIsPursuitMode || bIsFleeMode) {
        mUsableNOS=1.0f;
        mNitrousCapacity=nitrous.capacity;
    } else if (nitrous.capacity>0.000001f && mNosCapability>0.0f) {
        mNitrousCapacity=nitrous.capacity;
        mUsableNOS=(mNosCapability/nitrous.boost)*(available.capacity/nitrous.capacity);
    } else {
        mUsableNOS=0.0f;
        mNitrousCapacity=0.0f;
    }

    IVehicleAI* ai=GetVehicle() ? GetVehicle()->PcQueryInterface<IVehicleAI>() : 0;
    const float topSpeed=ai ? ai->GetTopSpeed() : 0.0f;
    float slowest=topSpeed;
    for (IVehicle* const* it=players.begin();it!=players.end();++it) {
        IVehicleAI* player=*it ? (*it)->PcQueryInterface<IVehicleAI>() : 0;
        if (!player) continue;
        const float speed=player->GetTopSpeed();
        if (speed>0.0f && speed<slowest) slowest=speed;
    }
    mTopSpeed=slowest+(topSpeed-slowest)*mPerformanceBias.TopSpeed;
}
#pragma optimize("", on)

#pragma optimize("y", off)
void AIActionRace::BeginAction(float dT )
{
    WRoadNav* nav=GetAI()->GetDriveToNav();
    nav->SetNavType(WRoadNav::kTypeDirection);
    nav->SetLaneType(WRoadNav::kLaneRacing);
    nav->SetCookieTrail(true);
    nav->ResetCookieTrail();
    GetAI()->ResetDriveToNav(SELECT_VALID_LANE);
    GetAI()->GetLastSpawnTime();
    IPursuitAI* pursuit=GetAI()->PcQueryInterface<IPursuitAI>();
    bIsFleeMode=GetAI()->GetGoalName().GetValue()==UCrc32("AIGoalFleePursuit").GetValue();
    bIsPursuitMode=bIsFleeMode;
    if (!bIsFleeMode && GetAI()->GetPursuit()) {
        ISimable* pursued=GetAI()->GetPursuit()->GetTarget()->GetSimable();
        ISimable* target=GetAI()->GetTarget()->GetSimable();
        bIsPursuitMode=target && pursued ? PcCompareCOMIdentity(target,pursued) : target==pursued;
    }
    bDontSeekAhead=bIsPursuitMode && pursuit &&
        pursuit->GetSupportGoal().GetValue()==UCrc32("AIGoalHeadOnRam").GetValue();
    ComputePotentials();
    mLastSpeed=GetVehicle()->GetSpeed();
    mLastAccel=0.0f;
    mUnstageTimer=0.0f;
    fSpeedLimit=mLastSpeed>0.0f ? mLastSpeed : 0.0f;
    mNOSTimer=0.0f;
    if (bIsFleeMode) GetAI()->GetDriveToNav()->SetRaceFilter(false);
    if (!mResetTask) {
        mResetTask=AddTask(UCrc32("Physics"),0.25f,1.0f,Sim::TASK_FRAME_FIXED);
        Sim::ProfileTask(mResetTask,"AIActionRace");
    }
}
#pragma optimize("", on)

float AIActionRace::UpdateNavPos(float lookAheadDistance,const Vector3& direction)
{
    if (GetAI()->GetDriveToNav()->HitDeadEnd()) return 0.0f;
    WRoadNav* nav=GetAI()->GetDriveToNav();
    const Vector3 position=nav->GetPosition();
    const Vector3 offset=sub(position,mIRigidBody->GetPosition());
    const float distance=PcMagnitudeUMathVector3(offset);
    Vector3 forward=nav->GetForwardVector();
    PcNormalizeUMathVector3InPlace(forward);
    const float a=forward.x*forward.x+forward.z*forward.z;
    const float b=2.0f*(forward.x*offset.x+forward.z*offset.z);
    const float c=(offset.x*offset.x+offset.z*offset.z)-lookAheadDistance*lookAheadDistance;
    const float discriminant=b*b-4.0f*c*a;
    const float denominator=2.0f*a;
    if (discriminant>=0.0f && denominator>0.00001f) {
        const float advance=(std::sqrt(discriminant)-b)/denominator;
        if (advance>0.0f)
            nav->IncNavPosition(advance,direction,lookAheadDistance);
    }
    nav->UpdateOccludedPosition(true);
    return distance;
}

float aNosScaleData[2]={0.25f,1.0f};
Table AiNosScaleTable(aNosScaleData,2,0.0f,1.0f);
float aSpeedScaleData[2]={0.85f,1.0f};
Table AiSpeedScaleTable(aSpeedScaleData,2,0.0f,1.0f);
float aDragSpeedScaleData[2]={0.85f,1.0f};
Table AiDragSpeedScaleTable(aDragSpeedScaleData,2,0.0f,1.0f);
float aAccelScaleDataMin[2]={0.65f,1.0f};
Table AiAccelScaleTableMin(aAccelScaleDataMin,2,0.0f,1.0f);
float aAccelScaleDataMax[2]={0.82f,1.0f};
Table AiAccelScaleTableMax(aAccelScaleDataMax,2,0.0f,1.0f);
float AiCatchupAccelerationData[4]={1.0f,1.33f,1.66f,2.0f};
Table AiCatchupAcceleration(AiCatchupAccelerationData,4,0.0f,1.0f);
float aCorneringScaleData[2]={0.36f,0.9f};
Table AICorneringScaleTable(aCorneringScaleData,2,0.0f,1.0f);
float aAiDragNavLookAheadData[2]={30.0f,100.0f};
Table AiDragNavLookAheadTable(aAiDragNavLookAheadData,2,0.0f,100.0f);

float PcClampScalar(float,float,float);

float AIActionRace::GetPotentialAcceleration(float speed,float skill,bool using_nos,bool drag) const
{
    const float own=GetAI()->GetAcceleration(speed);
    float minimum=own;
    const IVehicle::List& players=IVehicle::GetList(VEHICLE_PLAYERS);
    for (IVehicle* const* it=players.begin();it!=players.end();++it) {
        IVehicleAI* ai=(*it)->GetAIVehiclePtr();
        if (!ai) continue;
        const float candidate=ai->GetAcceleration(speed);
        if (candidate<minimum) minimum=candidate;
    }
    const float acceleration=minimum+(own-minimum)*mPerformanceBias.Acceleration;
    float multiplier=GetAI()->GetAttributes().AccelerationMultiplier();
    if (bIsPursuitMode && GRaceStatus::Exists() && GRaceStatus::Get().GetActivelyRacing())
        multiplier*=2.0f;
    else if (GetAI()->GetPursuit() && GetAI()->GetPursuit()->GetIsAJerk())
        multiplier*=1.5f;
    const float difficulty=(drag ? AiAccelScaleTableMax : AiAccelScaleTableMin).GetValue(skill);
    const float nitrous=using_nos ? mNosCapability+1.0f : 1.0f;
    float gravity=0.0f;
    if (mIRigidBody && GetVehicle()->GetPhysicsMode()==PHYSICS_MODE_SIMULATED) {
        Vector3 forward;
        mIRigidBody->GetForwardVector(forward);
        gravity=forward.y*-9.81f;
    }
    volatile float catchup=1.0f;
    if (mCheater) catchup=AiCatchupAcceleration.GetValue(mCheater->GetCatchupCheat());
    const float value=catchup*nitrous*difficulty*multiplier*acceleration+gravity;
    return value>0.0f ? value : 0.0f;
}

float AIActionRace::GetPotentialSpeed(float curvature,float skill,bool drag) const
{
    float limit=-1.0f;
    float speed;
    if (!(mTopSpeed>0.0f)) {
        speed=0.0f;
    } else if (drag) {
        speed=mTopSpeed;
    } else if (bIsPursuitMode && !bIsFleeMode) {
        WRoadNav* nav=GetAI()->GetDriveToNav();
        Vector3 forward;
        mIRigidBody->GetForwardVector(forward);
        Vector3 navForward=nav->GetForwardVector();
        PcNormalizeUMathVector3InPlace(navForward);
        AITarget* target=GetAI()->GetTarget();
        Vector3 heading=sub(mLastFindPosition,target->GetPosition());
        PcNormalizeUMathVector3InPlace(heading);
        Vector3 course=sub(nav->GetPosition(),mIRigidBody->GetPosition());
        Vector3 otherCourse=course;
        ISimable* sim=target->GetSimable();
        IVehicleAI* ai=sim ? sim->PcQueryInterface<IVehicleAI>() : 0;
        if (ai) otherCourse=sub(ai->GetDriveToNav()->GetPosition(),target->GetPosition());
        PcNormalizeUMathVector3InPlace(course);
        PcNormalizeUMathVector3InPlace(otherCourse);
        const Vector3 position=target->GetPosition();
        const Vector3 separation=sub(mIRigidBody->GetPosition(),position);
        const float along=dot(separation,heading);
        float closingScale=0.55555558f;
        if (along>0.0f) closingScale=0.27777779f;
        const float desired=target->GetSpeed()-along*closingScale;
        float maximum=GetAI()->GetAttributes().MAXIMUM_AI_SPEED()*0.27777779f;
        if (GetAI()->GetPursuit() && GetAI()->GetPursuit()->GetIsAJerk()) maximum*=1.1f;
        const float following=PcClampScalar(desired,2.77777791f,maximum);
        const float opposing=PcClampScalar(along>0.0f ? along*0.1388889f-target->GetSpeed() : maximum,
                                            11.11111164f,maximum);
        const float alignment=PcClampScalar(dot(forward,heading)+0.5f,0.0f,1.0f);
        const float blended=opposing+(following-opposing)*alignment;
        const float lateral=PcMagnitudeUMathVector3(sub(separation,scale(heading,along)))*2.5f;
        const float longitudinal=along>0.0f ? along*0.5f : along;
        const float distance=std::sqrt(lateral*lateral+longitudinal*longitudinal);
        const float proximity=PcClampScalar(1.0f-(distance-150.0f)*(1.0f/150.0f),0.0f,1.0f);
        const float weight=PcClampScalar(std::fabs(dot(otherCourse,course))+0.2f,0.0f,1.0f)*proximity;
        limit=PcClampScalar((1.0f-weight)*maximum+weight*blended,0.0f,maximum);
        speed=nav->HitDeadEnd() ? 0.0f :
            GetSpeedLimit(curvature,mStartGrip,(mEndGrip-mStartGrip)/mTopSpeed,mTopSpeed);
        if (limit<speed) speed=limit;
    } else {
        if (GetAI()->GetDriveToNav()->HitDeadEnd()) return 0.0f;
        const float cornering=AICorneringScaleTable.GetValue(skill);
        const float grip=mStartGrip+(mEndGrip-mStartGrip)*cornering;
        speed=GetSpeedLimit(curvature,mStartGrip,(grip-mStartGrip)/mTopSpeed,mTopSpeed);
    }
    float multiplier=GetAI()->GetAttributes().TopSpeedMultiplier();
    if (bIsPursuitMode && GRaceStatus::Exists() && GRaceStatus::Get().GetActivelyRacing())
        multiplier*=2.0f;
    else if (GetAI()->GetPursuit() && GetAI()->GetPursuit()->GetIsAJerk())
        multiplier*=1.2f;
    const float result=(drag ? AiDragSpeedScaleTable : AiSpeedScaleTable).GetValue(skill)*multiplier*speed;
    return limit>0.0f && limit<result ? limit : result;
}

float AIActionRace::GetPotentialNOS(float speed,bool was_on,float skill) const
{
    if (speed<10.0f || speed>=fSpeedLimit || mNosCapability<=0.0f || mUsableNOS<=0.0f || !mIEngine)
        return 0.0f;
    float reserve=1.0f-(skill*0.66999996f+0.33f)*mUsableNOS;
    if (!was_on) reserve=(skill*-0.19999999f+0.5f)*(1.0f-reserve);
    const float capacity=mIEngine->GetNOSCapacity();
    return capacity>reserve ? (capacity-reserve)*mNitrousCapacity : 0.0f;
}

bool AIActionRace::UseNOSForSpeedTrap(float speed,float skill,float duration,bool was_on) const
{
    if (!mPerpetrator) return false;
    GRaceStatus& race=GRaceStatus::Get();
    if (!race.GetActivelyRacing() || !race.GetRaceParameters() ||
        static_cast<int>(race.GetRaceParameters()->GetRaceType())!=5 ||
        !mPerpetrator->GetRacerInfo() || speed<10.0f || (!was_on && fSpeedLimit-5.0f<speed))
        return false;
    const Vector3& position=mIRigidBody->GetPosition();
    Vector3 forward;
    mIRigidBody->GetForwardVector(forward);
    const int count=race.GetNumRaceSpeedTraps();
    for (int i=0;i<count;++i) {
        GTrigger* trap=race.GetRaceSpeedTrap(i);
        if (!trap->IsEnabled()) continue;
        Vector3 centre;
        trap->GetPosition(centre);
        const float range=(skill*2.0f+1.0f)*speed;
        if (!(range*range>PcDistanceSquaredUMathVector3(centre,position))) continue;
        Vector3 direction=sub(centre,position);
        const float time=PcNormalizeUMathVector3InPlace(direction)/speed;
        if ((time<duration || was_on) && dot(direction,forward)>0.5f)
            return true;
    }
    return false;
}

#include "../../World/OnlineManager.hpp"

#pragma inline_depth(1)
void AIActionRace::Update(float dT)
{
    const volatile float speedConversion = 0.44703f;
    bool stop=GetVehicle()->IsDestroyed();
    const bool drag=GetVehicle()->GetDriverStyle()==STYLE_DRAG;
    const bool staging=GetVehicle()->IsStaging();
    WRoadNav* nav=GetAI()->GetDriveToNav();
    Vector3 direction=Vector3::kZero;
    const Vector3& position=mIRigidBody->GetPosition();
    IPlayer* player=GetOwner()->GetPlayer();
    IOnlinePlayer* online=player ? player->PcQueryInterface<IOnlinePlayer>() : 0;
    if (online) {
        OnlineRacer* racer=online->GetOnlineRacer();
        if (racer && racer->WantsDriverAI()) {
            nav->SetLaneType(WRoadNav::kLaneRacing);
            if (!nav->FindingPath()) {
                racer->ExtractExtrapolatedPosition(mLastFindPosition);
                nav->FindPath(&mLastFindPosition,0,0);
            }
            racer->ExtractExtrapolatedDirection(direction);
        }
    } else if (bIsPursuitMode) {
        nav->SetLaneType(WRoadNav::kLaneRacing);
        if (!nav->FindingPath()) {
            AITarget* target=GetAI()->GetTarget();
            ISimable* sim=target->GetSimable();
            IVehicleAI* ai=sim ? sim->PcQueryInterface<IVehicleAI>() : 0;
            Vector3 destination;
            if (bIsFleeMode) {
                IVehicle* pursuer=IVehicle::First(VEHICLE_PLAYERS);
                Vector3 source,heading;
                if (pursuer) {
                    source=pursuer->GetSimable()->GetPosition();
                    pursuer->GetSimable()->GetLinearVelocity(heading);
                    if (PcNormalizeUMathVector3InPlace(heading)<0.00001f)
                        pursuer->GetSimable()->GetRigidBody()->GetForwardVector(heading);
                } else {
                    source=target->GetPosition();
                    heading=target->GetLinearVelocity();
                    if (PcNormalizeUMathVector3InPlace(heading)<0.00001f)
                        target->GetSimable()->GetRigidBody()->GetForwardVector(heading);
                }
                const Vector3 delta=sub(source,mIRigidBody->GetPosition());
                const float distance=PcMagnitudeUMathVector3(delta);
                if (distance>50.0f) heading=scale(delta,1.0f/distance);
                destination=add(source,scale(heading,-500.0f));
                if (PcDistanceUMathVector3(mLastFindPosition,destination)<60.0f &&
                    PcDistanceUMathVector3(source,mLastFindPosition)>450.0f)
                    destination=mLastFindPosition;
            } else if (bDontSeekAhead) {
                destination=target->GetPosition();
            } else {
                destination=ai->GetSeekAheadPosition();
            }
            mLastFindPosition=destination;
            nav->FindPath(&destination,0,0);
        }
        direction=sub(mLastFindPosition,position);
    } else {
        nav->SetLaneType(drag ? WRoadNav::kLaneDrag : WRoadNav::kLaneRacing);
        if (GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing &&
            GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->HasFinishLine()) {
            AITarget* target=GetAI()->GetTarget();
            if (!target->IsValid() || GRaceStatus::Get().GetRaceRouteError()) {
                stop=true;
            } else {
                const Vector3& goal=target->GetPosition();
                WRoadNav* path=GetAI()->GetDriveToNav();
                if (path->GetNavType()!=WRoadNav::kTypePath && !path->FindingPath() &&
                        (PcDistanceSquaredUMathVector3(goal,mLastFindPosition)>=1.0f || !path->IsGoalInCookieTrail())) {
                    const Vector3 heading=target->GetDirection();
                    path->FindPath(&goal,&heading,0);
                    mLastFindPosition=goal;
                }
            }
        }
    }

    const float lookAhead=(drag ? AiDragNavLookAheadTable : AiNavLookAheadTable).GetValue(fSpeedLimit);
    UpdateNavPos(lookAhead,direction);
    GetAI()->SetAvoidableRadius(lookAhead);
    WRoadNav* road=GetAI()->GetDriveToNav();
    const Vector3& destination=road->GetOccludedPosition();
    const float curvature=road->CookieTrailCurvature(position,mIRigidBody->GetLinearVelocity());
    const float skill=GetAI()->GetSkill();
    fPotentialSpeed=GetPotentialSpeed(curvature,skill,drag);
    const float speed=GetVehicle()->GetSpeed();
    const float capacity=mIEngine->GetNOSCapacity();
    const bool usingNOS=mIInput->GetControls().fNOS && capacity>0.0f;
    const float acceleration=GetPotentialAcceleration(speed>fSpeedLimit ? speed : fSpeedLimit,skill,usingNOS,drag);
    mLastAccel=(speed-mLastSpeed)/dT;
    mLastSpeed=speed;
    if (mLastAccel<0.0f && fSpeedLimit<fPotentialSpeed && fSpeedLimit>speed) {
        const float loss=mLastAccel+acceleration;
        fSpeedLimit+=(loss<0.0f ? loss : 0.0f)*dT;
    }
    if (fSpeedLimit<fPotentialSpeed) {
        const float fraction=PcClampedRangeFraction(fSpeedLimit,0.0f,fPotentialSpeed);
        float gain=acceleration-std::pow(fraction,skill*0.5f+1.5f)*mLastAccel;
        if (gain>acceleration) gain=acceleration;
        if (gain<0.0f) gain=0.0f;
        fSpeedLimit+=gain*dT;
    }
    if (staging) {
        mUnstageTimer=2.5f;
    } else if (mUnstageTimer>0.0f && speed>24.0f) {
        mUnstageTimer-=dT;
        if (mUnstageTimer<0.0f) mUnstageTimer=0.0f;
    }
    if (fSpeedLimit>fPotentialSpeed) fSpeedLimit=fPotentialSpeed;
    if (fSpeedLimit<0.0f) fSpeedLimit=0.0f;
    Vector3 driveTarget=destination;
    if (staging) {
        fSpeedLimit=skill*0.5f*speedConversion+1.11757505f;
        driveTarget=road->GetPosition();
    }
    float driveSpeed=stop ? 0.0f : fSpeedLimit;
    mTurnAroundActive=false;
    if (mIRigidBody->GetSpeed()>11.11111164f && bIsPursuitMode) {
        const Vector3 offset=sub(driveTarget,position);
        const float along=dot(offset,mIRigidBody->GetLinearVelocity());
        const float distance=PcMagnitudeUMathVector3(offset);
        if (mIRigidBody->GetSpeed()*distance*-0.3f>along) {
            driveTarget=GetAI()->GetFutureRoad()->GetPosition();
            driveSpeed=0.0f;
            mTurnAroundActive=true;
        }
    }
    GetAI()->SetDriveTarget(driveTarget);
    GetAI()->SetDriveSpeed(driveSpeed);
    fDriveSpeed=driveSpeed;
    bool useNOS=false;
    const float duration=GetPotentialNOS(speed,usingNOS,skill);
    if (!mTurnAroundActive && !stop && !staging && duration>0.0f && !GetOwner()->IsPlayer()) {
        float weight=AiNosScaleTable.GetValue(skill);
        if (UseNOSForSpeedTrap(speed,skill,duration,usingNOS)) weight+=1.0f;
        const float speedGain=(fPotentialSpeed-speed)*weight;
        const float accelGain=(acceleration-mLastAccel)*weight;
        if (!usingNOS) {
            useNOS=-(skill*-16.0f+20.0f)>mNOSTimer && !nav->IsOccluded() &&
                speedGain>15.0f && acceleration*0.5f<accelGain;
        } else {
            useNOS=skill*2.0f+2.0f>=mNOSTimer || (speedGain>=5.0f && acceleration*0.15f<=accelGain);
        }
    }
    if (useNOS) {
        mNOSTimer+=dT;
        if (mNOSTimer<0.0f) mNOSTimer=0.0f;
    } else {
        mNOSTimer-=dT;
        if (mNOSTimer>0.0f) mNOSTimer=0.0f;
    }
    mIInput->SetControlNOS(useNOS);
    GetAI()->DoDriving(7);
}
#pragma inline_depth()

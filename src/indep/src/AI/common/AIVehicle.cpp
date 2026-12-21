#include "../../Physics/Behavior.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IAttachable.h"
#include "../AIVehicle.h"
#include "../AITarget.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../Sim/Simulation.h"
#include "../../Physics/PhysicsObject.h"
#include "../../../bware/inc/bMath.hpp"
#include "../../generated/attribsys/classes/aivehicle.h"
#include "../../generated/attribsys/classes/pursuitlevels.h"
#include "../../Generated/attribsys/classes/pursuitsupport.h"
#include "../../Generated/attribsys/classes/pursuitescalation.h"

// PC 00407DE0 | PS2 GetCaffeineLayerName__Fi
const char* GetCaffeineLayerName(int driver_class)
{
    switch(driver_class)
    {
    case DRIVER_HUMAN:return "PlayerCars";
    case DRIVER_COP:return "CopCars";
    case DRIVER_RACER:return "RacingCars";
    default:return "TrafficCars";
    }
}

// PC 00408370 | PS2 OnOwnerDetached__9AIVehicleP11IAttachable
void AIVehicle::OnOwnerDetached(IAttachable* pOther)
{
    if(UTL::COM::Comparator(mPursuit)(pOther))mPursuit=0;
    if(UTL::COM::Comparator(mRoadBlock)(pOther))mRoadBlock=0;
}


void AIVehicle::OnTaskSimulate(float dT)
{
    if (GetVehicle()->IsActive() && mDriveFlags)
        OnDriving(dT);
}


bool AIVehicle::OnClearCausality(float start_time)
{
    if (Sim::GetTime() - start_time > 2.0f) return true;
    return false;
}


void AIVehicle::OnDriving(float dT)
{
    OnReverse(dT);
    OnSteering(dT);
    OnGasBrake(dT);
}


void AIVehicle::OnCollision(const COLLISION_INFO& cinfo )
{

}


void AIVehicle::OnDebugDraw()
{

}


bool AIVehicle::CanRespawn(bool respawnAvailable)
{
    if (!respawnAvailable)
        mCanRespawn = true;
    if (mCanRespawn && mLastSpawnTime > 8.0f)
        return true;
    bool allow=false;
    if (respawnAvailable && mLastSpawnTime > 10.0f) allow=true;
    return allow;
}

#include "../../Gameplay/GRaceStatus.h"
#include "../../Misc/Table.hpp"

static const float Tweak_CatchupCheatSkill[3] = {0.5f, 0.5f, 0.5f};
Table CatchupCheatTable(Tweak_CatchupCheatSkill, 3, 0.0f, 1.0f);


float AIPerpVehicle::GetHeat() const
{
    return mHeat;
}


int AIPerpVehicle::GetCostToState() const
{
    return mCostToState;
}


void AIPerpVehicle::SetCostToState(int cts)
{
    mCostToState = cts;
}


float AIPerpVehicle::GetLastTrafficHitTime() const
{
    return LastTrafficHitTime;
}


bool AIPerpVehicle::OnClearCausality(float start_time )
{
    return false;
}


void AIPerpVehicle::OnBehaviorChange(const UCrc32& mechanic)
{
    AIVehicle::OnBehaviorChange(mechanic);
}


void AIPerpVehicle::SetRacerInfo(GRacerInfo* info)
{
    pRacerInfo = info;
    ComputeSkill();
}


void AIPerpVehicle::Set911CallTime(float time)
{
    const float previous=m911CallTimer;
    m911CallTimer = time > previous ? time : previous;
}


bool AIPerpVehicle::IsPartiallyHidden(float& HowHidden) const
{
    if (mHiddenZoneTimer > 0.07f) {
        float value = mHiddenZoneTimer / mHiddenZoneLatchTime;
        if (1.0f < value)
            value = 1.0f;
        HowHidden = value;
        return true;
    }
    HowHidden = 0.0f;
    return false;
}


float AIPerpVehicle::GetSkill() const
{
    float skill = fGlueSkill + fBaseSkill;
    return bMath::Clamp(skill,0.0f,1.0f);
}


float AIPerpVehicle::GetPercentRaceComplete() const
{
    return pRacerInfo ? pRacerInfo->GetPctRaceComplete() : 0.0f;
}


float AIPerpVehicle::GetCatchupCheat() const
{
    float value = fGlueSkill + fBaseSkill - 1.0f;
    if (!(value <= 1.0f))
        value = 1.0f;
    else if (value < 0.0f)
        value = 0.0f;
    return CatchupCheatTable.GetValue(fBaseSkill) * value;
}


bool AIPerpVehicle::IsRacing() const
{
    if (!GetRacerInfo() || !GRaceStatus::Exists() || GRaceStatus::Get().GetPlayMode() != GRaceStatus::kPlayMode_Racing)
        return false;
    AITarget* target = GetTarget();
    return target && target->IsValid();
}


bool AIPerpVehicle::IsBeingPursued() const
{
    ISimable* me = GetSimable();
    const IPursuit::List& pursuits = IPursuit::GetList();
    for (IPursuit* const* i = pursuits.begin(); i != pursuits.end(); ++i) {
        AITarget* target = (*i)->GetTarget();
        if (target && target->GetSimable() == me)
            return true;
    }
    return false;
}


void AIPerpVehicle::AddCostToState(int cost)
{
    if (GRaceStatus::Exists()) {
        IPursuit* ip = GetPursuit();
        if (ip) {
            GRaceParameters* parameters = GRaceStatus::Get().GetRaceParameters();
            bool challengeRace = false;
            if (parameters && parameters->GetRaceType() == static_cast<GRace::Type>(8))
                challengeRace = true;
            if (GRaceStatus::Get().GetRaceContext() == static_cast<GRace::Context>(2) || challengeRace) {
                mCostToState += cost;
                ip->NotifyPropertyDamaged(cost);
            }
        }
    }
}


void AIPerpVehicle::AddToPendingRepPointsNormal(int amount)
{
    if (!GRaceStatus::Exists())
        return;

    GRaceStatus& race = GRaceStatus::Get();
    if (race.GetPlayMode()==GRaceStatus::kPlayMode_Roaming || race.GetRaceType()==static_cast<GRace::Type>(8))
        mPendingRepPointsNormal += amount;
}


void AIPerpVehicle::AddToPendingRepPointsFromCopDestruction(int amount)
{
    if (!GRaceStatus::Exists())
        return;

    GRaceStatus& race = GRaceStatus::Get();
    if (race.GetPlayMode()==GRaceStatus::kPlayMode_Roaming || race.GetRaceType()==static_cast<GRace::Type>(8))
        mPendingRepPointsFromCopDestruction += amount;
}

#include "../../world/WRoadNetwork.h"
class AIVehicleHuman : public AIVehicleRacecar, public IHumanAI {
    friend struct VehicleFamilyBindings;
  public:
    AIVehicleHuman(const BehaviorParams &bp);

    static Behavior *Construct(const BehaviorParams &bp);

    
    ~AIVehicleHuman();


    
    void SetAiControl(bool ai_control);

    bool IsDragRacing();

    bool IsDragSteering();

    
    void ChangeDragLanes(bool left);

    
    void OnDebugDraw();

    
    void Update(float dT);

    
    
    bool IsPlayerSteering() ;

    
    bool GetAiControl() ;

    
    void SetWorldMoment(const UMath::Vector3 &position, float radius) ;

    
    const UMath::Vector3 &GetWorldMomentPosition() ;

    
    float GetWorldMomentRadius() ;

    
    void ClearWorldMoment() ;

    
    float GetSkill() const ;

    
    bool IsFacingWrongWay() const ;

    
    float GetCatchupCheat() const ;

  private:
    void UpdateWrongWay();
    bool bAiControl;                
    UMath::Vector3 vMomentPosition; 
    float fMomentRadius;            
    bool mWrongWay;                 
};


bool AIVehicleHuman::GetAiControl()
{
    return bAiControl;
}


void AIVehicleHuman::SetWorldMoment(const UMath::Vector3& position, float radius)
{
    vMomentPosition = position;
    fMomentRadius = radius;
}


const UMath::Vector3& AIVehicleHuman::GetWorldMomentPosition()
{
    return vMomentPosition;
}


float AIVehicleHuman::GetWorldMomentRadius()
{
    return fMomentRadius;
}


void AIVehicleHuman::ClearWorldMoment()
{
    fMomentRadius = 0.0f;
}


float AIVehicleHuman::GetSkill() const
{
    return 1.0f;
}


bool AIVehicleHuman::IsFacingWrongWay() const
{
    return mWrongWay;
}


float AIVehicleHuman::GetCatchupCheat() const
{
    return 0.0f;
}


bool AIVehicleHuman::IsPlayerSteering()
{
    return !bAiControl && !IsDragSteering();
}


void AIVehicleHuman::OnDebugDraw()
{

}


void AIVehicleHuman::ChangeDragLanes(bool left)
{
    if (!IsDragSteering())
        return;
    WRoadNav* road_nav = GetDriveToNav();
    if (road_nav)
        road_nav->ChangeDragLanes(left ? -1 : 1);
}


bool AIVehicleHuman::IsDragRacing()
{
    return GetVehicle()->GetDriverStyle() == static_cast<DriverStyle>(1);
}


bool AIVehicleHuman::IsDragSteering()
{
    if (!IsDragRacing())
        return false;
    if (GetVehicle()->GetSpeed() < 1.0f)
        return false;
    IPlayer* player = GetOwner()->GetPlayer();
    if (player && player->InGameBreaker())
        return false;
    if (mWrongWay) return false;
    return true;
}

#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../../world/WRoadNetwork.h"
#include "../../world/OnlineManager.hpp"
// Exact already-recovered original callee; declaration only.
float VU0_Atan2(float opposite,float adjacent);


float AIVehicle::GetAcceleration(float at) const
{
    if (mTopSpeed>0.0f) {
        Table table(mAccelData,10,0.0f,mTopSpeed);
        return table.GetValue(at<0.0f ? -at : at);
    }
    return 0.0f;
}


#pragma optimize("y", off)
#pragma inline_depth(0)
bool AIVehicle::OnUpdateAvoidable(UMath::Vector3& pos,float& sweep)
{
    if (mAvoidableRadius>0.0f && GetVehicle()->IsActive()) {
        IRigidBody* body=GetOwner()->GetRigidBody();
        if (body) {
            float speed=body->GetSpeed()*2.0f;
            sweep=mAvoidableRadius>speed ? mAvoidableRadius : speed;
            pos=body->GetPosition(); return true;
        }
    }
    return false;
}
#pragma inline_depth()
#pragma optimize("", on)


bool AIVehicle::OnTask(HSIMTASK hTask,float dT)
{
    if (hTask==mThinkTask) {
        if (IsPaused() || TheOnlineManager.GetState()==OLS_RACE_END) return true;
        ClearDriveFlags();
        if (GetVehicle()->IsActive()) Update(dT);
        if (GetOwner()->GetCausality()) {
            float startTime=GetOwner()->GetCausalityTime();
            if (OnClearCausality(startTime)) GetOwner()->SetCausality(0,0.0f);
        }
        return true;
    }
    return false;
}





void AIVehicle::SetReverseOverride(float time)
{
    if (mITransmission) {
        mReverseOverrideTimer=time;
        if (mITransmission->IsReversing()) mITransmission->Shift(G_FIRST);
        else mITransmission->Shift(G_REVERSE);
    }
}


void AIVehicle::UpdateReverseOverride(float dT)
{
    if (mReverseOverrideTimer>0.0f && (mReverseOverrideTimer-=dT)<=0.0f) {
        mReverseOverrideTimer=0.0f; mSteeringBehind=false;
        if (mITransmission && mITransmission->IsReversing()) mITransmission->Shift(G_FIRST);
    }
}


float AIVehicle::GetLookAhead()
{
    IRigidBody* body=GetSimable()->GetRigidBody();
    UMath::Vector3 dimension; body->GetDimension(dimension);
    float speed=body->GetSpeedXZ()*0.5f;
    float minimum=dimension.z+7.5f;
    float lookAhead=minimum>speed ? minimum : speed;
    return 15.0f<lookAhead ? 15.0f : lookAhead;
}


void AIVehicle::UpdateTargeting()
{
    if (!mTarget->IsValid()) return;
    mDrivableToTargetPos=!WorldCollision(GetPosition(),mTarget->GetPosition());
}


void AIVehicle::EnableSimplePhysics()
{
    if (IsSimplePhysicsActive()) return;
    GetVehicle()->SetPhysicsMode(static_cast<PhysicsMode>(2));
}


void AIVehicle::ResetDriveToNav(eLaneSelection lane_selection)
{
    UMath::Vector3 forward;
    GetVehicle()->ComputeHeading(&forward);
    IRigidBody* body=GetSimable()->GetRigidBody();
    WRoadNav* nav=GetDriveToNav();
    nav->InitAtPoint(body->GetPosition(),forward,lane_selection==SELECT_CENTER_LANE,1.0f);
    nav->CancelPathFinding();
    if (lane_selection==SELECT_VALID_LANE) nav->SnapToSelectableLane();
    UpdateRoadNavInfo();
}


bool AIVehicle::ResetVehicleToRoadNav(WRoadNav* other_nav)
{
    WRoadNav* nav=GetDriveToNav(); nav->InitFromOtherNav(other_nav,false);
    bool result=GetVehicle()->SetVehicleOnGround(nav->GetPosition(),nav->GetForwardVector());
    UpdateRoadNavInfo(); return result;
}


bool AIVehicle::ResetVehicleToRoadNav(short segInd,char laneInd,float timeStep)
{
    WRoadNav* nav=GetDriveToNav(); nav->InitAtSegment(segInd,laneInd,timeStep);
    bool result=GetVehicle()->SetVehicleOnGround(nav->GetPosition(),nav->GetForwardVector());
    UpdateRoadNavInfo(); return result;
}


bool AIVehicle::ResetVehicleToRoadPos(const UMath::Vector3& position,const UMath::Vector3& forwardVector)
{
    GetDriveToNav()->InitAtPoint(position,forwardVector,false,1.0f);
    bool result=GetVehicle()->SetVehicleOnGround(position,forwardVector);
    UpdateRoadNavInfo(); return result;
}


#pragma inline_depth(0)
void AIVehicle::Update(float dT)
{
    IRigidBody* body=GetOwner()->GetRigidBody();
    UMath::Vector3 forward; body->GetForwardVector(forward);
    float yaw=VU0_Atan2(forward.x,forward.z)*6.2831854820251465f;
    mDampedAngularVel.Integrate(body->GetAngularVelocity().y,dT);
    if (yaw < -1.5707963705062866f && mDampedAngle.GetPosition()>1.5707963705062866f)
        mDampedAngle.SetPosition(yaw);
    else if (yaw>1.5707963705062866f && mDampedAngle.GetPosition() < -1.5707963705062866f)
        mDampedAngle.SetPosition(yaw);
    else mDampedAngle.Integrate(yaw,dT);
    UpdateSimplePhysics(dT);
}
#pragma inline_depth()


const UMath::Vector3& AIVehicle::GetFarFuturePosition()
{
    UpdateRoads(); return mFarFuturePosition;
}


const UMath::Vector3& AIVehicle::GetFarFutureDirection()
{
    UpdateRoads(); return mFarFutureDirection;
}


WRoadNav* AIVehicle::GetCurrentRoad() { UpdateRoads(); return &mCurrentRoad; }


WRoadNav* AIVehicle::GetFutureRoad() { UpdateRoads(); return &mFutureRoad; }

// Original CPP-local declaration. The inherited aggregate ABI is still partial.
class AIVehicleEmpty : public AIVehicle {
public:
    AIVehicleEmpty(const BehaviorParams&);
    static Behavior* Construct(const BehaviorParams&);
    void Update(float) ;
    void OnDebugDraw() ;
};


void AIVehicleEmpty::Update(float dT) { AIVehicle::Update(dT); }


void AIVehicleEmpty::OnDebugDraw() {}


AIVehicleEmpty::AIVehicleEmpty(const BehaviorParams& params) : AIVehicle(params,1.0f,0.0f,Sim::TASK_FRAME_VARIABLE) {}

bool AIVehicle::IsSimplePhysicsActive()
{
    return GetVehicle()->GetPhysicsMode() == static_cast<PhysicsMode>(2);
}

// Native non-deleting bodies; original member/base cleanup is implicit C++.
AIVehicle::~AIVehicle()
{
    delete mDriveToNav;
    delete mTarget;
    delete mCollNav;
    delete mCurrentGoal;
    if(mThinkTask) RemoveTask(mThinkTask);
    delete mAttributes;
}

AIPerpVehicle::~AIPerpVehicle()
{
    delete mPursuitLevelAttrib;
    delete mPursuitSupportAttrib;
    delete mPursuitEscalationAttrib;
    delete pGlueError;
}

#pragma bss_seg(push, ".bss$W01")
float AIPerpVehicle::mStagger;
#pragma bss_seg(pop)

AIPerpVehicle::AIPerpVehicle(const BehaviorParams& bp)
    : AIVehiclePid(bp,0.5f,mStagger,Sim::TASK_FRAME_FIXED),IPerpetrator(bp.fowner),ICause(bp.fowner),ICheater(bp.fowner),
      mHeat(0.0f),mCostToState(0),mPendingRepPointsNormal(0),mPendingRepPointsFromCopDestruction(0),
      mHiddenFromCars(false),mHiddenFromHelicopters(false),mWasInRaceEventLastHeatUpdate(false),
      mHiddenZoneTimer(0.0f),mWasInZoneLastUpdate(false),mPursuitZoneCheck(0),pRacerInfo(0),
      fBaseSkill(0.5f),fGlueSkill(0.0f),fGlueOutput(0.0f),LastTrafficHitTime(-1.0f),m911CallTimer(0.0f)
{
    const float nextStagger=static_cast<float>(mStagger)+0.5f;
    mStagger=static_cast<float>(nextStagger);
    if(nextStagger>1.0f) mStagger=0.0f;
    mPursuitEscalationAttrib=new Attrib::Gen::pursuitescalation(0xEEC2271Au,0,0);
    mPursuitLevelAttrib=0;
    mPursuitSupportAttrib=0;
    SetHeat(1.0f);
    GetOwner()->SetCausality(ICause::GetInstanceHandle(),0.0f);
    mHiddenZoneLatchTime=0.05f;
    pGlueError=new PidError(10,5,1.0f);
    fGlueTimer=bRandom(1.0f);
}

AIVehicleHuman::AIVehicleHuman(const BehaviorParams& bp)
    : AIVehicleRacecar(bp),IHumanAI(bp.fowner),bAiControl(false),fMomentRadius(0.0f),mWrongWay(false)
{}

// PC00408420..00408429: exact constant return, thiscall pops one float.
// Temporary method placement; no original GetOverSteerCorrection association claimed.
float AIVehicle::PcGetOverSteerCorrection(float steer )
{
    return 0.0f;
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../AIGoal.h"
void AIVehicle::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_ENGINE.GetHash32())
    {
        GetOwner()->PcQueryInterface(&mIEngine);
        GetOwner()->PcQueryInterface(&mITransmission);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
    {
        GetOwner()->PcQueryInterface(&mISuspension);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface(&mIInput);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface(&mCollisionBody);
    }
    AIGoal* const& goal=mCurrentGoal;
    if(mCurrentGoal) goal->OnBehaviorChange(mechanic);
}

#include "../../world/WCollisionMgr.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/Itransmission.h"

bool AIVehicle::WorldCollision(const UMath::Vector3& pos,const UMath::Vector3& dest)
{
    const float dx=static_cast<float>(pos.x)-dest.x;
    const float dy=static_cast<float>(pos.y)-dest.y;
    const float dz=static_cast<float>(pos.z)-dest.z;
    if((dx*dx+dy*dy)+dz*dz>40000.0f) return true;
    UMath::Vector4 line[2];
    line[0].x=pos.x;line[0].y=pos.y+0.5f;line[0].z=pos.z;line[0].w=1.0f;
    line[1].x=dest.x;line[1].y=dest.y+0.5f;line[1].z=dest.z;line[1].w=1.0f;
    WCollisionMgr::WorldCollisionInfo collision;
    WCollisionMgr manager(0,3);
    if(!manager.CheckHitWorld(line,collision,2)) return false;
    const float cx=static_cast<float>(line[1].x)-collision.fCollidePt.x;
    const float cy=static_cast<float>(line[1].y)-collision.fCollidePt.y;
    const float cz=static_cast<float>(line[1].z)-collision.fCollidePt.z;
    return (cx*cx+cy*cy)+cz*cz>0.5f;
}

void AIVehicle::UpdateRoadNavInfo()
{
    WRoadNav* roadNav=GetDriveToNav();
    if(!roadNav->IsValid()) return;
    const UMath::Vector3& velocity=mCollisionBody->GetLinearVelocity();
    const UMath::Vector3& position=mCollisionBody->GetPosition();
    UMath::Vector3 predicted;
    predicted.x=static_cast<float>(static_cast<float>(velocity.x)*0.6499999761581421f+position.x);
    predicted.y=static_cast<float>(static_cast<float>(velocity.y)*0.6499999761581421f+position.y);
    predicted.z=static_cast<float>(static_cast<float>(velocity.z)*0.6499999761581421f+position.z);
    const UMath::Vector3& destination=roadNav->GetPosition();
    mDrivableToNav=!WorldCollision(predicted,destination);
    const UMath::Vector3& current=mCollisionBody->GetPosition();
    mDirToNav.x=destination.x-current.x;
    mDirToNav.y=destination.y-current.y;
    mDirToNav.z=destination.z-current.z;
    PcNormalizeUMathVector3Threshold(mDirToNav,mDirToNav);
}

void AIVehicle::OnReverse(float dT )
{
    if(!(mDriveFlags&4u)||GetReverseOverride()||!mITransmission) return;
    if(!mITransmission->IsReversing()&&GetVehicle()->GetSpeed()>=15.0f)
    {
        mReversingSpeed=false;
        return;
    }
    mReversingSpeed=true;
    const UMath::Vector3& position=mCollisionBody->GetPosition();
    UMath::Vector3 direction;
    direction.x=mDest.x-position.x;
    direction.y=mDest.y-position.y;
    direction.z=mDest.z-position.z;
    PcNormalizeUMathVector3Threshold(direction,direction);
    const UMath::Matrix4& matrix=mCollisionBody->GetMatrix4();
    const float dot=static_cast<float>((static_cast<float>(direction.y)*matrix.v2.y+
        static_cast<float>(direction.z)*matrix.v2.z)+static_cast<float>(direction.x)*matrix.v2.x);
    if(mITransmission->IsReversing()&&dot>0.0f)
    {
        mITransmission->Shift(G_FIRST);
        return;
    }
    if(!mITransmission->IsReversing()&&dot<-0.7070000171661377f)
        mITransmission->Shift(G_REVERSE);
}

#include "../../interfaces/simables/IDamageable.h"
#include "../../interfaces/simables/IRBVehicle.h"
#include "../../interfaces/simables/IArticulatedVehicle.h"
#include "../../interfaces/simables/IHelicopter.h"
#include "../../Main/EventSequencer.h"
class AIVehicleHelicopter;
extern AIVehicleHelicopter* gHeliVehicle;

void AIVehicle::OnOwnerAttached(IAttachable* other)
{
    if(!mPursuit)
    {
        IPursuit* pursuit=other->PcQueryInterface<IPursuit>();
        if(pursuit) mPursuit=pursuit;
    }
    if(!mRoadBlock)
    {
        IRoadBlock* roadblock=other->PcQueryInterface<IRoadBlock>();
        if(roadblock) mRoadBlock=roadblock;
    }
}

void AIVehicle::ResetInternals()
{
    GetOwner()->PcQueryInterface(&mITransmission);
    GetOwner()->PcQueryInterface(&mISuspension);
    GetOwner()->PcQueryInterface(&mIEngine);
    IInput* input;
    GetOwner()->PcQueryInterface(&input);
    static_cast<IInput* volatile&>(mIInput)=input;
    AIGoal* goal=static_cast<AIGoal* const volatile&>(mCurrentGoal);
    if(goal) { delete goal; mCurrentGoal=0; }
    mGoalName=UCrc32::kNull;
    mLastSpawnTime=0.0f;
    mCanRespawn=false;
    mDrivableToNav=false;
    mReverseOverrideTimer=0.0f;
    mReverseOverrideSteer=0.0f;
    mReverseOverrideDirection=false;
    mDrivableToTargetPos=false;
    mReversingSpeed=false;
    mSteeringBehind=false;
    mDestSegment=-1;
}

void AIVehicle::SetSpawned()
{
    ResetInternals();
    IDamageable* damage;
    GetSimable()->PcQueryInterface<IDamageable>(&damage);
    if(damage) damage->ResetDamage();
    EventSequencer::IEngine* sequencer=GetOwner()->GetEventSequencer();
    if(sequencer) sequencer->Reset(Sim::GetTime());
    IArticulatedVehicle* articulated;
    GetOwner()->PcQueryInterface<IArticulatedVehicle>(&articulated);
    if(articulated)
    {
        IVehicle* trailer=articulated->GetTrailer();
        if(trailer)
        {
            IVehicleAI* ai;
            trailer->PcQueryInterface<IVehicleAI>(&ai);
            if(ai) ai->SetSpawned();
        }
    }
    IAIHelicopter* helicopter;
    GetOwner()->PcQueryInterface<IAIHelicopter>(&helicopter);
    if(helicopter) helicopter->SetFuelFull();
    mCanRespawn=false;
}

void AIVehicle::UnSpawn()
{
    IAIHelicopter* heli;
    if(GetOwner()->PcQueryInterface(&heli)) gHeliVehicle=0;
    AIVehicle* controller=this;
    if(static_cast<int>(controller->GetVehicle()->GetPhysicsMode())==2) DisableSimplePhysics();
    ClearGoal();
    GetVehicle()->Deactivate();
    IPursuitAI* pursuit;
    GetOwner()->PcQueryInterface(&pursuit);
    if(pursuit) pursuit->SetSupportGoal(UCrc32(static_cast<const char*>(0)));
}

void AIVehicle::DisableSimplePhysics()
{
    AIVehicle* controller=this;
    if(static_cast<int>(controller->GetVehicle()->GetPhysicsMode())!=2) return;
    IVehicle* vehicle=GetVehicle();
    if(static_cast<int>(vehicle->GetPhysicsMode())==2)
        vehicle->SetPhysicsMode(static_cast<PhysicsMode>(1));
    IRigidBody* body=GetSimable()->GetRigidBody();
    UMath::Vector3 angular_velocity=body->GetAngularVelocity();
    UMath::Vector3 forward;
    body->GetForwardVector(forward);
    const float speed=body->GetSpeed();
    vehicle->SetVehicleOnGround(body->GetPosition(),forward);
    body->SetAngularVelocity(angular_velocity);
    vehicle->SetSpeed(speed);
    IRBVehicle* rb;
    GetOwner()->PcQueryInterface(&rb);
    if(rb) rb->SetInvulnerability(INVULNERABLE_FROM_PHYSICS_SWITCH,1.0f);
}

#include "../../interfaces/simables/ICollisionBody.h"
#include "../AIMath.h"

#pragma inline_depth(0)
WRoadNav* AIVehicle::GetCollNav(const UMath::Vector3& forwardVector,float predictTime)
{
    mCollNav->SetNavType(WRoadNav::kTypeDirection);
    if(predictTime>0.0f) {
        const UMath::Matrix4 matrix=mCollisionBody->GetMatrix4();
        const UMath::Vector3& velocity=mCollisionBody->GetLinearVelocity();
        const UMath::Vector3& position=mCollisionBody->GetPosition();
        const UMath::Vector3& angularVelocity=mCollisionBody->GetAngularVelocity();
        UMath::Vector3 predicted;
        AI::Math::PredictPosition(predictTime,position,matrix,velocity,angularVelocity,predicted);
        mCollNav->InitAtPoint(predicted,forwardVector,false,0);
    } else {
        mCollNav->InitAtPoint(mCollisionBody->GetPosition(),forwardVector,false,0);
    }
    return mCollNav;
}
#pragma inline_depth()

// Original CPP-local path_spot declaration: FDR0 0x0077858C.
// Native sixteen-byte data record; implicit alignment after segmentindex.
struct path_spot {
    short segmentindex;
    int nodeind;
    float param;
    float laneoffset;
    void init_nav(WRoadNav& nav) const;
    void init_nav(WRoadNav& nav,const UMath::Vector3& position) const;
};

void path_spot::init_nav(WRoadNav& nav) const
{
    const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(segmentindex);
    float time=param;
    UMath::Vector3 forward;
    WRoadNetwork::Get().GetSegmentForwardVector(*segment,forward);
    if(nodeind==0) {
        time=1.0f-time;
        forward.x=-forward.x;
        forward.y=-forward.y;
        forward.z=-forward.z;
    }
    UMath::Vector3 position;
    segment->GetStartControl(position);
    nav.SetPathType(WRoadNav::kPathCop);
    nav.SetLaneType(WRoadNav::kLaneCop);
    nav.SetNavType(WRoadNav::kTypeDirection);
    nav.InitAtSegment(segmentindex,time,position,forward,true);
    nav.ChangeLanes(laneoffset,0.0f);
}

void path_spot::init_nav(WRoadNav& nav,const UMath::Vector3& position) const
{
    const WRoadSegment* segment=WRoadNetwork::Get().GetSegment(segmentindex);
    float time=param;
    UMath::Vector3 forward;
    WRoadNetwork::Get().GetSegmentForwardVector(*segment,forward);
    if(nodeind==0) {
        time=1.0f-time;
        forward.x=-forward.x;
        forward.y=-forward.y;
        forward.z=-forward.z;
    }
    nav.SetPathType(WRoadNav::kPathCop);
    nav.SetLaneType(WRoadNav::kLaneCop);
    nav.SetNavType(WRoadNav::kTypeDirection);
    nav.InitAtSegment(segmentindex,time,position,forward,false);
    const float lane=nav.SnapToSelectableLane(nav.GetLaneOffset());
    nav.ChangeLanes(lane,0.0f);
}

#include "../../Generated/Events/EEnableAIPhysics.h"
#include <new>

void AIVehicleHuman::SetAiControl(bool ai_control)
{
    if(ai_control==bAiControl) return;
    ClearGoal();
    SetGoal(UCrc32("AIGoalRacer"));
    bAiControl=ai_control;
    void* memory=Event::operator new(sizeof(EEnableAIPhysics));
    if(memory) {
        try {
            IVehicle* vehicle=GetVehicle();
            const HSIMABLE handle=GetOwner()->GetInstanceHandle();
            const int enabled=ai_control?1:0;
            const float speed=vehicle->GetSpeed();
            ::new(memory) EEnableAIPhysics(handle,speed,enabled);
        } catch(...) {
            Event::operator delete(memory,sizeof(EEnableAIPhysics));
            throw;
        }
    }
}


class PlayerRaceProgressAverage
{
public:
    PlayerRaceProgressAverage() : progressTotal(0.0f),playerCount(0.0f) {}
    void IncludeVehicle(IVehicle* vehicle)
    {
        IPerpetrator* perpetrator=vehicle->PcQueryInterface<IPerpetrator>();
        if (!perpetrator) return;
        GRacerInfo* racer=perpetrator->GetRacerInfo();
        if (!racer) return;
        progressTotal+=racer->GetPctRaceComplete();
        playerCount+=1.0f;
    }
    float GetRatio() const;
private:
    float progressTotal,playerCount;
};

float PlayerRaceProgressAverage::GetRatio() const
{
    return playerCount>0.0f?static_cast<float>(static_cast<long double>(progressTotal)/playerCount):0.0f;
}

// Complete driving, pursuit and steering chain; all external operands own relocatable symbols.

#include "../../world/WRoadNetwork.h"
#include "../../world/WCollisionMgr.h"
#include "../../world/WWorldMath.h"
#include "../../interfaces/IBody.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../Generated/attribsys/classes/pursuitlevels.h"
#include "../AIAction.h"
#include "../../Main/Event.h"
#include <new>
#include "../../interfaces/simentities/IPlayer.h"
#include "../AIAvoidable.h"
#include "../../Misc/Table.hpp"
#include "../../../bware/inc/bMath.hpp"
extern "C" float rsqrt(float);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3&,UMath::Vector3&);
float PcNormalizeUMathVector3InPlace(UMath::Vector3&);
float PcDistanceUMathVector3(const UMath::Vector3&,const UMath::Vector3&);
float PcMagnitudeUMathVector3(const UMath::Vector3&);
unsigned int stringhash32(const char*);
UMath::Matrix4 Util_GenerateMatrix(const UMath::Vector3&,const UMath::Vector3*);
namespace AISteer {
void Seperation(UMath::Vector3&,IBody*,IBody*,float,float);
void VehicleSeperation(UMath::Vector3&,IVehicle*,const AIAvoidable::Neighbors&,float,float);
void Ram(UMath::Vector3&,const UMath::Vector3&,float,const UMath::Vector3&,const UMath::Vector3&);
void Separation(UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&,float,const UMath::Vector3&,const UMath::Vector3&,float);
void SetupCapsule(const IBody*,UMath::Vector3&,UMath::Vector3&,float&);
}
#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GRaceDatabase.h"
#include "../../Generated/attribsys/classes/gameplay.h"
static const float Tweak_AdaptiveSkillUp[3]={0.5f,0.75f,1.0f};
#if defined(_MSC_VER) && defined(_M_IX86)
struct PerpSkillBindings {
    static_assert(offsetof(AIPerpVehicle,pRacerInfo)==0x7A4,"Native racer info field");
    static_assert(offsetof(AIPerpVehicle,fBaseSkill)==0x7A8,"Native base skill field");
};
static_assert(sizeof(Table)==20,"Native lookup table extent");
#endif
static const float Tweak_AdaptiveSkillDown[3]={0.5f,0.375f,0.25f};
Table AdaptiveSkillUpTable(Tweak_AdaptiveSkillUp,3,0.0f,1.0f);
Table AdaptiveSkillDownTable(Tweak_AdaptiveSkillDown,3,0.0f,1.0f);

namespace VehicleClass { extern const UCrc32 CHOPPER; }
#include "../../Physics/PhysicsInfo.hpp"
#include "../../Generated/AttribSys/classes/pvehicle.h"

// Whole native0043A9A0..0043AD84. Unwritten scalar members remain untouched
// until ResetInternals, as in the original construction sequence.
AIVehicle::AIVehicle(const BehaviorParams& bp,float update_rate,float stagger,Sim::TaskMode taskmode)
    : VehicleBehavior(bp,0),IVehicleAI(bp.fowner),AIAvoidable(GetOwner()),
      mDriveSpeed(0.0f),mThinkTask(0),mCurrentGoal(0),mPursuit(0),
      mRoadBlock(0),mGoalName(UCrc32::kNull),mAvoidableRadius(20.0f),mDriveFlags(0),
      mDampedAngularVel(5.6f,3.0f),mDampedAngle(5.6f,3.0f),
      mRoadUpdateTimer(Sim::GetTime()-100.0f),mRoadIncrementTimer(Sim::GetTime()-100.0f),
      mSeekAheadTimer(Sim::GetTime()-100.0f),mSeekAheadPosition(UMath::Vector3::kZero),
      mLastFutureSegment(-1),mTopSpeed(0.0f)
{
    static_assert(sizeof(WRoadNav)==744,"Native vehicle navigation allocation");
    static_assert(sizeof(Attrib::Gen::aivehicle)==20,"Native AI attribute allocation");
    static_assert(sizeof(AITarget)==64,"Native target allocation");
    mProfile=0;
    GetOwner()->PcQueryInterface(&mCollisionBody);
    const Attrib::Gen::pvehicle& attributes=GetVehicle()->GetVehicleAttributes();
    memset(mAccelData,0,sizeof(mAccelData));
    Physics::Info::ComputeAccelerationTable(attributes,mTopSpeed,mAccelData,10);
#pragma inline_depth(1)
    mAttributes=new Attrib::Gen::aivehicle(attributes.aivehicle(),0,0);
#pragma inline_depth()
    mDriveToNav=new WRoadNav;
    mDrivableToNav=false;
    mDest=GetOwner()->GetRigidBody()->GetPosition();

    WRoadNav::EPathType pathType=WRoadNav::kPathNone;
    bool cookieTrail=false;
    bool decisionFilter=false;
    if (GetVehicle()->GetVehicleClass()==VehicleClass::CHOPPER) {
        pathType=WRoadNav::kPathChopper;
    } else {
        switch (GetVehicle()->GetDriverClass()) {
        case DRIVER_HUMAN:
        case DRIVER_REMOTE:
            pathType=WRoadNav::kPathPlayer;
            decisionFilter=true;
            cookieTrail=true;
            break;
        case DRIVER_TRAFFIC:
            cookieTrail=true;
            break;
        case DRIVER_COP:
            pathType=WRoadNav::kPathCop;
            cookieTrail=true;
            break;
        case DRIVER_RACER:
            pathType=WRoadNav::kPathRacer;
            decisionFilter=true;
            cookieTrail=true;
            break;
        default:
            break;
        }
    }
    mDriveToNav->SetVehicle(this);
    mDriveToNav->SetPathType(pathType);
    mDriveToNav->SetCookieTrail(cookieTrail);
    mDriveToNav->SetDecisionFilter(decisionFilter);
    mTarget=new AITarget(GetOwner());
    mCollNav=new WRoadNav;
    ResetInternals();
    mThinkTask=AddTask(UCrc32("AIVehicle"),update_rate,stagger,taskmode);
    Sim::ProfileTask(mThinkTask,"AI Think");
    (void)GetVehicle()->GetDriverClass();
}



// Whole control kernels, with the original complete-object or IVehicleAI
// receiver ABI retained at each entry. All callees and data are current owners.
#include "../../World/WCollisionMgr.h"
#include <new>
float PcScalarAbsoluteOrdered(float);
void PcCrossUMathVector3(const UMath::Vector3&,const UMath::Vector3&,UMath::Vector3&);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3&,UMath::Vector3&);
float PcMagnitudeUMathVector3(const UMath::Vector3&);

struct VehicleDrivingBindings
{
    static_assert(sizeof(AIVehicle)==0x73C,"Vehicle class extent");
    static_assert(offsetof(AIVehicle,mDriveFlags)==0xCC,"Vehicle drive flags");
    static_assert(offsetof(AIVehicle,mCollisionBody)==0xD0,"Vehicle collision interface");
    static_assert(offsetof(AIVehicle,mIInput)==0xE0,"Vehicle input interface");
    static_assert(offsetof(AIVehicle,mCurrentRoad)==0x140,"Vehicle current road");
    static_assert(offsetof(AIVehicle,mFutureRoad)==0x428,"Vehicle future road");
    static_assert(offsetof(AIVehicle,mSeekAheadPosition)==0x118,"Vehicle cached steering position");
};







#include "../AIVehicle.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../World/common/WGrid.h"
#include "../../../libs/support/utility/UTLFastVector.h"
#include "../../Sim/Simulation.h"
#include <new>
#include <algorithm>
#include <functional>
extern "C" float rsqrt(float);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3&,UMath::Vector3&);
float PcDistanceUMathVector3(const UMath::Vector3&,const UMath::Vector3&);
float PcMagnitudeUMathVector3(const UMath::Vector3&);
float PcNormalizeUMathVector3InPlace(UMath::Vector3&);
const WRoadSegment* GetAttachedDirectionalSegment(const WRoadNode*,short);

#include <cfloat>
#include <cmath>
#include "../../../bware/inc/bware.hpp"

struct _type_set;
static float roadTraversalTime;

class road_walker
{
    struct start_record
    {
        float score;
        path_spot spot;
        UMath::Vector3 point;
        start_record(float value, WRoadNav& nav)
            : score(value)
        {
            spot.segmentindex=nav.GetSegmentInd();
            spot.nodeind=nav.GetNodeInd();
            spot.param=nav.GetSegmentTime();
            spot.laneoffset=nav.GetLaneOffset();
            point=nav.GetPosition();
        }
        bool operator<(const start_record& other) const { return score < other.score; }
    };
    static_assert(sizeof(start_record)==32,"Road start record");
    bool raceroutes;
    float bestscore;
    path_spot beststartspot, bestfuturespot, besttargetspot;
    UMath::Vector3 direction, futurepoint, targetpoint;
    short previousfutures[2];
    float futurescale;
    path_spot futurespot, startspot;
    UMath::Vector3 startpoint;
    float startscore;
    int numwalkallpaths, numEvaluatedEnds;
public:
    void set_race_routes(bool on) { raceroutes = on; }
    path_spot& get_best_start_spot() { return beststartspot; }
    path_spot& get_best_future_spot() { return bestfuturespot; }
    path_spot& get_best_target_spot() { return besttargetspot; }
    bool walk_road(const UMath::Vector3&,const UMath::Vector3&,float,float,short,int);
private:
    void walk_all_paths(const path_spot&,float,float,bool);
    void evaluate_end(const path_spot&,bool);
};

static_assert(sizeof(road_walker)==156,"Road search state");

#pragma inline_depth(0)
void road_walker::evaluate_end(const path_spot& targetspot,bool coppenalty)
{
    ++numEvaluatedEnds;
    float score = startscore + (coppenalty ? 5.0f : 0.0f);
    if (score >= bestscore) return;

    WRoadNav targetnav;
    targetspot.init_nav(targetnav,targetpoint);
    const UMath::Vector3& end = targetnav.GetPosition();
    UMath::Vector3 deltarget = {end.x-startpoint.x,0.0f,end.z-startpoint.z};
    PcNormalizeUMathVector3InPlace(deltarget);
    score += 16.0f*(1.0f - (deltarget.z*direction.z + deltarget.y*direction.y + deltarget.x*direction.x));
    if (score >= bestscore) return;

    UMath::Vector3 localfuture = {
        startpoint.x + (end.x-startpoint.x)*futurescale,
        startpoint.y + (end.y-startpoint.y)*futurescale,
        startpoint.z + (end.z-startpoint.z)*futurescale
    };
    localfuture.x = futurepoint.x + (localfuture.x-futurepoint.x)*futurescale;
    localfuture.y = futurepoint.y + (localfuture.y-futurepoint.y)*futurescale;
    localfuture.z = futurepoint.z + (localfuture.z-futurepoint.z)*futurescale;
    WRoadNav futurenav;
    futurespot.init_nav(futurenav,localfuture);
    const UMath::Vector3& next = futurenav.GetPosition();
    UMath::Vector3 delfuture = {next.x-startpoint.x,0.0f,next.z-startpoint.z};
    PcNormalizeUMathVector3InPlace(delfuture);
    const float score1 = 24.0f*(1.0f - (delfuture.z*direction.z + delfuture.y*direction.y + delfuture.x*direction.x));
    UMath::Vector3 targetdir = targetnav.GetForwardVector();
    targetdir.y = 0.0f;
    PcNormalizeUMathVector3InPlace(targetdir);
    const float score2 = 2.0f*(1.0f - (targetdir.z*direction.z + targetdir.y*direction.y + targetdir.x*direction.x));
    score = (score + score1) + score2;
    if (futurenav.GetSegmentInd() != previousfutures[0] && futurenav.GetSegmentInd() != previousfutures[1])
        score += 2.0f;
    if (score < bestscore)
    {
        bestscore = score;
        beststartspot = startspot;
        { const path_spot value = {futurenav.GetSegmentInd(),futurenav.GetNodeInd(),futurenav.GetSegmentTime(),futurenav.GetLaneOffset()}; bestfuturespot = value; }
        { const path_spot value = {targetnav.GetSegmentInd(),targetnav.GetNodeInd(),targetnav.GetSegmentTime(),targetnav.GetLaneOffset()}; besttargetspot = value; }
    }
}
#pragma inline_depth()

void road_walker::walk_all_paths(const path_spot& start,float futuredist,float targetdist,bool coppenalty)
{
    ++numwalkallpaths;
    WRoadNetwork& roads = WRoadNetwork::Get();
    short segmentindex = start.segmentindex;
    int nodeind = start.nodeind;
    float param = start.param;
    const WRoadSegment* segment = roads.GetSegment(segmentindex);
    const WRoadNode* node;
    for (;;)
    {
        if (segment->IsOneWay() && !nodeind) return;
        const float segmentlength = segment->GetLength();
        coppenalty = coppenalty || !segment->ShouldCopsConsider();
        if (futuredist > 0.0f)
        {
            const float futurefraction = param + futuredist / segmentlength;
            if (futurefraction <= 1.0f) { const path_spot value = {segmentindex,nodeind,futurefraction,0.0f}; futurespot = value; }
        }
        const float targetfraction = targetdist / segmentlength;
        if (param + targetfraction <= 1.0f)
        {
            const path_spot endspot = {segmentindex,nodeind,param+targetfraction,0.0f};
            evaluate_end(endspot,coppenalty);
            return;
        }
        const float remaining = (1.0f-param)*segmentlength;
        futuredist -= remaining;
        targetdist -= remaining;
        node = roads.GetNode(segment->fNodeIndex[nodeind]);
        segment = GetAttachedDirectionalSegment(node,segmentindex);
        if (!segment) break;
        segmentindex = segment->fIndex;
        nodeind = roads.GetNode(segment->fNodeIndex[0]) == node ? 1 : 0;
        param = 0.0f;
    }
    for (int s=0; s<node->fNumSegments && numEvaluatedEnds<10 && numwalkallpaths<32; ++s)
    {
        const short newsegmentindex = static_cast<short>(node->fSegmentIndex[s]);
        if (newsegmentindex == segmentindex) continue;
        const WRoadSegment* newsegment = roads.GetSegment(node->fSegmentIndex[s]);
        if (newsegment->CrossesBarrier(true) || (raceroutes && !newsegment->IsInRace())) continue;
        const path_spot newspot = {newsegmentindex,roads.GetNode(newsegment->fNodeIndex[0])==node ? 1 : 0,0.0f,0.0f};
        walk_all_paths(newspot,futuredist,targetdist,coppenalty);
    }
}

bool road_walker::walk_road(const UMath::Vector3& start,const UMath::Vector3& dir,
    float futuredist,float targetdist,short prevfuture,int prevnodeind)
{
    const unsigned int ticks = bGetTicker();
    WGrid& grid = WGrid::Get();
    WRoadNetwork& roads = WRoadNetwork::Get();
    direction = dir;
    previousfutures[0] = prevfuture;
    previousfutures[1] = -1;
    futurescale = futuredist / targetdist;
    if (prevfuture >= 0)
    {
        const WRoadNode* node = roads.GetNode(roads.GetSegment(prevfuture)->fNodeIndex[prevnodeind]);
        const WRoadSegment* checksegment = GetAttachedDirectionalSegment(node,prevfuture);
        if (checksegment) previousfutures[1] = checksegment->fIndex;
    }
    PcNormalizeUMathVector3InPlace(direction);
    { const UMath::Vector3 value = {start.x+futuredist*direction.x,start.y+futuredist*direction.y,start.z+futuredist*direction.z}; futurepoint = value; }
    { const UMath::Vector3 value = {start.x+targetdist*direction.x,start.y+targetdist*direction.y,start.z+targetdist*direction.z}; targetpoint = value; }
    UTL::Std::set<short,_type_set> segments;
    UTL::FastVector<unsigned int,16> nodes;
    nodes.reserve(64);
    grid.FindNodes(start,25.0f,nodes);
    for (const unsigned int* it=nodes.begin(); it!=nodes.end(); ++it)
    {
        WGridNode* grid_node = grid.GetNode(*it);
        if (!grid_node) continue;
        const unsigned int numSegments = grid_node->GetElemTypeCount(WGrid_kRoadSegment);
        for (unsigned int i=0; i<numSegments; ++i)
        {
            const short index = static_cast<short>(grid_node->GetElemType(i,WGrid_kRoadSegment));
            if (!raceroutes || roads.GetSegment(index)->IsInRace()) segments.insert(index);
        }
    }

    WRoadNav startnav;
    startnav.SetPathType(WRoadNav::kPathCop);
    startnav.SetLaneType(WRoadNav::kLaneCop);
    startnav.SetNavType(WRoadNav::kTypeDirection);
    UTL::Std::vector<start_record,_type_vector> sortedstarts;
    sortedstarts.reserve(segments.size() > 33 ? segments.size() : 33);
    for (UTL::Std::set<short,_type_set>::iterator i=segments.begin(); i!=segments.end(); ++i)
    {
        if (static_cast<int>(*i) >= static_cast<int>(roads.GetNumSegments())) continue;
        startnav.InitAtSegment(*i,start,direction,false);
        if (startnav.GetSegment()->IsOneWay() && !startnav.GetNodeInd()) startnav.Reverse();
        const float lane = startnav.SnapToSelectableLane(startnav.GetLaneOffset());
        if (lane != startnav.GetLaneOffset()) startnav.ChangeLanes(lane,0.0f);
        const UMath::Vector3& point = startnav.GetPosition();
        const float x = start.x-point.x, z = start.z-point.z;
        const float horizontal = std::sqrt(x*x+z*z)-2.0f;
        const float vertical = std::fabs(start.y-point.y)-2.0f;
        const float distance = (horizontal<0.0f ? 0.0f : horizontal) + 3.0f*(vertical<0.0f ? 0.0f : vertical);
        UMath::Vector3 startdir = startnav.GetForwardVector();
        startdir.y = 0.0f;
        PcNormalizeUMathVector3InPlace(startdir);
        const float alignment = startdir.z*direction.z + startdir.y*direction.y + startdir.x*direction.x;
        sortedstarts.push_back(start_record(distance + 2.0f*(1.0f-alignment),startnav));
    }
    if (sortedstarts.empty()) return false;
    UTL::Std::NativeSort(sortedstarts.begin(),sortedstarts.end(),
        std::less<start_record>());
    numwalkallpaths = 0;
    numEvaluatedEnds = 0;
    bestscore = FLT_MAX;
    for (UTL::Std::vector<start_record,_type_vector>::iterator i=sortedstarts.begin(); i!=sortedstarts.end() && numwalkallpaths<32 && numEvaluatedEnds<10; ++i)
    {
        startscore = i->score;
        if (!(startscore < bestscore)) break;
        startspot = i->spot;
        startpoint = i->point;
        walk_all_paths(startspot,futuredist,targetdist,false);
    }
    roadTraversalTime += bGetTickerDifference(ticks);
    return bestscore < FLT_MAX;
}

// Exact inline PC witnesses4158C0..CB and4151F0..415201; original own
// AIVehicle.h procedures8279E4/827978. These are references, not copies.
const UMath::Vector3& AIVehicle::GetPosition()const { return mCollisionBody->GetPosition(); }
const UMath::Matrix4& AIVehicle::GetOrientation()const { return mCollisionBody->GetMatrix4(); }


bool bToggleAiControl=false;
static const float CatchupGlueData[3]={0.330000013f,0.660000026f,1.0f};
Table CatchupGlueTable(CatchupGlueData,3,0.0f,1.0f);
static const float SlowDownGlueData[3]={1.0f,1.0f,0.660000026f};
Table SlowDownGlueTable(SlowDownGlueData,3,0.0f,1.0f);
static const float HumanDrivingLookAheadData[2]={50.0f,60.0f};
Table HumanDrivingLookAheadTable(HumanDrivingLookAheadData,2,0.0f,100.0f);
static const float HumanDragLookAheadData[2]={8.0f,40.0f};
Table HumanDragLookAheadTable(HumanDragLookAheadData,2,0.0f,100.0f);


// Complete native vehicle behavior chain; current typed code/data owners only.

#include "../VehicleBehaviorBindings.hpp"


// Whole observed allocation extents; no partial public type is used by new/delete.
static_assert(sizeof(AIVehicle)==0x73C,"Native base vehicle allocation");
static_assert(sizeof(AIVehiclePid)==0x758,"Native PID prefix before secondary interfaces");
static_assert(sizeof(AIPerpVehicle)==0x7C4,"Native perpetrator extent before racer interface");
static_assert(sizeof(AIVehicleRacecar)==0x7CC,"Native racer allocation extent");
static_assert(sizeof(AIVehicleHuman)==0x7EC,"Native human allocation extent");
static_assert(sizeof(AIVehiclePursuit)==0x7A4,"Native pursuit prefix before helicopter interface");
static_assert(sizeof(AIVehicleCopCar)==0x7AC,"Native police allocation extent");
static_assert(sizeof(AIVehicleHelicopter)==0x8C0,"Native helicopter allocation extent");
static_assert(sizeof(WRoadNavWithCookies)==0xAF8,"Native Human update automatic cookie navigation");
static_assert(sizeof(IPlayer::List)==48,"Native player list bucket stride");
static_assert(sizeof(IRoadBlock::List)==48,"Native roadblock list extent");
static_assert(sizeof(eView)==112 && offsetof(eView,pCamera)==0x40,"Native shared view and camera cells");

Behavior* AIVehicleEmpty::Construct(const BehaviorParams& bp) { return new AIVehicleEmpty(bp); }
Behavior::Prototype __AIVehicleEmpty(UCrc32("AIVehicleEmpty"),&AIVehicleEmpty::Construct);

Behavior* AIVehicleHuman::Construct(const BehaviorParams& bp) { return new AIVehicleHuman(bp); }
Behavior::Prototype __AIVehicleHuman(UCrc32("AIVehicleHuman"),&AIVehicleHuman::Construct);

Behavior* AIVehicle::Construct(const BehaviorParams& bp) { return new AIVehicle(bp,1.0f,0.0f,Sim::TASK_FRAME_VARIABLE); }
Behavior::Prototype __AIVehicle(UCrc32("AIVehicle"),&AIVehicle::Construct);

#include "../../Interfaces/simables/IInput.h"
#include "../../Interfaces/simables/ITransmission.h"
#include "../../Interfaces/simables/ISuspension.h"
#include "../../Interfaces/simables/IRigidBody.h"
#include "../../Sim/SimTypes.h"
#include <cmath>

#pragma inline_depth(0)
void AIVehicle::OnSteering(float dT )
{
    if (!(mDriveFlags&1u) || !mIInput) return;
    mIInput->SetControlSteering(0.0f);
    mIInput->SetControlSteeringVertical(0.0f);
    const float currentSpeed=GetSimable()->GetRigidBody()->GetSpeedXZ();
    if (mDriveSpeed==0.0f && currentSpeed<1.0f) return;
    if (GetVehicle()->GetDriverClass()==DRIVER_TRAFFIC)
    {
        WRoadNav* road_nav=GetDriveToNav();
        road_nav->UpdateOccludedPosition(true);
        SetDriveTarget(road_nav->GetOccludedPosition());
    }
    const UMath::Vector3& position=mCollisionBody->GetPosition();
    UMath::Vector3 dirVector={mDest.x-position.x,0.0f,mDest.z-position.z};
    PcNormalizeUMathVector3Threshold(dirVector,dirVector);
    const UMath::Vector4& forward=mCollisionBody->GetMatrix4().v2;
    UMath::Vector3 forwardVector={forward.x,0.0f,forward.z};
    PcNormalizeUMathVector3Threshold(forwardVector,forwardVector);
    UMath::Vector3 steerProd;
    PcCrossUMathVector3(forwardVector,dirVector,steerProd);
    float steer=steerProd.y<1.0f?(steerProd.y<-1.0f?-1.0f:steerProd.y):1.0f;
    steer=std::asin(steer);
    steer/=mISuspension->GetMaxSteering()*6.2831854820251465f;
    mSteeringBehind=false;
    if (mITransmission && mITransmission->IsReversing()) steer=-steer;
    else
    {
        const float alignment=forwardVector.z*dirVector.z+forwardVector.x*dirVector.x+forwardVector.y*dirVector.y;
        if (alignment<-0.20000000298023224f)
        {
            mSteeringBehind=true;
            steer=steer<0.0f?-1.0f:1.0f;
        }
        else mIInput->GetControls();
    }
    if (steer<1.0f)
    {
        if (steer<-1.0f) steer=-1.0f;
    }
    else steer=1.0f;
    mIInput->SetControlSteering(steer);
}
#pragma inline_depth()

void AIVehicle::OnGasBrake(float dT )
{
    if (!(mDriveFlags&2u) || !mIInput) return;
    mIInput->SetControlGas(0.0f);
    mIInput->SetControlBrake(0.0f);
    mIInput->SetControlHandBrake(0.0f);
    mIInput->SetControlSteeringVertical(0.0f);
    const bool reversing=mITransmission && mITransmission->IsReversing();
    if (mITransmission && GetVehicle()->GetDriverClass()==DRIVER_TRAFFIC)
    {
        const bool in_shock=GetVehicle()->InShock();
        if ((mITransmission->GetGear()==G_NEUTRAL)!=in_shock)
        {
            const GearID drive_gear=in_shock?G_NEUTRAL:(reversing?G_REVERSE:G_FIRST);
            mITransmission->Shift(drive_gear);
        }
        if (in_shock) return;
    }
    const float currentSpeed=GetVehicle()->GetSpeed();
    const float desiredSpeed=mDriveSpeed;
    if (!mReversingSpeed && mSteeringBehind)
    {
        mIInput->SetControlGas(1.0f);
        mIInput->SetControlHandBrake(1.0f);
        return;
    }
    mIInput->GetControls();
    if (desiredSpeed<0.5f)
    {
        mIInput->SetControlBrake(1.0f);
        return;
    }
    if (reversing)
    {
        if (currentSpeed>1.0f) mIInput->SetControlBrake(1.0f);
        else mIInput->SetControlGas(1.0f);
    }
    else if (currentSpeed<-1.0f) mIInput->SetControlBrake(1.0f);
    else if (desiredSpeed<currentSpeed)
    {
        if (PcScalarAbsoluteOrdered(desiredSpeed-currentSpeed)>2.5f || desiredSpeed<5.0f)
            mIInput->SetControlBrake(1.0f);
    }
    else mIInput->SetControlGas(1.0f);
}

void AIVehicle::DoNOS()
{
    bool wantnos=false;
    const bool isnos=mIInput->GetControls().fNOS;
    const float myspeed=GetVehicle()->GetSpeed();
    const float desiredspeed=GetDriveSpeed();
    if (desiredspeed>(isnos?25.000001907348633f:33.333335876464844f) &&
        myspeed>(isnos?13.88888931274414f:22.22222328186035f) &&
        desiredspeed-myspeed>(isnos?2.777777910232544f:16.666667938232422f))
    {
        IRigidBody* irb;
        GetVehicle()->PcQueryInterface(&irb);
        if (irb)
        {
            UMath::Vector3 driveoff=GetDriveTarget();
            const UMath::Vector3& position=GetVehicle()->GetPosition();
            driveoff.x-=position.x;driveoff.y-=position.y;driveoff.z-=position.z;
            PcMagnitudeUMathVector3(driveoff);
            const UMath::Vector3& velocity=irb->GetLinearVelocity();
            const float projection=driveoff.z*velocity.z+driveoff.y*velocity.y+driveoff.x*velocity.x;
            const float limit=PcMagnitudeUMathVector3(driveoff)*(isnos?0.800000011920929f:0.949999988079071f)*myspeed;
            if (limit<projection) wantnos=true;
        }
    }
    mIInput->SetControlNOS(wantnos);
}

float AIVehicle::GetPathDistanceRemaining()
{
    float distance=0.0f;
    WRoadNav* road_nav=GetDriveToNav();
    if (!road_nav) return distance;
    const UMath::Vector3& car_position=GetSimable()->GetRigidBody()->GetPosition();
    const float path_distance_remaining=road_nav->GetPathDistanceRemaining();
    if (path_distance_remaining==0.0f)
    {
        AITarget* target=GetTarget();
        if (target->IsValid() && road_nav->IsPointInCookieTrail(target->GetPosition(),30.0f))
        {
            UMath::Vector3 target_direction;
            PcNormalizeUMathVector3Threshold(target->GetDirection(),target_direction);
            const UMath::Vector3& target_position=target->GetPosition();
            const volatile UMath::Vector3 car_to_target={target_position.x-car_position.x,
                target_position.y-car_position.y,target_position.z-car_position.z};
            distance=target_direction.z*car_to_target.z+target_direction.y*car_to_target.y+
                target_direction.x*car_to_target.x;
            if (distance<0.0f) distance=0.0f;
            return distance;
        }
        return path_distance_remaining;
    }
    UMath::Vector3 nav_forward;
    PcNormalizeUMathVector3Threshold(road_nav->GetForwardVector(),nav_forward);
    const UMath::Vector3& nav_position=road_nav->GetPosition();
    const volatile UMath::Vector3 car_to_nav={nav_position.x-car_position.x,nav_position.y-car_position.y,
        nav_position.z-car_position.z};
    return nav_forward.z*car_to_nav.z+nav_forward.y*car_to_nav.y+nav_forward.x*car_to_nav.x+
        path_distance_remaining;
}

#pragma optimize("y", off)
bool AIVehicle::GetWorldAvoidanceInfo(float dT ,UMath::Vector3& leftCollNormal,UMath::Vector3& rightCollNormal) const
{
    if (mITransmission && mITransmission->IsReversing()) return false;
    const IRigidBody* irb=GetSimable()->GetRigidBody();
    const UMath::Vector3& position=irb->GetPosition();
    UMath::Vector3 forwardVector,rightVector;
    irb->GetForwardVector(forwardVector);
    irb->GetRightVector(rightVector);
    UMath::Vector3 dimension;
    irb->GetDimension(dimension);
    { const UMath::Vector3 value = {0.0f,0.0f,0.0f}; leftCollNormal = value; }
    { const UMath::Vector3 value = {0.0f,0.0f,0.0f}; rightCollNormal = value; }
    bool foundCollision=false;
    for (float i=-1.0f;i<=1.0f;i+=2.0f)
    {
        const volatile float sideZ=rightVector.z*i;
        const volatile float edgeX=position.x+rightVector.x*i*dimension.x;
        const double edgeY=position.y+static_cast<double>(rightVector.y)*i*dimension.x;
        const double edgeZ=position.z+static_cast<double>(sideZ)*dimension.x;
        UMath::Vector3 boundPos={edgeX+forwardVector.x*dimension.z,
            static_cast<float>(edgeY+static_cast<double>(forwardVector.y)*dimension.z),
            static_cast<float>(edgeZ+static_cast<double>(forwardVector.z)*dimension.z)};
        const float side=i*0.25f;
        const volatile float offsetY=rightVector.y*side;
        const volatile float offsetZ=rightVector.z*side;
        UMath::Vector3 collVec={forwardVector.x+rightVector.x*side,
            forwardVector.y+offsetY,forwardVector.z+offsetZ};
        PcNormalizeUMathVector3Threshold(collVec,collVec);
        float minDistance=irb->GetRadius()+2.5f;
        const float forwardDistance=irb->GetSpeedXZ()*0.25f;
        const float predictedDistance=irb->GetRadius()+forwardDistance;
        if (predictedDistance>minDistance) minDistance=predictedDistance;
        UMath::Vector3 collPos={position.x+collVec.x*minDistance,
            position.y+collVec.y*minDistance,position.z+collVec.z*minDistance};
        const UMath::Vector4 posToDest[2]={{boundPos.x,boundPos.y,boundPos.z,1.0f},
            {collPos.x,collPos.y,collPos.z,1.0f}};
        WCollisionMgr::WorldCollisionInfo cInfo;
        WCollisionMgr collision(0,3);
        if (collision.CheckHitWorld(posToDest,cInfo,2))
        {
            foundCollision=true;
            UMath::Vector3& normal=i<0.0f?leftCollNormal:rightCollNormal;
            normal.x=cInfo.fNormal.x;normal.y=cInfo.fNormal.y;normal.z=cInfo.fNormal.z;
        }
    }
    return foundCollision;
}
#pragma optimize("", on)

#include "../aireflectedtypes.h"
#include "../../Interfaces/simables/IRBVehicle.h"
#include "../../Gameplay/GCharacter.h"

void AIVehicle::SetGoal(const UCrc32& name)
{
    if (mGoalName==name) return;
    if (mCurrentGoal) delete mCurrentGoal;
    mGoalName=name;
    mCurrentGoal=AIGoal::CreateInstance(name,GetOwner());
    const DriverClass driver=GetVehicle()->GetDriverClass();
    if (driver!=DRIVER_TRAFFIC && driver!=DRIVER_COP && driver!=DRIVER_RACER) return;
    IRBVehicle* vehicle=GetOwner()->PcQueryInterface<IRBVehicle>();
    if (!vehicle) return;
    const Attrib::Gen::aivehicle& attributes=GetAttributes();
    const unsigned int count=attributes.Num_PlayerCollisions();
    Attrib::Gen::collisionreactions reactions(0,0,0);
    for (unsigned int index=0;index<count;++index)
    {
        const AICollisionReactionRecord& reaction=attributes.PlayerCollisions(index);
        if (reaction.Goal==mGoalName.GetValue())
        {
            reactions.Change(reaction.Reaction);
            break;
        }
    }
    if (!reactions.mCollection) reactions.Change(attributes.PlayerCollisionsDefault());
    vehicle->SetPlayerReactions(reactions);
}

#pragma inline_depth(0)
void AIPerpVehicle::ComputeSkill()
{
    fBaseSkill=0.0f;
    if (!GRaceStatus::Exists() || GetOwner()->IsPlayer()) return;
    GRaceStatus& status=GRaceStatus::Get();
    if (status.GetRaceContext()==GRace::kRaceContext_QuickRace)
    {
        static const float difficultySkillWithCatchup[3]={0.15000000596046448f,0.4000000059604645f,1.0f};
        static const float difficultySkillWithoutCatchup[3]={0.15000000596046448f,0.4000000059604645f,0.800000011920929f};
        GRaceParameters* race=status.GetRaceParameters();
        if (race && !race->GetCatchUp())
            fBaseSkill=difficultySkillWithoutCatchup[static_cast<int>(race->GetDifficulty())];
        else
            fBaseSkill=difficultySkillWithCatchup[static_cast<int>(status.GetRaceParameters()->GetDifficulty())];
        return;
    }
    if (status.GetRaceContext()!=GRace::kRaceContext_Career || !pRacerInfo) return;
    GCharacter* character=pRacerInfo->GetGameCharacter();
    if (!character) return;
    const float skill=PcClampScalarUpperFirst(static_cast<float>(character->SkillLevel())*0.009999999776482582f,0.0f,1.0f);
    const float adaptive=status.GetAdaptiveDifficutly();
    const float adjustment=(adaptive>0.0f?AdaptiveSkillUpTable:AdaptiveSkillDownTable).GetValue(skill);
    fBaseSkill=PcClampScalarUpperFirst(adjustment*adaptive+skill,0.0f,1.0f);
}
#pragma inline_depth()

#include "../../Interfaces/simables/IExplosion.h"
#include "../../Interfaces/simmodels/IModel.h"

void AIPerpVehicle::SetHeat(float heat)
{
    const int old_level=static_cast<int>(mHeat);
    const int new_level=static_cast<int>(heat);
    bool race_event=false;
    if (GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing)
    {
        GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
        race_event=!race || !race->GetIsPursuitRace();
    }
    const bool changed_event=race_event!=mWasInRaceEventLastHeatUpdate;
    mWasInRaceEventLastHeatUpdate=race_event;
    if (new_level!=old_level || changed_event)
    {
        delete mPursuitLevelAttrib;
        mPursuitLevelAttrib=0;
        delete mPursuitSupportAttrib;
        mPursuitSupportAttrib=0;
    }
    if (!mPursuitLevelAttrib)
    {
        const unsigned int level=static_cast<unsigned int>(new_level-1);
        if (race_event)
        {
            mPursuitLevelAttrib=new Attrib::Gen::pursuitlevels(mPursuitEscalationAttrib->racetable(level),0,0);
            mPursuitSupportAttrib=new Attrib::Gen::pursuitsupport(mPursuitEscalationAttrib->supportracetable(level),0,0);
        }
        else
        {
            mPursuitLevelAttrib=new Attrib::Gen::pursuitlevels(mPursuitEscalationAttrib->heattable(level),0,0);
            mPursuitSupportAttrib=new Attrib::Gen::pursuitsupport(mPursuitEscalationAttrib->supporttable(level),0,0);
        }
    }
    mHeat=heat;
}

void AIPerpVehicle::OnCausedExplosion(IExplosion* explosion,ISimable* to)
{
    const float causalityTime=explosion->GetCausalityTime();
    if (Sim::GetTime()-causalityTime<=2.0f)
    {
        const SimableType type=to->GetSimableType();
        const IModel* model=static_cast<const ISimable*>(to)->GetModel();
        const bool rootModel=model && model->IsRootModel();
        if (type==SIMABLE_SMACKABLE)
        {
            if (rootModel)
            {
                int cost;
                {
                    Attrib::Gen::smackable attributes(to->GetAttributes());
                    cost=static_cast<int>(attributes.COST_TO_STATE());
                }
                if (cost!=0 && GetPursuit()) AddCostToState(cost);
            }
        }
        else if (type==SIMABLE_VEHICLE)
        {
            IVehicle* vehicle=to->PcQueryInterface<IVehicle>();
            if (!vehicle->IsDestroyed() && to->PcQueryInterface<IPursuitAI>() && GetPursuit())
                AddCostToState(2000);
        }
    }
    to->SetCausality(ICause::GetInstanceHandle(),causalityTime);
}

void AIVehicle::UpdateSimplePhysics(float dT)
{
    if (GetVehicle()->GetPhysicsMode()!=PHYSICS_MODE_EMULATED) return;
    ISimable* isimable=GetSimable();
    IVehicle* ivehicle=GetVehicle();
    IRigidBody* irigidbody=isimable->GetRigidBody();
    const UMath::Vector3& position=irigidbody->GetPosition();
    UMath::Vector3 newPosition=position;
    UMath::Vector3 destPos=mDest;
    destPos.y+=1.0f;
    UMath::Matrix4 vehicleMat=UMath::Matrix4::kIdentity;
    UMath::Vector3 dirVector={destPos.x-position.x,destPos.y-position.y,destPos.z-position.z};
    PcNormalizeUMathVector3Threshold(dirVector,dirVector);
    const float skill=GetSkill();
    float driveSpeed=irigidbody->GetSpeed();
    if (driveSpeed>mDriveSpeed)
    {
        const long double slowed=static_cast<long double>(driveSpeed)-static_cast<long double>(dT)*30.0f;
        driveSpeed=slowed>mDriveSpeed?static_cast<float>(slowed):mDriveSpeed;
    }
    else
    {
        const float acceleration=GetAcceleration(driveSpeed);
        const long double accelerated=static_cast<long double>(acceleration)*(static_cast<long double>(skill)*0.5f+0.5f)*dT+driveSpeed;
        driveSpeed=accelerated<mDriveSpeed?static_cast<float>(accelerated):mDriveSpeed;
    }
    const float maximumSpeed=static_cast<float>(static_cast<long double>(GetTopSpeed())*(static_cast<long double>(skill)*0.25f+0.75f));
    if (driveSpeed<0.0f) driveSpeed=0.0f;
    if (maximumSpeed<driveSpeed) driveSpeed=maximumSpeed;
    if (mITransmission->IsReversing()) driveSpeed*=-0.5f;
    const long double distance=static_cast<long double>(driveSpeed)*dT;
    newPosition.x=static_cast<float>(static_cast<long double>(dirVector.x)*distance+newPosition.x);
    newPosition.y=static_cast<float>(static_cast<long double>(dirVector.y)*distance+newPosition.y);
    newPosition.z=static_cast<float>(static_cast<long double>(dirVector.z)*distance+newPosition.z);
    WWorldPos& wpos=isimable->GetWPos();
    wpos.FindClosestFace(position,true);
    bool up_valid=false;
    UMath::Vector3 newUpVector={0.0f,1.0f,0.0f};
    if (!ivehicle->IsOffWorld())
    {
        UMath::Vector3 worldNormal;
        wpos.UNormal(&worldNormal);
        PcNormalizeUMathVector3(worldNormal,worldNormal);
        const long double magnitudeSquared=(static_cast<long double>(worldNormal.z)*worldNormal.z+static_cast<long double>(worldNormal.y)*worldNormal.y)+static_cast<long double>(worldNormal.x)*worldNormal.x;
        if (magnitudeSquared>0.0f && !(worldNormal.y<0.7070000171661377f))
        {
            newUpVector=worldNormal;
            up_valid=true;
        }
    }
    UMath::Vector3 rightVector;
    PcNormalizedCrossUMathVector3(newUpVector,dirVector,rightVector);
    UMath::Vector3 upVector={0.0f,1.0f,0.0f};
    UMath::Vector3 forwardVector=dirVector;
    if (up_valid)
    {
        upVector=newUpVector;
        PcNormalizedCrossUMathVector3(rightVector,newUpVector,forwardVector);
    }
    else PcNormalizedCrossUMathVector3(dirVector,rightVector,upVector);
    { const UMath::Vector4 value = {rightVector.x,rightVector.y,rightVector.z,0.0f}; vehicleMat.v0 = value; }
    { const UMath::Vector4 value = {upVector.x,upVector.y,upVector.z,0.0f}; vehicleMat.v1 = value; }
    { const UMath::Vector4 value = {forwardVector.x,forwardVector.y,forwardVector.z,0.0f}; vehicleMat.v2 = value; }
    float elevation=destPos.y;
    WRoadNav* road_nav=GetDriveToNav();
    if (road_nav && road_nav->HasCookieTrail()) elevation=road_nav->GetCurrentCookie().Centre.y+1.0f;
    if (!ivehicle->IsOffWorld()) elevation=wpos.HeightAtPoint(position);
    UMath::Vector3 dimension;
    irigidbody->GetDimension(dimension);
    float rideheight=0.0f;
    if (mISuspension)
    {
        for (unsigned int i=0;i<4;++i)
        {
            const float height=mISuspension->GetRideHeight(i);
            if (!(rideheight>height)) rideheight=height;
        }
    }
    newPosition.y=static_cast<float>((static_cast<long double>(dimension.y)+rideheight)+elevation);
    irigidbody->SetPosition(newPosition);
    irigidbody->SetOrientation(vehicleMat);
    const UMath::Vector3 linearVelocity={dirVector.x*driveSpeed,dirVector.y*driveSpeed,dirVector.z*driveSpeed};
    irigidbody->SetLinearVelocity(linearVelocity);
    irigidbody->SetAngularVelocity(UMath::Vector3::kZero);
}

#include "../../../bware/inc/bware.hpp"

void AIPerpVehicle::Update(float dT)
{
    static const unsigned int Car=bStringHash("Car");
    static const unsigned int Heli=bStringHash("Heli");
    m911CallTimer-=dT;
    AIVehicle::Update(dT);
    mDriveToNav->SetRaceFilter(IsRacing());
    fGlueSkill=0.0f;
    fGlueOutput=0.0f;
    const bool catchup=IsRacing() && !GetVehicle()->IsStaging();
    GRacerInfo* racer_info=GetRacerInfo();
    if (catchup && racer_info && !GetOwner()->IsPlayer())
    {
        const IVehicle::List& players=IVehicle::GetList(VEHICLE_PLAYERS);
        IVehicle* player=players.empty()?0:*players.begin();
        fGlueTimer+=dT;
        if (fGlueTimer>1.0f && player)
        {
            const float percent_complete=racer_info->GetPctRaceComplete();
            PlayerRaceProgressAverage average;
            for (IVehicle* const* participant=players.begin(); participant!=players.end(); ++participant) average.IncludeVehicle(*participant);
            float error=static_cast<float>((static_cast<long double>(average.GetRatio())-percent_complete)*GRaceStatus::Get().GetRaceLength()*0.009999999776482582f);
            Physics::Info::Performance performance;
            if (player->GetPerformance(performance))
                error=static_cast<float>(((1.0L-performance.TopSpeed)*0.5f+1.0f)*error);
            pGlueError->Record(error,fGlueTimer,false,false);
            fGlueTimer-=1.0f;
        }
        const bool emulated=GetVehicle()->GetPhysicsMode()==PHYSICS_MODE_EMULATED;
        if (GRaceStatus::Get().ComputeCatchUpSkill(racer_info,pGlueError,&fGlueOutput,&fGlueSkill,emulated))
        {
            if (!emulated)
            {
                if (fGlueSkill>0.0f)
                {
                    if (GRaceStatus::IsSpeedTrapRace()) fGlueSkill*=0.5f;
                    else fGlueSkill=static_cast<float>(static_cast<long double>(CatchupGlueTable.GetValue(fBaseSkill))*fGlueSkill);
                }
                else if (fGlueSkill<0.0f)
                {
                    if (GRaceStatus::IsSpeedTrapRace()) fGlueSkill*=0.5f;
                    else fGlueSkill=static_cast<float>(static_cast<long double>(SlowDownGlueTable.GetValue(fBaseSkill))*fGlueSkill);
                }
            }
        }
        else { fGlueOutput=0.0f;fGlueSkill=0.0f; }
    }
    const IRigidBody* rigid_body=GetSimable()->GetRigidBody();
    UMath::Vector3 myPos=rigid_body->GetPosition();
    const UMath::Vector3 dimension=rigid_body->GetDimension();
    myPos.y-=dimension.y;
    // PC00429721..00429745: track plane is (world z, -world x).
    const bVector2 pos2(myPos.z, -myPos.x);
    mHiddenFromCars=false;
    mHiddenFromHelicopters=false;
    bool NotSeenRightNow=true;
    IPursuit* ip=GetPursuit();
    if (ip)
    {
        if (ip->GetEvadeLevel()<0.05000000074505806f) NotSeenRightNow=false;
        if (ip->IsPerpBusted())
        {
            IInput* input=GetOwner()->PcQueryInterface<IInput>();
            if (input)
            {
                input->SetControlGas(0.0f);
                input->SetControlBrake(1.0f);
                input->SetControlSteering(0.0f);
                input->SetControlSteeringVertical(0.0f);
                input->SetControlHandBrake(1.0f);
                input->SetControlNOS(false);
            }
        }
    }
    else if (--mPursuitZoneCheck<0)
    {
        mPursuitZoneCheck=10;
        if (ICopMgr::Exists() && ICopMgr::Get()->VehicleSpawningEnabled(false) &&
            (!GRaceStatus::Exists() || GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming))
        {
            if (TheTrackPathManager.FindZone(&pos2,TRACK_PATH_ZONE_PURSUIT_START,0))
            {
                ICopMgr::Get()->LockoutCops(false);
                const UCrc32 port("AICopManager");
                MForcePursuitStart(static_cast<int>(GetHeat())).Post(port);
            }
        }
    }
    int zoneCount=0;
    TrackPathZone* azone=0;
    while ((azone=TheTrackPathManager.FindZone(&pos2,TRACK_PATH_ZONE_HIDDEN,azone))!=0)
    {
        if (azone->Elevation!=0.0f && !(std::fabs(myPos.y-azone->Elevation)<1.25f)) continue;
        if (!mWasInZoneLastUpdate)
        {
            mWasInZoneLastUpdate=true;
            mHiddenZoneLatchTime=NotSeenRightNow?0.05000000074505806f:99999.0f;
        }
        else if (mHiddenZoneLatchTime>999.0f) mHiddenZoneTimer=0.0f;
        else mHiddenZoneTimer+=dT;
        const bool inZoneLongEnough=mHiddenZoneTimer>mHiddenZoneLatchTime;
        dT=0.0f;
        if (inZoneLongEnough)
        {
            const unsigned int kind=static_cast<unsigned int>(azone->Data[0]);
            if (kind!=Car)
            {
                mHiddenFromHelicopters=true;
                if (kind!=Heli) mHiddenFromCars=true;
            }
            else mHiddenFromCars=true;
        }
        ++zoneCount;
    }
    if (!zoneCount) { mWasInZoneLastUpdate=false;mHiddenZoneTimer=0.0f; }
}

void AIVehicleHuman::UpdateWrongWay()
{
    mWrongWay=false;
    IVehicle* vehicle=GetVehicle();
    if (vehicle->GetPhysicsMode()!=PHYSICS_MODE_SIMULATED || vehicle->IsAnimating() || vehicle->IsStaging()) return;
    if (!GRaceStatus::Exists() || GRaceStatus::Get().GetPlayMode()!=GRaceStatus::kPlayMode_Racing || !GRaceStatus::Get().GetActivelyRacing()) return;
    WRoadNav* road_nav=GetDriveToNav();
    if (!road_nav) return;
    UMath::Vector3 drive_dir;
    vehicle->ComputeHeading(&drive_dir);
    WRoadNav nav;
    nav.SetNavType(WRoadNav::kTypeDirection);
    nav.SetPathType(WRoadNav::kPathPlayer);
    nav.SetRaceFilter(true);
    nav.SetLaneType(WRoadNav::kLaneRacing);
    nav.SetTrafficFilter(false);
    nav.SetDecisionFilter(false);
    nav.InitAtPoint(vehicle->GetPosition(),drive_dir,false,1.0f);
    if (!nav.IsValid() || !nav.GetSegment()->IsInRace()) return;
    const UMath::Vector3& forward=nav.GetForwardVector();
    const long double dot=(static_cast<long double>(drive_dir.z)*forward.z+static_cast<long double>(drive_dir.y)*forward.y)+static_cast<long double>(drive_dir.x)*forward.x;
    if (dot<0.0f) mWrongWay=true;
}

void AIVehicleHuman::Update(float dT)
{
    if (bToggleAiControl)
    {
        SetAiControl(!GetAiControl());
        bToggleAiControl=false;
    }
    UpdateWrongWay();
    if (GetAiControl())
    {
        (void)GetInput()->GetControls();
        AIVehicleRacecar::Update(dT);
        return;
    }
    AIPerpVehicle::Update(dT);
    UMath::Vector3 car_forward_vector;
    GetVehicle()->ComputeHeading(&car_forward_vector);
    const IRigidBody* rigid_body=GetSimable()->GetRigidBody();
    const float current_speed=rigid_body->GetSpeed();
    Table* lookAhead=GetVehicle()->GetDriverStyle()==STYLE_DRAG?&HumanDragLookAheadTable:&HumanDrivingLookAheadTable;
    bool reset_nav=false;
    WRoadNav* road_nav=GetDriveToNav();
    if (road_nav->GetNavType()!=WRoadNav::kTypeNone)
    {
        const float look_ahead_distance=lookAhead->GetValue(current_speed);
        const float distance=PcDistanceUMathVector3(road_nav->GetPosition(),rigid_body->GetPosition());
        if (distance<look_ahead_distance)
        {
            if (!road_nav->HitDeadEnd()) road_nav->IncNavPosition(look_ahead_distance-distance,car_forward_vector,look_ahead_distance);
        }
        else if (distance>70.0f) reset_nav=true;
        road_nav->UpdateOccludedPosition(GetVehicle()->GetDriverStyle()!=STYLE_DRAG);
        if (!reset_nav)
        {
            const float old_out_of_bounds=road_nav->GetOutOfBounds();
            if (old_out_of_bounds>2.0f)
            {
                WRoadNavWithCookies nav;
                nav.SetNavType(WRoadNav::kTypeDirection);
                nav.SetPathType(road_nav->GetPathType());
                nav.SetLaneType(road_nav->GetLaneType());
                nav.SetRaceFilter(road_nav->GetRaceFilter());
                nav.SetTrafficFilter(road_nav->GetTrafficFilter());
                nav.SetDecisionFilter(road_nav->GetDecisionFilter());
                nav.InitAtPoint(rigid_body->GetPosition(),car_forward_vector,false,1.0f);
                if (nav.IsValid())
                {
                    const int segment_number=nav.GetSegmentInd();
                    if (!nav.GetSegment()->IsDecision() && !road_nav->IsSegmentInCookieTrail(segment_number,false) && !road_nav->IsSegmentInPath(segment_number))
                    {
                        nav.UpdateOccludedPosition(false);
                        if (nav.GetOutOfBounds()<old_out_of_bounds) reset_nav=true;
                    }
                }
            }
        }
    }
    else reset_nav=true;
    if (reset_nav)
    {
        ResetDriveToNav(SELECT_VALID_LANE);
        road_nav->SetNavType(WRoadNav::kTypeDirection);
        road_nav->IncNavPosition(lookAhead->GetValue(current_speed),car_forward_vector,0.0f);
        road_nav->UpdateOccludedPosition(true);
    }
    if (GRaceStatus::Exists() && (GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming || GRaceStatus::Get().GetActivelyRacing()) &&
        road_nav->GetNavType()!=WRoadNav::kTypePath && !road_nav->FindingPath() && road_nav->IsValid())
    {
        AITarget* target=GetTarget();
        if (target->IsValid()) road_nav->FindPath(&target->GetPosition(),&target->GetDirection(),0);
    }
    if (GetVehicle()->GetDriverStyle()==STYLE_DRAG)
    {
        road_nav->SetLaneType(WRoadNav::kLaneDrag);
        if (IsDragSteering())
        {
            DoSteering();
            SetDriveTarget(road_nav->GetPosition());
        }
        else road_nav->ChangeDragLanes(0);
    }
    else road_nav->SetLaneType(WRoadNav::kLaneRacing);
    if (GetPursuit() && GetPursuit()->IsPerpInSight() && GetPursuit()->IsPlayerPursuit() &&
        !GetCurrentRoad()->HasTrafficRoadAccess() && GetPursuit()->GetMinDistanceToTarget()<25.0f)
        GInfractionManager::Get().ReportDrivingOffRoadWay();
}


inline IEngine* AIVehicle::GetEngine() const { return mIEngine; }
IInput* AIVehicle::GetInput() const { return mIInput; }
ITransmission* AIVehicle::GetTransmission() const { return mITransmission; }
ISuspension* AIVehicle::GetSuspension() const { return mISuspension; }

const UMath::Vector3& AIVehicle::GetSeekAheadPosition()
{
    UpdateRoads();
    if (!((Sim::GetTime())-mSeekAheadTimer>0.33000001311302185f))
        return mSeekAheadPosition;
    IPerpetrator* perpetrator;
    GetOwner()->PcQueryInterface(&perpetrator);
    const bool racing=perpetrator && perpetrator->IsRacing();
    WRoadNav nav;
    nav.InitFromOtherNav(GetCurrentRoad(),false);
    nav.SetRaceFilter(racing);
    nav.SetLaneType(WRoadNav::kLaneCop);
    nav.SetCopFilter(!racing && mCurrentRoad.GetSegment()->ShouldCopsConsider());
    nav.SetCookieTrail(false);
    nav.SetNavType(WRoadNav::kTypeDirection);
    if (nav.IsValid()) {
        mSeekAheadTimer=Sim::GetTime();
        float horizon=7.800000190734863f;
        if (mPursuit && mPursuit->GetIsAJerk()) horizon=3.120000123977661f;
        UMath::Vector3 velocity;
        GetSimable()->GetLinearVelocity(velocity);
        const float squared=static_cast<float>(((velocity.z)*velocity.z+
            (velocity.y)*velocity.y)+(velocity.x)*velocity.x);
        long double distance=(rsqrt(squared))*horizon+8.0f;
        if (distance>500.0f) distance=500.0f;
        nav.IncNavPosition(static_cast<float>(distance),UMath::Vector3::kZero,0.0f);
        mSeekAheadPosition=nav.GetPosition();
    }
    return mSeekAheadPosition;
}



void AIPerpVehicle::OnCausedCollision(const Sim::Collision::Info& collision,ISimable* from,ISimable* to)
{
    const float now=Sim::GetTime();
    const bool direct=PcCompareCOMIdentity(GetSimable(),from);
    const SimableType type=to->GetSimableType();
    const float causalityTime=direct?now:from->GetCausalityTime();
    if (type==SIMABLE_SMACKABLE &&
        ((to->GetInstanceHandle()==collision.objA && collision.objAImmobile) ||
         (to->GetInstanceHandle()==collision.objB && collision.objBImmobile))) return;
    bool clearCausality=false;
    if (now-causalityTime<=2.0f) {
        IPursuit* pursuit=GetPursuit();
        int cost=0;
        if (type==SIMABLE_SMACKABLE) {
            Attrib::Gen::smackable attributes(to->GetAttributes());
            cost=static_cast<int>(attributes.COST_TO_STATE());
            const IModel* model=static_cast<const ISimable*>(to)->GetModel();
            if (model && model->IsRootModel() && direct && pursuit && pursuit->IsPerpInSight() &&
                pursuit->IsPlayerPursuit() && pursuit->GetMinDistanceToTarget()<25.0f)
                GInfractionManager::Get().ReportDamageToProperty();
            IPlayer* player=GetSimable()->GetPlayer();
            if (player) player->ChargeGameBreaker(0.0f);
            IEngine* engine=GetEngine();
            if (engine) engine->ChargeNOS(0.0f);
        } else if (type==SIMABLE_VEHICLE) {
            const float closingSpeed=PcMagnitudeUMathVector3(collision.closingVel);
            const bool strong=closingSpeed>4.0f;
            bool atFault=false;
            if (direct) {
                const bool first=from->GetOwnerHandle()==collision.objA;
                const float sign=first?1.0f:-1.0f;
                const UMath::Vector3& ownVelocity=first?collision.objAVel:collision.objBVel;
                const UMath::Vector3& otherVelocity=first?collision.objBVel:collision.objAVel;
                const long double ownDot=(static_cast<long double>(collision.normal.z)*ownVelocity.z+
                    static_cast<long double>(collision.normal.y)*ownVelocity.y)+static_cast<long double>(collision.normal.x)*ownVelocity.x;
                const long double otherDot=(static_cast<long double>(collision.normal.z)*otherVelocity.z+
                    static_cast<long double>(collision.normal.y)*otherVelocity.y)+static_cast<long double>(collision.normal.x)*otherVelocity.x;
                atFault=otherDot*sign<-ownDot*sign;
            }
            IVehicle* vehicle=to->PcQueryInterface<IVehicle>();
            IPursuitAI* cop=to->PcQueryInterface<IPursuitAI>();
            if (cop) {
                if (!cop->GetDamagedByPerp() && direct && strong) {
                    cop->SetDamagedByPerp(true);
                    if (pursuit) {
                        pursuit->NotifyCopDamaged(vehicle);
                        if (pursuit->IsPlayerPursuit() && atFault)
                            GInfractionManager::Get().ReportAssaultingPoliceOfficer();
                    }
                }
                if (!vehicle->IsDestroyed()) {
                    if (atFault || !direct) {
                        const int maximum=atFault?2000:500;
                        cost=static_cast<int>(PcClampedRangeFraction(closingSpeed,4.0f,30.0f)*(maximum/50))*50;
                        if (cost<=50) cost=50;
                    }
                    if (direct && !cop->GetInPursuit()) {
                        IVehicleAI* victimAI=to->PcQueryInterface<IVehicleAI>();
                        if (victimAI && !victimAI->GetTarget()->IsValid()) {
                            const DriverClass driver=GetVehicle()->GetDriverClass();
                            if ((driver==DRIVER_HUMAN || driver==DRIVER_REMOTE ||
                                (ICopMgr::Get() && ICopMgr::Get()->CanPursueRacers())) && atFault)
                                victimAI->GetTarget()->Aquire(from);
                        }
                    }
                }
            }
            if (strong && atFault && to->PcQueryInterface<ITrafficAI>()) {
                LastTrafficHitTime=now;
                GManager::Get().IncValue("insurance_claims");
                if (pursuit) pursuit->NotifyTrafficCarHit();
                if (GRaceStatus::Exists()) {
                    GRacerInfo* racer=GRaceStatus::Get().GetRacerInfo(from);
                    if (racer) racer->NotifyTrafficCollision();
                }
                if (pursuit && pursuit->IsPerpInSight() && pursuit->IsPlayerPursuit() &&
                    pursuit->GetMinDistanceToTarget()<25.0f)
                    GInfractionManager::Get().ReportHitAndRun();
            }
            clearCausality=!atFault;
        }
        if (cost && pursuit) AddCostToState(cost);
    }
    to->SetCausality(ICause::GetInstanceHandle(),clearCausality?0.0f:causalityTime);
}

AIVehicleHuman::~AIVehicleHuman()
{
    IPerpetrator* perpetrator;
    GetOwner()->PcQueryInterface(&perpetrator);
    if (perpetrator) {
        float heat=perpetrator->GetHeat();
        if (heat>5.0f) heat=5.0f;
        FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11));
        // PC0043509E tests FEGameMode+0x12C bit CAREER; profile-loaded is a different field.
        if (FEDatabase->IsCareerMode()) {
            CareerSettings* career=FEDatabase->GetCareerSettings();
            if (career) {
                FEPlayerCarDB* cars=FEDatabase->GetPlayerCarStable(0);
                if (cars) {
                    FECarRecord* car=cars->GetCarByIndex(static_cast<int>(career->GetCurrentCar()));
                    if (car) {
                        FECareerRecord* record=cars->GetCareerRecordByHandle(car->CareerHandle);
                        if (record) record->SetVehicleHeat(heat);
                    }
                }
            }
        }
    }
}

void AIVehicle::UpdateRoads()
{
    ICollisionBody* body;
    GetOwner()->PcQueryInterface(&body);
    const UMath::Vector3& position = body->GetPosition();
    const UMath::Vector3& current = mCurrentRoad.GetPosition();
    const UMath::Vector3 currentoff = {position.x-current.x,position.y-current.y,position.z-current.z};
    const bool isvalid = PcMagnitudeUMathVector3(currentoff) < 20.0f && mCurrentRoad.IsValid() && mFutureRoad.IsValid();
    const float timeSinceIncrement = Sim::GetTime() - mRoadIncrementTimer;
    if (isvalid && timeSinceIncrement < 0.02f) return;

    UMath::Vector3 velocity;
    GetSimable()->GetLinearVelocity(velocity);
    float speed = PcMagnitudeUMathVector3(velocity);
    IPerpetrator* perp;
    GetOwner()->PcQueryInterface(&perp);
    const bool bRaceRouteOnly = perp && perp->IsRacing();
    mCurrentRoad.SetRaceFilter(bRaceRouteOnly);
    mFutureRoad.SetRaceFilter(bRaceRouteOnly);
    const float timeSinceUpdate = Sim::GetTime() - mRoadUpdateTimer;
    if (isvalid && timeSinceUpdate < 0.33f)
    {
        mRoadIncrementTimer = Sim::GetTime();
        UMath::Vector3 road_direction;
        PcNormalizeUMathVector3Threshold(mCurrentRoad.GetForwardVector(),road_direction);
        UMath::Vector3 road_side = {road_direction.z,0.0f,-road_direction.x};
        PcNormalizeUMathVector3InPlace(road_side);
        const float dist = road_direction.y*currentoff.y + road_direction.z*currentoff.z + road_direction.x*currentoff.x;
        if (dist > 0.05f)
        {
            const float lanedelta = road_side.z*currentoff.z + road_side.y*currentoff.y + road_side.x*currentoff.x;
            const float lane = mCurrentRoad.SnapToSelectableLane(mCurrentRoad.GetLaneOffset()+lanedelta);
            mCurrentRoad.ChangeLanes(lane,0.0f);
            mCurrentRoad.IncNavPosition(dist,mCurrentRoad.GetForwardVector(),0.0f);
        }
        const UMath::Vector3& future = mFutureRoad.GetPosition();
        const float futuredistance = PcMagnitudeUMathVector3(velocity) -
            PcDistanceUMathVector3(future,mCurrentRoad.GetPosition());
        if (futuredistance > 0.05f)
        {
            UMath::Vector3 incdir = {mFarFuturePosition.x-future.x,
                mFarFuturePosition.y-future.y,mFarFuturePosition.z-future.z};
            PcNormalizeUMathVector3InPlace(incdir);
            PcNormalizeUMathVector3Threshold(mFutureRoad.GetForwardVector(),road_direction);
            { const UMath::Vector3 value = {road_direction.z,0.0f,-road_direction.x}; road_side = value; }
            const float lateral = road_side.z*velocity.z + road_side.y*velocity.y + road_side.x*velocity.x;
            const float lanedelta = lateral / speed * futuredistance;
            const float lane = mFutureRoad.SnapToSelectableLane(mFutureRoad.GetLaneOffset()+lanedelta);
            const float advance = (incdir.y*road_direction.y + incdir.z*road_direction.z +
                incdir.x*road_direction.x)*futuredistance;
            mFutureRoad.ChangeLanes(lane,0.0f);
            mFutureRoad.IncNavPosition(advance,incdir,0.0f);
        }
        return;
    }

    mRoadUpdateTimer = Sim::GetTime();
    const UMath::Vector3 start = body->GetPosition();
    if (speed < 1.0f)
    {
        velocity = body->GetForwardVector();
        speed = PcMagnitudeUMathVector3(velocity);
    }
    const float inverse = 1.0f / speed;
    const UMath::Vector3 dir = {velocity.x*inverse,velocity.y*inverse,velocity.z*inverse};
    const float futuredist = (2.0f*inverse < 1.0f ? 1.0f : 2.0f*inverse)*speed;
    const float targetdist = (90.0f*inverse < 2.0f ? 2.0f : 90.0f*inverse)*speed;
    road_walker walker;
    walker.set_race_routes(bRaceRouteOnly);
    if (!walker.walk_road(start,dir,futuredist,targetdist,mLastFutureSegment,
                          mLastFutureSegment >= 0 ? mLastFutureNodeInd : 0))
        return;
    mCurrentRoad.SetRaceFilter(bRaceRouteOnly);
    mCurrentRoad.SetTrafficFilter(false);
    mCurrentRoad.SetCopFilter(false);
    mFutureRoad.SetRaceFilter(bRaceRouteOnly);
    mFutureRoad.SetTrafficFilter(false);
    mFutureRoad.SetCopFilter(false);
    walker.get_best_start_spot().init_nav(mCurrentRoad);
    walker.get_best_future_spot().init_nav(mFutureRoad);
    mLastFutureSegment = mFutureRoad.GetSegmentInd();
    mLastFutureNodeInd = mFutureRoad.GetNodeInd();
    WRoadNav target;
    walker.get_best_target_spot().init_nav(target);
    mFarFuturePosition = target.GetPosition();
    PcNormalizeUMathVector3Threshold(target.GetForwardVector(),mFarFutureDirection);
}

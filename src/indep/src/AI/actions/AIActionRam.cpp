#include "../../Physics/Behavior.h"
#include "../AIAction.h"
#include "../AITarget.h"
#include "../../Debug/Debugable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../../interfaces/simables/IRigidBody.h"
class IPursuitAI;
// Original class declaration. Full named payload is retained; legacy base and
// empty-base placement remain ABI gates before compiled-byte matching.
class AIActionRam : public AIAction, public Debugable {
  public:
    AIActionRam(AIActionParams *params, float score);
    

    static AIAction *Construct(AIActionParams *params);

    // AIAction
    bool CanBeAttempted(float dT);
    void BeginAction(float dT);
    bool IsFinished();
    void FinishAction(float dT);
    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

    virtual void OnDebugDraw();

  private:
    void GetSeekPosition(UMath::Vector3 &seekPosition, bool avoid);
    void UpdateSeek(UMath::Vector3 &seek, UMath::Vector3 &seekPosition, bool pull_over);
    bool ShouldDoIt();

  private:
    IVehicleAI *mIVehicleAI;
    IRigidBody *mIRigidBody;
    IVehicle *mIVehicle;
    IPursuitAI *mIPursuitAI;
    ITransmission *mITransmission;
    IInput *mIInput;
    bool mBrakeLeft;
    performance_limiter mLimiter;
};


void AIActionRam::FinishAction(float dT )
{

}


AIAction* AIActionRam::Construct(AIActionParams* params)
{
    return new AIActionRam(params, 0.1f);
}


bool AIActionRam::ShouldDoIt()
{
    if (!mIVehicleAI->GetDrivableToTargetPos())
        return false;
    return (mIVehicleAI->GetDrivableToDriveToNav()) ? true : false;
}


bool AIActionRam::CanBeAttempted(float dT )
{
    if (!mIVehicleAI || !mIPursuitAI || !mITransmission || !mIRigidBody)
        return false;
    if (mIPursuitAI->GetChicken())
        return false;
    if (ShouldDoIt()) return true;
    return false;
}


bool AIActionRam::IsFinished()
{
    if (!mIVehicleAI->GetTarget()->IsValid() ||
        !mIVehicleAI->GetDrivableToTargetPos() ||
        !mIVehicleAI->GetDrivableToDriveToNav())
        return true;
    return false;
}


void AIActionRam::BeginAction(float dT )
{
    if (mIVehicleAI->GetLastSpawnTime() <= 0.0f)
        mIVehicle->SetSpeed(26.8218f);
    mLimiter.speed_limit = mIVehicle->GetSpeed();
}


void AIActionRam::OnDebugDraw()
{

}

// Original global factory registration; compiler initializer receives no function credit.
AIAction::Prototype _AIActionRam(UCrc32("AIActionRam"), AIActionRam::Construct);

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/Itransmission.h"
void AIActionRam::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<IRigidBody>(&mIRigidBody);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_ENGINE.GetHash32())
    {
        GetOwner()->PcQueryInterface<ITransmission>(&mITransmission);
    }
}

AIActionRam::AIActionRam(AIActionParams* params,float score)
    : AIAction(params,score)
{
    // Original constructor-local brakeLeft, PS2 record0074E49C; PC90D984.
    static int brakeLeft;
    params->mOwner->PcQueryInterface<IInput>(&mIInput);
    params->mOwner->PcQueryInterface<IVehicleAI>(&mIVehicleAI);
    params->mOwner->PcQueryInterface<IPursuitAI>(&mIPursuitAI);
    params->mOwner->PcQueryInterface<IVehicle>(&mIVehicle);
    params->mOwner->PcQueryInterface<ITransmission>(&mITransmission);
    mIRigidBody=params->mOwner->GetRigidBody();
    brakeLeft=static_cast<int>(static_cast<unsigned int>(brakeLeft)+1u);
    mBrakeLeft=(brakeLeft&1)!=0;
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
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(AIActionRam)==104,"Native complete action extent");
#endif

#include "AIActionDriveMath.h"
#include "../../Generated/AttribSys/classes/aivehicle.h"

void AIActionRam::GetSeekPosition(Vector3& seekPosition, bool avoid)
{
    AITarget* target=mIVehicleAI->GetTarget();
    const Vector3 position=target->GetPosition();
    ISimable* sim=target->GetSimable();
    const Vector3 velocity=sim ? sim->GetRigidBody()->GetLinearVelocity() : Vector3::kZero;
    const Vector3 self=mIRigidBody->GetPosition();
    Vector3 forward=target->GetSimable() && target->GetSimable()->GetRigidBody()->GetSpeedXZ()>=1.38888896f
        ? velocity : target->GetDirection();
    PcNormalizeUMathVector3InPlace(forward);
    Vector3 right={forward.z,0.0f,-forward.x};
    PcNormalizeUMathVector3InPlace(right);
    const Vector3 desired=mIPursuitAI->GetInPositionOffset();
    const Vector3 delta=sub(position,self);
    Vector3 offset=add(scale(forward,desired.z),scale(right,desired.x));
    const Vector3 seek=add(delta,offset);
    const float offsetDistance=horizontalLength(offset);
    const float targetDistance=horizontalLength(delta);
    const float seekDistance=horizontalLength(seek);
    const float radius=(offsetDistance<targetDistance ? offsetDistance : targetDistance)-0.2f;
    float enter,leave;
    if (avoid && radius>0.1f && WWorldMath::IntersectCircle(-delta.x,-delta.z,offset.x,offset.z,
            0.0f,0.0f,radius,enter,leave)) {
        Vector3 side={-delta.z,0.0f,delta.x};
        side=scale(side,offsetDistance*2.1f/PcMagnitudeUMathVector3(side));
        Vector3 first=add(delta,side);
        Vector3 second=sub(delta,side);
        first=scale(first,seekDistance/PcMagnitudeUMathVector3(first));
        second=scale(second,seekDistance/PcMagnitudeUMathVector3(second));
        const float firstDistance=PcDistanceUMathVector3(first,seek);
        offset=PcDistanceUMathVector3(second,seek)<firstDistance ? second : first;
    }
    seekPosition=add(position,offset);
}

void AIActionRam::UpdateSeek(Vector3& seek, Vector3& seekPosition, bool pull_over )
{
    const Vector3 self=mIRigidBody->GetPosition();
    Vector3 forward;
    mIRigidBody->GetForwardVector(forward);
    const Vector3 velocity=mIRigidBody->GetLinearVelocity();
    ISimable* sim=mIVehicleAI->GetTarget()->GetSimable();
    const Vector3 targetVelocity=sim ? sim->GetRigidBody()->GetLinearVelocity() : Vector3::kZero;
    PcMagnitudeUMathVector3(velocity);
    const float speed=PcMagnitudeUMathVector3(targetVelocity);
    Vector3 position=seekPosition;
    if (speed>0.01f) {
        const Vector3 delta=sub(position,self);
        const float inverse=1.0f/speed;
        const float lead=dot(delta,targetVelocity)*inverse*inverse*0.7f;
        position=add(self,add(delta,scale(targetVelocity,lead)));
    }
    seek=sub(add(targetVelocity,position),self);
}

void AIActionRam::Update(float dT)
{
    const unsigned int goal=stringhash32("AIGoalPullOver");
    const bool pullOver=mIVehicleAI->GetGoalName().GetValue()==goal;
    Vector3 position,seek;
    GetSeekPosition(position,pullOver);
    UpdateSeek(seek,position,pullOver);
    Vector3 direction=seek;
    Vector3 avoid={};
    float aggression=0.0f;
    if (pullOver) {
        ISimable* sim=mIVehicleAI->GetTarget()->GetSimable();
        IPerpetrator* perp=sim ? sim->PcQueryInterface<IPerpetrator>() : 0;
        if (perp)
            aggression=perp->GetPursuitLevelAttrib()->CollapseAggression();
        if (mIVehicleAI->GetPursuit() && mIVehicleAI->GetPursuit()->GetIsAJerk())
            aggression=1.0f;
        const float distance=(1.0f-aggression)*4.0f;
        AISteer::VehicleSeperation(avoid,mIVehicle,mIVehicleAI->GetAvoidableList(),distance,distance+1.5f);
        const float projection=dot(avoid,direction);
        const float opposition=-projection/PcMagnitudeUMathVector3(direction);
        if (opposition>0.0001f) {
            const float weight=unitClamp((15.27777863f-opposition)*0.06545454f);
            const Vector3 along=scale(avoid,projection/dot(avoid,avoid));
            direction=add(sub(direction,along),scale(along,weight));
        }
        direction=add(direction,avoid);
    }
    float driveSpeed=PcMagnitudeUMathVector3(direction);
    ISimable* target=mIVehicleAI->GetPursuit()->GetTarget()->GetSimable();
    IVehicleAI* ai=target ? target->PcQueryInterface<IVehicleAI>() : 0;
    if (ai) {
        const float speed=mIVehicle->GetSpeed();
        float speedScale=mIVehicleAI->GetAttributes().TopSpeedMultiplier();
        float accelScale=mIVehicleAI->GetAttributes().AccelerationMultiplier();
        float maximum=mIVehicleAI->GetAttributes().MAXIMUM_AI_SPEED()*0.27777779f;
        if (mIVehicleAI->GetPursuit()->GetIsAJerk()) {
            speedScale*=1.2f;
            accelScale*=1.5f;
            maximum*=1.1f;
        }
        const float scaledSpeed=ai->GetTopSpeed()*speedScale;
        if (scaledSpeed<maximum) maximum=scaledSpeed;
        mLimiter.update(speed,maximum,ai->GetAcceleration(speed)*accelScale,dT);
        if (mLimiter.get_speed_limit()<driveSpeed) driveSpeed=mLimiter.get_speed_limit();
    }
    if (pullOver && (1.0f-aggression)*0.05555556f+0.1388889f>PcMagnitudeUMathVector3(seek)) {
        mIInput->SetControlGas(0.0f);
        mIInput->SetControlBrake(1.0f);
        mIInput->SetControlSteering(0.0f);
        mIInput->SetControlSteeringVertical(0.0f);
        mIInput->SetControlHandBrake(1.0f);
        mIInput->SetControlNOS(false);
        return;
    }
    mIVehicleAI->SetDriveSpeed(driveSpeed);
    direction=add(direction,mIRigidBody->GetPosition());
    mIVehicleAI->SetDriveTarget(direction);
    mIVehicleAI->DoDriving(7);
    mIInput->SetControlNOS(false);
}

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
class AIActionHeadOnRam : public AIAction, public Debugable {
  public:
    AIActionHeadOnRam(AIActionParams *params, float score);
    

    static AIAction *Construct(AIActionParams *params);

    // AIAction
    bool CanBeAttempted(float dT);
    bool IsFinished();
    void BeginAction(float dT);
    void FinishAction(float dT);
    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

    virtual void OnDebugDraw();

  private:
    void GetSeekPosition(UMath::Vector3 &seekPosition);
    float GetDesiredSpeed(UMath::Vector3 &seekPosition);
    void UpdateSeek(UMath::Vector3 &seek, UMath::Vector3 &seekPosition, float &distToSeekPos);

    IVehicleAI *mIVehicleAI;
    IRigidBody *mIRigidBody;
    IVehicle *mIVehicle;
    IPursuitAI *mIPursuitAI;
    ITransmission *mITransmission;
    bool mBrakeLeft;
};


void AIActionHeadOnRam::FinishAction(float dT )
{

}


AIAction* AIActionHeadOnRam::Construct(AIActionParams* params)
{
    return new AIActionHeadOnRam(params, 0.1f);
}


bool AIActionHeadOnRam::CanBeAttempted(float dT )
{
    if (!mIVehicleAI || !mIPursuitAI || !mITransmission || !mIRigidBody)
        return false;
    if (!mIVehicleAI->GetDrivableToTargetPos())
        return false;
    if (!mIVehicleAI->GetDrivableToDriveToNav())
        return false;
    return (!mIPursuitAI->GetChicken()) ? true : false;
}


bool AIActionHeadOnRam::IsFinished()
{
    return !mIVehicleAI->GetTarget()->IsValid();
}


void AIActionHeadOnRam::BeginAction(float dT )
{
    if (mIVehicleAI->GetLastSpawnTime() <= 0.0f)
    {
        UMath::Vector3 seekPosition;
        GetSeekPosition(seekPosition);
        float desiredSpeed = GetDesiredSpeed(seekPosition);
        mIVehicle->SetSpeed(26.8218f < desiredSpeed ? 26.8218f : desiredSpeed);
    }
}


void AIActionHeadOnRam::OnDebugDraw()
{

}

// Original global factory registration; compiler initializer receives no function credit.
AIAction::Prototype _AIActionHeadOnRam(UCrc32("AIActionHeadOnRam"), AIActionHeadOnRam::Construct);

namespace AISteer {
void Ram(UMath::Vector3& result,const UMath::Vector3& myPos,float mySpeed,
         const UMath::Vector3& targetPos,const UMath::Vector3& targetVel);
}

void AIActionHeadOnRam::Update(float dT )
{
    UMath::Vector3 steer=UMath::Vector3::kZero;
    UMath::Vector3 seek=UMath::Vector3::kZero;
    UMath::Vector3 seekPosition;
    GetSeekPosition(seekPosition);
    AITarget* target=mIVehicleAI->GetTarget();
    const UMath::Vector3& targetVelocity=target->GetLinearVelocity();
    const UMath::Vector3& targetPosition=target->GetPosition();
    float speed=mIRigidBody->GetSpeed();
    const UMath::Vector3& position=mIRigidBody->GetPosition();
    AISteer::Ram(seek,position,speed,targetPosition,targetVelocity);
    steer.x=steer.x+seek.x;
    steer.y=seek.y+steer.y;
    steer.z=seek.z+steer.z;
    mIVehicleAI->SetDriveSpeed(27.77777862548828f);
    const UMath::Vector3& currentPosition=mIRigidBody->GetPosition();
    steer.x=steer.x+currentPosition.x;
    steer.y=steer.y+currentPosition.y;
    steer.z=steer.z+currentPosition.z;
    mIVehicleAI->SetDriveTarget(steer);
    mIVehicleAI->DoDriving(7);
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/Itransmission.h"
void AIActionHeadOnRam::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<IRigidBody>(&mIRigidBody);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_ENGINE.GetHash32())
    {
        GetOwner()->PcQueryInterface<ITransmission>(&mITransmission);
    }
}

AIActionHeadOnRam::AIActionHeadOnRam(AIActionParams* params,float score)
    : AIAction(params,score)
{
    // Original constructor-local brakeLeft, PS2 record0074C018; PC90D980.
    static int brakeLeft;
    params->mOwner->PcQueryInterface<IVehicleAI>(&mIVehicleAI);
    params->mOwner->PcQueryInterface<IPursuitAI>(&mIPursuitAI);
    params->mOwner->PcQueryInterface<IVehicle>(&mIVehicle);
    params->mOwner->PcQueryInterface<ITransmission>(&mITransmission);
    mIRigidBody=params->mOwner->GetRigidBody();
    brakeLeft=static_cast<int>(static_cast<unsigned int>(brakeLeft)+1u);
    mBrakeLeft=(brakeLeft&1)!=0;
}

namespace AISteer { float GetDesiredSpeedToTarget(float,float); }
extern "C" float rsqrt(float);

#pragma inline_depth(0)
void AIActionHeadOnRam::GetSeekPosition(UMath::Vector3& seekPosition)
{
    AITarget* target=mIVehicleAI->GetTarget();
    const UMath::Vector3 targetPosition=target->GetPosition();
    const UMath::Vector3 velocity=target->GetLinearVelocity();
    UMath::Vector3 forward;
    if(!target->GetSimable()||target->GetSpeed()<1.388888955116272f)
        forward=target->GetDirection();
    else forward=velocity;
    PcNormalizeUMathVector3InPlace(forward);
    UMath::Vector3 right;
    right.x=forward.z;right.y=0.0f;right.z=-forward.x;
    PcNormalizeUMathVector3InPlace(right);
    const UMath::Vector3 offset=mIPursuitAI->GetInPositionOffset();
    seekPosition.x=static_cast<float>((static_cast<float>(right.x)*offset.x+
        static_cast<float>(forward.x)*offset.z)+targetPosition.x);
    seekPosition.y=static_cast<float>((static_cast<float>(right.y)*offset.x+
        static_cast<float>(forward.y)*offset.z)+targetPosition.y);
    seekPosition.z=static_cast<float>((static_cast<float>(right.z)*offset.x+
        static_cast<float>(forward.z)*offset.z)+targetPosition.z);
}
#pragma inline_depth()

float AIActionHeadOnRam::GetDesiredSpeed(UMath::Vector3& seekPosition)
{
    const UMath::Vector3 position=mIRigidBody->GetPosition();
    UMath::Vector3 forward;
    mIRigidBody->GetForwardVector(forward);
    AITarget* target=mIVehicleAI->GetTarget();
    const UMath::Vector3 targetDirection=target->GetDirection();
    const float targetSpeed=target->GetSpeed();
    UMath::Vector3 delta;
    delta.x=seekPosition.x-position.x;
    delta.y=seekPosition.y-position.y;
    delta.z=seekPosition.z-position.z;
    const float distance=PcNormalizeUMathVector3InPlace(delta);
    const float projected=static_cast<float>(((static_cast<float>(targetDirection.z)*delta.z+
        static_cast<float>(targetDirection.y)*delta.y)+static_cast<float>(delta.x)*targetDirection.x)*distance);
    return AISteer::GetDesiredSpeedToTarget(projected,targetSpeed);
}

void AIActionHeadOnRam::UpdateSeek(UMath::Vector3& seek,UMath::Vector3& seekPosition,float& distToSeekPos)
{
    const UMath::Vector3 position=mIRigidBody->GetPosition();
    UMath::Vector3 forward;
    mIRigidBody->GetForwardVector(forward);
    const UMath::Vector3 velocity=mIRigidBody->GetLinearVelocity();
    AITarget* target=mIVehicleAI->GetTarget();
    if(target->GetSimable()) target->GetSimable()->GetRigidBody()->GetLinearVelocity();
    rsqrt(static_cast<float>((static_cast<float>(velocity.z)*velocity.z+
        static_cast<float>(velocity.x)*velocity.x)+static_cast<float>(velocity.y)*velocity.y));
    const long double dx=static_cast<float>(position.x)-seekPosition.x;
    const long double dz=static_cast<float>(position.z)-seekPosition.z;
    distToSeekPos=rsqrt(static_cast<float>(dx*dx+dz*dz));
    const long double x=0.0L+seekPosition.x;
    const long double y=0.0L+seekPosition.y;
    const float z=static_cast<float>(0.0L+seekPosition.z);
    seek.x=static_cast<float>(x-position.x);
    seek.y=static_cast<float>(y-position.y);
    seek.z=static_cast<float>(static_cast<float>(z)-position.z);
}

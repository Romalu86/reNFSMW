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
class AIActionAirborne : public AIAction {
  public:
    AIActionAirborne(AIActionParams *params, float score);
    

    static AIAction *Construct(AIActionParams *params);

    // AIAction
    bool CanBeAttempted(float dT);

    bool IsFinished();

    void BeginAction(float dT);

    void FinishAction(float dT);

    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

  private:
    ISuspension *mISuspension;
    IInput *mIInput;
    ICollisionBody *mRBComplex;
    bool mIsAirborne;
    float mAirborneTimer;
};


void AIActionAirborne::BeginAction(float dT )
{

}


void AIActionAirborne::FinishAction(float dT )
{

}


AIAction* AIActionAirborne::Construct(AIActionParams* params)
{
    return new AIActionAirborne(params, 0.0f);
}


bool AIActionAirborne::CanBeAttempted(float dT)
{
    if (mISuspension && mIInput && mRBComplex && mRBComplex->IsModeling())
    {
        if (mIsAirborne)
        {
            mAirborneTimer += dT;
            if (mAirborneTimer > 1.5f)
                return true;
        }
        mIsAirborne = mISuspension->GetNumWheelsOnGround() == 0;
    }
    return false;
}


bool AIActionAirborne::IsFinished()
{
    return !mIsAirborne;
}


void AIActionAirborne::Update(float dT )
{
    mIInput->SetControlGas(0.0f);
    mIInput->SetControlBrake(0.0f);
    mIInput->SetControlSteering(0.0f);
    mIInput->SetControlSteeringVertical(0.0f);
    mIInput->SetControlHandBrake(0.0f);
    mIsAirborne = mISuspension->GetNumWheelsOnGround() == 0;
}

// Original global factory registration; compiler initializer receives no function credit.
AIAction::Prototype _AIActionAirborne(UCrc32("AIActionAirborne"), AIActionAirborne::Construct);

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/ISuspension.h"
void AIActionAirborne::OnBehaviorChange(const UCrc32& mechanic)
{
    const unsigned int key=mechanic.GetValue();
    if(key==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
    {
        GetOwner()->PcQueryInterface<ISuspension>(&mISuspension);
    }
    else if(key==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    }
    else if(key==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<ICollisionBody>(&mRBComplex);
    }
}

AIActionAirborne::AIActionAirborne(AIActionParams* params,float score)
    : AIAction(params,score),mIsAirborne(false),mAirborneTimer(0.0f)
{
    params->mOwner->PcQueryInterface<ISuspension>(&mISuspension);
    params->mOwner->PcQueryInterface<IInput>(&mIInput);
    params->mOwner->PcQueryInterface<ICollisionBody>(&mRBComplex);
}

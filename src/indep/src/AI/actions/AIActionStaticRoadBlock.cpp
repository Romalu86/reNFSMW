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
class AIActionStaticRoadBlock : public AIAction, public Debugable {
  public:
    static AIAction *Construct(AIActionParams *params);

    AIActionStaticRoadBlock(AIActionParams *params, float score);

    virtual void OnDebugDraw();

    // Virtuals
    // IUnknown
    

    // AIAction
    bool CanBeAttempted(float dT);

    bool IsFinished();

    void BeginAction(float dT);
    void FinishAction(float dT);
    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

  private:
    IVehicle *mIVehicle;
    IInput *mIInput;
};


bool AIActionStaticRoadBlock::IsFinished()
{
    return false;
}


void AIActionStaticRoadBlock::BeginAction(float dT )
{

}


void AIActionStaticRoadBlock::FinishAction(float dT )
{

}


AIAction* AIActionStaticRoadBlock::Construct(AIActionParams* params)
{
    return new AIActionStaticRoadBlock(params, 1.0f);
}


bool AIActionStaticRoadBlock::CanBeAttempted(float dT )
{
    if (!mIVehicle) return false;
    return mIInput ? true : false;
}


void AIActionStaticRoadBlock::Update(float dT )
{
    mIInput->SetControlGas(0.0f);
    mIInput->SetControlBrake(1.0f);
    mIInput->SetControlSteering(0.0f);
    mIInput->SetControlSteeringVertical(0.0f);
    mIInput->SetControlHandBrake(0.0f);
    mIInput->SetControlNOS(false);
}


void AIActionStaticRoadBlock::OnDebugDraw()
{

}

// Original global factory registration; compiler initializer receives no function credit.
AIAction::Prototype _AIActionStaticRoadBlock(UCrc32("AIActionStaticRoadBlock"), AIActionStaticRoadBlock::Construct);

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IINput.h"
void AIActionStaticRoadBlock::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    }
}

AIActionStaticRoadBlock::AIActionStaticRoadBlock(AIActionParams* params,float score)
    : AIAction(params,score)
{
    params->mOwner->PcQueryInterface<IVehicle>(&mIVehicle);
    params->mOwner->PcQueryInterface<IInput>(&mIInput);
}

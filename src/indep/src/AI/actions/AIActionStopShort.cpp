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
class AIActionStopShort : public AIAction {
  public:
    AIActionStopShort(AIActionParams *params, float score);
    

    static AIAction *Construct(AIActionParams *params);

    // AIAction
    bool CanBeAttempted(float dT);
    bool IsFinished();

    void BeginAction(float dT);

    void FinishAction(float dT);

    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

  private:
    IInput *mIInput;
    IPursuitAI *mPursuitAI;
};


bool AIActionStopShort::CanBeAttempted(float dT )
{
    return true;
}


void AIActionStopShort::BeginAction(float dT )
{

}


void AIActionStopShort::FinishAction(float dT )
{

}


AIAction* AIActionStopShort::Construct(AIActionParams* params)
{
    return new AIActionStopShort(params, 0.0f);
}


void AIActionStopShort::Update(float dT )
{
    mIInput->SetControlGas(0.0f);
    mIInput->SetControlBrake(1.0f);
    mIInput->SetControlSteering(0.0f);
    mIInput->SetControlSteeringVertical(0.0f);
    mIInput->SetControlHandBrake(1.0f);
    mIInput->SetControlNOS(false);
}


bool AIActionStopShort::IsFinished()
{
    return (!mPursuitAI->GetBreaker()) ? true : false;
}

// Original global factory registration; compiler initializer receives no function credit.
AIAction::Prototype _AIActionStopShort(UCrc32("AIActionStopShort"), AIActionStopShort::Construct);

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simables/IINput.h"
void AIActionStopShort::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_AI.GetHash32())
    {
        GetOwner()->PcQueryInterface<IPursuitAI>(&mPursuitAI);
    }
}

AIActionStopShort::AIActionStopShort(AIActionParams* params,float score)
    : AIAction(params,score)
{
    params->mOwner->PcQueryInterface<IInput>(&mIInput);
    params->mOwner->PcQueryInterface<IPursuitAI>(&mPursuitAI);
}

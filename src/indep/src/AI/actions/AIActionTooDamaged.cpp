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
class AIActionTooDamaged : public AIAction, public Debugable {
  public:
    AIActionTooDamaged(AIActionParams *params, float score);
    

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
    IVehicle *mIVehicle;
    IInput *mIInput;
};


bool AIActionTooDamaged::IsFinished()
{
    return false;
}


void AIActionTooDamaged::FinishAction(float dT )
{

}


AIAction* AIActionTooDamaged::Construct(AIActionParams* params)
{
    return new AIActionTooDamaged(params, 1.0f);
}


bool AIActionTooDamaged::CanBeAttempted(float dT )
{
    if (!mIVehicle) return false;
    if (!mIInput) return false;
    return mIVehicle->IsDestroyed();
}


void AIActionTooDamaged::Update(float dT )
{
    mIInput->SetControlGas(0.0f);
    mIInput->SetControlBrake(0.0f);
    mIInput->SetControlSteering(0.0f);
    mIInput->SetControlSteeringVertical(0.0f);
    mIInput->SetControlHandBrake(0.0f);
    if (!mIVehicle->InShock() && GetOwner()->GetRigidBody()->GetSpeedXZ() >= 2.5f)
        mIInput->SetControlBrake(0.25f);
}


void AIActionTooDamaged::OnDebugDraw()
{

}

// Original global factory registration; compiler initializer receives no function credit.
AIAction::Prototype _AIActionTooDamaged(UCrc32("AIActionTooDamaged"), AIActionTooDamaged::Construct);

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IINput.h"
void AIActionTooDamaged::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    }
}

void AIActionTooDamaged::BeginAction(float dT )
{
    IPursuitAI* pursuit;
    GetOwner()->PcQueryInterface<IPursuitAI>(&pursuit);
    if(pursuit) pursuit->EndPursuit();
}

AIActionTooDamaged::AIActionTooDamaged(AIActionParams* params,float score)
    : AIAction(params,score)
{
    params->mOwner->PcQueryInterface<IVehicle>(&mIVehicle);
    params->mOwner->PcQueryInterface<IInput>(&mIInput);
}

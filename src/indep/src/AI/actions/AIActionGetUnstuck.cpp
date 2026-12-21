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
struct AIActionGetUnstuck : public AIAction {
  public:
    AIActionGetUnstuck(AIActionParams *params, float score);
    

    static AIAction *Construct(AIActionParams *params);

    // AIAction
    bool CanBeAttempted(float dT);
    bool IsFinished();
    void BeginAction(float dT);
    void FinishAction(float dT);
    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

  private:
    UMath::Vector3 mStuckPos;
    float mStuckTimer;
    IInput *mIInput;
};


void AIActionGetUnstuck::BeginAction(float dT )
{

}


AIAction* AIActionGetUnstuck::Construct(AIActionParams* params)
{
    return new AIActionGetUnstuck(params, 1.0f);
}


void AIActionGetUnstuck::FinishAction(float dT )
{
    if (GetAI()->GetDriveToNav())
        GetAI()->ResetDriveToNav(SELECT_VALID_LANE);
}


bool AIActionGetUnstuck::IsFinished()
{
    return !GetAI()->GetReverseOverride();
}


void AIActionGetUnstuck::Update(float dT )
{
    GetAI()->SetDriveSpeed(15.0f);
    GetAI()->DoSteering();
    GetAI()->DoGasBrake();
}

// Original global factory registration; compiler initializer receives no function credit.
AIAction::Prototype _AIActionGetUnstuck(UCrc32("AIActionGetUnstuck"), AIActionGetUnstuck::Construct);

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IINput.h"
void AIActionGetUnstuck::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    }
}

AIActionGetUnstuck::AIActionGetUnstuck(AIActionParams* params,float score)
    : AIAction(params,score),mStuckTimer(0.0f)
{
    params->mOwner->PcQueryInterface<IInput>(&mIInput);
}

#include "../../Sim/SimTypes.h"

bool AIActionGetUnstuck::CanBeAttempted(float dT)
{
    if(!GetVehicle()||!GetAI()||!mIInput||GetAI()->GetReverseOverride()) return false;
    const UMath::Vector3 position=GetOwner()->GetPosition();
    if(!(mIInput->GetControls().fGas>=0.5f)
        &&!(mIInput->GetControls().fSteeringVertical>=0.5f))
    {
        mStuckTimer=0.0f;
        return false;
    }
    if(GetVehicle()->IsStaging()||mStuckTimer<=0.0f)
    {
        mStuckPos=position;
        mStuckTimer=dT;
        return false;
    }
    const float elapsed=static_cast<float>(dT)+mStuckTimer;
    mStuckTimer=static_cast<float>(elapsed);
    if(elapsed>=3.0f)
    {
        const float distance=PcDistanceUMathVector3(mStuckPos,position);
        mStuckTimer=0.0f;
        if(distance<3.0f)
        {
            GetAI()->SetReverseOverride(2.0f);
            mStuckTimer=0.0f;
            GetAI()->ResetDriveToNav(SELECT_CENTER_LANE);
            return true;
        }
    }
    return false;
}

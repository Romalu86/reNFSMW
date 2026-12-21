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
class AIActionStrafe : public AIAction {
  public:
    AIActionStrafe(AIActionParams *params, float score);
    

    static AIAction *Construct(AIActionParams *params);

    // AIAction
    bool CanBeAttempted(float dT);

    bool IsFinished();

    void BeginAction(float dT);

    void FinishAction(float dT);

    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

  private:
    void UpdateNavPos(UMath::Vector3 &dest, float lookAheadDistance);
};

AIActionStrafe::AIActionStrafe(AIActionParams* params,float score)
    : AIAction(params,score)
{
}


bool AIActionStrafe::CanBeAttempted(float dT )
{
    return false;
}


bool AIActionStrafe::IsFinished()
{
    return true;
}


void AIActionStrafe::OnBehaviorChange(const UCrc32& mechanic )
{

}


void AIActionStrafe::BeginAction(float dT )
{

}


void AIActionStrafe::FinishAction(float dT )
{

}


void AIActionStrafe::Update(float dT )
{

}


AIAction* AIActionStrafe::Construct(AIActionParams* params)
{
    return new AIActionStrafe(params, 0.0f);
}

// Original global factory registration; compiler initializer receives no function credit.
AIAction::Prototype _AIActionStrafe(UCrc32("AIActionStrafe"), AIActionStrafe::Construct);

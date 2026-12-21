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
class AIActionNone : public AIAction {
  public:
    AIActionNone(AIActionParams *params, float score);
    

    static AIAction *Construct(AIActionParams *params);

    bool CanBeAttempted(float dT);

    bool IsFinished();

    void BeginAction(float dT);

    void FinishAction(float dT);

    void Update(float dT);

    void OnBehaviorChange(const UCrc32 &mechanic);
};

AIActionNone::AIActionNone(AIActionParams* params,float score)
    : AIAction(params,score)
{
}


bool AIActionNone::CanBeAttempted(float dT )
{
    return false;
}


bool AIActionNone::IsFinished()
{
    return true;
}


void AIActionNone::OnBehaviorChange(const UCrc32& mechanic )
{

}


void AIActionNone::BeginAction(float dT )
{

}


void AIActionNone::FinishAction(float dT )
{

}


void AIActionNone::Update(float dT )
{

}


AIAction* AIActionNone::Construct(AIActionParams* params)
{
    return new AIActionNone(params, 0.0f);
}

// Original global factory registration; compiler initializer receives no function credit.
AIAction::Prototype _AIActionNone(UCrc32("AIActionNone"), AIActionNone::Construct);

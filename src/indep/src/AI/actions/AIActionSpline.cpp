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
class AIActionSpline : public AIAction {
  public:
    AIActionSpline(AIActionParams *params, float score);
    

    static AIAction *Construct(AIActionParams *params);

    // AIAction
    bool CanBeAttempted(float dT);

    bool IsFinished();

    void BeginAction(float dT);

    void FinishAction(float dT);

    void Update(float dT);

    void OnBehaviorChange(const UCrc32 &mechanic);
};

AIActionSpline::AIActionSpline(AIActionParams* params,float score)
    : AIAction(params,score)
{
}


bool AIActionSpline::CanBeAttempted(float dT )
{
    return false;
}


bool AIActionSpline::IsFinished()
{
    return true;
}


void AIActionSpline::OnBehaviorChange(const UCrc32& mechanic )
{

}


void AIActionSpline::BeginAction(float dT )
{

}


void AIActionSpline::FinishAction(float dT )
{

}


void AIActionSpline::Update(float dT )
{

}


AIAction* AIActionSpline::Construct(AIActionParams* params)
{
    return new AIActionSpline(params, 0.0f);
}

// Original global factory registration; compiler initializer receives no function credit.
AIAction::Prototype _AIActionSpline(UCrc32("AIActionSpline"), AIActionSpline::Construct);

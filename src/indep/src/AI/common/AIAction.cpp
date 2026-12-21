#include "../AIAction.h"


void performance_limiter::init(float speed)
{
    speed_limit = speed;
}

// Native x87 stages retain the intermediate register value after the store.
void performance_limiter::update(float speed, float maxspeed, float maxaccel, float dt)
{
    float currentNext;
    if (speed > 0.0f) {
        if (speed < speed_limit) {
            const float delta = static_cast<float>(speed_limit) - speed;
            const float t = 0.719999969005584716796875f * delta;
            float f = (t * t) * dt;
            if (1.0f < f) f = 1.0f;
            speed_limit = static_cast<float>(static_cast<float>(speed_limit) - delta * f);
        }
        currentNext = speed > speed_limit ? speed : speed_limit;
        currentNext += (maxaccel) * dt;
        speed_limit = static_cast<float>(currentNext);
    } else {
        if (speed > speed_limit) {
            const float delta = static_cast<float>(speed_limit) - speed;
            const float t = 0.719999969005584716796875f * delta;
            float f = (t * t) * dt;
            if (-1.0f > f) f = -1.0f;
            speed_limit = static_cast<float>(delta * f + speed_limit);
        }
        currentNext = speed < speed_limit ? speed : speed_limit;
        currentNext -= (maxaccel) * dt;
        speed_limit = static_cast<float>(currentNext);
        currentNext = -currentNext;
    }
    if (maxspeed < currentNext) currentNext = maxspeed;
    speed_limit = static_cast<float>(currentNext);
}

#include "../../interfaces/simables/ISimable.h"

AIAction::AIAction(AIActionParams* params,float score)
    : Sim::Object(0),mActionParams(*params),mActionNameCrc(0u),mScore(score)
{
    mActionParams.mOwner->PcQueryInterface<IVehicle>(&mVehicle);
    mActionParams.mOwner->PcQueryInterface<IVehicleAI>(&mAI);
}

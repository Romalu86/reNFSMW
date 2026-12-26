#include "EEnableAIPhysics.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/Iengine.h"

#include "../../Physics/Behavior.h"

#pragma optimize("w", on)
EEnableAIPhysics::EEnableAIPhysics(HSIMABLE vehicle,float speed,int enabled)
    : Event(32),fPcVehicleHandle(vehicle),fPcSpeed(speed),fPcEnabled(enabled)
{}
#pragma optimize("", on)

const char* EEnableAIPhysics::GetEventName() const
{
    return "EEnableAIPhysics";
}

EEnableAIPhysics::~EEnableAIPhysics()
{
    ISimable* simable=ISimable::FindInstance(fPcVehicleHandle);
    if(simable) {
        IVehicle* vehicle;
        simable->PcQueryInterface(&vehicle);
        if(vehicle) {
            if(fPcEnabled) {
                vehicle->SetBehaviorOverride(UCrc32(BEHAVIOR_MECHANIC_SUSPENSION.GetHash32()),
                                             UCrc32("SuspensionSimple"));
            } else {
                vehicle->RemoveBehaviorOverride(UCrc32(BEHAVIOR_MECHANIC_SUSPENSION.GetHash32()));
            }
            vehicle->CommitBehaviorOverrides();
            ISuspension* suspension=vehicle->PcQueryInterface<ISuspension>();
            if(suspension) suspension->MatchSpeed(fPcSpeed);
            IEngine* engine=vehicle->PcQueryInterface<IEngine>();
            if(engine) engine->MatchSpeed(fPcSpeed);
        }
    }
}

namespace {
struct EnableAIPhysicsEventParameters {
    unsigned int eventID;
    HSIMABLE vehicle;
    float speed;
    int enabled;
};

}

void EEnableAIPhysics_MakeEvent_Callback(const void* staticData)
{
    const EnableAIPhysicsEventParameters* data=static_cast<const EnableAIPhysicsEventParameters*>(staticData);
    new EEnableAIPhysics(data->vehicle,data->speed,data->enabled);
}

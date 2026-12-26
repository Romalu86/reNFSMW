#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../eaxsound/EAXCarState.hpp"

class WTrigger;
struct HSIMABLE__;
struct HMODEL__;
class GRuntimeInstance;
class IPlayer;
class GRacerInfo;
class GMarker;
class GMilestone;
namespace CARP { struct Trigger; struct CollisionObject; }
namespace Physics { struct Tunings; }
namespace UTL { namespace COM { class IUnknown; } }

class EPlayerTriggeredNOS : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
    };
    EPlayerTriggeredNOS(HSIMABLE__* phSimable);
    virtual ~EPlayerTriggeredNOS();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
};

#pragma optimize("w", on)
EPlayerTriggeredNOS::EPlayerTriggeredNOS(HSIMABLE__* phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EPlayerTriggeredNOS::GetEventName() const
{
    return "EPlayerTriggeredNOS";
}

void EPlayerTriggeredNOS_MakeEvent_Callback(const void* staticData)
{
    const EPlayerTriggeredNOS::StaticData* data = static_cast<const EPlayerTriggeredNOS::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EPlayerTriggeredNOS) + 15U) & ~15U;
    if (memory)
        ::new (memory) EPlayerTriggeredNOS(data->fhSimable);
}

EPlayerTriggeredNOS::~EPlayerTriggeredNOS()
{
    ISimable* simable=ISimable::FindInstance(fhSimable);
    if(simable && simable->GetPlayer()) {
        IEngine* engine=simable->PcQueryInterface<IEngine>();
        if(engine && engine->HasNOS() && engine->GetNOSCapacity()<=0.0f) {
            EAX_CarState* car_state=EAX_CarState::Find(simable->GetWorldID());
            if(car_state) car_state->SetNosEmptyFlag(true);
        }
    }
}

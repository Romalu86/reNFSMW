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

// Declaration names: PS2 type record 0x01218B24.
class EPlayerTriggeredNOS : public Event
{
public:
    // Original nested type record 0x01218B18.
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

// PC 0x00623C10; PS2 procedure 0x01218B54.
#pragma optimize("w", on)
EPlayerTriggeredNOS::EPlayerTriggeredNOS(HSIMABLE__* phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

// PC 0x00623C30; PS2 procedure 0x012193AC.
const char* EPlayerTriggeredNOS::GetEventName() const
{
    return "EPlayerTriggeredNOS";
}


// PC 0x0062F5E0; PS2 procedure 0x01219424.
void EPlayerTriggeredNOS_MakeEvent_Callback(const void* staticData)
{
    const EPlayerTriggeredNOS::StaticData* data = static_cast<const EPlayerTriggeredNOS::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EPlayerTriggeredNOS) + 15U) & ~15U;
    if (memory)
        ::new (memory) EPlayerTriggeredNOS(data->fhSimable);
}

// Native0063A940..0063AA0C; original own destructor01218C68.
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

#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IAI.h"
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../../Sim/SimEffect.h"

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

// Declaration names: PS2 type record 0x01235354.
class ETireBlown : public Event
{
public:
    // Original nested type record 0x01235348.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        unsigned int fIndex;
    };
    ETireBlown(HSIMABLE__* phSimable, unsigned int pIndex);
    virtual ~ETireBlown();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    unsigned int fIndex;
};

// PC 0x00625760; PS2 procedure 0x01235384.
#pragma optimize("w", on)
ETireBlown::ETireBlown(HSIMABLE__* phSimable, unsigned int pIndex)
    : Event(16),
      fhSimable(phSimable),
      fIndex(pIndex)
{
}
#pragma optimize("", on)

// PC 0x00625780; PS2 procedure 0x01235BF4.
const char* ETireBlown::GetEventName() const
{
    return "ETireBlown";
}


// PC 0x00632000; PS2 procedure 0x01235C6C.
void ETireBlown_MakeEvent_Callback(const void* staticData)
{
    const ETireBlown::StaticData* data = static_cast<const ETireBlown::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ETireBlown) + 15U) & ~15U;
    if (memory)
        ::new (memory) ETireBlown(data->fhSimable, data->fIndex);
}

// Native0063BAF0..0063BCB5; original own destructor012354A4.
ETireBlown::~ETireBlown()
{
    ISimable* isimable=ISimable::FindInstance(fhSimable);
    if(!isimable) return;
    ISuspension* suspension=isimable->PcQueryInterface<ISuspension>();
    if(!suspension) return;
    IVehicle* vehicle=isimable->PcQueryInterface<IVehicle>();
    if(!vehicle) return;
    IVehicleAI* vehicleAI=vehicle->PcQueryInterface<IVehicleAI>();
    if(vehicleAI)
    {
        IPursuit* ip=vehicleAI->GetPursuit();
        if(ip) ip->SpikesHit(vehicleAI);
    }
    const UMath::Vector3 position=suspension->GetWheelPos(fIndex);
    UMath::Vector3 direction;
    isimable->GetRigidBody()->GetUpVector(direction);
    Attrib::Instance effect(vehicle->GetVehicleAttributes().OnTireBlow(),0,0);
    const Attrib::Collection* participant=isimable->GetAttributes().GetConstCollection();
    const Attrib::Collection* effectCollection=effect.GetConstCollection();
    const unsigned int owner=isimable->GetWorldID();
    Sim::Effect::Fire(effectCollection,position,direction,owner,participant,0,0);
}

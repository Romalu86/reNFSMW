#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../generated/messages/MGamePlayMoment.h"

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

// Declaration names: PS2 type record 0x01235CD8.
class ETirePunctured : public Event
{
public:
    // Original nested type record 0x01235CCC.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        unsigned int fIndex;
    };
    ETirePunctured(HSIMABLE__* phSimable, unsigned int pIndex);
    virtual ~ETirePunctured();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    unsigned int fIndex;
};

// PC 0x00625790; PS2 procedure 0x01235D08.
#pragma optimize("w", on)
ETirePunctured::ETirePunctured(HSIMABLE__* phSimable, unsigned int pIndex)
    : Event(16),
      fhSimable(phSimable),
      fIndex(pIndex)
{
}
#pragma optimize("", on)

// PC 0x006257B0; PS2 procedure 0x012367B8.
const char* ETirePunctured::GetEventName() const
{
    return "ETirePunctured";
}


// PC 0x00632040; PS2 procedure 0x01236830.
void ETirePunctured_MakeEvent_Callback(const void* staticData)
{
    const ETirePunctured::StaticData* data = static_cast<const ETirePunctured::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ETirePunctured) + 15U) & ~15U;
    if (memory)
        ::new (memory) ETirePunctured(data->fhSimable, data->fIndex);
}

// Native0063BCC0..0063BE31; original own destructor01235E28.
ETirePunctured::~ETirePunctured()
{
    ISimable* isimable=ISimable::FindInstance(fhSimable);
    if(!isimable) return;
    ISuspension* suspension=isimable->PcQueryInterface<ISuspension>();
    if(!suspension || !isimable->IsPlayer()) return;
    const UMath::Vector3 position=suspension->GetWheelPos(fIndex);
    const UMath::Vector4 pos4=PcVector4FromVector3AndW(position,1.0f);
    const UCrc32 kind("TireBlo");
    MGamePlayMoment(pos4,UMath::Vector4::kZero,UMath::Vector4::kZero,
        reinterpret_cast<unsigned int>(fhSimable),0).Send(kind);
}

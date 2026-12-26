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

class ETirePunctured : public Event
{
public:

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

#pragma optimize("w", on)
ETirePunctured::ETirePunctured(HSIMABLE__* phSimable, unsigned int pIndex)
    : Event(16),
      fhSimable(phSimable),
      fIndex(pIndex)
{
}
#pragma optimize("", on)

const char* ETirePunctured::GetEventName() const
{
    return "ETirePunctured";
}

void ETirePunctured_MakeEvent_Callback(const void* staticData)
{
    const ETirePunctured::StaticData* data = static_cast<const ETirePunctured::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ETirePunctured) + 15U) & ~15U;
    if (memory)
        ::new (memory) ETirePunctured(data->fhSimable, data->fIndex);
}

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

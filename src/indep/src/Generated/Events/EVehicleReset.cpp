#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simentities/IEntity.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../Main/Event.h"
#include "../../../libs/support/utility/UMath.h"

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

// Declaration names: PS2 type record 0x012389E4.
class EVehicleReset : public Event
{
public:
    // Original nested type record 0x012389D8.
    struct StaticData : public Event::StaticData
    {
        unsigned int fhSimable;
        UMath::Vector3 fFrom;
        UMath::Vector3 fTo;
    };
    EVehicleReset(unsigned int phSimable, UMath::Vector3 pFrom, UMath::Vector3 pTo);
    virtual ~EVehicleReset();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
    UMath::Vector3 fFrom;
    UMath::Vector3 fTo;
};

// PC 0x006259A0; PS2 procedure 0x01238A14.
#pragma optimize("w", on)
EVehicleReset::EVehicleReset(unsigned int phSimable, UMath::Vector3 pFrom, UMath::Vector3 pTo)
    : Event(48),
      fhSimable(phSimable),
      fFrom(pFrom),
      fTo(pTo)
{
}
#pragma optimize("", on)

// PC 0x006259F0; PS2 procedure 0x01238F54.
const char* EVehicleReset::GetEventName() const
{
    return "EVehicleReset";
}


// PC 0x006321F0; PS2 procedure 0x01238FCC.
void EVehicleReset_MakeEvent_Callback(const void* staticData)
{
    const EVehicleReset::StaticData* data = static_cast<const EVehicleReset::StaticData*>(staticData);
    new (gCreationPoint) EVehicleReset(data->fhSimable, data->fFrom, data->fTo);
}

// R26 complete event executor; native 0063C150..0063C204.
EVehicleReset::~EVehicleReset()
{
    ISimable* isimable = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (isimable) {
        Sim::IEntity* entity = isimable->GetEntity();
        if (entity) {
            IPlayer* player;
            entity->PcQueryInterface<IPlayer>(&player);
            if (player && player->InGameBreaker())
                player->ToggleGameBreaker();
        }
    }
}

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

class EVehicleReset : public Event
{
public:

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

#pragma optimize("w", on)
EVehicleReset::EVehicleReset(unsigned int phSimable, UMath::Vector3 pFrom, UMath::Vector3 pTo)
    : Event(48),
      fhSimable(phSimable),
      fFrom(pFrom),
      fTo(pTo)
{
}
#pragma optimize("", on)

const char* EVehicleReset::GetEventName() const
{
    return "EVehicleReset";
}

void EVehicleReset_MakeEvent_Callback(const void* staticData)
{
    const EVehicleReset::StaticData* data = static_cast<const EVehicleReset::StaticData*>(staticData);
    new (gCreationPoint) EVehicleReset(data->fhSimable, data->fFrom, data->fTo);
}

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

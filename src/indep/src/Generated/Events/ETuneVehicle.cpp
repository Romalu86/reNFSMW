#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;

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

class ETuneVehicle : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        unsigned int fPlayer;
        const Physics::Tunings* fTunings;
    };
    ETuneVehicle(unsigned int pPlayer, const Physics::Tunings* pTunings);
    virtual ~ETuneVehicle();
    virtual const char* GetEventName() const;
private:
    unsigned int fPlayer;
    const Physics::Tunings* fTunings;
};

#pragma optimize("w", on)
ETuneVehicle::ETuneVehicle(unsigned int pPlayer, const Physics::Tunings* pTunings)
    : Event(16),
      fPlayer(pPlayer),
      fTunings(pTunings)
{
}
#pragma optimize("", on)

const char* ETuneVehicle::GetEventName() const
{
    return "ETuneVehicle";
}

void ETuneVehicle_MakeEvent_Callback(const void* staticData)
{
    const ETuneVehicle::StaticData* data = static_cast<const ETuneVehicle::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ETuneVehicle) + 15U) & ~15U;
    if (memory)
        ::new (memory) ETuneVehicle(data->fPlayer, data->fTunings);
}

ETuneVehicle::~ETuneVehicle()
{
    IPlayer* player = fPlayer == 0 ? IPlayer::First(PLAYER_LOCAL) : IPlayer::Last(PLAYER_LOCAL);
    if (player) {
        ISimable* simable = player->GetSimable();
        if (simable) {
            IVehicle* vehicle;
            simable->PcQueryInterface(&vehicle);
            if (vehicle)
                vehicle->SetTunings(*fTunings);
        }
    }
}

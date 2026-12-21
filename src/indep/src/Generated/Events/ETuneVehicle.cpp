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

// Declaration names: PS2 type record 0x0123722C.
class ETuneVehicle : public Event
{
public:
    // Original nested type record 0x01237220.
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

// PC 0x00625840; PS2 procedure 0x0123725C.
#pragma optimize("w", on)
ETuneVehicle::ETuneVehicle(unsigned int pPlayer, const Physics::Tunings* pTunings)
    : Event(16),
      fPlayer(pPlayer),
      fTunings(pTunings)
{
}
#pragma optimize("", on)

// PC 0x00625860; PS2 procedure 0x01237574.
const char* ETuneVehicle::GetEventName() const
{
    return "ETuneVehicle";
}


// PC 0x00632120; PS2 procedure 0x012375EC.
void ETuneVehicle_MakeEvent_Callback(const void* staticData)
{
    const ETuneVehicle::StaticData* data = static_cast<const ETuneVehicle::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ETuneVehicle) + 15U) & ~15U;
    if (memory)
        ::new (memory) ETuneVehicle(data->fPlayer, data->fTunings);
}

// R26 complete event executor; actual native destructor 006424E0..0064257D.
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

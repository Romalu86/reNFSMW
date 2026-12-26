#include "../../Identifiers/Events.hpp"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../interfaces/simables/IINput.h"
#include "../../world/OnlineManager.hpp"
#include "../../sim/simulation.h"
#include "../Messages/MNotifyVehicleDestroyed.h"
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

class EVehicleDestroyed : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
    };
    EVehicleDestroyed(HSIMABLE__* phSimable);
    virtual ~EVehicleDestroyed();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
};

#pragma optimize("w", on)
EVehicleDestroyed::EVehicleDestroyed(HSIMABLE__* phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EVehicleDestroyed::GetEventName() const
{
    return "EVehicleDestroyed";
}

void EVehicleDestroyed_MakeEvent_Callback(const void* staticData)
{
    const EVehicleDestroyed::StaticData* data = static_cast<const EVehicleDestroyed::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EVehicleDestroyed) + 15U) & ~15U;
    if (memory)
        ::new (memory) EVehicleDestroyed(data->fhSimable);
}

EVehicleDestroyed::~EVehicleDestroyed()
{
    if (fhSimable)
        if (ISimable* simable=ISimable::FindInstance(fhSimable))
        {
            if (IPlayer* player=simable->GetPlayer())
            {
                if (!player->PcIsLocalPlayer()) return;
                if (player->InGameBreaker()) player->ToggleGameBreaker();
            }
            MNotifyVehicleDestroyed(simable->GetInstanceHandle()).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
            GRacerInfo* racer=GRaceStatus::Get().GetRacerInfo(simable);
            if (racer) racer->TotalVehicle();
            if (IInputPlayer* input=simable->PcQueryInterface<IInputPlayer>()) input->BlockInput(true);
            GRaceStatus::Get().PcUpdateAdaptiveOutcome(1,simable);
            if (TheOnlineManager.IsOnlineRace())
                TheOnlineManager.FinishDriver(racer->GetIndex(),racer->GetRanking(),false,9);
            if (Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN && simable->IsPlayer())
                new EShowRaceOverMessage(simable->GetPlayer());
        }
}

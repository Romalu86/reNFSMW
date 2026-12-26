#include "../../Identifiers/Events.hpp"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../interfaces/simables/IINput.h"
#include "../../world/OnlineManager.hpp"
#include "../../sim/simulation.h"
#include "../Messages/MNotifyEngineBlown.h"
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

class EEngineBlown : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
    };
    EEngineBlown(HSIMABLE__* phSimable);
    virtual ~EEngineBlown();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
};

#pragma optimize("w", on)
EEngineBlown::EEngineBlown(HSIMABLE__* phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EEngineBlown::GetEventName() const
{
    return "EEngineBlown";
}

void EEngineBlown_MakeEvent_Callback(const void* staticData)
{
    const EEngineBlown::StaticData* data = static_cast<const EEngineBlown::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEngineBlown) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEngineBlown(data->fhSimable);
}

EEngineBlown::~EEngineBlown()
{
    if (fhSimable)
        if (ISimable* simable=ISimable::FindInstance(fhSimable))
        {
            GRacerInfo* racer=GRaceStatus::Get().GetRacerInfo(simable);
            if (racer) racer->BlowEngine();
            MNotifyEngineBlown(simable->GetInstanceHandle()).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
            if (IPlayer* player=simable->GetPlayer())
                if (player->InGameBreaker()) player->ToggleGameBreaker();
            if (IInputPlayer* input=simable->PcQueryInterface<IInputPlayer>()) input->BlockInput(true);
            GRaceStatus::Get().PcUpdateAdaptiveOutcome(0,simable);
            if (TheOnlineManager.IsOnlineRace())
                TheOnlineManager.FinishDriver(racer->GetIndex(),racer->GetRanking(),false,8);
            if (Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN && simable->IsPlayer())
                new EShowRaceOverMessage(simable->GetPlayer());
        }
}

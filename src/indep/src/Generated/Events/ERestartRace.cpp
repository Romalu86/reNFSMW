#include "../../Identifiers/Events.hpp"
#include "../../interfaces/simactivities/IGameState.h"
#include "../../interfaces/simactivities/ITrafficMgr.h"
#include "../../World/VisualTreatment.h"
#include "../../Camera/ICE/ICEManager.hpp"
void World_RestoreProps();
void CleanParticlesOnRaceRestart();
void KillSkidsOnRaceRestart();
void ResetCameraShakers();
void CameraMoverRestartRace();
#include "../../Main/Event.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../eaxsound/eaxsound.hpp"
#include "../../frontend/hud/FEPkg_Hud.hpp"
#include "../../generated/messages/MRestartRace.h"

#include "../../Main/Event.h"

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

const char* ERestartRace::GetEventName() const
{
    return "ERestartRace";
}

void ERestartRace_MakeEvent_Callback(const void* staticData )
{
    new (static_cast<int>(sizeof(ERestartRace))) ERestartRace();
}

#pragma optimize("w", on)
ERestartRace::ERestartRace()
    : Event(16)
{
    if (GRaceStatus::Exists() && GRaceStatus::Get().GetActivelyRacing()
        && (!GRaceStatus::Get().GetRaceParameters() || static_cast<int>(GRaceStatus::Get().GetRaceType())!=8))
        g_pEAXSound->ReStartRace(true);
    else
        g_pEAXSound->ReStartRace(false);
    GRaceStatus::Get().PcUpdateAdaptiveOutcome(5,0);
    FEngHud::bIsRestartingRace=true;
    MRestartRace().Send(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
    new (static_cast<int>(sizeof(EFadeScreenOn))) EFadeScreenOn(false);
}
#pragma optimize("", on)

ERestartRace::~ERestartRace()
{
    World_RestoreProps();
    CleanParticlesOnRaceRestart();
    KillSkidsOnRaceRestart();
    if (IVisualTreatment::Get()) IVisualTreatment::Get()->Reset();
    if (IGameState::Get()) IGameState::Get()->RaceReset();
    if (ITrafficMgr::Get()) ITrafficMgr::Get()->FlushAllTraffic(true);
    ResetCameraShakers();
    CameraMoverRestartRace();
    void (ICEManager::*setCamera)(const char*, const char*) = &ICEManager::SetGenericCameraToPlay;
    (TheICEManager.*setCamera)("","");
}

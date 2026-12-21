#include "../Main/Event.h"
#include "../interfaces/simactivities/ITrafficMgr.h"
#include "../world/VisualTreatment.h"
#include "../eaxsound/EAXSound.hpp"
#define LUA_GAME_MESSAGE_CTOR __declspec(noinline)
#include "../Generated/Messages/MAIEngineRev.h"
#undef LUA_GAME_MESSAGE_CTOR
#include "../Sim/SimTypes.h"
#include "../interfaces/simables/IEngineDamage.h"
#include "../interfaces/simables/IArticulatedVehicle.h"
#include "../interfaces/simables/IAI.h"
#include "../Gameplay/GSpeedTrap.h"
#include "../Main/EventSequencer.h"
#include "../Sim/Simulation.h"
#include "../misc/Joylog.hpp"
#include "../world/OnlineManager.hpp"
#include "../interfaces/IFengHud.h"
#include "../Generated/Messages/MNISComplete.h"
#include "../Generated/Messages/MFlowReadyForOutro.h"
#include "../generated/messages/MGamePlayMoment.h"
#include "../frontend/FEManager.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../interfaces/simentities/IPlayer.h"
#include "../interfaces/simactivities/ICopMgr.h"
#include "../interfaces/simables/IVehicle.h"
#define LUA_GAME_MESSAGE_CTOR __declspec(noinline)
#include "../Generated/Messages/MForcePursuitStart.h"
#undef LUA_GAME_MESSAGE_CTOR
#include "../Generated/Messages/MJackKnife.h"
#define LUA_GAME_MESSAGE_CTOR __declspec(noinline)
#include "../Generated/Messages/MSetTrafficSpeed.h"
#undef LUA_GAME_MESSAGE_CTOR
#include "../Gameplay/GActivity.h"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simables/IRigidBody.h"
#include "../Generated/Messages/MNotifyRacePlacement.h"
#include "../Gameplay/GCharacter.h"
#include "../Gameplay/GTrigger.h"
#include "../Gameplay/GRaceDatabase.h"
#include "../Gameplay/GRaceStatus.h"
#include "../Gameplay/GManager.h"
#include "../Generated/Messages/MSetCopsEnabled.h"
#include "../Generated/Messages/MNotifyChallengePassed.h"
#include "../Generated/Messages/MNotifyFinished.h"
#include "UMath.h"
#include "bMath.hpp"
#include "Event.h"
#include "../frontend/menuscreens/common/FEAnyMovieScreen.hpp"
#include "../Generated/Events/EPlayRaceMovie.h"
#include "../Generated/Messages/MNotifyMovieFinished.h"
#include "../Generated/Messages/MNotifySpeedTrap.h"
#include "../frontend/menuscreens/ingame/PhotoFinish.hpp"
#include "../frontend/fenginterfaces/FEngInterface.hpp"
#include "../frontend/hud/FEPkg_Hud.hpp"
#include "../Gameplay/GMarker.h"
#include "../world/WRoadNetwork.h"
#include "../world/TrackStreamer.hpp"
#include "../physics/PhysicsInfo.hpp"
#include "../generated/attribsys/classes/pvehicle.h"
#include "../interfaces/simentities/IOnlinePlayer.h"
#include "../AI/AITarget.h"
#include "../Generated/Messages/MControlPathfinder.h"
#include "../speech/SoundAI.h"

namespace Sim { float GetTime(); }
enum SpeechModuleIndex;
namespace Speech {
class Manager { public: static bool IsPlaying(SpeechModuleIndex module); };
}
class WorldMap { public: static void ClearGPSing(); static void SetGPSing(GIcon* icon); };
void GPS_Disengage();
void SetOverRideRainIntensity(float intensity);

// Original dependencies that are still outside this source package.
int Game_GetRacerIndex(ISimable* simable);
void Game_AwardPoints(ISimable* simable, float points);
void FE_ShowPostRaceScreen(bool won);

void Game_SetCopsEnabled(bool enabled)
{
    MSetCopsEnabled(enabled).Post(UCrc32("AICopManager"));
}

void Game_ChallengeCompleted()
{
    MNotifyChallengePassed("").Post(UCrc32(0x20D60DBFu));
}

void Game_NotifyFinished(GRuntimeInstance* activityInstance)
{
    MNotifyFinished(activityInstance).Post(UCrc32(0x20D60DBFu));
}

// PC 006048A0.
void Activity_Run(GRuntimeInstance* activityInstance)
{
    GActivity* activity = static_cast<GActivity*>(activityInstance);
    GRaceParameters* race = GRaceDatabase::Get().GetRaceFromActivity(activity);
    if (race)
        race->BlockUntilLoaded();
    activity->Reset();
    activity->Run();
}

// PC 006048D0.
void Activity_Suspend(GRuntimeInstance* activityInstance)
{
    static_cast<GActivity*>(activityInstance)->Suspend();
}

// PC 00604A00.
bool Audio_IsCopSpeechPlaying()
{
    return Speech::Manager::IsPlaying(static_cast<SpeechModuleIndex>(1));
}

// PC 00604A10.
int Bin_GetNumChallengesPassed(int binIndex)
{
    GRaceBin* bin = GRaceDatabase::Get().GetBinNumber(binIndex);
    return bin ? bin->GetCompletedChallenges() : 0;
}

// PC 00604A30.
int Bin_GetNumRacesWon(int binIndex)
{
    GRaceBin* bin = GRaceDatabase::Get().GetBinNumber(binIndex);
    return bin ? bin->GetAwardedRaceWins() : 0;
}

// PC 00604B50. The original release body performs the attribute lookup only.
void MiniMap_AddEngagedRace(GRuntimeInstance* engageTriggerInstance)
{
    if (!engageTriggerInstance->GetAttributePointer(0x9F743A0Eu, 0))
        Attrib::DefaultDataArea(12);
}

// PCs 00604C60, 00604C90 and 00604CA0 contain only RET in the input EXE.
void Movie_PlayHackE3FMV() {}
void Demo_SetRaceCompleteForFE(GRuntimeInstance*) {}
void Demo_StorePursuitRepForFE(GRuntimeInstance*) {}

// PC 00604CB0.
int Math_RandomInt(int range)
{
    return static_cast<int>(bRandom(range) + 1u);
}

// PC 00604CC0. The value comes from the PC body, independently of PS2.
bool Platform_IsNextGen()
{
    return true;
}

// PC 00604CD0.
float Game_GetSimTime()
{
    const float time = Sim::GetTime();
    return time;
}

// PC 00604D10.
void Game_ResetTrigger(GRuntimeInstance* trigger)
{
    if (trigger)
        static_cast<GTrigger*>(trigger)->Reset();
}

// PC 00604D40.
void Game_SpawnCharacter(GRuntimeInstance* characterInst, GRuntimeInstance* spawnMarker,
                         GRuntimeInstance* targetMarker, float initialSpeed)
{
    if (spawnMarker && characterInst) {
        UMath::Vector3 position;
        UMath::Vector3 direction;
        if (spawnMarker->GetPosition(position) && spawnMarker->GetDirection(direction))
            static_cast<GCharacter*>(characterInst)->Spawn(position, direction,
                reinterpret_cast<GMarker*>(targetMarker), initialSpeed);
    }
}

// PC 00604DA0.
void Game_UnspawnCharacter(GRuntimeInstance* characterInst)
{
    static_cast<GCharacter*>(characterInst)->UnspawnWhenOffscreen();
}

// PC 00604DB0. The release executable discards the returned racer reference.
void Game_SetRacerLapsLeft(int racer, int)
{
    GRaceStatus::Get().GetRacerInfo(racer - 1);
}

// PC 00604DE0.
GRuntimeInstance* Game_GetRacerCharacter(int racerLuaIndex)
{
    return GRaceStatus::Get().GetRacerInfo(racerLuaIndex - 1).GetGameCharacter();
}

// PC 00604E00.
int Game_GetNumRacers()
{
    return GRaceStatus::Get().GetRacerCount();
}

// PC 00604E90.
void Game_SaveStartPositions()
{
    for (int index = 0; index < GRaceStatus::Get().GetRacerCount(); ++index)
        GRaceStatus::Get().GetRacerInfo(index).SaveStartPosition();
}

// PC 00604ED0.
void Game_SetRaceActivity(GRuntimeInstance* raceActivity)
{
    GRaceStatus::Get().SetRaceActivity(static_cast<GActivity*>(raceActivity));
}

// PC 00604EF0.
void Game_StartRaceTimers()
{
    GRaceStatus::Get().StartMasterTimer();
    for (int index = 0; index < GRaceStatus::Get().GetRacerCount(); ++index)
        GRaceStatus::Get().GetRacerInfo(index).StartRace();
}

// PC 00605020: the original release body is empty.
void Game_HideRaceOverSummary() {}

// PC 00605170.
bool Game_IsRaceUnlocked(GRuntimeInstance* activityInstance)
{
    if (!activityInstance)
        return false;
    GRaceParameters* race = GRaceDatabase::Get().GetRaceFromActivity(static_cast<GActivity*>(activityInstance));
    if (!race)
        return false;
    GRaceDatabase& database = GRaceDatabase::Get();
    const unsigned int eventHash = race->GetEventHash();
    return database.CheckRaceScoreFlags(eventHash,
        static_cast<GRaceDatabase::ScoreFlags>(8));
}

// PC 006051B0.
bool Game_IsRaceCompleted(GRuntimeInstance* activityInstance)
{
    if (!activityInstance)
        return false;
    GRaceParameters* race = GRaceDatabase::Get().GetRaceFromActivity(static_cast<GActivity*>(activityInstance));
    if (!race)
        return false;
    GRaceDatabase& database = GRaceDatabase::Get();
    const unsigned int eventHash = race->GetEventHash();
    return database.CheckRaceScoreFlags(eventHash,
        static_cast<GRaceDatabase::ScoreFlags>(2));
}

// PC 006051F0.
bool Game_AllRacersDone()
{
    for (int index = 0; index < GRaceStatus::Get().GetRacerCount(); ++index) {
        const GRacerInfo& racer = GRaceStatus::Get().GetRacerInfo(index);
        if (!racer.IsFinishedRacing() && !racer.GetIsKnockedOut() &&
            !racer.GetIsTotalled() && !racer.GetIsEngineBlown() && !racer.GetIsBusted())
            return false;
    }
    return true;
}

// PC 00605300.
void Game_SetTimer(const char* name, float interval)
{
    GManager::Get().SetTimer(name, interval);
}

// PC 00605320.
void Game_KillTimer(const char* name)
{
    GManager::Get().KillTimer(name);
}

// PC 00605340.
void Game_ShowGPS(bool show)
{
    if (!show) {
        GPS_Disengage();
        WorldMap::ClearGPSing();
    }
}

// PC 00605410: the original release body contains only RET.
void Debug_Assert(bool, const char*) {}

// PC 006054A0. The input EXE reduces the clamped probability to -1 or 0.
void Game_SetChanceOfRain(float chance)
{
    float limited;
    limited = chance<1.0f ? chance : 1.0f;
    if (0.0f>limited) limited=0.0f;
    chance = -1.0f;
    if (!(limited < 0.01f)) chance=0.0f;
    SetOverRideRainIntensity(chance);
}

// PC 00605550: the original release body contains only RET.
void Game_IntroduceRival() {}

// PC 00605610.
bool Game_IsCareerMode()
{
    if (GRaceStatus::Exists()) {
        const GRace::Context context = GRaceStatus::Get().GetRaceContext();
        return static_cast<int>(context) == 2;
    }
    return false;
}

// PC 00605640.
bool Game_AllowEngageEvents()
{
    return GManager::Get().GetAllowEngageEvents();
}

// PC 00605650.
bool Game_AllowMenuGates()
{
    return GManager::Get().GetAllowMenuGates();
}

// PC 00605660.
bool Game_AllowEngageSafehouse()
{
    return GManager::Get().GetAllowEngageSafehouse();
}

// PC 00611540.
void Game_DetachCameraFromRacer(ISimable* simable)
{
    if (simable) {
        const int racerIndex = Game_GetRacerIndex(simable) - 1;
        GRaceStatus::Get().GetRacerInfo(racerIndex).DetachCamera();
    }
}

// PC 0060E200.
void Game_ChallengeComplete(ISimable* simable)
{
    if (simable) {
        const int racerIndex = Game_GetRacerIndex(simable) - 1;
        GRaceStatus::Get().GetRacerInfo(racerIndex).ChallengeComplete();
    }
}

// PC 00612130: original named tail call.
void Game_AwardCash(ISimable* simable, float cashAmount)
{
    Game_AwardPoints(simable, cashAmount);
}

// PCs 0060E230 and 0060E240: original named forwarding functions.
void FE_ShowLosingPostRaceScreen()
{
    FE_ShowPostRaceScreen(false);
}
void FE_ShowWinningPostRaceScreen()
{
    FE_ShowPostRaceScreen(true);
}

// Declaration shared verbatim with the original generated event translation unit.
class EEnterEngagableTrigger : public Event
{
public:
    // Original nested type record 0x011FDA58.
    struct StaticData : public Event::StaticData
    {
        GRuntimeInstance* fRaceActivity;
    };
    EEnterEngagableTrigger(GRuntimeInstance* pRaceActivity);
    virtual ~EEnterEngagableTrigger();
    virtual const char* GetEventName() const;
private:
    GRuntimeInstance* fRaceActivity;
};


// Declaration shared verbatim with the original generated event translation unit.
class EExitEngagableTrigger : public Event
{
public:
    // Original nested type record 0x011FE01C.
    struct StaticData : public Event::StaticData
    {
        GRuntimeInstance* fRaceActivity;
    };
    EExitEngagableTrigger(GRuntimeInstance* pRaceActivity);
    virtual ~EExitEngagableTrigger();
    virtual const char* GetEventName() const;
private:
    GRuntimeInstance* fRaceActivity;
};


// PC 00604F80.
void Game_EnterEngagableTrigger(GRuntimeInstance* raceActivity)
{
    new EEnterEngagableTrigger(raceActivity);
}

// PC 00604FD0.
void Game_ExitEngagableTrigger(GRuntimeInstance* raceActivity)
{
    new EExitEngagableTrigger(raceActivity);
}

// PC 0060DAE0. Null simables participate in the comparison, as in the input EXE.
int Game_GetRacerIndex(ISimable* simable)
{
    for (int index = 0; index < GRaceStatus::Get().GetRacerCount(); ++index)
        if (GRaceStatus::Get().GetRacerInfo(index).GetSimable() == simable)
            return index + 1;
    return -1;
}

// PC 0060DB60.
ISimable* Game_GetRacerElement(int racerLuaIndex)
{
    return GRaceStatus::Get().GetRacerInfo(racerLuaIndex - 1).GetSimable();
}

// PC 00604E40.
bool Game_IsActiveMenuGate(GRuntimeInstance* triggerInstance)
{
    if (!triggerInstance || (!triggerInstance->GetFlag(0x8000) && !triggerInstance->GetFlag(0x2000) &&
                      !triggerInstance->GetFlag(0x4000)))
        return false;
    GIcon* icon = static_cast<GTrigger*>(triggerInstance)->GetIcon();
    if (icon && GManager::Get().GetIsIconVisible(icon)) return true;
    return false;
}

// PC 006117F0. The input body has no null-simable guard.
void Game_NotifyCheckpointReached(ISimable* simable, int checkIndex)
{
    const int racerIndex = Game_GetRacerIndex(simable) - 1;
    GRacerInfo& racer = GRaceStatus::Get().GetRacerInfo(racerIndex);
    const float time = racer.GetCheckTime();
    GRaceStatus::Get().SetCheckpointTime(racer.GetLapsCompleted(), checkIndex, racerIndex, time);
    racer.StartCheckpoint(checkIndex);
}

float rsqrt(float value);


float Game_GetSimableSpeedKmh(ISimable* simable)
{
    if (simable)
    {
        IRigidBody* body = simable->GetRigidBody();
        if (body) return body->GetSpeed() * 3.6f;
    }
    return 0.0f;
}


float Game_SimableAngle(ISimable* simable, GRuntimeInstance* target)
{
    if (simable && target)
    {
        IRigidBody* body = simable->GetRigidBody();
        if (body)
        {
            UMath::Vector3 forward, direction;
            body->GetForwardVector(forward);
            target->GetDirection(direction);
            return direction.y * forward.y + forward.x * direction.x + forward.z * direction.z;
        }
    }
    return 0.0f;
}


float Game_SimableDistance(ISimable* simable, GRuntimeInstance* instance)
{
    if (simable && instance)
    {
        UMath::Vector3 position = simable->GetPosition();
        UMath::Vector3 target;
        instance->GetPosition(target);
        float x = position.x - target.x;
        float y = position.y - target.y;
        float z = position.z - target.z;
        float square = (z * z + x * x) + y * y;
        return rsqrt(square);
    }
    return 0.0f;
}


void Game_NotifyRacePlacement(GRuntimeInstance* raceActivity, ISimable* simable, int placing)
{
    MNotifyRacePlacement(raceActivity, simable->GetInstanceHandle(), placing)
        .Post(UCrc32(0x20D60DBFu));
}

class EKnockoutRacer : public Event
{
public:
    // Original nested type record 0x01206074.
    struct StaticData : public Event::StaticData
    {
        GRacerInfo* fRacer;
    };
    EKnockoutRacer(GRacerInfo* pRacer);
    virtual ~EKnockoutRacer();
    virtual const char* GetEventName() const;
private:
    GRacerInfo* fRacer;
};

void Game_KnockoutRacer(ISimable* simable);


void Game_NotifyLapFinished(ISimable* simable, int lapIndexOneBased)
{
    int index = Game_GetRacerIndex(simable) - 1;
    GRaceStatus& status = GRaceStatus::Get();
    GRacerInfo& racer = status.GetRacerInfo(index);
    const float time = racer.GetLapTime();
    const int laps = racer.GetLapsCompleted();
    status.SetLapTime(laps, index, time);
    racer.StartLap(lapIndexOneBased + 1);
    GRaceStatus::Get().CalculateRankings();
    if (GRaceStatus::IsKnockoutRace())
    {
        int knockouts = status.GetRaceParameters()->GetKnockoutsPerLap();
        int remaining = status.GetRaceParameters()->GetNumOpponents() + 1 - knockouts * lapIndexOneBased;
        int finished = 0;
        for (int racerIndex = 0; racerIndex < status.GetRacerCount(); ++racerIndex)
            if (status.GetRacerInfo(racerIndex).GetLapsCompleted() >= lapIndexOneBased) ++finished;
        if (finished == remaining)
            for (int racerIndex = 0; racerIndex < status.GetRacerCount(); ++racerIndex)
            {
                GRacerInfo& other = status.GetRacerInfo(racerIndex);
                if (!other.GetIsKnockedOut() && other.GetLapsCompleted() < lapIndexOneBased)
                {
                    Game_KnockoutRacer(other.GetSimable());
                    new EKnockoutRacer(&other);
                }
            }
    }
}


void Game_SpawnCop(GRuntimeInstance* spawnMarker, const char* vehicleName, bool inPursuit, bool roadblock)
{
    UMath::Vector3 position, direction;
    if (spawnMarker && vehicleName && spawnMarker->GetPosition(position) && spawnMarker->GetDirection(direction)) {
        ICopMgr::Get()->LockoutCops(false);
        ICopMgr::Get()->SpawnCop(position, direction, vehicleName, inPursuit, roadblock);
    }
}


void Game_NoNewPursuitsOrCops()
{
    if (ICopMgr::Exists())
        ICopMgr::Get()->NoNewPursuitsOrCops();
}


void Game_ForcePursuitStart(int minHeatLevel)
{
    ICopMgr::Get()->LockoutCops(false);
    MForcePursuitStart(minHeatLevel).Post(UCrc32("AICopManager"));
}


void Game_ResetCopsForRestart()
{
    if (ICopMgr::Exists())
        ICopMgr::Get()->ResetCopsForRestart(true);
}


void Game_JackKnife(GRuntimeInstance* characterInst)
{
    GCharacter* character = static_cast<GCharacter*>(characterInst);
    IVehicle* vehicle = character->GetSpawnedVehicle();
    if (vehicle) {
        MJackKnife msg;
        msg.SetID(vehicle->GetSimable()->GetWorldID());
        msg.Post(UCrc32("AIAction"));
    }
}


void Game_SetTrafficSpeed(GRuntimeInstance* characterInst, float speedDefault, float speedHighway)
{
    IVehicle* vehicle = static_cast<GCharacter*>(characterInst)->GetSpawnedVehicle();
    if (vehicle) {
        MSetTrafficSpeed message(speedDefault, speedHighway, 1);
        message.SetID(vehicle->GetSimable()->GetWorldID());
        message.Post(UCrc32("AIAction"));
    }
}









void SetTimeOfDay(float);

#pragma bss_seg(push, ".bss$754")
static bool kPrintScriptMessages; // Native zero-filled BSS91E0DC; original raw01190EDC.
#pragma bss_seg(pop)


void Debug_Print(const char* message ) { (void)*static_cast<volatile const bool*>(&kPrintScriptMessages); }


void Debug_PrintInstance(GRuntimeInstance* inst ) { (void)*static_cast<volatile const bool*>(&kPrintScriptMessages); }


bool Game_IsOnlineGame() { return FEDatabase->IsOnlineMode(); }


bool Game_IsLANGame() { return FEDatabase->IsLANMode(); }


void Game_SetHasRapSheet() { FEDatabase->GetCareerSettings()->SetHasRapSheet(); }


void Game_ShowPauseMenu() { new EPause(0,0,0); }


void Game_DoFade() { new EFadeScreenOn(false); }


void Game_JumpToCarLot() { SetTimeOfDay(0.0f); new EQuitToFE(GARAGETYPE_CAR_LOT,"Car_Select.fng"); }


void Game_JumpToSafeHouse() { new EQuitToFE(GARAGETYPE_CAREER_SAFEHOUSE,"MainMenu_Sub.fng"); }

const char* PcGetAnyMoviePackage();
extern int SkipFE;

void Game_DoSafeHouseIntro(GRuntimeInstance* respawnMarker)
{
    if (respawnMarker)
    {
        unsigned int markerKey = respawnMarker->GetCollection();
        GManager::Get().SetFreeRoamStartMarker(markerKey);
        GManager::Get().alternateFreeRoamStartMarker = markerKey;
        GManager::Get().useAlternateFreeRoamStartMarker = true;
    }
    CareerSettings* career = FEDatabase->GetCareerSettings();
    career->CurrentBin = 16;
    FEAnyMovieScreen::PlaySafehouseIntroMovie();
    SetTimeOfDay(0.0f);
    new EQuitToFE(static_cast<eGarageType>(2), PcGetAnyMoviePackage());
}

void Game_DoZoneMenuAction(GRuntimeInstance* zoneTrigger)
{
    IMenuZoneTrigger* menu;
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    if (!player)
        return;
    unsigned int markerKey = zoneTrigger->RespawnMarker().GetCollectionKey();
    GManager::Get().SetFreeRoamStartMarker(markerKey);
    IHud* hud = player->GetHud();
    if (hud)
        if (hud->PcQueryInterface(&menu))
        {
            if (menu->IsType("safehouse"))
                GManager::Get().alternateFreeRoamStartMarker = markerKey;
            menu->RequestDoAction();
        }
}

void Game_WarpToMarkerWhenRoaming(GRuntimeInstance* marker)
{
    if (marker) {
        GRaceStatus& status = GRaceStatus::Get();
        status.mPendingRoamingWarpMarkerKey = marker->GetCollection();
    }
}

void PlaceSplitScreenRacersAtStart()
{
    GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
    UMath::Vector3 startPosition;
    UMath::Vector3 startDirection;
    race->GetStartPosition(startPosition);
    race->GetStartDirection(startDirection);
    WRoadNav road;
    road.SetNavType(WRoadNav::kTypeDirection);
    road.SetPathType(WRoadNav::kPathPlayer);
    road.SetLaneType(WRoadNav::kLaneAny);
    road.InitAtPoint(startPosition, startDirection, false, 1.0f);
    road.SnapToSelectableLane();
    int leftLanes = 0;
    while (road.ShiftLane(-1))
        ++leftLanes;
    road.InitAtPoint(startPosition, startDirection, false, 1.0f);
    road.SnapToSelectableLane();
    int rightLanes = 0;
    while (road.ShiftLane(1))
        ++rightLanes;
    bool oddLaneCount = ((leftLanes + rightLanes + 1) & 1) != 0;

    for (int index = 0; index < 2; ++index)
    {
        GRacerInfo& racer = GRaceStatus::Get().GetRacerInfo(index);
        ISimable* simable = racer.GetSimable();
        IVehicle* vehicle = simable ? simable->PcQueryInterface<IVehicle>() : 0;
        road.InitAtPoint(startPosition, startDirection, false, 1.0f);
        road.SnapToSelectableLane();
        UMath::Vector3 direction;
        PcNormalizeUMathVector3Threshold(road.GetForwardVector(), direction);
        if (oddLaneCount)
        {
            if (index == 0)
            {
                if (leftLanes)
                    road.ShiftLane(-1);
            }
            else
            {
                road.ShiftLane(1);
                if (!leftLanes)
                    road.ShiftLane(1);
            }
        }
        else if (index == 0)
        {
            if (leftLanes > rightLanes)
                road.ShiftLane(-1);
        }
        else if (leftLanes < rightLanes)
            road.ShiftLane(1);

        UMath::Vector3 dimensions = simable->GetRigidBody()->GetDimension();
        float offset = -dimensions.z;
        UMath::Vector3 position = road.GetPosition();
        position.x = static_cast<float>(static_cast<long double>(direction.x) * offset + position.x);
        position.y = static_cast<float>(static_cast<long double>(direction.y) * offset + position.y);
        position.z = static_cast<float>(static_cast<long double>(direction.z) * offset + position.z);
        vehicle->SetVehicleOnGround(position, direction);
        racer.ForceStartPosition(position, direction);
    }
}

void MiniMainLoop();

void Game_WarpPlayerToTrigger(GRuntimeInstance* startMarker)
{
    IVehicle* vehicle;
    GMarker* marker = static_cast<GMarker*>(startMarker);
    const UMath::Vector3& position = marker->GetPosition();
    const UMath::Vector3& direction = marker->GetDirection();
    if (!TheOnlineManager.IsOnlineRace())
    {
        TheTrackStreamer.EnableZoneSwitching();
        Sim::SetStream(position, false);
        if (TheTrackStreamer.IsLoadingInProgress())
        {
            new EFadeScreenOn(false);
            while (TheTrackStreamer.IsLoadingInProgress())
                MiniMainLoop();
        }
    }
    if (Sim::GetUserMode() == Sim::USER_SPLIT_SCREEN)
    {
        PlaceSplitScreenRacersAtStart();
        return;
    }
    ISimable* simable = IPlayer::First(PLAYER_LOCAL)->GetSimable();
    if (simable->PcQueryInterface(&vehicle))
        vehicle->SetVehicleOnGround(position, direction);
}

void Game_PlayTutorial()
{
    if (GRaceStatus::Exists() && !SkipFE &&
        GRaceStatus::Get().GetRaceContext() == static_cast<GRace::Context>(2))
    {
        IPlayer* player = IPlayer::First(PLAYER_LOCAL);
        if (player)
        {
            UserProfile* profile = FEDatabase->CurrentUserProfiles[player->GetSettingsIndex()];
            GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
            if (race)
            {
                CareerSettings* career = profile->GetCareer();
                const char* movie = 0;
                switch (static_cast<int>(race->GetRaceType()))
                {
                case static_cast<GRace::Type>(2):
                    if (!career->HasDoneDragTutorial())
                    {
                        movie = "drag_tutorial";
                        career->SetHasDoneDragTutorial();
                    }
                    break;
                case static_cast<GRace::Type>(4):
                    if (!career->HasDoneTollBoothTutorial())
                    {
                        movie = "tollbooth_tutorial";
                        career->SetHasDoneTollBoothTutorial();
                    }
                    break;
                case static_cast<GRace::Type>(5):
                    if (!career->HasDoneSpeedTrapTutorial())
                    {
                        movie = "speedtrap_tutorial";
                        career->SetHasDoneSpeedTrapTutorial();
                    }
                    break;
                default:
                    break;
                }
                if (movie)
                {
                    new EPlayRaceMovie(movie);
                    return;
                }
            }
        }
    }
    MNotifyMovieFinished().Post(0x20D60DBFu);
}

extern float photoFinishBounty_;
extern bool photoFinishActive_;
int FEngMapJoyportToJoyParam(int joyport);
char* GetLocalizedString(unsigned int hash);

// The PC version has a second float argument absent from the PS2 declaration.
void FE_ShowSpeedTrapScreen(float speedKmh, float bounty)
{
    float speed = speedKmh * 0.2777799963951111f;
    photoFinishBounty_ = bounty;
    photoFinishActive_ = true;
    PhotoFinishScreen::SetTrapSpeed(speed);
    int controller = FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
    cFEng::Get()->QueuePackagePush("InGamePhotoMaster.fng", 2, controller, true);
}

void Game_NotifySpeedTrapTriggered(GRuntimeInstance* trapActivity,
                                 GRuntimeInstance* trapTrigger,
                                 ISimable* simable, float speedKmh)
{
    IGenericMessage* message;
    MNotifySpeedTrap(trapActivity, simable->GetInstanceHandle(), speedKmh)
        .Post(0x20D60DBFu);
    GManager::Get().TrackValue("speedtrap_speed", speedKmh);
    float speed = speedKmh * 0.2777799963951111f;

    GSpeedTrap* trap = GManager::Get().GetFirstSpeedTrap(true, 0);
    unsigned int triggerKey = trapTrigger->GetCollection();
    while (trap && trap->GetSpeedTrapKey() != triggerKey)
        trap = GManager::Get().GetNextSpeedTrap(trap, true, 0);
    if (trap)
        trap->NotifyTriggered(speed);

    if (!GRaceStatus::Exists())
        return;
    if (GRaceStatus::Get().GetPlayMode() == GRaceStatus::kPlayMode_Roaming)
    {
        FE_ShowSpeedTrapScreen(speedKmh, trap->GetBounty());
        Game_ChallengeCompleted();
        return;
    }

    GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
    if (race && race->GetRaceType() == static_cast<GRace::Type>(5))
    {
        Attrib::Gen::gameplay* raceAttributes = GRaceStatus::Get().GetRaceParameters()->GetGameplayObj();
        for (unsigned int index = 0; index < raceAttributes->Num_SpeedTrapList(); ++index)
        {
            unsigned int trapKey = raceAttributes->SpeedTrapList(index).GetCollectionKey();
            if (trapKey == trapTrigger->GetCollection())
                if (GRacerInfo* racer = GRaceStatus::Get().GetRacerInfo(simable))
                    racer->NotifySpeedTrapTriggered(static_cast<int>(index), speed);
        }
    }

    if (IPlayer* player = simable->GetPlayer())
        if (player->GetHud()->PcQueryInterface(&message))
        {
            unsigned int units;
            if (FEDatabase->CurrentUserProfiles[0]->GetOptions()->TheGameplaySettings.SpeedoUnits == 0)
            {
                speed *= 2.236989974975586f;
                units = 0x8569AB44u;
            }
            else
            {
                speed *= 3.5999999046325684f;
                units = 0x8569A25Fu;
            }
            const char* unitLabel = GetLocalizedString(units);
            char text[64];
            bSPrintf(text, "+%0.0f %s", static_cast<double>(speed), unitLabel);
            message->RequestGenericMessage(text, false, 0x8AB83EDBu,
                bStringHash("SPEEDTRAP_FLASHER_ICON"), 0x609F6B15u,
                static_cast<GenericMessage_Priority>(3));
        }
}

class EResetProps : public Event
{
public:
    struct StaticData : public Event::StaticData {};
    EResetProps();
    virtual ~EResetProps();
    virtual const char* GetEventName() const;
};

class EFadeScreenOff : public Event
{
public:
    struct StaticData : public Event::StaticData { int fDurationScript; };
    EFadeScreenOff(int pDurationScript);
    virtual ~EFadeScreenOff();
    virtual const char* GetEventName() const;
private:
    int fDurationScript;
};

class FadeScreen : public MenuScreen
{
public:
    FadeScreen(ScreenConstructorData*);~FadeScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static bool IsFadeScreenOn();
};

void FESoundControl(bool bOn, const char* name);
void RedoTopologyAndSceneryGroups();

struct PerfMaximizer
{
    Physics::Info::Performance Performance;
    void operator()(IVehicle* vehicle)
    {
        Physics::Info::Performance current;
        if (vehicle->GetPerformance(current))
            Performance.Maximize(current);
    }
};

struct _type_ShuffleVector;

bool Game_FindPerformanceCandidates(UTL::Std::list<unsigned int, _type_list>& result,
                                    unsigned int count,
                                    const Physics::Info::Performance& performance)
{
    Physics::Info::Performance maximum = performance;
    maximum.Grow(0.2f);
    result.clear();
    UTL::Std::list<unsigned int, _type_list> candidates;
    Physics::Info::Performance minimum;
    Physics::Info::FindPerformanceCandidates(minimum, maximum, candidates);
    if (candidates.empty())
        return false;

    UTL::Std::vector<unsigned int, _type_ShuffleVector> shuffled;
    shuffled.reserve(candidates.size());
    for (UTL::Std::list<unsigned int, _type_list>::const_iterator current = candidates.begin();
         current != candidates.end(); ++current)
    {
        Attrib::Gen::pvehicle vehicle(*current, 0, 0);
        if (vehicle.IsValid() && vehicle.RandomOpponent())
            shuffled.push_back(*current);
    }
    if (shuffled.empty())
        return false;

    unsigned int size = shuffled.size();
    for (unsigned int index = 0; index < size; ++index)
    {
        unsigned int other = bRandom(static_cast<int>(size));
        unsigned int key = shuffled[index];
        shuffled[index] = shuffled[other];
        shuffled[other] = key;
    }
    for (unsigned int index = 0; index < size && index < count; ++index)
        result.push_back(shuffled[index]);
    return !result.empty();
}

void Game_AddPlayer(IVehicle* player_vehicle)
{
    ISimable* simable = player_vehicle->GetSimable();
    if (!simable)
        return;
    IPlayer* player = simable->GetPlayer();
    if (!player)
        return;
    GRacerInfo& racer = GRaceStatus::Get().AddSimablePlayer(simable);
    if (IPerpetrator* perpetrator = simable->PcQueryInterface<IPerpetrator>())
        perpetrator->SetRacerInfo(&racer);
    if (IOnlinePlayer* online = player->PcQueryInterface<IOnlinePlayer>())
        racer.SetName(online->GetOnlineRacer()->GetPersona());
}



class ECommitRenderAssets : public Event
{
public:
    struct StaticData : public Event::StaticData {};
    ECommitRenderAssets();
    virtual ~ECommitRenderAssets();
    virtual const char* GetEventName() const;
};

extern "C" void MATRIX4_multyrot(const UMath::Matrix4*, float, UMath::Matrix4*);

void Game_InitRacers(GRuntimeInstance* startMarker)
{
    GRaceStatus::Get().ClearRacers();
    GRaceStatus::Get().SyncronizeAdaptiveBonus();
    GManager::Get().ClearStockCars();
    WRoadNetwork::Get().ResetShortcuts();
    if (ICopMgr::Exists())
        ICopMgr::Get()->ResetCopsForRestart(true);
    if (ITrafficMgr::Exists())
        ITrafficMgr::Get()->FlushAllTraffic(true);
    IVehicle::List& playerVehicles = IVehicle::GetList(VEHICLE_PLAYERS);
    IVehicle** playerEnd = playerVehicles.end();
    for (IVehicle** player = playerVehicles.begin(); player != playerEnd; ++player)
        Game_AddPlayer(*player);

    GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
    float minimumPerformance = 0.0f;
    if (Sim::GetUserMode() == Sim::USER_SINGLE &&
        race->GetRaceType() != static_cast<GRace::Type>(4))
    {
        unsigned int count = static_cast<unsigned int>(
            1 - GRaceStatus::Get().GetRacerCount() + race->GetNumOpponents());
        for (unsigned int index = 0; index < count; ++index)
        {
            GCharacter* character = race->GetOpponentChar(index);
            GRaceStatus::Get().AddRacer(character);
            if (GRaceStatus::Get().GetRaceContext() == static_cast<GRace::Context>(2))
            {
                float performance = character->MinimumAIPerformance();
                if (performance > minimumPerformance)
                    minimumPerformance = performance;
            }
        }
    }

    GMarker* marker = static_cast<GMarker*>(startMarker);
    const UMath::Vector3& markerDirection = marker->GetDirection();
    UMath::Vector3 backward;
    backward.x = markerDirection.x * -1.0f;
    backward.y = markerDirection.y * -1.0f;
    backward.z = markerDirection.z * -1.0f;
    WRoadNav road;
    road.SetNavType(WRoadNav::kTypeDirection);
    road.InitAtPoint(marker->GetPosition(), backward, false, 1.0f);
    GRaceStatus::Get().LockVehicleCache(true);

    PerfMaximizer maximizer;
    maximizer.Performance.TopSpeed = minimumPerformance;
    maximizer.Performance.Handling = minimumPerformance;
    maximizer.Performance.Acceleration = minimumPerformance;
    maximizer = std::for_each(playerVehicles.begin(), playerVehicles.end(), maximizer);
    UTL::Std::list<unsigned int, _type_list> candidates;
    Game_FindPerformanceCandidates(candidates, 3, maximizer.Performance);
    UTL::Std::list<unsigned int, _type_list>::iterator candidate = candidates.begin();
    float spacing = 1.5f;

    for (int index = 0; index < GRaceStatus::Get().GetRacerCount(); ++index)
    {
        GRacerInfo& racer = GRaceStatus::Get().GetRacerInfo(index);
        GCharacter* character = racer.GetGameCharacter();
        if (!character)
            continue;
        UMath::Vector3 position;
        UMath::Vector3 direction;
        unsigned int forcedStart = character->ForceStartPosition().GetCollectionKey();
        if (forcedStart)
        {
            Attrib::Gen::gameplay start(forcedStart, 0, 0);
            const UMath::Vector3& authoredPosition = start.Position();
            UMath::Matrix4 rotation = UMath::Matrix4::kIdentity;
            UMath::Vector3 initial;
            initial.x = 0.0f;
            initial.y = 0.0f;
            initial.z = 1.0f;
            MATRIX4_multyrot(&rotation,
                static_cast<float>(static_cast<float>(start.Rotation()) * -0.0027777778450399637f),
                &rotation);
            direction.x = static_cast<float>(
                (static_cast<float>(rotation.v1.x) * initial.y +
                 static_cast<float>(rotation.v2.x) * initial.z) +
                 static_cast<float>(rotation.v0.x) * initial.x);
            direction.y = static_cast<float>(
                (static_cast<float>(rotation.v0.y) * initial.x +
                 static_cast<float>(rotation.v2.y) * initial.z) +
                 static_cast<float>(rotation.v1.y) * initial.y);
            direction.z = static_cast<float>(
                (static_cast<float>(rotation.v0.z) * initial.x +
                 static_cast<float>(rotation.v1.z) * initial.y) +
                 static_cast<float>(rotation.v2.z) * initial.z);
            position.x = -authoredPosition.y;
            position.y = authoredPosition.z;
            position.z = authoredPosition.x;
        }
        else
        {
            road.IncNavPosition(7.0f, backward, 0.0f);
            const UMath::Vector3& forward = road.GetForwardVector();
            direction.x = forward.x * -1.0f;
            direction.y = forward.y * -1.0f;
            direction.z = forward.z * -1.0f;
            position = road.GetPosition();
            bVector3 up;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            bVector3 facing;
            facing.x = direction.x;
            facing.y = direction.y;
            facing.z = direction.z;
            bVector3 lateral;
            PcCrossVector3(&lateral, &up, &facing);
            lateral.x *= spacing;
            lateral.y *= spacing;
            lateral.z *= spacing;
            position.x += lateral.x;
            position.y += lateral.y;
            position.z += lateral.z;
        }
        unsigned int carKey = 0;
        if (!candidates.empty())
        {
            if (candidate == candidates.end())
                candidate = candidates.begin();
            carKey = *candidate;
            ++candidate;
        }
        if (IVehicle* vehicle = racer.CreateVehicle(carKey))
        {
            vehicle->SetVehicleOnGround(position, direction);
            if (IPerpetrator* perpetrator = vehicle->PcQueryInterface<IPerpetrator>())
                perpetrator->SetRacerInfo(&racer);
        }
        spacing *= -1.0f;
    }
    GRaceStatus::Get().LockVehicleCache(false);
    GManager::Get().PreloadStockCarsForActivity(GRaceStatus::Get().GetRaceParameters()->GetActivity());
    const char* copType = GRaceStatus::Get().GetRaceParameters()->GetGameplayObj()->CopSpawnType();
    if (copType && copType[0])
        GManager::Get().ReserveStockCar(copType);
    if (GRaceStatus::Get().GetRaceContext() == static_cast<GRace::Context>(2))
    {
        new ECommitAudioAssets();
        new ECommitRenderAssets();
    }
    IPlayer::List& players = IPlayer::GetList(PLAYER_LOCAL);
    for (IPlayer** player = players.begin(); player != players.end(); ++player)
        (*player)->SetHud(PHT_NONE);
    g_pEAXSound->StartNewGamePlay();
}

void Game_StartRace(GRuntimeInstance* raceActivity)
{
    FEngHud::bIsRestartingRace = false;
    GRaceStatus::Get().SetRacing();
    GManager::Get().UnspawnAllCharacters();
    FESoundControl(false, "Game_StartRace");
    GPS_Disengage();

    int traffic = GRaceStatus::Get().GetRaceParameters()->GetTrafficDensity();
    if (raceActivity->ForceTrafficDensity() > 0)
        traffic = raceActivity->ForceTrafficDensity();
    if (GRaceStatus::IsDragRace())
        GRaceStatus::Get().SetTrafficDensity(0);
    else
        GRaceStatus::Get().SetTrafficDensity(traffic);

    const char* pattern = GRaceStatus::Get().GetRaceParameters()->GetTrafficPattern();
    if (pattern && pattern[0])
        GRaceStatus::Get().SetTrafficPattern(Attrib::StringToLowerCaseKey(pattern));
    else
        GRaceStatus::Get().SetTrafficPattern(0);

    if (bStrCmp("e3demo", GRaceStatus::Get().GetRaceParameters()->GetEventID()) == 0)
        RedoTopologyAndSceneryGroups();
    GRaceStatus::Get().EnableBarriers();
    new EResetProps();
    GRaceStatus::Get().DetermineRaceLength();
    GRaceStatus::Get().MakeCatchUpData();

    for (int index = 0; index < GRaceStatus::Get().GetRacerCount(); ++index)
    {
        ISimable* simable = GRaceStatus::Get().GetRacerInfo(index).GetSimable();
        if (!simable)
            continue;
        const DriverStyle style = static_cast<DriverStyle>(GRaceStatus::Get().GetRaceType() == static_cast<GRace::Type>(2) ? 1 : 0);
        IRacer* racer;
        if (simable->PcQueryInterface(&racer))
            racer->PcBeginRaceDriving(style);
        IPerpetrator* perpetrator;
        if (simable->PcQueryInterface(&perpetrator))
        {
            float minimumHeat = static_cast<float>(raceActivity->ForceHeatLevel());
            float heat = perpetrator->GetHeat();
            perpetrator->SetHeat(heat > minimumHeat ? heat : minimumHeat);
        }
    }
    if (FadeScreen::IsFadeScreenOn())
        new EFadeScreenOff(0x0161A918);
}


ISimable* Game_GetPlayerElement(int index)
{
    IPlayer* player = index == 0 ? IPlayer::First(PLAYER_LOCAL) : IPlayer::Last(PLAYER_LOCAL);
    return player ? player->GetSimable() : 0;
}

class ESndGameState : public Event
{
public:
    // Original nested type record 0x011FF0D8.
    struct StaticData : public Event::StaticData
    {
        int fState;
        bool fTurningOn;
    };
    ESndGameState(int pState, bool pTurningOn);
    virtual ~ESndGameState();
    virtual const char* GetEventName() const;
private:
    int fState;
    bool fTurningOn;
};



#include "../Generated/Events/EPlayRaceNIS.h"

class EShowTimeExtension : public Event
{
public:
    // Original nested type record 0x0122E214.
    struct StaticData : public Event::StaticData
    {
        IPlayer* fPlayer;
        float fTimeToShow;
    };
    EShowTimeExtension(IPlayer* pPlayer, float pTimeToShow);
    virtual ~EShowTimeExtension();
    virtual const char* GetEventName() const;
private:
    IPlayer* fPlayer;
    float fTimeToShow;
};

// Shared declaration from the original generated event translation unit.
class EAwardUpgrade : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        unsigned int fUpgradeKey;
    };
    EAwardUpgrade(unsigned int pUpgradeKey);
    virtual ~EAwardUpgrade();
    virtual const char* GetEventName() const;
private:
    unsigned int fUpgradeKey;
};

void AdjustStableHeat_EventWin(int player);
void AdjustStableImpound_EventWin(int player);

void Game_NotifyRaceFinished(ISimable* simable)
{
    if (!simable)
    {
        IPlayer* player = IPlayer::First(PLAYER_LOCAL);
        if (player) simable = player->GetSimable();
    }
    const int racerIndex = Game_GetRacerIndex(simable) - 1;
    GRacerInfo& racer = GRaceStatus::Get().GetRacerInfo(racerIndex);
    racer.FinishRace();
    racer.mPctRaceComplete = 100.0f;
    GRaceStatus::Get().CalculateRankings();

    if (simable->IsPlayer())
    {
        if (Sim::GetUserMode() == Sim::USER_SPLIT_SCREEN &&
            !racer.GetGameCharacter() && !racer.GetIsEngineBlown() &&
            !racer.GetIsTotalled())
        {
            IPlayer* player = simable->GetPlayer();
            if (player && player->PcIsLocalPlayer())
                new EShowRaceOverMessage(player);
        }
        if (GRaceStatus::Get().GetRaceContext() == static_cast<GRace::Context>(1))
            TheOnlineManager.FinishDriver(racerIndex, racer.GetRanking(), false,
                TheOnlineManager.IsRaceTimeup() ? 11 : 1);

        if (racer.GetRanking() == 1)
        {
            const int settingsIndex = simable->GetPlayer()->GetSettingsIndex();
            if (settingsIndex == 0 || settingsIndex == 1)
            {
                GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
                Attrib::Gen::gameplay* attributes = race->GetGameplayObj();
                if (!GRaceStatus::Get().GetHasBeenWon())
                {
                    GRaceStatus::Get().SetHasBeenWon(true);
                    const bool previouslyWon = GRaceDatabase::Get().CheckRaceScoreFlags(
                        race->GetEventHash(), GRaceDatabase::kCompleted_ContextCareer);
                    if (GRaceStatus::Get().GetRaceContext() == static_cast<GRace::Context>(2))
                    {
                        CareerSettings* career = FEDatabase->GetUserProfile(settingsIndex)->GetCareer();
                        career->AwardCash(static_cast<int>(static_cast<long long>(
                            GRaceStatus::Get().GetRaceParameters()->GetCashValue())));
                        if (!previouslyWon)
                        {
                            for (unsigned int rewardIndex = 0;
                                 rewardIndex < attributes->Num_RewardsForWinner(); ++rewardIndex)
                                new EAwardUpgrade(attributes->RewardsForWinner(rewardIndex).GetCollectionKey());
                        }
                        AdjustStableHeat_EventWin(settingsIndex);
                        AdjustStableImpound_EventWin(settingsIndex);
                    }
                    if (!previouslyWon)
                    {
                        for (unsigned int unlockIndex = 0;
                             unlockIndex < attributes->Num_UnlockRaces(); ++unlockIndex)
                        {
                            const unsigned int raceKey = attributes->UnlockRaces(unlockIndex).GetCollectionKey();
                            if (!raceKey) continue;
                            GRaceParameters* unlockedRace = GRaceDatabase::Get().GetRaceFromKey(raceKey);
                            if (!unlockedRace) continue;
                            GRaceSaveInfo* score = GRaceDatabase::Get().GetScoreInfo(unlockedRace->GetEventHash());
                            score->mFlags |= GRaceDatabase::kUnlocked_QuickRace;
                            if (!unlockedRace->GetNeverInQuickRace())
                                score->mFlags |= GRaceDatabase::kUnlocked_Career;
                        }
                    }
                }
                GRaceDatabase::Get().UpdateRaceScore(true);
                GManager::Get().RefreshEngageTriggerIcons();
            }
            if (Sim::GetUserMode() == Sim::USER_SPLIT_SCREEN) racer.ForceStop();
        }
        else
            racer.ForceStop();
    }

    IVehicleAI* vehicleAI = simable->PcQueryInterface<IVehicleAI>();
    if (vehicleAI)
    {
        AITarget* target = vehicleAI->GetTarget();
        if (target) target->Clear();
    }
    GRaceStatus::Get().PcUpdateAdaptiveOutcome(4, simable);
    if (GRaceStatus::Exists())
    {
        GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
        if (race && race->GetIsPursuitRace() && bStrICmp(race->GetEventID(), "19.8.69") == 0)
            FEDatabase->GetUserProfile(0)->GetCareer()->SpecialFlags |= 0x8000u;
    }
    GRaceBin* bin = GRaceDatabase::Get().GetBinNumber(19);
    for (unsigned int raceIndex = 0; raceIndex < bin->GetWorldRaceCount(); ++raceIndex)
    {
        const unsigned int raceHash = bin->GetWorldRaceHash(raceIndex);
        GRaceParameters* race = GRaceDatabase::Get().GetRaceFromHash(raceHash);
        if (race)
        {
            const bool excluded = bStrCmp(race->GetEventID(), "19.8.31") == 0;
            const bool collectorsEdition = race->PcIsCollectorsEditionRace();
            if (!collectorsEdition && !excluded &&
                !GRaceDatabase::Get().CheckRaceScoreFlags(raceHash, GRaceDatabase::kCompleted_ContextQuickRace))
                return;
        }
    }
    FEDatabase->GetUserProfile(0)->GetCareer()->SpecialFlags |= 0x10000u;
}

enum eSNDCTLSTATE;
void SetSoundControlState(bool,eSNDCTLSTATE,char*);
void Game_AbandonRace();
extern bool SkipCareerIntro;
#include "../Generated/Events/EShowResults.hpp"


void Audio_SetFlag(const char* flagName,bool value)
{
    static struct { const char* mFlagName; int mSndEnum; } flagMapping[9] = {
        {"eNIS_Start",2},
        {"eNIS_321GO",3},
        {"eNIS_Busted",4},
        {"eNIS_EndofRace",5},
        {"eFE_PostRaceScreen",6},
        {"eFE_CameraScreen",7},
        {"eLOAD_GeneralLoading",10},
        {"eLOAD_BustedLoading",11},
        {"eMAX_GameFlowStates",15}
    };
    for (int onFlag=0; onFlag<9; ++onFlag)
    {
        if (bStrCmp(flagName,flagMapping[onFlag].mFlagName)==0)
        {
            new ESndGameState(flagMapping[onFlag].mSndEnum,value);
            switch (flagMapping[onFlag].mSndEnum)
            {
        case 0: SetSoundControlState(value,static_cast<eSNDCTLSTATE>(16),const_cast<char*>("LuaCall:error")); break;
        case 5: SetSoundControlState(value,static_cast<eSNDCTLSTATE>(7),const_cast<char*>("LuaCall:end of race")); break;
        case 7: case 8: SetSoundControlState(value,static_cast<eSNDCTLSTATE>(1),const_cast<char*>("LuaCall:fe cam")); break;
        case 10: SetSoundControlState(value,static_cast<eSNDCTLSTATE>(0),const_cast<char*>("LuaCall:loading")); break;
        case 11: SetSoundControlState(value,static_cast<eSNDCTLSTATE>(14),const_cast<char*>("LuaCall:bust load")); break;
        case 13: SetSoundControlState(value,static_cast<eSNDCTLSTATE>(5),const_cast<char*>("LuaCall:sms")); break;
        case 14: SetSoundControlState(value,static_cast<eSNDCTLSTATE>(3),const_cast<char*>("LuaCall:raceover")); break;
            default: break;
            }
        }
    }
}


void Camera_SetGenericCamera(const char* groupName,const char* trackName)
{
    new ECinematicMoment(groupName,trackName,0.0f);
    if (bStrCmp(groupName,"Cinematics")==0 && bStrCmp(trackName,"Challenge")==0)
    {
        UCrc32 kind("MomentStrm");
        MGamePlayMoment(UMath::Vector4::kZero,UMath::Vector4::kZero,
                        UMath::Vector4::kZero,0,0x76221F3Du).Send(kind);
    }
}


void NIS_Play(GRuntimeInstance* startMarker,const char* animName,const char* animType,int cameraTrack,const char* preMovie,const char* postMovie)
{
    static bool kDisableNIS=false;
    GMarker* marker = reinterpret_cast<GMarker*>(startMarker);
    if (!kDisableNIS && animName && animName[0])
        new EPlayRaceNIS(marker,animName,animType,0,cameraTrack,preMovie,postMovie);
    else {
        MNISComplete(animName).Post(UCrc32(0x20D60DBFu));
    }
}


void HUD_ShowTimeExtension(float seconds)
{ new EShowTimeExtension(IPlayer::First(PLAYER_LOCAL),seconds); }


void Game_SetPlayerStartPosition(GRuntimeInstance* startMarker)
{
    if (startMarker)
    {
        UMath::Vector3 markerPos=UMath::Vector3::kZero;
        UMath::Vector3 markerDir=UMath::Vector3::kZero;
        startMarker->GetPosition(markerPos);
        startMarker->GetDirection(markerDir);
        ISimable* simable = IPlayer::First(PLAYER_LOCAL)->GetSimable();
        GRacerInfo* info = GRaceStatus::Get().GetRacerInfo(simable);
        if (info) info->ForceStartPosition(markerPos,markerDir);
    }
}


void Game_EnterPostRaceFlow()
{
    GRaceStatus::Get().FinalizeRaceStats();
    Game_AbandonRace();
    if (GRaceStatus::Get().GetRaceContext()==static_cast<GRace::Context>(2))
    {
        GRaceParameters* parms=GRaceStatus::Get().GetRaceParameters();
        GRaceStatus::Get().GetWinningPlayerInfo();
        if (parms && parms->GetNoPostRaceScreen())
        {
            MFlowReadyForOutro().Post(UCrc32(0x20D60DBFu));
            GRaceSaveInfo* info=GRaceDatabase::Get().GetScoreInfo(parms->GetEventHash());
            info->mFlags |= 2u;
            return;
        }
    }
    FE_ShowPostRaceScreen(true);
}


void Game_ShowRaceOverSummary()
{
    if (Sim::GetUserMode()!=Sim::USER_SPLIT_SCREEN)
    {
        IPlayer* player=IPlayer::First(PLAYER_LOCAL);
        if (player) new EShowRaceOverMessage(player);
    }
}


void Game_UnlockRace(GRuntimeInstance* activityInstance)
{
    if (!activityInstance) return;
    Debug_Print(0);
    GRaceParameters* raceParms=GRaceDatabase::Get().GetRaceFromActivity(static_cast<GActivity*>(activityInstance));
    if (!raceParms) return;
    GRaceSaveInfo* saveInfo=GRaceDatabase::Get().GetScoreInfo(raceParms->GetEventHash());
    if (!raceParms->GetNeverInQuickRace()) saveInfo->mFlags |= 4u;
    saveInfo->mFlags |= 8u;
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    if (player)
    {
        IHud* hud=player->GetHud();
        if (hud) hud->RefreshMiniMapItems();
    }
    GManager::Get().RefreshEngageTriggerIcons();
}


int Game_GetPlayerBounty()
{
    if (IPlayer::First(PLAYER_LOCAL))
    {
        ISimable* simable=IPlayer::First(PLAYER_LOCAL)->GetSimable();
        if (simable && simable->IsPlayer())
        {
            int plrIndex=simable->GetPlayer()->GetSettingsIndex();
            FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(plrIndex);
            if (stable) return static_cast<int>(stable->GetTotalBounty());
        }
    }
    return 0;
}


bool Game_SkipCareerIntro()
{
    if (SkipFE || SkipCareerIntro==true) return true;
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    if (player)
    {
        UserProfile* prof=FEDatabase->GetUserProfile(player->GetSettingsIndex());
        return prof->GetCareer()->HasDoneCareerIntro();
    }
    return true;
}


bool FE_ShowOnlinePostRaceScreen()
{
    if (TheOnlineManager.IsOnlineRace())
    {
        new EShowResults(FERESULTTYPE_RACE,false);
        return true;
    }
    return false;
}

extern bool photoFinishActive_;

void FE_ShowPostRaceScreen(bool won)
{
    if (GRaceStatus::Exists())
        GRaceStatus::Get().FinalizeRaceStats();
    if (FE_ShowOnlinePostRaceScreen() || !GRaceStatus::Exists())
        return;

    GRaceStatus& status = GRaceStatus::Get();
    if (status.GetRaceParameters()->GetIsPursuitRace())
    {
        const bool musicActive = SoundAI::Exists() && SoundAI::Get()->IsMusicActive();
        if (won)
        {
            if (musicActive)
                MControlPathfinder(false, 14, 0, 0).Send(UCrc32("Event"));
            new EShowMilestones(0);
        }
        else
        {
            if (musicActive)
                MControlPathfinder(false, 15, 0, 0).Send(UCrc32("Event"));
            new EPause(0, 1, 0);
        }
    }
    else if (GRaceStatus::Get().GetPlayMode() == GRaceStatus::kPlayMode_Racing)
    {
        if (won && Sim::GetUserMode() != Sim::USER_SPLIT_SCREEN)
        {
            photoFinishActive_ = true;
            const int control = FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
            cFEng::Get()->QueuePackagePush("InGamePhotoMaster.fng", 0, control, true);
        }
        else
            new EShowResults(FERESULTTYPE_RACE, false);
    }
}


void PcLuaShowTriggerIcon(GRuntimeInstance* instance)
{ if (instance) static_cast<GTrigger*>(instance)->ShowIcon(); }


void PcLuaHideTriggerIcon(GRuntimeInstance* instance)
{ if (instance) static_cast<GTrigger*>(instance)->HideIcon(); }


bool PcLuaIsSplitScreen()
{ return Sim::GetUserMode() == Sim::USER_SPLIT_SCREEN; }


void PcLuaDoSpecialFinalization(GRuntimeInstance* instance)
{
    if (instance)
        GRaceDatabase::Get().GetRaceFromActivity(static_cast<GActivity*>(instance));
}


bool PcLuaPlayerIsLocal(ISimable* simable)
{
    for (IPlayer** current=IPlayer::GetList(PLAYER_LOCAL).begin();
         current!=IPlayer::GetList(PLAYER_LOCAL).end(); ++current)
        if ((*current)->GetSimable()==simable) return true;
    return false;
}


void Game_BlowEngine(ISimable* who)
{
    if (who)
        if (IEngineDamage* damage=who->PcQueryInterface<IEngineDamage>())
            damage->Blow();
}


void Game_SabotageEngine(ISimable* who, float time)
{
    if (who)
        if (IEngineDamage* damage=who->PcQueryInterface<IEngineDamage>())
            damage->Sabotage(time);
}


void Game_ForceAIControl(int index)
{
    IHumanAI* humanAI;
    IPlayer* player=index==0 ? IPlayer::First(PLAYER_LOCAL) : IPlayer::Last(PLAYER_LOCAL);
    if (player)
    {
        ISimable* simable=player->GetSimable();
        if (simable)
            if (simable->PcQueryInterface(&humanAI))
                if (!humanAI->GetAiControl()) humanAI->SetAiControl(true);
    }
}


void Game_ClearAIControl(int index)
{
    IHumanAI* humanAI;
    IPlayer* player=index==0 ? IPlayer::First(PLAYER_LOCAL) : IPlayer::Last(PLAYER_LOCAL);
    if (player)
    {
        ISimable* simable=player->GetSimable();
        if (simable)
            if (simable->PcQueryInterface(&humanAI))
                if (humanAI->GetAiControl()) humanAI->SetAiControl(false);
    }
}


void Game_SetWorldHeat(float heat)
{
    IPerpetrator* perpetrator;
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    if (player)
    {
        ISimable* simable=player->GetSimable();
        if (simable)
            if (simable->PcQueryInterface(&perpetrator))
                perpetrator->SetHeat(heat);
    }
}


bool Game_RacerIsHuman(int racerLuaIndex)
{
    ISimable* simable=GRaceStatus::Get().GetRacerInfo(racerLuaIndex-1).GetSimable();
    IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
    if (vehicle && vehicle->GetDriverClass()==DRIVER_HUMAN) return true;
    return false;
}


bool Game_IsActiveSpeedTrap(GRuntimeInstance* trapTrigger)
{
    if (GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing) return false;
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    ISimable* simable=player ? player->GetSimable() : 0;
    if (simable)
    {
        IVehicleAI* vehicleAI = simable->PcQueryInterface<IVehicleAI>();
        if (vehicleAI && vehicleAI->GetPursuit())
            return false;
    }
    if (!trapTrigger)
        return false;
    {
        unsigned int trapKey=trapTrigger->GetCollection();
        for (GSpeedTrap* activeTrap=GManager::Get().GetFirstSpeedTrap(true,0);
             activeTrap; activeTrap=GManager::Get().GetNextSpeedTrap(activeTrap,true,0))
            if (activeTrap->GetSpeedTrapKey()==trapKey) return true;
    }
    return false;
}


void Game_SendCharacterStimulus(GRuntimeInstance* characterInst, const char* stimulus)
{
    IVehicle* vehicle=static_cast<GCharacter*>(characterInst)->GetSpawnedVehicle();
    if (!vehicle) return;
    IArticulatedVehicle* articulated=vehicle->PcQueryInterface<IArticulatedVehicle>();
    if (articulated && articulated->GetTrailer()) vehicle=articulated->GetTrailer();
    ISimable* simable=vehicle->PcQueryInterface<ISimable>();
    if (simable)
    {
        EventSequencer::IEngine* sequencer=simable->GetEventSequencer();
        if (sequencer)
        {
            unsigned int stimulusID=stringhash32(stimulus);
            sequencer->ProcessStimulus(stimulusID,Sim::GetTime(),0,EventSequencer::QUEUE_ALLOW);
        }
    }
}


bool PcLuaSetCurrentTimeOfDay(GRuntimeInstance* activity)
{
    GRaceParameters* race=GRaceDatabase::Get().GetRaceFromActivity(static_cast<GActivity*>(activity));
    if (race && !(race->GetTimeOfDay()<0.0f) && race->GetTimeOfDay()>=0.0f)
        SetTimeOfDay(race->GetTimeOfDay());
    return false;
}

char* GetTranslatedString(int hash);
bool GPS_Engage(const UMath::Vector3& target,float maxDeviation);
// R25 provisional name for native writable vector storage0091E0BC; declaration only.
#pragma bss_seg(push, ".bss$753")
UMath::Vector3 PcLuaNavigationPosition;
#pragma bss_seg(pop)


void HUD_ShowMessage(const char* languageString)
{
    if (!languageString || !languageString[0]) return;
    const char* redundantPrefix="LANGUAGE_";
    if (bStrNCmp(languageString,redundantPrefix,bStrLen(redundantPrefix))==0)
        languageString+=bStrLen(redundantPrefix);
    unsigned int languageHash=bStringHash(languageString);
    if (IPlayer::First(PLAYER_LOCAL)->GetHud())
    {
        IGenericMessage* generic;
        IPlayer::First(PLAYER_LOCAL)->GetHud()->PcQueryInterface<IGenericMessage>(&generic);
        if (generic)
            generic->RequestGenericMessage(GetTranslatedString(static_cast<int>(languageHash)),false,
                                           0x8AB83EDBu,0,0,static_cast<GenericMessage_Priority>(5));
    }
}


void Debug_ShowScreenMessage(const char* message , float seconds )
{
    IGenericMessage* generic;
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    if (player && player->GetHud())
        if (player->GetHud()->PcQueryInterface(&generic))
            generic->RequestGenericMessage("ERROR - Debug.ShowScreenMessage",false,
                                           0x8AB83EDBu,0,0,static_cast<GenericMessage_Priority>(5));
}


void Game_SetAllStaging(bool staging)
{
    IVehicle* vehicle;
    for (int onRacer=0; onRacer<GRaceStatus::Get().GetRacerCount(); ++onRacer)
    {
        ISimable* simable=GRaceStatus::Get().GetRacerInfo(onRacer).GetSimable();
        if (simable)
            if (simable->PcQueryInterface(&vehicle))
                vehicle->SetStaging(staging);
    }
    if (staging)
    {
        UCrc32 kind("AIRev");
        MAIEngineRev(0,0xFFFFFFFFu,0,0).Post(kind);
    }
}


bool PcLuaAllHumanPlayersDone()
{
    for (int index=0; index<GRaceStatus::Get().GetRacerCount(); ++index)
    {
        GRacerInfo& racer=GRaceStatus::Get().GetRacerInfo(index);
        ISimable* simable=racer.GetSimable();
        if (simable)
        {
            IVehicle* vehicle = simable->PcQueryInterface<IVehicle>();
            if (vehicle && vehicle->GetDriverClass()==DRIVER_HUMAN && !racer.IsFinishedRacing() &&
                !racer.GetIsKnockedOut() && !racer.GetIsTotalled() && !racer.GetIsEngineBlown() &&
                !racer.GetIsBusted()) return false;
        }
    }
    return true;
}


void Game_NavigatePlayerTo(GRuntimeInstance* goalTrigger, GRuntimeInstance* realTarget, float maxDeviation, bool engage)
{
    if (goalTrigger)
    {
        goalTrigger->GetPosition(PcLuaNavigationPosition);
        if (realTarget) WorldMap::SetGPSing(static_cast<GTrigger*>(realTarget)->GetIcon());
        if (engage) GPS_Engage(PcLuaNavigationPosition,maxDeviation);
    }
}


void Game_EnterGateZone(GRuntimeInstance* zoneTrigger , const char* zoneType)
{
    IMenuZoneTrigger* zone;
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    if (player)
        if (IHud* hud=player->GetHud())
            if (hud->PcQueryInterface(&zone))
                zone->EnterTrigger(zoneType);
}


void Game_ExitGateZone(GRuntimeInstance* zoneTrigger , const char* zoneType )
{
    IMenuZoneTrigger* zone;
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    if (player)
        if (IHud* hud=player->GetHud())
            if (hud->PcQueryInterface(&zone))
                zone->ExitTrigger();
}


void Game_RestoreStartPositions()
{
    if (ITrafficMgr::Get()) ITrafficMgr::Get()->FlushAllTraffic(false);
    for (int onRacer=0; onRacer<GRaceStatus::Get().GetRacerCount(); ++onRacer)
    {
        GRacerInfo& racerInfo=GRaceStatus::Get().GetRacerInfo(onRacer);
        racerInfo.RestoreStartPosition();
        racerInfo.ClearRaceStats();
    }
}


void Game_AwardPoints(ISimable* simable, float points)
{
    const int racerIndex = Game_GetRacerIndex(simable) - 1;
    GRacerInfo& racer = GRaceStatus::Get().GetRacerInfo(racerIndex);
    racer.AddToPointTotal(points);
    IPlayer* player=simable->GetPlayer();
    if (player)
    {
        IGenericMessage* generic;
        player->GetHud()->PcQueryInterface(&generic);
        if (generic)
        {
            IVisualTreatment* visual=IVisualTreatment::Get();
            if (visual) visual->TriggerPulse(0.20000000298023223876953125f);
            g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(4));
        }
    }
}


void Game_AbandonRace()
{
    IRacer* racer;
    GRaceStatus::Get().StopMasterTimer();
    GRaceStatus::Get().SetNextCheckpointPos(0);
    GRaceStatus::Get().ClearCheckpoints();
    if (GRaceStatus::Get().GetRaceContext()==static_cast<GRace::Context>(2))
    {
        GManager::Get().UnspawnAllCharacters();
        GManager::Get().ClearStockCars();
    }
    for (int index=0; index<GRaceStatus::Get().GetRacerCount(); ++index)
    {
        ISimable* simable=GRaceStatus::Get().GetRacerInfo(index).GetSimable();
        if (simable)
            if (simable->PcQueryInterface(&racer))
                racer->PcEndRaceDriving();
    }
}

#include "../AI/AITarget.h"
#include "../world/WRoadNetwork.h"

// Same complete event declaration as Generated/Events/EReloadGame.cpp.
class EReloadGame : public Event
{
public:
    explicit EReloadGame(GActivity* activity);
    virtual ~EReloadGame();
    virtual const char* GetEventName() const;
private:
    GActivity* pcActivity;
};

void PcLuaReloadWorld(GRuntimeInstance* instance)
{
    new EReloadGame(static_cast<GActivity*>(instance));
}

void PcLuaPreventPlayerBeingBusted()
{
    if (ICopMgr::Exists()) ICopMgr::Get()->PcResetAllPursuitBustedTimers();
}

bool PcLuaDoSpecialSetup(GRuntimeInstance* instance)
{
    if (!instance) return false;
    GRaceParameters* activityRace = GRaceDatabase::Get().GetRaceFromActivity(static_cast<GActivity*>(instance));
    if (!activityRace || !activityRace->PcUsesArrestSpeechCellCallRule()) return false;
    UserProfile* profile = FEDatabase->GetUserProfile(0);
    const unsigned char flags = static_cast<unsigned char>(profile->GetCareer()->SpecialFlags >> 20);
    if (flags & 1u) return false;
    FEPlayerCarDB* garage = FEDatabase->GetPlayerCarStable(0);
    FECarRecord* car = garage->AwardRivalCar(0x03A94520u);
    FEDatabase->GetCareerSettings()->CurrentCar = car->Handle;
    return true;
}

void Game_SetRacerGoal(int racerLuaIndex, GRuntimeInstance* goalTrigger)
{
    if (!goalTrigger) return;
    GTrigger* trigger = static_cast<GTrigger*>(goalTrigger);
    ISimable* currentSimable = GRaceStatus::Get().GetRacerInfo(racerLuaIndex - 1).GetSimable();
    if (!currentSimable) return;
    IVehicleAI* currentVehicleAI = currentSimable->PcQueryInterface<IVehicleAI>();
    if (currentVehicleAI)
    {
        AITarget* target = currentVehicleAI->GetTarget();
        UMath::Vector3 triggerPos;
        trigger->GetPosition(triggerPos);
        UMath::Vector3 triggerDir = trigger->GetDirection();
        target->Aquire(triggerPos, triggerDir);
        currentVehicleAI->GetDriveToNav()->CancelPathFinding();
    }
    IPlayer* player = currentSimable->GetPlayer();
    if (player == IPlayer::First(PLAYER_LOCAL)) GRaceStatus::Get().SetNextCheckpointPos(trigger);
}

#include "../Generated/Messages/MNotifyKnockedOut.h"

int PcLuaCalculateRanking(ISimable* currentSimable, int fallback)
{
    if (Sim::GetUserMode() == Sim::USER_SPLIT_SCREEN || !GRaceStatus::Exists() ||
        static_cast<int>(GRaceStatus::Get().GetRaceContext()) == 1) return fallback;
    if (currentSimable && currentSimable->IsPlayer() && static_cast<int>(GRaceStatus::Get().GetRaceType()) == 5)
    {
        GRaceStatus::Get().FinalizeRaceStats();
        GRaceStatus::Get().CalculateRankings();
        GRacerInfo* racerInfo = GRaceStatus::Get().GetRacerInfo(currentSimable);
        if (racerInfo) return racerInfo->GetRanking();
    }
    return fallback;
}

void Game_KnockoutRacer(ISimable* simable)
{
    if (!simable) return;
    const int racerIndex = Game_GetRacerIndex(simable) - 1;
    GRacerInfo& racerInfo = GRaceStatus::Get().GetRacerInfo(racerIndex);
    racerInfo.KnockOut();
    simable = racerInfo.GetSimable();
    if (simable)
    {
        MNotifyKnockedOut(simable->GetInstanceHandle()).Post(0x20D60DBFu);
        if (!simable->IsPlayer())
        {
            IVehicle* currentVehicle = simable->PcQueryInterface<IVehicle>();
            if (currentVehicle) currentVehicle->Deactivate();
        }
    }
    GRaceStatus::Get().PcUpdateAdaptiveOutcome(3, simable);
}

void Game_NotifyCountdownDone()
{
    for (int onRacer = 0; onRacer < GRaceStatus::Get().GetRacerCount(); ++onRacer)
    {
        ISimable* currentSimable = GRaceStatus::Get().GetRacerInfo(onRacer).GetSimable();
        if (currentSimable)
        {
            IVehicle* currentVehicle;
            currentSimable->PcQueryInterface<IVehicle>(&currentVehicle);
            if (currentVehicle) currentVehicle->Launch();
        }
    }
    if (TheOnlineManager.IsOnlineRace())
        TheOnlineManager.SetPostCountdownStartRaceTime(WorldTimer.GetSeconds());
}

#include "../Generated/Messages/MNotifyPlayerRep.h"

void Game_AwardPlayerBounty(int amount)
{
    if (!IPlayer::First(PLAYER_LOCAL)) return;
    ISimable* simable = IPlayer::First(PLAYER_LOCAL)->GetSimable();
    if (!simable || !simable->IsPlayer()) return;
    const int plrIndex = simable->GetPlayer()->GetSettingsIndex();
    UserProfile* prof = FEDatabase->GetUserProfile(plrIndex);
    if (plrIndex < 0 || plrIndex >= 2) return;
    FEPlayerCarDB* stable = &prof->PlayersCarStable;
    if (!stable) return;
    FECarRecord* fe_car = stable->GetCarRecordByHandle(prof->GetCareer()->CurrentCar);
    if (!fe_car) return;
    FECareerRecord* record = stable->GetCareerRecordByHandle(fe_car->CareerHandle);
    if (!record) return;
    record->TweakBounty(record->GetBounty() + static_cast<unsigned int>(amount));
    const HSIMABLE handle = simable->GetInstanceHandle();
    MNotifyPlayerRep(handle, static_cast<int>(stable->GetTotalBounty())).Post(UCrc32(0x20D60DBFu));
}

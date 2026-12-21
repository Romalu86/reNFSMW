#include "QuickGame.h"
#include "../../frontend/MenuScreens/loading/FELoadingTips.hpp"
#include "../../interfaces/simactivities/INIS.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/ISimable.h"


bool QuickGame::OnTask(HSIMTASK htask, float dT )
{
    return (htask == mUpdateTask) ? true : false;
}


void QuickGame::OnRemovedVehicleCache(IVehicle* ivehicle )
{
}


bool QuickGame::ShouldPauseInput()
{
    return Sim::GetState() != Sim::STATE_ACTIVE || INIS::Exists();
}


eVehicleCacheResult QuickGame::OnQueryVehicleCache(
    const IVehicle* removethis, const IVehicleCache* whosasking ) const
{
    for (IPlayer** iter = IPlayer::GetList(PLAYER_ALL).begin();
         iter != IPlayer::GetList(PLAYER_ALL).end(); ++iter)
    {
        IPlayer* player = *iter;
        if (UTL::COM::Comparator(removethis)(player->GetSimable()))
            return VCR_WANT;
    }
    return VCR_DONTCARE;
}


void QuickGame::RaceReset()
{
    IPlayer* player1 = IPlayer::First(PLAYER_LOCAL);
    if (player1 && player1->InGameBreaker())
        player1->ToggleGameBreaker();
    mInGameBreaker = false;
}

#include "../SimTypes.h"
#include "../../Input/ActionQueue.h"
#include "../../Gameplay/GRaceDatabase.h"
#include "../../world/TrackStreamer.hpp"
#include "../../Gameplay/GManager.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../frontend/FEManager.hpp"
#include "../../interfaces/simentities/IEntity.h"
#include "../../interfaces/simables/IAudible.h"
#include "../../interfaces/simables/IRenderable.h"
#include "../../interfaces/simactivities/ICopMgr.h"
#include "../../interfaces/IFengHud.h"
#include <cstdint>
#include <cstring>
#include "../../frontend/FECarViewer.hpp"
#include "../../Physics/PVehicle.h"
#include "../../physics/PhysicsInfo.hpp"
#include "../../physics/PhysicsUpgrades.hpp"
#include "../../World/WWorld.h"
#include "../../world/WCollisionMgr.h"
#include "../../interfaces/simables/IAI.h"
#include "../../generated/attribsys/classes/pvehicle.h"

// Original named dependency, independently bound by this own constructor.
void World_DEBUGStartLocation(UMath::Vector3&,UMath::Vector3&);

QuickGame::QuickGame(Sim::Param params )
    : Sim::Activity(4),Sim::ITimeManager(this),Sim::IStateManager(this),
      IVehicleCache(this),IGameState(this),mTestingSplitscreen(false),
      mInGameBreaker(false),mStartLocation(UMath::Vector3::kZero),
      mState(RACESTATE_LOADING_WORLD),mActionQ(0)
{
    mUpdateTask=AddTask(UCrc32("WorldUpdate"),1.0f,0.0f,Sim::TASK_FRAME_FIXED);
    World_DEBUGStartLocation(mStartLocation,mStartDirection);
    bool foundIntroNIS=false;
    GRaceCustom* quickRace=GRaceDatabase::Get().GetStartupRace();
    if(quickRace)
    {
        const char* nisName=quickRace->GetGameplayObj()->IntroNIS();
        foundIntroNIS=nisName && *nisName;
    }
    if(foundIntroNIS) TheTrackStreamer.DisableZoneSwitching();
    else Sim::SetStream(mStartLocation,false);
}

QuickGame::~QuickGame()
{
    RemoveTask(mUpdateTask);
    delete mActionQ;
}

Sim::IActivity* QuickGame::Construct(Sim::Param params)
{
    return new QuickGame(params);
}

// Original global registration0160EC08; native startup00888FF0.
Sim::IActivity::Prototype _QuickGame(UCrc32("QuickGame"),&QuickGame::Construct);

#include "../../frontend/database/FEDatabase.hpp"
#include "../../world/RaceParameters.hpp"
extern int SkipFE;
extern char SkipFERaceID[16];
extern eTrackDirection SkipFETrackDirection;
extern int SkipFENumLaps,SkipFEDisableTraffic,SkipFETrafficDensity,SkipFENumAICars;
extern eOpponentStrength SkipFEDifficulty;
extern int SkipFEDisableCops;

void QuickGame::HandleSkipFEOptions()
{
    if(!SkipFE || GRaceDatabase::Get().GetStartupRace() || !SkipFERaceID[0])
        return;
    GRaceDatabase* database=&GRaceDatabase::Get();
    unsigned int hash=Attrib::StringHash32(SkipFERaceID);
    GRaceParameters* parameters=database->GetRaceFromHash(hash);
    if(!parameters)
        return;
    GRaceCustom* race=GRaceDatabase::Get().AllocCustomRace(parameters);
    race->SetReversed(SkipFETrackDirection==eDIRECTION_BACKWARD);
    bool looping=parameters->GetIsLoopingRace();
    int laps=SkipFENumLaps;
    if(!looping) laps=1;
    race->SetNumLaps(laps);
    int disable_traffic=SkipFEDisableTraffic;
    int density=SkipFETrafficDensity;
    race->SetTrafficDensity(disable_traffic?0:density);
    race->SetNumOpponents(SkipFENumAICars);
    race->SetDifficulty(static_cast<GRace::Difficulty>(SkipFEDifficulty));
    if(SkipFEDisableCops)
        race->SetCopsEnabled(false);
    FEDatabase->RaceMode=race->GetRaceType();
    GRaceDatabase::Get().SetStartupRace(race,static_cast<GRace::Context>(0));
    GRaceDatabase::Get().FreeCustomRace(race);
}

#include "../../Main/Event.h"

// Original generated event types; declarations only, with their complete
// native eight-byte Event layout and no additional instance fields.

class ECommitRenderAssets : public Event
{
public:
    struct StaticData : public Event::StaticData {};
    ECommitRenderAssets();
    virtual ~ECommitRenderAssets();
    virtual const char* GetEventName() const;
};

void QuickGame::OnBeginState()
{
    switch(mState)
    {
    case RACESTATE_LOADING_PLAYERS:
        HandleSkipFEOptions();
        CreatePlayers();
        CreateCars(mStartLocation);
        break;
    case RACESTATE_LOADING_PLAYER_AUDIO:
        new ECommitAudioAssets;
        break;
    case RACESTATE_LOADING_PLAYER_MODELS:
        new ECommitRenderAssets;
        break;
    case RACESTATE_LOADING_ACTIVITIES:
        Sim::IActivity::CreateInstance(UCrc32("AvoidableManager"),Sim::Param());
        Sim::IActivity::CreateInstance(UCrc32("AICopManager"),Sim::Param());
        Sim::IActivity::CreateInstance(UCrc32("AITrafficManager"),Sim::Param());
        Sim::IActivity::CreateInstance(UCrc32("AIParkedCarSpawner"),Sim::Param());
        Sim::IActivity::CreateInstance(UCrc32("PathFinder"),Sim::Param());
        Sim::IActivity::CreateInstance(UCrc32("GameplayActivity"),Sim::Param());
        Sim::IActivity::CreateInstance(UCrc32("Gps"),Sim::Param());
        Sim::IActivity::CreateInstance(UCrc32("NISListenerActivity"),Sim::Param());
        break;
    case RACESTATE_LOADING_OPPONENT_AUDIO:
        new ECommitAudioAssets;
        break;
    case RACESTATE_LOADING_OPPONENT_MODELS:
        new ECommitRenderAssets;
        break;
    default:
        break;
    }
}

#include "../../ecstasy/Ecstasy.hpp"
#include "../../camera/Camera.hpp"
#include "../../../bware/inc/bMath.hpp"

extern eView eViews[24];

// PC 00901B1C: original global spelling/owner unproved; R24_CONT_CORE_T0061.
float gPcQuickGameTimeOverride = 1.0f;

// PC 006F4D10..006F4E9C; original OnManageTime__9QuickGameff.
float QuickGame::OnManageTime(float real_time_delta, float sim_speed)
{
    if (gPcQuickGameTimeOverride != 1.0f)
        return gPcQuickGameTimeOverride;

    IPlayer* player1 = IPlayer::First(PLAYER_LOCAL);
    Camera* camera = eViews[1].GetCamera();
    float camera_time = camera ? camera->GetSimTimeMultiplier() : 1.0f;
    if (Sim::GetUserMode() == Sim::USER_SPLIT_SCREEN)
        return 1.0f;

    float target_speed = 1.0f;
    float delta_speed = 0.0f;
    if (camera_time < 1.0f)
    {
        target_speed = camera_time > 0.01f ? camera_time : 0.01f;
        mInGameBreaker = false;
    }
    else if (!INIS::Exists())
    {
        if (player1 && player1->InGameBreaker())
        {
            mInGameBreaker = true;
            target_speed = 0.25f;
            delta_speed = 2.0f;
        }
        else if (mInGameBreaker && sim_speed < 1.0f)
        {
            delta_speed = 0.5f;
        }
        else
        {
            mInGameBreaker = false;
        }
    }
    else
    {
        mInGameBreaker = false;
    }

    if (sim_speed != target_speed)
    {
        if (delta_speed > 0.0f)
        {
            if (sim_speed < target_speed)
                sim_speed = PcScalarMinimum(static_cast<float>(
                    (sim_speed) +
                    (delta_speed) * real_time_delta),
                    target_speed);
            else
                sim_speed = PcScalarMaximum(static_cast<float>(
                    (sim_speed) -
                    (delta_speed) * real_time_delta),
                    target_speed);
        }
        else
        {
            sim_speed = target_speed;
        }
    }
    return sim_speed;
}

// Actual native readiness worker; original C++ spelling remains unconfirmed.
bool PcQuickGameMayRunSimulation();

Sim::State QuickGame::OnManageState(Sim::State state)
{
    if((state==Sim::STATE_INITIALIZING || state==Sim::STATE_NONE) && mState<RACESTATE_READY)
    {
        if(IsStateDone())
        {
            mState=static_cast<eState>(mState+1);
            OnBeginState();
        }
        return Sim::STATE_INITIALIZING;
    }
    return PcQuickGameMayRunSimulation()?Sim::STATE_ACTIVE:Sim::STATE_IDLE;
}

// Native0056B5B0..0056B5B6; temporary function/global placement by purpose.
extern bool inGameMoviePlaying_;
unsigned char PcGetMoviePlaybackState()
{
    return static_cast<unsigned char>(inGameMoviePlaying_);
}

// Original camera-owned storage. Reading it must observe the same flag that
// the TrackCop mover sets and clears; no second simulation flag is allocated.
extern bool TrackCopCameraMover_IdleSim;

bool PcQuickGameMayRunSimulation()
{
    if (TrackCopCameraMover_IdleSim) return false;
    if (PcGetMoviePlaybackState()) return false;
    if (INIS::Exists())
    {
        if (!INIS::Get()->IsLoaded())
            return false;
        if (INIS::Get()->InMovie())
            return false;
    }
    if (GRaceStatus::Exists() && GRaceStatus::Get().IsLoading())
        return false;
    if (GManager::Exists() && GManager::Get().GetIsWarping())
        return false;
    if (FEManager::Get() && FEManager::ShouldPauseSimulation(true))
        return false;
    return true;
}

void QuickGame::CreatePlayers()
{
    const bool splitScreen=Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN;
    Sim::IEntity* entity=Sim::IEntity::CreateInstance(UCrc32("LocalPlayer"),Sim::Param());
    IPlayer* player=entity->PcQueryInterface<IPlayer>();
    if (player)
    {
        player->SetControllerPort(FEDatabase->GetPlayersJoystickPort(0));
        player->SetSettings(0);
        player->SetRenderPort(1);
    }
    if (splitScreen)
    {
        entity=Sim::IEntity::CreateInstance(UCrc32("LocalPlayer"),Sim::Param());
        player=entity->PcQueryInterface<IPlayer>();
        if (player)
        {
            player->SetControllerPort(FEDatabase->GetPlayersJoystickPort(1));
            player->SetSettings(1);
            player->SetRenderPort(2);
        }
    }
}

// Original local type01611974. Native stack objects are436 bytes with the
// customization record at+10 and performance values at+1A8.
class CarBuilder
{
public:
    unsigned int Key;
    unsigned int Flags;
    const FECustomizationRecord* Customization;
    const Physics::Info::Performance* Performance;
    CarBuilder() : Key(0),Flags(11),Customization(0),Performance(0) {}
    void Match(float performance);
    void Match(const Physics::Info::Performance& performance);
    void Customize(const FECustomizationRecord& customization)
    {
        mCustomization=customization;
        Customization=&mCustomization;
    }
private:
    FECustomizationRecord mCustomization;
    Physics::Info::Performance mPerformance;
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(CarBuilder)==436,"Native CarBuilder layout");
#endif

void CarBuilder::Match(const Physics::Info::Performance& perf)
{
    Attrib::Gen::pvehicle vehicle(Key,0,0);
    if (Physics::Upgrades::MatchPerformance(vehicle,perf))
    {
        mPerformance=perf;
        Performance=&mPerformance;
    }
    else
        Performance=0;
}

void CarBuilder::Match(float performance)
{
    if (performance>0.0f)
    {
        Physics::Info::Performance matched;
        matched.Set(performance);
        Match(matched);
    }
}

extern const char* SkipFEPlayerCar;
extern const char* SkipFEPlayer2Car;
extern float SkipFEPlayerPerformance;

void QuickGame::CreateCars(const UMath::Vector3& startLoc)
{
    UMath::Vector3 position=startLoc;
    UMath::Vector3 direction=mStartDirection;
    if (!WWorld::Get().GetMapGroup())
        position=UMath::Vector3::kZero;
    WCollisionMgr collision(0,3);
    float height=0.0f;
    if (collision.GetWorldHeightAtPoint(position,height,0))
        position.y=height+1.0f;

    float heat=1.0f;
    CarBuilder playerCar;
    if (SkipFE && SkipFEPlayerCar && *SkipFEPlayerCar)
    {
        playerCar.Key=Attrib::StringToKey(SkipFEPlayerCar);
        playerCar.Match(SkipFEPlayerPerformance);
    }
    else
    {
        GRaceCustom* race=GRaceDatabase::Get().GetStartupRace();
        if (race)
        {
            const char* presetName=race->GetPlayerCarType();
            if (presetName && *presetName)
            {
                PresetCar* preset=FindFEPresetCar(bStringHashUpper(presetName));
                if (preset)
                {
                    playerCar.Key=static_cast<unsigned int>(preset->VehicleKey);
                    playerCar.Flags|=0x10;
                    FECustomizationRecord customization;
                    customization.BecomePreset(preset);
                    playerCar.Customize(customization);
                    playerCar.Match(race->GetPlayerCarPerformance());
                }
            }
        }
        if (!playerCar.Key)
        {
            unsigned int carHandle=FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SelectedCar[0];
            if (FEDatabase->IsCareerMode())
            {
                CareerSettings* career=FEDatabase->GetCareerSettings();
                carHandle=career->CurrentCar;
                if (career)
                {
                    FEPlayerCarDB* cars=FEDatabase->GetPlayerCarStable(0);
                    if (cars)
                    {
                        FECarRecord* car=cars->GetCarByIndex(career->CurrentCar);
                        if (car)
                        {
                            FECareerRecord* record=cars->GetCareerRecordByHandle(car->CareerHandle);
                            if (record)
                                heat=PcScalarMaximum(1.0f,record->GetVehicleHeat());
                        }
                    }
                }
            }
            FEPlayerCarDB* cars=FEDatabase->GetPlayerCarStable(0);
            FECarRecord* car=cars->GetCarRecordByHandle(carHandle);
            playerCar.Key=car->VehicleKey;
            FECustomizationRecord* customization=cars->GetCustomizationRecordByHandle(car->Customization);
            if (customization)
                playerCar.Customize(*customization);
        }
    }

    CarBuilder secondCar;
    if (Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN)
    {
        if (!SkipFE)
        {
            secondCar.Key=Attrib::StringToKey(FEDatabase->SplitScreenCarType);
            FECustomizationRecord* customization=FEDatabase->SplitScreenCustomization;
            if (customization)
            {
                secondCar.Customize(*customization);
                bFree(FEDatabase->SplitScreenCustomization);
            }
        }
        else
            secondCar.Key=Attrib::StringToKey(SkipFEPlayer2Car);
    }

    CarViewer::haveLoadedOnce=false;
    VehicleParams params(this,DRIVER_HUMAN,playerCar.Key,direction,position,
                         playerCar.Flags,playerCar.Customization,playerCar.Performance);
    ISimable* simable=ISimable::CreateInstance(UCrc32("PVehicle"),params);
    simable->Attach(IPlayer::First(PLAYER_LOCAL));
    IPerpetrator* perpetrator=simable->PcQueryInterface<IPerpetrator>();
    if (perpetrator)
        perpetrator->SetHeat(heat);
    if (secondCar.Key)
    {
        position.x=static_cast<float>((direction.x)*5.0f+position.x);
        position.y=static_cast<float>((direction.y)*5.0f+position.y);
        position.z=static_cast<float>((direction.z)*5.0f+position.z);
        VehicleParams secondParams(this,DRIVER_HUMAN,secondCar.Key,direction,position,
                                   secondCar.Flags,secondCar.Customization,secondCar.Performance);
        ISimable* second=ISimable::CreateInstance(UCrc32("PVehicle"),secondParams);
        const IPlayer::List& players=IPlayer::GetList(PLAYER_LOCAL);
        second->Attach(players.size()?players.back():0);
    }
}

extern unsigned char frontendLoadingPhaseDone;

bool QuickGame::IsStateDone() const
{
    switch (mState)
    {
    case RACESTATE_LOADING_WORLD:
        return !TheTrackStreamer.IsLoadingInProgress();
    case RACESTATE_LOADING_PLAYER_AUDIO:
        for (IVehicle** iter=IVehicle::GetList(VEHICLE_PLAYERS).begin();
             iter!=IVehicle::GetList(VEHICLE_PLAYERS).end();++iter)
        {
            IVehicle* vehicle=*iter;
            if (vehicle)
            {
                IAudible* audible=vehicle->PcQueryInterface<IAudible>();
                if (audible && !audible->IsAudible())
                    return false;
            }
        }
        return true;
    case RACESTATE_LOADING_PLAYER_MODELS:
        for (IVehicle** iter=IVehicle::GetList(VEHICLE_PLAYERS).begin();
             iter!=IVehicle::GetList(VEHICLE_PLAYERS).end();++iter)
        {
            IVehicle* vehicle=*iter;
            if (vehicle)
            {
                IRenderable* renderable=vehicle->PcQueryInterface<IRenderable>();
                if (renderable && !renderable->IsRenderable())
                    return false;
            }
        }
        return true;
    case RACESTATE_LOADING_UI:
        for (IHud** iter=IHud::GetList().begin();iter!=IHud::GetList().end();++iter)
            if (!(*iter)->AreResourcesLoaded())
                return false;
        return true;
    case RACESTATE_LOADING_OPPONENT_AUDIO:
        return !GRaceStatus::Exists() || !GRaceStatus::Get().IsAudioLoading();
    case RACESTATE_LOADING_OPPONENT_MODELS:
        if (GRaceStatus::Exists() && GRaceStatus::Get().IsModelsLoading())
            return false;
        if (GRaceDatabase::Get().GetStartupRace())
            return true;
        if (!GManager::Get().mStartFreeRoamPursuit)
            return true;
        ICopMgr::Get()->LockoutCops(false);
        {
            // The native compiler helper returns a signed 64-bit integer;
            // this caller passes only its low 32 bits, including invalid input.
            const float minimumHeat=GManager::Get().mQueuedPursuitMinHeat;
            const long long converted=
                (minimumHeat>=-9223372036854775808.0L &&
                 minimumHeat<9223372036854775808.0L)
                ?static_cast<long long>(minimumHeat):(-9223372036854775807LL-1LL);
            const std::uint32_t lowBits=static_cast<std::uint32_t>(converted);
            int heatLevel;
            std::memcpy(&heatLevel,&lowBits,sizeof(heatLevel));
            ICopMgr::Get()->PursueAtHeatLevel(heatLevel);
        }
        if (!ICopMgr::Get()->PlayerPursuitHasCop())
            return false;
        GManager::Get().mStartFreeRoamPursuit=false;
        GManager::Get().mQueuedPursuitMinHeat=0.0f;
        return true;
    case RACESTATE_LOADING_WAIT_FOR_USER_INPUT:
        if (LoadingTips::IsDoneShowingLoadingTips())
            return true;
        frontendLoadingPhaseDone=1;
        return false;
    case RACESTATE_LOADING_NIS:
        return !INIS::Exists() || INIS::Get()->IsLoaded();
    default:
        return true;
    }
}


// Native006F88F0..006F88F6; installed IVehicleCache table008B0984, entry+4.
const char* QuickGame::PcGetVehicleCacheName() const
{
    return "QuickGame";
}

// NFS.ELF OnlineGame:Tt29146. The PC activity interfaces occupy 0x68 bytes.
#include "../../World/OnlineManager.hpp"
#include "../../interfaces/simentities/IOnlinePlayer.h"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../online/RichPresence.hpp"

class OnlineGame : public Sim::Activity, public Sim::ITimeManager,
                   private Sim::IStateManager, public IVehicleCache,
                   public IGameState
{
public:
    OnlineGame(Sim::Param parms);
    virtual ~OnlineGame();
    static Sim::IActivity* Construct(Sim::Param parms);
    virtual bool InGameBreaker() const;
    virtual void RaceReset();
    virtual float OnManageTime(float, float);
    virtual Sim::State OnManageState(Sim::State state);
    virtual bool ShouldPauseInput();
    virtual const char* PcGetVehicleCacheName() const;
    virtual eVehicleCacheResult OnQueryVehicleCache(
        const IVehicle* removethis, const IVehicleCache* whosasking) const;
    virtual void OnRemovedVehicleCache(IVehicle*);
    void OnWorldLoaded();
    bool ArePlayersLoading() const;

private:
    enum eState {
        RACESTATE_LOADING_WORLD,
        RACESTATE_LOADING_PARTICIPANTS,
        RACESTATE_LOADING_DONE
    };
    eState mState;
    UMath::Vector3 mStartLocation;
    UMath::Vector3 mStartDirection;
    void CreatePlayersAndCars(const UMath::Vector3& startLoc);
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(OnlineGame) == 0x84, "PC OnlineGame allocation");
#endif

// PC 006F9BB0 and 006F8A20.
OnlineGame::OnlineGame(Sim::Param)
    : Sim::Activity(4), Sim::ITimeManager(this), Sim::IStateManager(this),
      IVehicleCache(this), IGameState(this), mState(RACESTATE_LOADING_WORLD),
      mStartLocation(UMath::Vector3::kZero)
{
    const unsigned int eventHash = SkipFE ? Attrib::StringHash32("4.1.4")
        : FEDatabase->GetOnlineSettings()->GetRaceSettings()->EventHash;
    GRaceParameters* race = GRaceDatabase::Get().GetRaceFromHash(eventHash);
    race->GetStartPosition(mStartLocation);
    race->GetStartDirection(mStartDirection);
    World_DEBUGStartLocation(mStartLocation, mStartDirection);
    Sim::SetStream(mStartLocation, false);
    RichPresence::Instance()->SetEventHash(eventHash);
    RichPresence::Instance()->SetIsRacing(true);
}

OnlineGame::~OnlineGame()
{
    RichPresence::Instance()->SetIsRacing(false);
}

// PC 006F9E10 and 00889070.
Sim::IActivity* OnlineGame::Construct(Sim::Param parms)
{
    return new OnlineGame(parms);
}

#pragma bss_seg(push, ".bss$NET")
Sim::IActivity::Prototype _OnlineGame(UCrc32("OnlineGame"), &OnlineGame::Construct);
#pragma bss_seg(pop)

// PC 006F8B30, 006F8B40 and 006F8B50.
bool OnlineGame::InGameBreaker() const { return false; }
void OnlineGame::RaceReset() {}
const char* OnlineGame::PcGetVehicleCacheName() const { return "OnlineGame"; }

// PC 006EA150. Only a finished local racer follows the post-race camera.
float OnlineGame::OnManageTime(float, float)
{
    OnlineRacer* racer = TheOnlineManager.GetLocalRacer();
    if (racer && racer->IsFinishedRacing())
    {
        Camera* camera = eViews[1].GetCamera();
        float camera_time = camera ? camera->GetSimTimeMultiplier() : 1.0f;
        if (camera_time < 1.0f)
            return camera_time > 0.01f ? camera_time : 0.01f;
    }
    return 1.0f;
}

// PC 006EF1D0.
bool OnlineGame::ShouldPauseInput()
{
    if (Sim::GetState() != Sim::STATE_ACTIVE || INIS::Exists())
        return true;
    if (FEManager::Get() && FEManager::ShouldPauseSimulation(true))
        return true;
    return TheOnlineManager.GetLocalRacer()->IsFinishedRacing();
}

// PC 006EF220 and 006EF260.
bool OnlineGame::ArePlayersLoading() const
{
    for (IVehicle** iter = IVehicle::GetList(VEHICLE_PLAYERS).begin();
         iter != IVehicle::GetList(VEHICLE_PLAYERS).end(); ++iter)
    {
        if ((*iter)->IsLoading())
            return true;
    }
    return false;
}

eVehicleCacheResult OnlineGame::OnQueryVehicleCache(
    const IVehicle* removethis, const IVehicleCache*) const
{
    for (IPlayer** iter = IPlayer::GetList(PLAYER_ALL).begin();
         iter != IPlayer::GetList(PLAYER_ALL).end(); ++iter)
    {
        if (UTL::COM::Comparator(removethis)((*iter)->GetSimable()))
            return VCR_WANT;
    }
    return VCR_DONTCARE;
}

// PC 006EA1B0.
void OnlineGame::OnRemovedVehicleCache(IVehicle*) {}

// PC 006F2850. Compute the shared performance target before creating any car.
void OnlineGame::CreatePlayersAndCars(const UMath::Vector3& startLoc)
{
    cOnlineSettings* settings = FEDatabase->GetOnlineSettings();
    Physics::Info::Performance best;
    for (int i = 0; i < 4; ++i)
    {
        OnlineRacer* racer = TheOnlineManager.GetOnlineRacer(i);
        if (!racer)
            continue;
        Attrib::Gen::pvehicle vehicle(racer->CarTypeKey, 0, 0);
        if (racer->IsCustomCar)
        {
            FECustomizationRecord& custom = racer->CarCustomization;
            if (!settings->UseNOS)
                custom.SetInstalledPhysics(Physics::Upgrades::PUT_NOS, 0);
            else if (settings->PerformanceMatching &&
                     Physics::Upgrades::GetMaxLevel(vehicle, Physics::Upgrades::PUT_NOS) >= 1)
                custom.SetInstalledPhysics(Physics::Upgrades::PUT_NOS, 1);
            custom.WriteRecordIntoPhysics(vehicle);
        }
        if (settings->PerformanceMatching)
        {
            Physics::Info::Performance performance;
            if (Physics::Info::ComputePerformance(vehicle, performance))
                best.Maximize(performance);
        }
    }

    UMath::Vector3 direction = mStartDirection;
    UMath::Vector3 position = startLoc;
    if (!WWorld::Get().GetMapGroup())
        position = UMath::Vector3::kZero;
    WCollisionMgr collision(0, 3);
    float height = 0.0f;
    if (collision.GetWorldHeightAtPoint(position, height, 0))
        position.y = height + 1.0f;

    for (int slot = 0; slot < 4; ++slot)
    {
        OnlineRacer* racer = TheOnlineManager.GetOnlineRacer(slot);
        if (!racer)
            continue;
        const bool isLocal = racer == TheOnlineManager.GetLocalRacer();
        Sim::IEntity* entity = Sim::IEntity::CreateInstance(
            UCrc32(isLocal ? "OnlineLocalPlayer" : "OnlineRemotePlayer"), Sim::Param());
        IPlayer* player = entity->PcQueryInterface<IPlayer>();
        if (!player)
            continue;

        int driverNum = racer->DriverNumber;
        float gridPos = static_cast<float>(driverNum) * 3.0f - 6.0f;
        UMath::Vector3 initialPos = position;
        initialPos.x += gridPos;

        Attrib::Gen::pvehicle vehicle(racer->CarTypeKey, 0, 0);
        const FECustomizationRecord* custom = racer->IsCustomCar ? &racer->CarCustomization : 0;
        unsigned int vp_flags = 2;
        if (!settings->UseNOS)
            vp_flags = 6;
        else if (settings->PerformanceMatching)
            vp_flags = 0x12;

        const Physics::Info::Performance* match = 0;
        if (settings->PerformanceMatching && Physics::Upgrades::MatchPerformance(vehicle, best))
            match = &best;
        VehicleParams params(this, isLocal ? DRIVER_HUMAN : DRIVER_REMOTE, racer->CarTypeKey,
                             direction, initialPos, vp_flags, custom, match);
        ISimable* simable = ISimable::CreateInstance(UCrc32("PVehicle"), params);
        simable->Attach(player);
        IOnlinePlayer* onlinePlayer = entity->PcQueryInterface<IOnlinePlayer>();
        if (onlinePlayer)
            onlinePlayer->SetOnlineRacer(racer);
        if (isLocal)
        {
            player->SetControllerPort(FEDatabase->GetPlayersJoystickPort(0));
            player->SetSettings(0);
            player->SetRenderPort(1);
        }
    }
    CarViewer::haveLoadedOnce = false;
}

// PC 006F2D70.
void OnlineGame::OnWorldLoaded()
{
    CreatePlayersAndCars(mStartLocation);
    Sim::IActivity::CreateInstance(UCrc32("GameplayActivity"), Sim::Param());
    Sim::IActivity::CreateInstance(UCrc32("PathFinder"), Sim::Param());
    Sim::IActivity::CreateInstance(UCrc32("Gps"), Sim::Param());
    Sim::IActivity::CreateInstance(UCrc32("NISListenerActivity"), Sim::Param());
}

// PC 006F2E70. Readiness is announced once, after the last car finishes loading.
Sim::State OnlineGame::OnManageState(Sim::State state)
{
    if (state == Sim::STATE_NONE)
        return mState == RACESTATE_LOADING_DONE ? state : Sim::STATE_INITIALIZING;
    if (state == Sim::STATE_INITIALIZING)
    {
        switch (mState)
        {
        case RACESTATE_LOADING_WORLD:
            if (!TheTrackStreamer.IsLoadingInProgress())
            {
                OnWorldLoaded();
                mState = RACESTATE_LOADING_PARTICIPANTS;
            }
            break;
        case RACESTATE_LOADING_PARTICIPANTS:
            if (!ArePlayersLoading())
            {
                mState = RACESTATE_LOADING_DONE;
                TheOnlineManager.ReadyStartLine();
            }
            break;
        case RACESTATE_LOADING_DONE:
            if (TheOnlineManager.GetState() == OLS_RACING)
                return Sim::STATE_ACTIVE;
            break;
        }
    }
    else if (state == Sim::STATE_ACTIVE &&
             TheOnlineManager.GetLocalRacer()->IsFinishedRacing() &&
             cFEng::Get()->IsPackagePushed("PostRace_Results.fng") &&
             FEManager::Get() && FEManager::ShouldPauseSimulation(true))
        return Sim::STATE_IDLE;
    return state;
}

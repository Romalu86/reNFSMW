#include "LocalPlayer.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../Main/Event.h"
#include "../SimTypes.h"
#include "../Simulation.h"
#include "../../interfaces/IFengHud.h"

LocalPlayer::LocalPlayer(Sim::Param params )
    : Sim::Entity(), IPlayer(this), Sim::Collision::IListener(),
      mFFB(0), mWheelDevice(0), mRenderPort(-1), mControllerPort(-1),
      mSettingIndex(-1), mName(""), mNeighbourhoodHash(0), mHud(0),
      mHudTask(0), mSpeech(0), mInGameBreaker(false), mGameBreakerCharge(1.0f),
      mCostToStatePursuitHandle(0)
{
    Sim::IEntity::AddToList(ENTITY_PLAYERS);
    IPlayer::AddToList(PLAYER_LOCAL);
    IPlayer::AddToList(PLAYER_ALL);
    mSpeech=Sim::IActivity::CreateInstance(UCrc32("SoundAI"),Sim::Param());
    if(mSpeech)
        Sim::Entity::Attach(mSpeech);
    mHudTask=AddTask(UCrc32("WorldUpdate"),1.0f,0.0f,Sim::TASK_FRAME_VARIABLE);
}

LocalPlayer::~LocalPlayer()
{
    if(mFFB)
    {
        mFFB->ResetEffects();
        mFFB=0;
    }
    SetGameBreaker(false);
    RemoveTask(mHudTask);
    ReleaseHud();
    if(mSpeech)
        mSpeech->Release();
    Sim::Collision::RemoveListener(this);
}

// Original static prototype; its native startup registers the same factory.
Sim::IEntity::Prototype _LocalPlayer(UCrc32("LocalPlayer"),&LocalPlayer::Construct);

void LocalPlayer::ReleaseHud()
{
    if(mHud)
    {
        mHud->Release();
        mHud=0;
    }
}

bool LocalPlayer::OnTask(HSIMTASK htask,float dT)
{
    if(htask!=mHudTask)
        return false;
    float realTimeStep=0.0f;
    const float speed=Sim::GetSpeed();
    if(speed>9.999999974752427e-7f)
        realTimeStep=dT/speed;
    UpdateHud(dT);
    DoGameBreaker(dT,realTimeStep);
    DoFFB();
    return true;
}

// Exact existing generated event declaration; dedicated header owner absent.
class EPursuitBreaker : public Event
{
public:
    // Original nested type record 0x0121F2BC.
    struct StaticData : public Event::StaticData
    {
        int fBegin;
    };
    EPursuitBreaker(int pBegin);
    virtual ~EPursuitBreaker();
    virtual const char* GetEventName() const;
private:
    int fBegin;
};


PlayerSettings* LocalPlayer::GetSettings() const
{
    return mSettingIndex >= 0 ? FEDatabase->GetPlayerSettings(mSettingIndex) : 0;
}


IFeedback* LocalPlayer::GetFFB()
{
    return mFFB;
}


ISteeringWheel* LocalPlayer::GetSteeringDevice()
{
    return mWheelDevice;
}


bool LocalPlayer::CanRechargeNOS() const
{
    return (!mInGameBreaker) ? true : false;
}


void LocalPlayer::ResetGameBreaker(bool full)
{
    mGameBreakerCharge = full ? 1.0f : 0.0f;
    SetGameBreaker(false);
}


bool LocalPlayer::ToggleGameBreaker()
{
    if (!CanDoGameBreaker() && !mInGameBreaker)
        return false;
    if (mInGameBreaker)
        SetGameBreaker(false);
    else if (mGameBreakerCharge > 0.0f)
        SetGameBreaker(true);
    else
        return false;
    return true;
}


void LocalPlayer::SetGameBreaker(bool on)
{
    if (on != mInGameBreaker) {
        new EPursuitBreaker(on ? 1 : 0);
        mInGameBreaker = on;
    }
}

#include "../Simulation.h"
#include "../SimTypes.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simactivities/INIS.h"
#include "../../Input/IOModule.h"
#include "../../Input/InputDevice.h"
#include "../../../bware/inc/bMath.hpp"
unsigned char gPcGameBreakerDrainInhibited=0;
float gPcGameBreakerRechargeSeconds=25.0f;
float gPcGameBreakerRechargeSpeed=100.0f;
unsigned int gPcCollisionFeedbackEnabled=1;

void LocalPlayer::OnAttached(IAttachable* other)
{
    IVehicle* vehicle=other->PcQueryInterface<IVehicle>();
    if(vehicle)
    {
        if(mSpeech) mSpeech->Attach(vehicle);
        Sim::Collision::AddListener(this,vehicle,"LocalPlayer");
    }
}

void LocalPlayer::OnDetached(IAttachable* other)
{
    IVehicle* vehicle=other->PcQueryInterface<IVehicle>();
    if(vehicle)
    {
        if(mSpeech) mSpeech->Detach(vehicle);
        Sim::Collision::RemoveListener(this,vehicle);
        SetGameBreaker(false);
    }
    if(mSpeech&&PcCompareCOMIdentity(mSpeech,other)) mSpeech=0;
    Sim::Entity::OnDetached(other);
}

bool LocalPlayer::CanDoGameBreaker()
{
    if(Sim::GetUserMode()!=Sim::USER_SINGLE) return false;
    ISimable* simable=GetSimable();
    if(!simable||INIS::Exists()) return false;
    IVehicle* vehicle;
    simable->PcQueryInterface(&vehicle);
    if(!vehicle) return false;
    if(vehicle->GetSpeedometer()*2.236989974975586f<30.0f) return false;
    if(vehicle->IsAnimating()||vehicle->IsStaging()||vehicle->IsLoading()) return false;
    return true;
}

void LocalPlayer::DoGameBreaker(float dT,float dT_real)
{
    if(!CanDoGameBreaker()) { SetGameBreaker(false); return; }
    ISimable* simable=GetSimable();
    if(!simable) { SetGameBreaker(false); return; }
    IVehicle* vehicle;
    simable->PcQueryInterface(&vehicle);
    if(!vehicle) { SetGameBreaker(false); return; }
    const long double speed=static_cast<float>(vehicle->GetSpeedometer())*2.236989974975586f;
    if(mInGameBreaker)
    {
        if(!gPcGameBreakerDrainInhibited)
            mGameBreakerCharge=PcScalarMaximum(mGameBreakerCharge
                -dT_real*0.10000000149011612f,0.0f);
    }
    else if(speed>gPcGameBreakerRechargeSpeed)
        mGameBreakerCharge=PcScalarMinimum(dT
            /gPcGameBreakerRechargeSeconds+mGameBreakerCharge,1.0f);
    if(mGameBreakerCharge<=0.0f) SetGameBreaker(false);
}

#pragma optimize("s", on)
#pragma auto_inline(off)
void LocalPlayer::SetControllerPort(int port)
{
    if(port==mControllerPort) return;
    mControllerPort=port;
    if(mFFB)
    {
        mFFB->ResetEffects();
        mFFB=0;
    }
    mWheelDevice=0;
    if(mControllerPort>=0)
    {
        InputDevice* device=IOModule::GetIOModule().GetDevice(mControllerPort);
        if(device)
        {
            UTL::COM::IUnknown* interfaces=device->GetInterfaces();
            mFFB=interfaces?interfaces->PcQueryInterface<IFeedback>():0;
            UTL::COM::IUnknown* secondary=device->GetSecondaryDevice();
            mWheelDevice=secondary?secondary->PcQueryInterface<ISteeringWheel>():0;
        }
    }
    if(mFFB) mFFB->ResetEffects();
}
#pragma auto_inline(on)
#pragma optimize("", on)

void LocalPlayer::OnCollision(const Sim::Collision::Info& info)
{
    if(!info.objA) return;
    ISimable* first=ISimable::FindInstance(info.objA);
    if(!first) return;
    if(info.type==Sim::Collision::Info::OBJECT&&info.objB)
        ISimable::FindInstance(info.objB);
    PlayerSettings* settings=GetSettings();
    if(mFFB&&settings&&settings->Rumble&&gPcCollisionFeedbackEnabled)
        mFFB->ReportCollision(info,PcCompareCOMIdentity(first,GetSimable()));
}

// R26: complete native 006F8F40..006F8F43; temporary original method spelling.
bool LocalPlayer::PcIsLocalPlayer() const
{
    return true;
}

#include "../../world/TrackPath.hpp"
#include "../../interfaces/simactivities/IGameState.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../interfaces/simables/IEngineDamage.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/ISpikeable.h"
#include "../SimSurface.h"

char* GetTranslatedString(int hash);

#pragma optimize("y", off)
#pragma auto_inline(off)
void LocalPlayer::UpdateNeighbourhood()
{
    const UMath::Vector3& position=GetPosition();
    const bVector2 point(position.z, -position.x);
    TrackPathZone* zone=TheTrackPathManager.FindZone(
        &point,static_cast<eTrackPathZoneType>(11),0);
    const unsigned int neighbourhoodHash=zone?static_cast<unsigned int>(zone->Data[0]):0;
    if(neighbourhoodHash==mNeighbourhoodHash)
        return;
    if(mHud)
    {
        IGenericMessage* message;
        mHud->PcQueryInterface(&message);
        if(message&&neighbourhoodHash)
            message->RequestGenericMessage(GetTranslatedString(static_cast<int>(neighbourhoodHash)),
                false,0xA19BB14Cu,0,0,GenericMessage_Priority_5);
    }
    mNeighbourhoodHash=neighbourhoodHash;
}
#pragma auto_inline(on)
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma auto_inline(off)
bool LocalPlayer::CanUpdateForceFeedback()
{
    GetSettings();
    if(!gPcCollisionFeedbackEnabled)
        return false;
    IGameState* gameState=IGameState::Get();
    if(!gameState)
        return false;
    Sim::IStateManager* stateManager=gameState->PcQueryInterface<Sim::IStateManager>();
    if(!stateManager||stateManager->ShouldPauseInput())
        return false;
    ISimable* simable=GetSimable();
    if(!simable)
        return false;
    IHumanAI* human=simable->PcQueryInterface<IHumanAI>();
    if(!human||human->GetAiControl())
        return false;
    IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
    return vehicle&&!vehicle->IsAnimating();
}
#pragma auto_inline(on)
#pragma optimize("", on)

void LocalPlayer::DoFFB()
{
    if(!mFFB)
        return;
    if(!CanUpdateForceFeedback())
    {
        mFFB->PauseEffects();
        return;
    }
    if(mWheelDevice&&mWheelDevice->IsConnected())
    {
        mWheelDevice->UpdateForces(this);
        return;
    }
    ISimable* simable=GetSimable();
    if(!simable)
        return;
    IInput* input=simable->PcQueryInterface<IInput>();
    if(!input)
        return;
    IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
    if(!vehicle)
        return;
    ISuspension* suspension=simable->PcQueryInterface<ISuspension>();
    if(!suspension)
        return;
    IEngine* engine=simable->PcQueryInterface<IEngine>();
    if(!engine)
        return;
    ITransmission* transmission=simable->PcQueryInterface<ITransmission>();
    if(!transmission)
        return;
    mFFB->ResumeEffects();
    mFFB->BeginUpdate();
    for(unsigned int wheel=0;wheel<suspension->GetNumWheels();++wheel)
    {
        ISpikeable* spikeable=simable->PcQueryInterface<ISpikeable>();
        const bool damaged=spikeable&&static_cast<int>(spikeable->GetTireDamage(wheel))!=0;
        const bool onGround=suspension->IsWheelOnGround(wheel);
        const unsigned int surfaceKey=0xD929E923u;
        SimSurface surface(onGround && damaged
            ? static_cast<const SimSurface&>(SimSurface(surfaceKey))
            : (onGround ? suspension->GetWheelRoadSurface(wheel) : SimSurface::kNull));
        const float slip=PcScalarAbsoluteOrdered(suspension->GetWheelSlip(wheel));
        const float skid=PcScalarAbsoluteOrdered(suspension->GetWheelSkid(wheel));
        const bool front=wheel<2;
        mFFB->UpdateTireSlip(front,surface,slip);
        mFFB->UpdateTireSkid(front,surface,skid);
        mFFB->UpdateRoadNoise(front,surface,vehicle->GetAbsoluteSpeed());
    }
    const float gas=input->GetControls().fGas;
    const float minimumRPM=engine->GetMinRPM();
    const float rpm=engine->GetRPM();
    const float rpmRange=(engine->GetRedline())-minimumRPM;
    float normalizedRPM=0.0f;
    if(rpmRange>0.0f)
        normalizedRPM=PcClampScalarUpperFirst(
            static_cast<float>(((rpm)-minimumRPM)/rpmRange),0.0f,1.0f);
    mFFB->UpdateRPM(normalizedRPM,0.0f,gas);
    mFFB->UpdateShiftPotential(transmission->GetShiftPotential());
    if(engine->HasNOS())
    {
        const float capacity=engine->GetNOSCapacity();
        const bool engaged=engine->IsNOSEngaged();
        mFFB->UpdateNOS(engaged,capacity);
    }
    IEngineDamage* damage=simable->PcQueryInterface<IEngineDamage>();
    if(damage)
        mFFB->UpdateEngineBlown(damage->IsBlown()||damage->IsSabotaged());
    else
        mFFB->UpdateShifting(transmission->IsGearChanging()&&vehicle->GetSpeed()>0.10000000149011612f);
    mFFB->EndUpdate();
}

#include "../../frontend/hud/FEPkg_Hud.hpp"

void LocalPlayer::SetHud(ePlayerHudType ht)
{
    if(ht==PHT_NONE)
    {
        ReleaseHud();
        return;
    }
    if(mSettingIndex<0)
        return;
    const char* package=HudResourceManager::GetHudFengName(ht);
    if(!package)
    {
        ReleaseHud();
        return;
    }
    ReleaseHud();
    mHud=new ("FEngHUD", 0) FEngHud(ht,package,this,mSettingIndex);
}

#include "../../interfaces/simables/IInductable.h"
#include "../../interfaces/simables/ICarAudio.h"
#include "../../interfaces/simentities/IOnlinePlayer.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GManager.h"
#include "../../Gameplay/GMilestone.h"
#include "../../Gameplay/GInfractionManager.h"
#include "../../world/OnlineManager.hpp"
#include "../../frontend/menuscreens/ingame/FEPkg_PostRace.hpp"

void LocalPlayer::UpdateHud(float dT)
{
    ISpeedometer* speedometer;
    if(!mHud)
        return;
    ISimable* simable=GetSimable();
    if(!simable)
        return;
    IVehicle* vehicle;
    simable->PcQueryInterface(&vehicle);
    if(!vehicle)
        return;
    IHumanAI* human;
    simable->PcQueryInterface(&human);
    if(!human)
        return;
    if(!simable->PcQueryInterface<ISuspension>())
        return;
    IEngine* engine=simable->PcQueryInterface<IEngine>();
    if(!engine)
        return;
    IDragEngine* dragEngine=simable->PcQueryInterface<IDragEngine>();
    IEngineDamage* engineDamage=simable->PcQueryInterface<IEngineDamage>();
    IInductable* inductable=simable->PcQueryInterface<IInductable>();
    ITransmission* transmission=simable->PcQueryInterface<ITransmission>();
    if(!transmission)
        return;
    IPursuit* pursuit=vehicle->GetAIVehiclePtr()->GetPursuit();
    IPerpetrator* perpetrator=vehicle->PcQueryInterface<IPerpetrator>();
    if (mHud->PcQueryInterface(&speedometer))
        speedometer->SetSpeed(vehicle->GetSpeed());
    if(ITachometer* tachometer=mHud->PcQueryInterface<ITachometer>())
    {
        const bool staging=vehicle->IsStaging();
        float rpm=engine->GetRPM();
        if(!staging&&static_cast<int>(vehicle->GetDriverStyle())!=1)
            if(ICarAudio* audio=simable->PcQueryInterface<ICarAudio>())
                rpm=audio->GetRPM();
        tachometer->SetRpm(rpm);
        const float maximumRPM=engine->GetMaxRPM();
        const float redline=engine->GetRedline();
        tachometer->SetRevLimiter(redline,maximumRPM);
        const ShiftPotential potential=transmission->GetShiftPotential();
        const GearID gear=transmission->GetGear();
        tachometer->SetGear(gear,potential,true);
        tachometer->SetShifting(transmission->IsGearChanging());
        tachometer->SetInPerfectLaunchRange(false);
        if(vehicle->IsStaging())
            if(IRaceEngine* raceEngine=engine->PcQueryInterface<IRaceEngine>())
            {
                float width=0.0f;
                const float start=raceEngine->GetPerfectLaunchRange(width);
                if(width>0.0f&&start>0.0f&&rpm>=start
                    &&(start)+width>=rpm)
                    tachometer->SetInPerfectLaunchRange(true);
            }
    }
    if(IShiftUpdater* shift=mHud->PcQueryInterface<IShiftUpdater>())
    {
        const bool manual=!vehicle->IsStaging();
        const ShiftPotential potential=transmission->GetShiftPotential();
        const ShiftStatus status=transmission->GetShiftStatus();
        const GearID gear=transmission->GetGear();
        shift->SetGear(gear,status,potential,manual);
        if(dragEngine)
            shift->SetEngineTemp(dragEngine->GetHeat());
        if(engineDamage)
            shift->SetEngineBlown(engineDamage->IsBlown());
    }
    if(inductable)
    {
        mHud->SetHasTurbo(static_cast<int>(inductable->InductionType())!=0);
        if(ITurbometer* turbo=mHud->PcQueryInterface<ITurbometer>())
            turbo->SetInductionPsi(inductable->GetInductionPSI());
    }
    if(dragEngine)
        if(IEngineTempGauge* temperature=mHud->PcQueryInterface<IEngineTempGauge>())
            temperature->SetEngineTemp(dragEngine->GetHeat());
    if(INos* nitrous=mHud->PcQueryInterface<INos>())
    {
        float capacity=engine->GetNOSCapacity();
        if((FEDatabase->GetGameMode()&(eFE_GAME_MODE_ONLINE|eFE_GAME_MODE_LAN))
            &&!FEDatabase->OnlineSettings.UseNOS)
            capacity=0.0f;
        nitrous->SetNos(capacity);
    }
    if(ISpeedBreakerMeter* speedBreaker=mHud->PcQueryInterface<ISpeedBreakerMeter>())
        speedBreaker->SetPursuitLevel(mGameBreakerCharge);
    mHud->PcQueryInterface<IGetAwayMeter>();
    if(GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming
        ||GRaceStatus::Get().GetRaceParameters()->GetIsPursuitRace())
        if(IPursuitBoard* board=mHud->PcQueryInterface<IPursuitBoard>())
        {
            mHud->SetInPursuit(pursuit&&!pursuit->IsPursuitBailed());
            board->SetInPursuit(pursuit&&!pursuit->IsPursuitBailed());
            if(pursuit)
            {
                board->SetIsInView(pursuit->IsPerpInSight());
                board->SetPursuitDuration(pursuit->GetPursuitDuration());
                board->SetCooldownTimeRemaining(pursuit->GetCoolDownTimeRemaining());
                board->SetCooldownTimeRequired(pursuit->GetCoolDownTimeRequired());
                board->SetNumCopsInPursuit(pursuit->GetNumCopsRemainingInWave());
                const int recentPoints=pursuit->GetMostRecentCopDestroyedRepPoints();
                const int multiplier=pursuit->GetCopDestroyedBonusMultiplier();
                const UCrc32 type=pursuit->GetMostRecentCopDestroyedType();
                const int destroyed=pursuit->GetNumCopsDestroyed();
                board->SetNumCopsDestroyed(destroyed,type,multiplier,recentPoints);
                board->SetNumCopsDamaged(pursuit->GetNumCopsDamaged());
                board->SetTotalNumCopsInvolved(pursuit->GetTotalNumCopsInvolved());
                board->SetHeliInvolvedInPursuit(pursuit->IsHeliInPursuit());
                const bool busted=pursuit->IsPerpBusted();
                const float timeUntilBusted=pursuit->TimeUntilBusted();
                board->SetTimeUntilBusted(timeUntilBusted,busted);
                board->SetTimeUntilBackup(pursuit->GetTimeToBackupSpawned());
                if(perpetrator)
                {
                    float hidden=0.0f;
                    board->SetIsHiding(perpetrator->IsPartiallyHidden(hidden));
                    board->SetTimeUntilHidden(hidden);
                    const int destroyedPoints=perpetrator->GetPendingRepPointsFromCopDestruction();
                    const int normalPoints=perpetrator->GetPendingRepPointsNormal();
                    board->SetPursuitRep(static_cast<int>(
                        static_cast<unsigned int>(destroyedPoints)+static_cast<unsigned int>(normalPoints)));
                }
            }
        }
    if(IMilestoneBoard* board=mHud->PcQueryInterface<IMilestoneBoard>())
    {
        if(GRaceStatus::Exists())
        {
            GRaceParameters* parameters=GRaceStatus::Get().GetRaceParameters();
            if(parameters&&parameters->GetIsPursuitRace()&&!FEDatabase->IsFinalEpicChase())
            {
                board->SetNumberOfMilestones(1);
                board->SetChallengeSeries(true);
                board->SetMilestoneIconHash(0,static_cast<int>(FEDatabase->GetMilestoneIconHash(
                    parameters->GetChallengeType(),true)));
                board->SetMilestoneType(0,parameters->GetChallengeType());
                board->SetMilestoneGoal(0,parameters->GetChallengeGoal());
                board->SetMilestoneCurrValue(0,GManager::Get().GetValue(parameters->GetChallengeType()));
                board->SetMilestoneHeaderHash(0,parameters->GetLocalizationTag());
                const float current=GManager::Get().GetValue(parameters->GetChallengeType());
                board->SetMilestoneComplete(0,parameters->GetChallengeGoal()<=current);
            }
            else if(pursuit&&!pursuit->IsPursuitBailed())
            {
                const unsigned int bin=FEDatabase->CurrentUserProfiles[0]->GetCareer()->CurrentBin;
                GMilestone* milestone=GManager::Get().GetFirstMilestone(false,bin);
                unsigned char index=0;
                while(milestone)
                {
                    board->SetMilestoneIconHash(index,static_cast<int>(
                        FEDatabase->GetMilestoneIconHash(milestone->GetTypeKey(),true)));
                    board->SetMilestoneType(index,milestone->GetTypeKey());
                    board->SetMilestoneGoal(index,milestone->GetRequiredValue());
                    board->SetMilestoneCurrValue(index,milestone->GetCurrentValue());
                    board->SetMilestoneHeaderHash(index,milestone->GetLocalizationTag());
                    board->SetMilestoneComplete(index,
                        milestone->GetIsDonePendingEscape()||milestone->GetIsAwarded());
                    milestone=GManager::Get().GetNextMilestone(milestone,false,bin);
                    ++index;
                }
                board->SetNumberOfMilestones(index);
                board->SetChallengeSeries(false);
            }
        }
        board->SetInPursuit(pursuit&&!pursuit->IsPursuitBailed());
    }
    if(IBustedMeter* meter=mHud->PcQueryInterface<IBustedMeter>())
    {
        meter->SetInPursuit(pursuit&&!pursuit->IsPursuitBailed());
        if(pursuit)
        {
            meter->SetTimeUntilBusted(pursuit->TimeUntilBusted());
            meter->SetIsBusted(pursuit->IsPerpBusted());
            if(perpetrator)
            {
                float hidden=0.0f;
                meter->SetIsHiding(perpetrator->IsPartiallyHidden(hidden));
            }
        }
    }
    if(GRaceStatus::IsTollboothRace())
        if(ITimeExtension* extension=mHud->PcQueryInterface<ITimeExtension>())
            extension->SetPlayerLapTime(GRaceStatus::Get().GetRaceTimeRemaining());
    if(GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing)
        if(IRaceInformation* information=mHud->PcQueryInterface<IRaceInformation>())
        {
            GRaceStatus& status=GRaceStatus::Get();
            information->SetNumRacers(status.GetRacerCount());
            information->SetNumLaps(status.GetRaceParameters()->GetNumLaps());
            if(GRacerInfo* racer=status.GetRacerInfo(GetSimable()))
            {
                information->SetPlayerPosition(racer->GetRanking());
                information->SetPlayerLapNumber(racer->GetLapsCompleted()+1);
                const int raceType=static_cast<int>(status.GetRaceType());
                if(raceType>=6&&raceType<=7)
                {
                    const float remaining=status.GetRaceTimeRemaining();
                    const float limit=status.GetRaceParameters()->GetTimeLimit();
                    information->SetPlayerPercentComplete(static_cast<float>(
                        (1.0f-(remaining)/limit)*100.0f));
                }
                else
                    information->SetPlayerPercentComplete(racer->GetHudPctRaceComplete());
                if(status.GetIsTimeLimited())
                {
                    information->SetPlayerLapTime(status.GetRaceTimeRemaining());
                    information->SetSuddenDeathMode(status.GetIsSuddenDeath());
                }
                else
                {
                    information->SetPlayerLapTime(racer->GetRaceTime());
                    information->SetSuddenDeathMode(false);
                }
                if(GRaceStatus::IsTollboothRace())
                {
                    information->SetPlayerTollboothsCrossed(
                        racer->GetTollboothsCrossed()+(racer->IsFinishedRacing()?1:0));
                    information->SetNumTollbooths(status.GetNumRaceTollbooths()+1);
                }
            }
        }
    if(GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing)
        if(ILeaderBoard* board=mHud->PcQueryInterface<ILeaderBoard>())
        {
            GRaceStatus& status=GRaceStatus::Get();
            board->SetNumRacers(status.GetRacerCount());
            board->SetNumLaps(status.GetRaceParameters()->GetNumLaps());
            GRacerInfo* playerInfo=GRaceStatus::Get().GetRacerInfo(GetSimable());
            for(int row=0;row<4;++row)
            {
                int racerIndex=-1;
                for(int index=0;index<status.GetRacerCount();++index)
                    if(status.GetRacerInfo(index).GetRanking()==row+1)
                    {
                        racerIndex=index;
                        break;
                    }
                board->SetRacerHasHeadset(row,false);
                if(racerIndex<0)
                    continue;
                GRacerInfo& racer=status.GetRacerInfo(racerIndex);
                if(TheOnlineManager.IsOnlineRace())
                    if(ISimable* remoteSimable=racer.GetSimable())
                        if(IPlayer* remotePlayer=remoteSimable->GetPlayer())
                            if(IOnlinePlayer* onlinePlayer=remotePlayer->PcQueryInterface<IOnlinePlayer>())
                                if(OnlineRacer* onlineRacer=onlinePlayer->GetOnlineRacer())
                                    board->SetRacerHasHeadset(row,onlineRacer->HasHeadset());
                if(&racer==playerInfo)
                    board->SetPlayerIndex(row);
                board->SetRacerName(row,racer.GetName());
                board->SetRacerNum(row,racer.GetRanking());
                board->SetRacerTotalPoints(row,racer.GetPointTotal());
                const float raceTime=racer.GetRaceTime();
                const float percent=racer.GetHudPctRaceComplete();
                board->SetRacerPercentComplete(row,percent,raceTime,this);
                const int laps=racer.GetLapsCompleted();
                const float lapTime=racer.GetLapTime();
                board->SetRacerNumLapsCompleted(row,laps,lapTime,this);
                board->SetRacerIsBusted(row,racer.GetIsBusted());
                board->SetRacerIsKoed(row,racer.GetIsKnockedOut());
            }
        }
    if(ICostToState* cost=mHud->PcQueryInterface<ICostToState>())
    {
        if(pursuit&&!pursuit->IsPursuitBailed())
        {
            cost->SetInPursuit(true);
            Sim::IActivity* activity=pursuit->PcQueryInterface<Sim::IActivity>();
            if(activity&&activity->GetInstanceHandle()!=mCostToStatePursuitHandle)
            {
                cost->SetCostToState(0);
                mCostToStatePursuitHandle=activity->GetInstanceHandle();
            }
            cost->SetCostToState(static_cast<int>(pursuit->CalcTotalCostToState()));
        }
        else
            cost->SetInPursuit(false);
    }
    if(IWrongWay* wrongWay=mHud->PcQueryInterface<IWrongWay>())
        wrongWay->SetWrongWay(human->IsFacingWrongWay());
    if(IHeatMeter* heat=mHud->PcQueryInterface<IHeatMeter>())
        if(perpetrator)
        {
            const float value=perpetrator->GetHeat();
            heat->SetVehicleHeat(value);
            GManager::Get().TrackValue("heat_meter",value);
        }
    const bool cooling=pursuit&&pursuit->GetPursuitStatus()==PS_COOL_DOWN;
    DoRadar(pursuit&&!pursuit->IsPursuitBailed(),cooling);
    if(mHud)
        mHud->Update(this,dT);
    if(pursuit&&!pursuit->IsPursuitBailed()&&pursuit->GetMinDistanceToTarget()<25.0f)
    {
        const float speed=vehicle->GetSpeed();
        const bool reckless=speed>89.4000015258789f;
        const bool speeding=speed>80.5f;
        const bool racing=speed>67.0f;
        GInfractionManager::Get().ReportRacing(racing);
        GInfractionManager::Get().ReportRecklessDriving(reckless);
        GInfractionManager::Get().ReportSpeeding(speeding);
    }
    if(GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming)
        UpdateNeighbourhood();
    PostRacePursuitScreen::GetPursuitData().PopulateData(pursuit,perpetrator,-1);
}

#include "../../Gameplay/GSpeedTrap.h"
#include "../../Gameplay/GTrigger.h"
#include "../../interfaces/simables/IRigidBody.h"
#include <cmath>

namespace VehicleClass { extern const UCrc32 CHOPPER; }
static float radarHalfAngleRadians=0.785398185253143310546875f;

void LocalPlayer::DoRadar(bool inPursuit,bool isCoolingDown)
{
    if(!GRaceStatus::Exists())
        return;
    IRadarDetector* detector;
    mHud->PcQueryInterface(&detector);
    if(!detector)
        return;
    detector->SetInPursuit(inPursuit);
    detector->SetIsCoolingDown(isCoolingDown);
    ISimable* simable=GetSimable();
    if(!simable)
    {
        detector->SetTarget(IRadarDetector::RADAR_TARGET_NONE,0.0f,0.0f);
        return;
    }
    IVehicle* vehicle;
    simable->PcQueryInterface(&vehicle);
    if(!vehicle)
    {
        detector->SetTarget(IRadarDetector::RADAR_TARGET_NONE,0.0f,0.0f);
        return;
    }
    IRigidBody* rigidBody=vehicle->PcQueryInterface<IRigidBody>();
    if(!rigidBody)
    {
        detector->SetTarget(IRadarDetector::RADAR_TARGET_NONE,0.0f,0.0f);
        return;
    }
    IPerpetrator* perpetrator=vehicle->PcQueryInterface<IPerpetrator>();
    if(!perpetrator)
        return;
    const float cosine=static_cast<float>(std::cos(static_cast<long double>(radarHalfAngleRadians)));
    UMath::Vector3 forward;
    rigidBody->GetForwardVector(forward);
    PcNormalizeUMathVector3InPlace(forward);
    const UMath::Vector3 position=rigidBody->GetPosition();
    IRadarDetector::RadarTarget target=IRadarDetector::RADAR_TARGET_NONE;
    float closestDistance=310.0f;
    float closestDot=1.0f;
    UMath::Vector3 closestDirection = {};
    GRaceStatus& status=GRaceStatus::Get();
    if(status.GetPlayMode()==GRaceStatus::kPlayMode_Roaming)
    {
        const unsigned int count=GManager::Get().GetNumSpeedTraps();
        for(unsigned int index=0;index<count;++index)
        {
            GSpeedTrap* trap=GManager::Get().GetSpeedTrap(index);
            if(!trap->GetIsActive())
                continue;
            GTrigger* trigger=trap->GetTrapTrigger();
            if(!trigger||!trigger->IsEnabled())
                continue;
            UMath::Vector3 point;
            trigger->GetPosition(point);
            UMath::Vector3 direction={point.x-position.x,point.y-position.y,point.z-position.z};
            const float distance=PcNormalizeUMathVector3InPlace(direction);
            if(distance<=300.0f)
            {
                const long double dot=(static_cast<long double>(forward.z)*direction.z
                    +static_cast<long double>(forward.y)*direction.y)
                    +static_cast<long double>(direction.x)*forward.x;
                if(!(dot<cosine)&&!(distance>=closestDistance))
                {
                    closestDot=static_cast<float>(dot);
                    closestDistance=distance;
                    target=IRadarDetector::RADAR_TARGET_CAMERA;
                    closestDirection=direction;
                }
            }
        }
    }
    else if(static_cast<int>(status.GetRaceType())==5&&perpetrator->GetRacerInfo())
    {
        const int count=status.GetNumRaceSpeedTraps();
        for(int index=0;index<count;++index)
        {
            GTrigger* trigger=status.GetRaceSpeedTrap(index);
            if(!trigger||!trigger->IsEnabled())
                continue;
            UMath::Vector3 point;
            trigger->GetPosition(point);
            UMath::Vector3 direction={point.x-position.x,point.y-position.y,point.z-position.z};
            const float distance=PcNormalizeUMathVector3InPlace(direction);
            if(distance<=300.0f)
            {
                const long double dot=(static_cast<long double>(forward.z)*direction.z
                    +static_cast<long double>(forward.y)*direction.y)
                    +static_cast<long double>(direction.x)*forward.x;
                if(!(dot<cosine)&&!(distance>=closestDistance))
                {
                    closestDot=static_cast<float>(dot);
                    closestDistance=distance;
                    target=IRadarDetector::RADAR_TARGET_CAMERA;
                    closestDirection=direction;
                }
            }
        }
    }
    for(IVehicle** iter=IVehicle::GetList(VEHICLE_AICOPS).begin();
        iter!=IVehicle::GetList(VEHICLE_AICOPS).end();++iter)
    {
        IVehicle* cop=*iter;
        if(cop->GetVehicleClass().GetValue()==VehicleClass::CHOPPER.GetValue()
            ||!cop->IsActive()||cop->IsAnimating()||cop->IsDestroyed())
            continue;
        UMath::Vector3 direction;
        PcSubtractUMathVector3(cop->GetPosition(),position,direction);
        const float distance=PcNormalizeUMathVector3InPlace(direction);
        if(!(distance>300.0f))
        {
            const long double dot=(static_cast<long double>(forward.z)*direction.z
                +static_cast<long double>(forward.y)*direction.y)
                +static_cast<long double>(direction.x)*forward.x;
            if(!(dot<cosine)&&!(distance>=closestDistance))
            {
                closestDot=static_cast<float>(dot);
                closestDistance=distance;
                target=IRadarDetector::RADAR_TARGET_COP;
                closestDirection=direction;
            }
        }
    }
    if(target!=IRadarDetector::RADAR_TARGET_NONE)
    {
        float angle=static_cast<float>(std::acos(static_cast<double>(
            PcClampScalarUpperFirst(closestDot,-1.0f,1.0f))));
        UMath::Vector3 right;
        rigidBody->GetRightVector(right);
        const long double side=(static_cast<long double>(right.z)*closestDirection.z
            +static_cast<long double>(right.y)*closestDirection.y)
            +static_cast<long double>(right.x)*closestDirection.x;
        if(side<0.0f)
            angle=-angle;
        const float distance=PcClampScalarUpperFirst(static_cast<float>(
            static_cast<long double>(closestDistance)*0.0033333334140479565f),0.0f,1.0f);
        detector->SetTarget(target,distance,angle);
    }
    else
        detector->SetTarget(IRadarDetector::RADAR_TARGET_NONE,0.0f,0.0f);
}

#include "../../frontend/FEManager.hpp"

// NFS.ELF Tt26763. The local entity keeps LocalPlayer's variable HUD task
// and adds the fixed WorldUpdate task used by the network simulation.
class OnlineLocalPlayer : public LocalPlayer, public IOnlinePlayer
{
public:
    static Sim::IEntity* Construct(Sim::Param params)
    {
        return new OnlineLocalPlayer(params);
    }

    virtual void SetOnlineRacer(OnlineRacer* racer)
    {
        mOnlineRacer = racer;
        if (mOnlineRacer)
            mOnlineRacer->ExportSimable(GetSimable());
    }
    virtual OnlineRacer* GetOnlineRacer() { return mOnlineRacer; }
    virtual void Reposition()
    {
        if (mOnlineRacer)
            mOnlineRacer->IncreaseRepositionCount();
    }

protected:
    explicit OnlineLocalPlayer(Sim::Param params);
    virtual ~OnlineLocalPlayer();
    virtual bool OnTask(HSIMTASK task, float dT);

private:
    OnlineRacer* mOnlineRacer;
    HSIMTASK mOnlineTask;
    bool mOnlineForceStop;
};

// PC 006FCC90, 006F9070.
OnlineLocalPlayer::OnlineLocalPlayer(Sim::Param params)
    : LocalPlayer(params), IOnlinePlayer(this), mOnlineRacer(0),
      mOnlineTask(0), mOnlineForceStop(false)
{
    mOnlineTask = AddTask(UCrc32("WorldUpdate"), 1.0f, 0.0f, Sim::TASK_FRAME_FIXED);
}

OnlineLocalPlayer::~OnlineLocalPlayer()
{
    RemoveTask(mOnlineTask);
}

// PC 006F2420. Bit 0x10 belongs to the online pause/finish transition.
bool OnlineLocalPlayer::OnTask(HSIMTASK task, float dT)
{
    if (task != mOnlineTask)
        return LocalPlayer::OnTask(task, dT);

    const bool stop = FEManager::ShouldPauseSimulation(true) ||
                      (mOnlineRacer && mOnlineRacer->IsFinishedRacing());
    if (mOnlineForceStop != stop)
    {
        ISimable* simable = GetSimable();
        IVehicle* vehicle;
        if (simable && simable->PcQueryInterface(&vehicle))
        {
            if (stop)
                vehicle->ForceStopOn(0x10);
            else
                vehicle->ForceStopOff(0x10);
        }
        mOnlineForceStop = stop;
    }
    if (mOnlineRacer)
        mOnlineRacer->ExportSimable(GetSimable());
    return true;
}

// NFS.ELF Tt26774. PC 006F92D0..006F93F3 has no local HUD, input
// devices, game breaker or local reposition count for the remote player.
class OnlineRemotePlayer : public Sim::Entity, public IOnlinePlayer, public IPlayer
{
public:
    static void* operator new(std::size_t size)
    {
        return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
    }
    static void operator delete(void* memory, std::size_t size)
    {
        if (memory)
            gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
    }
    static Sim::IEntity* Construct(Sim::Param params)
    {
        return new OnlineRemotePlayer(params);
    }

    virtual void SetOnlineRacer(OnlineRacer* racer)
    {
        mOnlineRacer = racer;
        if (mOnlineRacer)
            mOnlineRacer->ExportSimable(GetSimable());
    }
    virtual OnlineRacer* GetOnlineRacer() { return mOnlineRacer; }
    virtual void Reposition() {}
    virtual ISimable* GetSimable() const { return Sim::Entity::GetSimable(); }
    virtual const UMath::Vector3& GetPosition() const { return Sim::Entity::GetPosition(); }
    virtual bool SetPosition(const UMath::Vector3& position)
    {
        return Sim::Entity::SetPosition(position);
    }
    virtual bool PcIsLocalPlayer() const { return false; }
    virtual PlayerSettings* GetSettings() const { return 0; }
    virtual void SetSettings(int index) { mSettingIndex = index; }
    virtual int GetSettingsIndex() const { return mSettingIndex; }
    virtual IHud* GetHud() const { return 0; }
    virtual void SetHud(ePlayerHudType) {}
    virtual void SetRenderPort(int) {}
    virtual int GetRenderPort() const { return -1; }
    virtual void SetControllerPort(int) {}
    virtual int GetControllerPort() const { return -1; }
    virtual IFeedback* GetFFB() { return 0; }
    virtual ISteeringWheel* GetSteeringDevice() { return 0; }
    virtual bool InGameBreaker() const { return false; }
    virtual bool CanRechargeNOS() const { return true; }
    virtual void ResetGameBreaker(bool) {}
    virtual void ChargeGameBreaker(float) {}
    virtual bool ToggleGameBreaker() { return false; }

protected:
    explicit OnlineRemotePlayer(Sim::Param);
    virtual ~OnlineRemotePlayer();
    virtual bool OnTask(HSIMTASK task, float dT);

private:
    int mSettingIndex;
    OnlineRacer* mOnlineRacer;
    HSIMTASK mOnlineTask;
};

// PC 006FAC70, 006F91D0.
OnlineRemotePlayer::OnlineRemotePlayer(Sim::Param)
    : Sim::Entity(), IOnlinePlayer(this), IPlayer(this), mSettingIndex(0),
      mOnlineRacer(0), mOnlineTask(0)
{
    mOnlineTask = AddTask(UCrc32("WorldUpdate"), 1.0f, 0.0f, Sim::TASK_FRAME_FIXED);
    Sim::IEntity::AddToList(ENTITY_PLAYERS);
    IPlayer::AddToList(PLAYER_REMOTE);
    IPlayer::AddToList(PLAYER_ALL);
}

OnlineRemotePlayer::~OnlineRemotePlayer()
{
    RemoveTask(mOnlineTask);
}

// PC 006E9C00. Sim::GetTime() supplies the same simulation clock used by
// the incoming samples, including time lost to frame scheduling.
bool OnlineRemotePlayer::OnTask(HSIMTASK task, float dT)
{
    if (task != mOnlineTask)
        return false;
    if (mOnlineRacer)
        mOnlineRacer->ImportSimable(GetSimable(), dT, Sim::GetTime());
    return true;
}

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(OnlineLocalPlayer) == 0xA0, "OnlineLocalPlayer allocation");
static_assert(sizeof(OnlineRemotePlayer) == 0x68, "OnlineRemotePlayer allocation");
#endif

#pragma bss_seg(push, ".bss$NET")
Sim::IEntity::Prototype _OnlineLocalPlayer(UCrc32("OnlineLocalPlayer"), &OnlineLocalPlayer::Construct);
Sim::IEntity::Prototype _OnlineRemotePlayer(UCrc32("OnlineRemotePlayer"), &OnlineRemotePlayer::Construct);
#pragma bss_seg(pop)

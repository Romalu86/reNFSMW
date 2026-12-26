#include "../Identifiers/GameplayFlags.hpp"
#include "../Identifiers/NetworkFlags.hpp"
#include "../Identifiers/Events.hpp"
#include "../Identifiers/Gameplay.hpp"
#include "../Identifiers/Network.hpp"
#include "../eaxsound/EAXSound.hpp"
#include "OnlineManager.hpp"

extern int SkipFE;
extern int OnlineEnabled;

void OnlineManager::Initialize(int argc , char** argv )
{
    static_cast<void>(argc);
    static_cast<void>(argv);
    if (!SkipFE)
        OnlineEnabled = 1;
}

void OnlineManager::StartSimFrame()
{
}

#include "../online/ingame/online.hpp"
#include "../online/ingame/onlinetimer.hpp"
#include "../online/NetworkCore.hpp"
#include "../online/ConnectionCore.hpp"
#include "../online/LobbyGameSessions.hpp"
#include "../../../pc/src/NetworkLinkStatus.hpp"
#include "../online/smartbitstream.hpp"
#include "../Gameplay/GRaceStatus.h"
#include "../interfaces/simentities/IPlayer.h"
#include "../interfaces/simentities/IOnlinePlayer.h"
#include "../camera/CameraAI.hpp"
#include "../Camera/ICE/ICEManager.hpp"
#include "../Main/Event.h"
#include "../../bware/inc/bware.hpp"
#include <cstring>
#include <cmath>
#include <new>
#include "World.hpp"
#include "RaceParameters.hpp"
#include "../animation/AnimPlayer.hpp"
#include "../Generated/Messages/MNotifyOnlineRaceOver.h"
#include "../frontend/database/FEDatabase.hpp"
#include "../Main/Scheduler.h"
#include "../misc/Base64.hpp"
#include "../online/LobbyCore.hpp"

extern int OnlineIsServer;

struct OnlineRacerDataAccess
{
    static FinishedRaceStatsEntry& Stats(OnlineRacer* racer)
    { return racer->FinishedRaceStats; }
    static signed char PlayerID(OnlineRacer* racer)
    { return racer->PlayerID; }
    static unsigned short* CheatTallies(OnlineRacer* racer)
    { return racer->CheatTally; }
    static bool& ShouldRestart(OnlineRacer* racer)
    { return racer->bShouldRestart; }
    static eOnlineRacerState State(const volatile OnlineRacer* racer)
    { return racer->State; }
    static int& RaceScore(OnlineRacer* racer)
    { return racer->RaceScore; }
};

void OnlineManager::EndSimFrame()
{
    const unsigned int elapsed = NetworkCore::Instance().GetTime() - mLastUpdateTime;
    if (elapsed > 100)
    {
        if (!bHasStalled)
            NetworkCore::Instance().GetTime();
        bHasStalled = true;
    }
    else
    {
        bHasStalled = false;
    }

    if (OnlineIsServer)
    {
        LobbyGameSessions::Instance().SetSessionLatency(0);
        return;
    }

    ConnectionCore& connection=ConnectionCore::Instance();
    if (connection.GetPlayer(0))
    {
        ConnectionCore& activeConnection=ConnectionCore::Instance();
        if (activeConnection.GetPlayer(0)->GameInfo.eStatus == CONNAPI_STATUS_ACTV)
        {
            ConnectionCore& peer=ConnectionCore::Instance();
            NetworkLinkStatistics* statistics = NetGameLinkStatus(peer.GetPlayer(0)->pGameLinkRef);
            LobbyGameSessions::Instance().SetSessionLatency(static_cast<int>(statistics->peerLatency));
            return;
        }
    }
    LobbyGameSessions::Instance().SetSessionLatency(-1);
}

void OnlineManager::InitQuantizers()
{
    PositionQuantizerX.Init("PositionQuantizerX",-4800.0f,1792.0f,0.01f);
    PositionQuantizerY.Init("PositionQuantizerY",-15.0f,300.0f,0.01f);
    PositionQuantizerZ.Init("PositionQuantizerZ",-1664.0f,4840.0f,0.01f);
    VelocityQuantizer.Init("VelocityQuantizer",-125.0f,125.0f,0.1f);
    MatrixQuantizer.Init("MatrixQuantizer",-1.0f,1.0f,0.01f);
    AngleQuantizer.Init("AngleQuantizer",-0.5f,0.5f,0.0025f);
    AccelerationQuantizer.Init("AccelerationQuantizer",-25.0f,25.0f,0.1f);
    AVelocityQuantizer.Init("AVelocityQuantizer",-5.0f,5.0f,0.01f);
    ControlQuantizer.Init("ControlQuantizer",0.0f,1.0f,0.15f);
    QuantFloatSimTime.Init("QuantFloatSimTime",0.0f,5400.0f,0.001f);
    QuantCarSlotID.Init("QuantCarSlotID",0,139);
    QuantCarPartIndex.Init("QuantPartIndex",0,16000);
    QuantCarType.Init("QuantCarType",0,84);
    QuantInt2Bit.Init("QuantInt2Bit",0,3);
    QuantInt3Bit.Init("QuantInt3Bit",0,7);
    QuantInt4Bit.Init("QuantInt4Bit",0,15);
    QuantFloatTime.Init("QuantFloatTime",0.0f,14400.0f,24);
}
void OnlineManager::UninitForRace()
{
    ResetFPSLimiter();
}
bool OnlineManager::IsOnlineRace()
{
    return bOnlineRace||Online::IsInitialized();
}
bool OnlineManager::IsServer()
{
    return (OnlineIsServer!=0) ? true : false;
}
void OnlineManager::SetRaceEndDisconnect()
{
    RaceEndReason=OEND_DISCONNECTED;
}
void OnlineManager::UpdateIncoming()
{
    if(Online::IsInitialized())Online::ReadIncomingPackets();
}
void OnlineManager::UpdateOutgoing()
{
    if(Online::IsInitialized())Online::SendUpdates();
}
bool OnlineManager::GetRestartingRace()
{
    return RestartingRace;
}
bool OnlineManager::IsRestartRequested()
{
    return RestartRequested;
}
float OnlineManager::GetStartRaceTime(unsigned int fromtick)
{
    if (mStartRaceIsSet) {
        return mStartRaceTime-bGetTickerDifference(mStartRaceTick,fromtick)*0.001f;
    }
    return 2.0f;
}
int OnlineManager::GetNumRacers()
{
    int count=0;
    for(int i=0;i<4;++i)if(pRacers[i])++count;
    return count;
}
OnlineRacer* OnlineManager::GetOnlineRacer(int index)
{
    return pRacers[index];
}
void OnlineManager::SetPlayerIDs(const char (*personas)[16])
{
    std::memcpy(PersonaMap,personas,sizeof(PersonaMap));
    RestartingRace=false;
    RestartRequested=false;
}
unsigned int OnlineManager::GetMasterTime()
{
    return NetworkCore::Instance().GetTime()-mMasterTime;
}

float OnlineManager::GetSynchronizedSunPhase()
{
    const unsigned int seconds=mSunPhaseTime;
    const unsigned int elapsed=NetworkCore::Instance().GetTime()-mMasterTime;
    const unsigned int remainder=(elapsed+(seconds%3600u)*1000u)%3600000u;
    const float phase=static_cast<float>(remainder)*5.555555731007189e-7f;
    return static_cast<float>(phase<1.0f?phase:2.0f-phase);
}
void OnlineManager::SetServerTime(unsigned int time)
{
    mServerTime=time-NetworkCore::Instance().GetTime();
}
unsigned int OnlineManager::GetServerTime()
{
    return NetworkCore::Instance().GetTime()+mServerTime;
}
void OnlineManager::TrackLoaded()
{
    if(State!=OLS_RACE_LOAD_TRACK)return;
    CountdownSyncAnims.ResetLow();
    CountdownSendDataCRC.ResetLow();
    LastSyncedWTTimeStamp.ResetLow();
    LastAntiCheatRealTimer.ResetLow();
    LastAntiCheatWorldTimer.ResetLow();
    TimeRaceFinished.ResetLow();
    FrameRateIsTooLow=false;
    OnlineTimer::GetTimer()=WorldTimer;
    TimeTrackLoaded=RealTimer;
    if(Online::IsInitialized())Online::SignalStartClockSync();
}
void OnlineManager::SendSyncAnimations()
{
    if(!NumWorldObjects)return;
    SmartBitStream stream;
    stream.AddByte(NumWorldObjects);
    stream.AddQuantizedFloat(WorldTimer.GetSeconds(),QuantFloatTime);
    if(Online::IsInitialized())Online::SignalSyncAnimationMessage(stream);
}

void OnlineManager::StartLobby()
{
    if(State==OLS_DISCONNECTED)State=OLS_LOBBY_IN_LOBBY;
}

class EMomentStrm : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        const char* fAttribStrm;
        unsigned int fAttribKey;
    };
    EMomentStrm(UMath::Vector4 pPosition, UMath::Vector4 pVector, UMath::Vector4 pVelocity, unsigned int phSimable, const char* pAttribStrm, unsigned int pAttribKey);
    virtual ~EMomentStrm();
    virtual const char* GetEventName() const;
private:
    UMath::Vector4 fPosition;
    UMath::Vector4 fVector;
    UMath::Vector4 fVelocity;
    unsigned int fhSimable;
    const char* fAttribStrm;
    unsigned int fAttribKey;
};

void SetSoundControlState(bool bON, eSNDCTLSTATE esndstate, char* Reason);

OnlineRacer* OnlineManager::GetOnlineRacer(const char* racerName)
{
    for (int i=0; i<4; ++i)
        if (pRacers[i] && bStrCmp(pRacers[i]->GetPersona(), racerName)==0)
            return pRacers[i];
    return 0;
}

bool OnlineRacer::IsFinishedRacing()
{
    if (!IsConnected()) return true;
    if (State==OPS_FINISHED) return true;
    if (TheOnlineManager.GetState()>=OLS_RACE_END) {
        if (State<OPS_RACING) return true;
    }
    return false;
}

void OnlineRacer::ChangeState(eOnlineRacerState new_state)
{
    if (new_state==State)
        return;
    State=new_state;
    if (new_state==OPS_RACING)
    {
        BadnessCountdown=Timer(20.0f);
        GraceCountdown=Timer(6.0f);
        BadnessReason=0;
    }
}

void OnlineRacer::DriverDisconnect(eOnlineRacerState new_state, int finish_reason)
{
    if (IsConnected())
        ChangeState(new_state);
    FinishedRaceStats.FinishReason=finish_reason;
}

float OnlineRacer::GetEndRaceCountdown()
{
    return EndRaceCountdown;
}

GRacerInfo* OnlineRacer::FindRacerInfo(ISimable** simable)
{
    if (!GRaceStatus::Exists()) return 0;
    for (IPlayer* player=IPlayer::First(PLAYER_ALL); player;
         player=player->Next(PLAYER_ALL))
    {
        IOnlinePlayer* onlinePlayer=player->PcQueryInterface<IOnlinePlayer>();
        if (onlinePlayer && this==onlinePlayer->GetOnlineRacer())
        {
            *simable=player->GetSimable();
            if (*simable)
                return GRaceStatus::Get().GetRacerInfo(*simable);
        }
    }
    return 0;
}

struct OnlineRacerStatisticsAccess
{
    static __forceinline void Write(const GRacerInfo& racer,SmartBitStream& data)
    {
        data.AddFloat(racer.mPctRaceComplete);
        data.AddFloat(racer.mDistanceDriven);
        data.AddFloat(racer.mTopSpeed);
        data.AddFloat(racer.mPoundsNOSUsed);
        data.AddFloat(racer.mZeroToSixtyTime);
        data.AddFloat(racer.mQuarterMileTime);
    }
    static __forceinline void Read(GRacerInfo& racer,SmartBitStream& data)
    {
        const float raceTime=data.GetFloat();
        racer.mRaceTimer.SetTime(raceTime);
        racer.mLapsCompleted=static_cast<int>(static_cast<long long>(data.GetFloat()));
        racer.mPctRaceComplete=data.GetFloat();
        racer.mDistanceDriven=data.GetFloat();
        racer.mTopSpeed=data.GetFloat();
        racer.mPoundsNOSUsed=data.GetFloat();
        racer.mZeroToSixtyTime=data.GetFloat();
        racer.mQuarterMileTime=data.GetFloat();
        racer.mNumPerfectShifts=data.GetInt();
    }
};

void OnlineRacer::Finish(int nRank, bool bBlinkBlinkPoof, int raceFinishReason)
{
    SmartBitStream data;
    data.AddByte(static_cast<unsigned char>(DriverNumber));
    data.AddByte(static_cast<unsigned char>(nRank));
    data.AddByte(bBlinkBlinkPoof || raceFinishReason==11);
    data.AddByte(static_cast<unsigned char>(raceFinishReason));
    data.AddRawData(reinterpret_cast<const char*>(CheatTally), sizeof(CheatTally));

    ISimable* simable;
    GRacerInfo* racerInfo=FindRacerInfo(&simable);
    if (racerInfo)
    {
        data.AddBool(true);
        data.AddFloat(racerInfo->GetRaceTime());
        data.AddFloat(static_cast<float>(racerInfo->GetLapsCompleted()));
        OnlineRacerStatisticsAccess::Write(*racerInfo,data);
        data.AddInt(racerInfo->GetPerfectShifts());

        if (GRaceStatus::Get().GetRaceParameters() &&
            static_cast<int>(GRaceStatus::Get().GetRaceParameters()->GetRaceType())==1)
        {
            for (int lap=0; lap<GRaceStatus::Get().GetRaceParameters()->GetNumLaps(); ++lap)
                data.AddFloat(GRaceStatus::Get().GetLapTime(lap,racerInfo->GetIndex(),false));
        }
        else
        {
            for (int split=0; split<4; ++split)
            {
                const float time=racerInfo->mNativeProgressTimes[split];
                data.AddFloat(time);
                data.AddInt(racerInfo->mNativeProgressPositions[split]);
            }
        }
    }
    else
    {
        data.AddBool(false);
    }
    if (Online::IsInitialized())
        Online::SignalDriverFinish(data);

    ChangeState(OPS_FINISHED);
    CameraAI::StartCinematicSlowdown(static_cast<EVIEW_ID>(1),0.75f);
    SetSoundControlState(true,static_cast<eSNDCTLSTATE>(15),const_cast<char*>("CinemSlow"));
    new EMomentStrm(UMath::Vector4::kZero,UMath::Vector4::kZero,
                   UMath::Vector4::kZero,0,0,GAMEPLAY_MOMENT_ONLINE_RACE_FINISH);
    TheICEManager.SetUseRealTime(true);
}

bool OnlineManager::FinishDriver(int driver_number, int nRank,
                                 bool bBlinkBlinkPoof, int raceFinishReason)
{
    GRacerInfo& racerInfo=GRaceStatus::Get().GetRacerInfo(driver_number);
    OnlineRacer* racer=GetOnlineRacer(racerInfo.GetName());
    bool finished=racer->IsFinishedRacing();
    if (!finished && racer==pLocalRacer)
    {
        racer->Finish(nRank,bBlinkBlinkPoof,raceFinishReason);
        finished=true;
        if (raceFinishReason==11 && racer->GetCheatTally(CHEAT_TOOSLOW)>0)
            for (int i=0; i<4; ++i)
            {
                OnlineRacer* other_racer=pRacers[i];
                if (other_racer && other_racer!=racer)
                    other_racer->DriverDisconnect(OPS_DISCONNECTED,12);
            }
    }

    if (!TimeupStartTime.IsSet())
    {
        TimeupStartTime=Timer(static_cast<int>(static_cast<long long>(
            (static_cast<float>(racerInfo.GetRaceTime())+
             mPostCountdownStartRaceTime)*4000.0f+0.5f)));
        if (raceFinishReason==8 || raceFinishReason==9)
        {
            const int timeSteps=static_cast<int>(static_cast<long long>(
                6.0f-static_cast<float>(racerInfo.GetPctRaceComplete())*
                0.0599999986588954925537109375f));
            TimeupLength=static_cast<float>((static_cast<float>(timeSteps)+1.0f)*10.0f);
        }
        else
        {
            TimeupLength=30.0f;
        }
    }
    return finished;
}

void OnlineManager::EndOnlineRace(bool bForced)
{
    const eOnlineRaceEndReason reason=static_cast<const volatile eOnlineRaceEndReason&>(RaceEndReason);
    bool showPostRace=true;
    if(reason==OEND_NO_PLAYERS) showPostRace=false;
    MNotifyOnlineRaceOver(showPostRace).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
    if (pCurrentWorld)
        TheAnimPlayer.EndOnlinePause();
    if (FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING)
    {
        bool disabled=false;
        LobbyGameSessions::Instance().UpdateSessionOption(disabled);
    }

    const eOnlineState currentState=GetState();
    if (currentState==OLS_RACING || currentState==OLS_RACE_LOAD_TRACK || currentState==OLS_RACE_START_LINE)
    {
        if (bForced)
        {
            OnlineRacer* local=pLocalRacer;
            if (local)
            {
                if (local->IsConnected())
                    local->State=OPS_QUIT;
                local->FinishedRaceStats.FinishReason=12;
            }
            for (int i=0;i<4;++i)
            {
                OnlineRacer* racer=GetOnlineRacer(i);
                if (!racer || racer==pLocalRacer || !racer->IsConnected() ||
                    racer->State==OPS_FINISHED)
                    continue;
                if (TheOnlineManager.State>=OLS_RACE_END && racer->State<OPS_RACING)
                    continue;
                const eOnlineRacerState state=OnlineRacerDataAccess::State(racer);
                if(state!=OPS_LOST_CONNECTION && state!=OPS_QUIT &&
                   state!=OPS_DISCONNECTED && state!=OPS_DISCERROR)
                    racer->State=OPS_DISCONNECTED;
                racer->FinishedRaceStats.FinishReason=12;
            }
        }
        for (int i=0;i<4;++i)
        {
            OnlineRacer* racer=GetOnlineRacer(i);
            if (racer)
                OnlineRacerDataAccess::ShouldRestart(racer)=racer->IsConnected();
        }

        if (OnlineIsServer)
        {
            const float now=WorldTimer.GetSeconds();
            int numDiscAtCurrentTime=0;
            int index=-1;
            for (int i=0;i<4;++i)
            {
                OnlineRacer* r=GetOnlineRacer(i);
                if (!r || r==pLocalRacer)
                    continue;
                if (!(std::fabs(r->DisconnectTime.GetSeconds()-now)<=0.3f))
                    continue;
                ++numDiscAtCurrentTime;
                if (numDiscAtCurrentTime>1)
                {
                    if (OnlineRacerDataAccess::State(r)!=OPS_DISCONNECTED)
                        r->State=OPS_DISCONNECTED;
                    if (index>=0)
                    {
                        if (OnlineRacerDataAccess::State(pRacers[index])!=OPS_DISCONNECTED)
                            pRacers[index]->State=OPS_DISCONNECTED;
                        index=-1;
                    }
                }
                else index=i;
            }
            if (numDiscAtCurrentTime>1 && pLocalRacer->State!=OPS_LOST_CONNECTION)
                pLocalRacer->State=OPS_LOST_CONNECTION;
        }
        CalculateFinishOrder();
        SendEndOfRaceResults();
        NumWorldObjects=0;
        for (int i=0;i<8;++i)
            pAnimWorldObjects[i]=0;
        PositionQuantizerX.PrintUsageReport();
        PositionQuantizerY.PrintUsageReport();
        PositionQuantizerZ.PrintUsageReport();
        VelocityQuantizer.PrintUsageReport();
        AccelerationQuantizer.PrintUsageReport();
        AngleQuantizer.PrintUsageReport();
        AVelocityQuantizer.PrintUsageReport();
        MatrixQuantizer.PrintUsageReport();
        ControlQuantizer.PrintUsageReport();
    }

    struct Transition { static void apply(eOnlineState& State,eOnlineState next)
    {
        if (State==next)
            return;
        const eOnlineState previous=State;
        State=next;
        if (previous==OLS_RACING)
        {
            const unsigned int elapsed=NetworkCore::Instance().GetTime()-
                                       TheOnlineManager.mMasterTime;
            const float elapsedSeconds=static_cast<float>(elapsed)*0.001f;
            Scheduler::Get().Synchronize(Timer(elapsedSeconds));
        }
    } };
    if (!bForced && State!=OLS_RACE_END)
    {
        Transition::apply(State,OLS_RACE_END);
        return;
    }
    if (RestartingRace)
    {
        bRandom(2,&GameSeed);
        SetupRestartRace();
        Transition::apply(State,OLS_RACE_LOAD_TRACK);
        Online::SignalRestart();
    }
    else
        Disconnect(false);
}

void OnlineManager::PrintQuantizersUsageReport()
{
    unsigned char* object=reinterpret_cast<unsigned char*>(this);
    const unsigned int offsets[] = {
        offsetof(OnlineManager, PositionQuantizerX),
        offsetof(OnlineManager, PositionQuantizerY),
        offsetof(OnlineManager, PositionQuantizerZ),
        offsetof(OnlineManager, VelocityQuantizer),
        offsetof(OnlineManager, AccelerationQuantizer),
        offsetof(OnlineManager, AngleQuantizer),
        offsetof(OnlineManager, AVelocityQuantizer),
        offsetof(OnlineManager, MatrixQuantizer),
        offsetof(OnlineManager, ControlQuantizer)
    };
    for (unsigned int i=0;i<9;++i)
        reinterpret_cast<FloatQuantizer*>(object+offsets[i])->PrintUsageReport();
}

void OnlineManager::CalculateFinishOrder()
{
    extern int g_tweakIsDriftRace;
    OnlineRacer* racers[4];
    int count=0;
    for (int i=0;i<4;++i)
        if (pRacers[i])
            racers[count++]=pRacers[i];
    bool swapped;
    do
    {
        swapped=false;
        for (int i=0;i<count-1;++i)
        {
            OnlineRacer* racer[2]={racers[i],racers[i+1]};
            int sort_score[2]={0,0};
            FinishedRaceStatsEntry* frs[2];
            frs[0]=&OnlineRacerDataAccess::Stats(racer[0]);
            frs[1]=&OnlineRacerDataAccess::Stats(racer[1]);
            const int firstReason=frs[0]->FinishReason;
            if(firstReason==12) sort_score[0]=2;
            else if(firstReason!=1) sort_score[0]=1;
            const int secondReason=static_cast<FinishedRaceStatsEntry* const volatile&>(frs[1])->FinishReason;
            if(secondReason==12) sort_score[1]=2;
            else if(secondReason!=1) sort_score[1]=1;
            if(sort_score[0]==sort_score[1]) {
                int behind_index=-1;
                if(!TheRaceParameters.bDriftRaceFlag && !g_tweakIsDriftRace) {
                    if(!sort_score[0]) {
                        const long rightTime=frs[1]->RaceTime.GetPackedTime();
                        const long leftTime=frs[0]->RaceTime.GetPackedTime();
                        if(leftTime!=rightTime) behind_index=leftTime<rightTime?1:0;
                    } else if(frs[0]->NumLapsCompletedExact!=frs[1]->NumLapsCompletedExact)
                        behind_index=frs[0]->NumLapsCompletedExact>frs[1]->NumLapsCompletedExact?1:0;
                }
                if(behind_index>-1) ++sort_score[behind_index];
            }
            if(sort_score[0]>sort_score[1]) {
                racers[i]=racer[1];
                racers[i+1]=racer[0];
                swapped=true;
            }
        }
    } while (swapped);
    for (int i=0;i<count;++i)
        OnlineRacerDataAccess::Stats(racers[i]).FinishPosition=i+1;
}

extern int NetworkUseLobbies;

void OnlineManager::SendEndOfRaceResults()
{
    unsigned char race_mode=ONLINE_RACE_MODE_UNSET;
    const int ugmMode=static_cast<int>(FEDatabase->GetOnlineSettings()->RaceMode);
    if (ugmMode==1) race_mode=0;
    else if (ugmMode==0) race_mode=1;
    else if (ugmMode==2) race_mode=2;

    SmartBitStream data;
    data.AddByte(3);
    data.AddByte(static_cast<unsigned char>(GetNumRacers()));
    data.AddByte(race_mode);
    data.AddByte(static_cast<unsigned char>(OnlineRacerDataAccess::PlayerID(pLocalRacer)));
    data.AddShort(static_cast<short>(TheRaceParameters.TrackNumber));
    data.AddByte(static_cast<unsigned char>(TheRaceParameters.TrackDirection));
    data.AddByte(static_cast<unsigned char>(TheRaceParameters.NumLapsInRace));

    IPlayer** iter=IPlayer::GetList(PLAYER_ALL).begin();
    while (iter!=IPlayer::GetList(PLAYER_ALL).end())
    {
        IPlayer* player=*iter;
        IOnlinePlayer* online=player->PcQueryInterface<IOnlinePlayer>();
        if (!online)
            break;
        OnlineRacer* racer=online->GetOnlineRacer();
        GRaceStatus& raceStatus=GRaceStatus::Get();
        GRacerInfo* racerInfo=raceStatus.GetRacerInfo(player->GetSimable());
        FinishedRaceStatsEntry local_frs;
        local_frs.LongestPowerSlide=0.0f;

        data.AddByte(static_cast<unsigned char>(OnlineRacerDataAccess::PlayerID(racer)));
        data.AddByte(static_cast<unsigned char>(racerInfo->GetRanking()));
        data.AddByte(static_cast<unsigned char>(OnlineRacerDataAccess::Stats(racer).FinishReason));
        data.AddByte(0);
        data.AddFloat(static_cast<float>(racerInfo->GetLapsCompleted()));
        data.AddFloat(racerInfo->GetRaceTime());
        if (racerInfo->GetLapsCompleted()!=0)
            data.AddFloat(GRaceStatus::Get().GetBestLapTime(racerInfo->GetIndex()));
        else
            data.AddFloat(0.0f);
        data.AddFloat(racerInfo->CalcAverageSpeed());
        data.AddFloat(racerInfo->GetTopSpeed());
        data.AddFloat(racerInfo->GetZeroToSixtyTime());
        data.AddFloat(racerInfo->GetQuarterMileTime());
        data.AddFloat(OnlineRacerDataAccess::Stats(racer).QuarterMileSpeed);
        data.AddFloat(OnlineRacerDataAccess::Stats(racer).LongestJump);
        data.AddFloat(local_frs.LongestPowerSlide);
        data.AddFloat(racerInfo->GetPoundsNOSUsed());

        unsigned char lostconnection;
        const eOnlineRacerState state=racer->GetState();
        switch(state) {
        case OPS_LOST_CONNECTION: lostconnection=1;break;
        case OPS_QUIT: lostconnection=2;break;
        case OPS_DISCERROR: lostconnection=3;break;
        default: lostconnection=0;break;
        }
        data.AddByte(lostconnection);
        unsigned short cheat_bitmask=0;
        for (int i=0;i<16;++i)
            if (OnlineRacerDataAccess::CheatTallies(racer)[i]>0)
                cheat_bitmask|=1<<i;
        data.AddShort(static_cast<short>(cheat_bitmask));
        for (int i=0;i<16;++i)
            if (OnlineRacerDataAccess::CheatTallies(racer)[i]>0)
                data.AddShort(static_cast<short>(OnlineRacerDataAccess::CheatTallies(racer)[i]));
        ++iter;
    }
    const unsigned long byteLength=static_cast<unsigned long>(data.GetByteLength());
    if (NetworkUseLobbies)
    {
        char b64encoded[1024];
        Base64::Encode(data.GetBuffer(),byteLength,b64encoded,sizeof(b64encoded),true);
        LobbyCore::Instance().SaveRaceResults(b64encoded);
    }
}

OnlineRacer::~OnlineRacer() {}

void OnlineManager::PurgeDisconnectedRacers()
{
    if (pLocalRacer && !pLocalRacer->IsConnected())
        pLocalRacer=0;
    for (int i=0;i<4;++i)
    {
        OnlineRacer* racer=pRacers[i];
        if (racer && !racer->IsConnected())
        {
            racer->~OnlineRacer();
            bFree(racer);
            pRacers[i]=0;
            --NumRacers;
        }
    }
}

void OnlineManager::Disconnect(bool forceDisconnect)
{
    if (Online::IsInitialized())
        Online::Close();
    ConnectionCore::Instance().LeaveSession();
    bOnlineRace=false;
    for (int i=0;i<4;++i)
        if (pRacers[i] && pRacers[i]->State!=OPS_DISCONNECTED)
            pRacers[i]->State=OPS_DISCONNECTED;
    if (State==OLS_RACE_DATA_SYNC && NetworkUseLobbies && !forceDisconnect)
        State=OLS_LOBBY_IN_LOBBY;
    else if (State!=OLS_DISCONNECTED)
    {
        const eOnlineState previous=State;
        State=OLS_DISCONNECTED;
        if (previous==OLS_RACING)
        {
            const unsigned int elapsed=NetworkCore::Instance().GetTime()-
                                       TheOnlineManager.mMasterTime;
            const float elapsedSeconds=static_cast<float>(elapsed)*0.001f;
            Scheduler::Get().Synchronize(Timer(elapsedSeconds));
        }
    }
    PurgeDisconnectedRacers();
}

void OnlineManager::SetupRestartRace()
{
    TheRaceParameters.RaceType=RACE_TYPE_SINGLE_RACE;
    for (int i=0;i<4;++i)
    {
        OnlineRacer* racer=pRacers[i];
        if (!racer || racer==pLocalRacer)
            continue;
        if (!OnlineRacerDataAccess::ShouldRestart(racer))
        {
            racer->~OnlineRacer();
            bFree(racer);
            pRacers[i]=0;
            --NumRacers;
        }
        else
        {
            OnlineRacerDataAccess::ShouldRestart(racer)=false;
            if (OnlineRacerDataAccess::RaceScore(racer)!=0)
                OnlineRacerDataAccess::RaceScore(racer)=0;
        }
    }
}

OnlineManager::OnlineManager() : RestartingRace(false),RestartRequested(false)
{
    State=OLS_DISCONNECTED;
    for(int i=0;i<4;++i)
        for(int j=0;j<16;++j) PersonaMap[i][j]=0;
    InitQuantizers();
    pLocalRacer=0;
    NumRacers=0;
    bOnlineRace=false;
    mMasterTime=0;
    mServerTime=0;
    mSimulationRaceStartTime=0.0f;
    CountdownSyncAnims=Timer(0);
    CountdownSendDataCRC=Timer(0);
    LastSyncedWTTimeStamp=Timer(0);
    LastAntiCheatWorldTimer=Timer(0);
    LastAntiCheatRealTimer=Timer(0);
    TimeRaceFinished=Timer(0);
    RaceTimeup=false;
    pcRaceTimeupRequested=false;
    pcRaceControlState=0;
    for(int i=0;i<4;++i) pRacers[i]=0;
    NumWorldObjects=0;
    for(int i=0;i<8;++i) pAnimWorldObjects[i]=0;
}
OnlineManager::~OnlineManager() {}

#pragma bss_seg(push, ".bss$W59")
OnlineManager TheOnlineManager;
#pragma bss_seg(pop)

OnlineRacer::OnlineRacer(signed char driver_number,bool is_server,const char* persona)
    : ExtrapolatedCar(0),GraceCountdown(0),BadnessCountdown(0),DisconnectTime(0)
{

    DriverNumber=driver_number;
    bIsServer=is_server;
    PlayerID=-1;
    Reputation=100;
    RaceScore=0;
    State=OPS_DISCONNECTED;
    bShouldRestart=false;
    PhysicsDataCRC=0;
    BadnessReason=0;
    SyncScoreMsgID=0;
    BadnessCountdown.ResetLow();
    GraceCountdown.ResetLow();
    LastSpamRealTime=-1.0f;
    EndRaceCountdown=-1.0f;
    for(int i=0;i<16;++i) CheatTally[i]=0;
    DisconnectTime.ResetLow();
    std::memset(&FinishedRaceStats,0,sizeof(FinishedRaceStats));
    extern int SkipFE;
    if(SkipFE) {

        static const unsigned char fallback[16]={0x53,0x6B,0x69,0x70,0x46,0x45,0,0,0,0,0xFA,0x42,0x43,0x55,0x4C,0x4C};
        std::memcpy(Persona,fallback,sizeof(Persona));
    }
    else if(persona) std::memcpy(Persona,persona,sizeof(Persona));
    else std::memset(Persona,0,sizeof(Persona));
}

void OnlineManager::SetStartRaceTime(unsigned int tick,float startTime,float ping,unsigned int sunPhaseTime)
{
    if(mStartRaceIsSet && !(ping<mStartRacePing)) return;
    RestartingRace=false;
    RestartRequested=false;
    mStartRaceTick=tick;
    mStartRaceTime=startTime;
    mStartRacePing=ping;
    mSunPhaseTime=sunPhaseTime;
    const unsigned int now=NetworkCore::Instance().GetTime();
    const int offset=static_cast<int>(static_cast<long long>(startTime*-1000.0f));
    mMasterTime=now-static_cast<unsigned int>(offset);
    const unsigned int elapsed=NetworkCore::Instance().GetTime()-mMasterTime;
    mServerTime=elapsed-NetworkCore::Instance().GetTime();
    mStartRaceIsSet=true;
}

void OnlineManager::DriverLeft(int driver_number,bool he_quit)
{
    OnlineRacer* racer=pRacers[driver_number];
    if(!racer) return;
    extern const float onlineTimerTicksPerSecond;
    const float seconds=WorldTimer.GetSeconds();
    const int ticks=static_cast<int>(static_cast<long long>(seconds*onlineTimerTicksPerSecond+0.5f));
    racer->DisconnectTime=Timer(ticks);
    if(State==OLS_RACE_DATA_SYNC)
        racer->ChangeState(OPS_DISCONNECTED);
    else
        racer->ChangeState(he_quit?OPS_QUIT:OPS_LOST_CONNECTION);
    if(racer->bIsServer) {
        for(int i=0;i<4;++i)
            if(pRacers[i] && pRacers[i]!=racer) pRacers[i]->ChangeState(OPS_DISCONNECTED);
    }
}

extern __declspec(selectany) const float onlineTimerTicksPerSecond=4000.0f;

OnlineRacer* OnlineManager::GetServerRacer()
{
    for (int i=0; i<4; ++i) {
        if (GetOnlineRacer(i) && GetOnlineRacer(i)->bIsServer) return pRacers[i];
    }
    return 0;
}

int OnlineManager::RaceStartAborted()
{
    if(State==OLS_RACE_END) {
        const eOnlineRacerState state=pLocalRacer->GetState();
        if(state!=OPS_LOST_CONNECTION && state!=OPS_QUIT && state!=OPS_DISCONNECTED && state!=OPS_DISCERROR)
            return 1;
        if(OnlineRacerDataAccess::State(pLocalRacer)==OPS_QUIT) return 1;
        const long finish=static_cast<const volatile Timer&>(TimeRaceFinished).GetPackedTime();
        if(finish && finish!=TIMER_HIGH_RESET_VALUE && (WorldTimer-TimeRaceFinished).GetSeconds()>3.0f) return 1;
        return 0;
    }
    return State==OLS_DISCONNECTED;
}

void OnlineManager::SignalRestartLoad(int driver_num)
{
    OnlineRacer* racer=pRacers[driver_num];
    if(racer) racer->ChangeState(OPS_CONNECTED);
}

void OnlineManager::SignalSyncAnimationMessage(SmartBitStream& data) {}
void OnlineManager::SignalScoreMessage(SmartBitStream& data) {}

void OnlineManager::SetupStartingPositions() {}

inline void* OnlineRacer::operator new(std::size_t size) throw()
{
    return bMalloc(static_cast<int>(size),8);
}

inline void OnlineRacer::operator delete(void* memory) throw()
{
    bFree(memory);
}

void OnlineManager::CreateOnlineRacer(int driver_num,SmartBitStream* pdata,bool is_server,const char* persona)
{
    PurgeDisconnectedRacers();
    OnlineRacer*& racer=pRacers[driver_num];
    if(!racer) {
        racer=new OnlineRacer(static_cast<signed char>(driver_num),is_server,persona);
        racer->ChangeState(OPS_CONNECTED);
        ++NumRacers;
    } else if(racer->bIsServer) std::memcpy(racer->Persona,persona,sizeof(racer->Persona));
}

void OnlineRacer::DetectedCheat(eOnlineCheatReason reason)
{
    if(!(FEDatabase->GetOnlineSettings()->RankedGame || SkipFE) || TheOnlineManager.FrameRateIsTooLow) return;
    unsigned short& tally=CheatTally[reason];
    if(tally<ONLINE_CHEAT_TALLY_LIMIT) ++tally;
}

void OnlineManager::SignalDataCRCMessage(SmartBitStream& data)
{
    const signed char driver=static_cast<signed char>(data.GetByte());
    const unsigned int crc=static_cast<unsigned int>(data.GetInt());
    OnlineRacer* racer=GetOnlineRacer(driver);
    if(!racer) return;
    const unsigned int expected_crc=racer->PhysicsDataCRC;
    if((FEDatabase->GetOnlineSettings()->RankedGame || SkipFE) &&
       !TheOnlineManager.FrameRateIsTooLow && crc!=expected_crc)
        racer->DetectedCheat(CHEAT_DATA_TAMPER);
}

#include "../misc/GameFlow.hpp"
#include "../Interfaces/simactivities/INIS.h"
#include "../online/ingame/client.hpp"
#include "../online/ingame/server.hpp"
#include <new>

extern unsigned char pcOnlineErrorPending;
extern unsigned int pcOnlineErrorDialogHandle;
bool ShowOnlineConnectionError(unsigned int messageHash);

void OnlineManager::MapRacers2PlayerIDs()
{
    for(int player=0;player<4;++player) {
        if(!PersonaMap[player][0]) continue;
        for(int driver=0;driver<4;++driver) {
            OnlineRacer* racer=pRacers[driver];
            if(racer && bStrICmp(PersonaMap[player],racer->Persona)==0)
                racer->PlayerID=static_cast<signed char>(player);
        }
    }
    std::memset(PersonaMap,0,sizeof(PersonaMap));
}

void OnlineManager::SignalLoad()
{
    if(NetworkUseLobbies) MapRacers2PlayerIDs();
    if(State!=OLS_RACE_LOAD_TRACK) {
        const eOnlineState previous=State;
        State=OLS_RACE_LOAD_TRACK;
        if(previous==OLS_RACING) {
            const unsigned int elapsed=NetworkCore::Instance().GetTime()-TheOnlineManager.mMasterTime;
            const float elapsedSeconds=static_cast<float>(elapsed)*0.001f;
            Scheduler::Get().Synchronize(Timer(elapsedSeconds));
        }
    }
    if(TheGameFlowManager.IsInFrontend()) TheGameFlowManager.UnloadFrontend();
    else TheGameFlowManager.LoadTrack();
}

void OnlineManager::StartRace()
{
    mSimulationRaceStartTime=2.5f;
    if(INIS::Get()) {
        ICEScene* scene=INIS::Get()->GetScene();
        if(scene) mSimulationRaceStartTime+=scene->GetTimeTotalLength();
    }
    TheAnimPlayer.UnPauseAll();
    RaceEndReason=OEND_RACE_FINISHED;
    for(int i=0;i<4;++i)
        if(pRacers[i] && pRacers[i]->IsConnected()) pRacers[i]->ChangeState(OPS_RACING);
    mStartTime=mMasterTime;
    mPostCountdownStartRaceTime=0;
    if(State!=OLS_RACING) {
        State=OLS_RACING;
        const unsigned int elapsed=NetworkCore::Instance().GetTime()-TheOnlineManager.mMasterTime;
        const float elapsedSeconds=static_cast<float>(elapsed)*0.001f;
        Scheduler::Get().Synchronize(Timer(elapsedSeconds));
    }
}

void OnlineManager::CheckWorldTimerHacking()
{
    if(!(FEDatabase->GetOnlineSettings()->RankedGame || SkipFE) || TheOnlineManager.FrameRateIsTooLow) return;
    if(LastAntiCheatRealTimer.IsSet()) {
        const float world=(WorldTimer-LastAntiCheatWorldTimer).GetSeconds();
        const float real=(RealTimer-LastAntiCheatRealTimer).GetSeconds();
        if(std::fabs(world-real)>0.5f) {
            OnlineRacer* server=GetServerRacer();
            if(server) server->DetectedCheat(CHEAT_TIMER_FUDGE);
        }
    }
    LastAntiCheatRealTimer=RealTimer;
    LastAntiCheatWorldTimer=WorldTimer;
}

void OnlineManager::SendLocalPlayerDataCRC()
{
    if(!pLocalRacer) return;
    SmartBitStream data;
    data.AddByte(static_cast<unsigned char>(pLocalRacer->DriverNumber));
    data.AddInt(pLocalRacer->PhysicsDataCRC);
    if(Online::IsInitialized()) Online::SignalDataCRCMessage(data);
    if((FEDatabase->GetOnlineSettings()->RankedGame || SkipFE) &&
       !TheOnlineManager.FrameRateIsTooLow && pLocalRacer->PhysicsDataCRC!=SavedLocalPhysicsCRC)
        pLocalRacer->DetectedCheat(CHEAT_DATA_TAMPER);
}

bool OnlineManager::HandleNetworkDisconnect()
{
    const int status=NetworkCore::Instance().GetConnectionStatusPC();
    if(pcRaceTimeupRequested!=true && !status) return false;
    if(OnlineIsServer) {
        for(int i=0;i<4;++i)
            if(pRacers[i]) pRacers[i]->DriverDisconnect(OPS_DISCONNECTED,12);
    }
    pLocalRacer->DriverDisconnect(pcRaceTimeupRequested==true?OPS_DISCERROR:OPS_LOST_CONNECTION,12);
    Online::Close();
    RaceEndReason=OEND_NO_PLAYERS;
    return true;
}

void OnlineManager::Update(bool receive)
{
    Online::ShowDiagnostics();
    const unsigned int time=NetworkCore::Instance().GetTime();
    if(time-mLastUpdateTime>100) NetworkCore::Instance().GetTime();
    mLastUpdateTime=time;
    if(TheGameFlowManager.IsInGame() && pcOnlineErrorPending && !pcOnlineErrorDialogHandle) {
        ShowOnlineConnectionError(0);
        return;
    }
    if((bOnlineRace || Online::IsInitialized()) && State!=OLS_RACE_END && !OnlineIsServer && !pcOnlineErrorPending) {
        ConnectionCore& connection=ConnectionCore::Instance();
        if(!connection.GetPlayer(0)) {
            if(TheGameFlowManager.IsInGame()) ShowOnlineConnectionError(0);
        } else {
            ConnectionCore& activeConnection=ConnectionCore::Instance();
            if(activeConnection.GetPlayer(0)->GameInfo.eStatus!=CONNAPI_STATUS_ACTV &&
               TheGameFlowManager.IsInGame()) ShowOnlineConnectionError(0);
        }
    }
    if(State==OLS_RACING && !OnlineIsServer) {
        const unsigned int master=GetMasterTime();
        const unsigned int server=GetServerTime();
        const int delta=static_cast<int>(server-master);
        if(delta>100 || delta<-100) mMasterTime+=master-server;
        else if(delta>3) mMasterTime-=3;
        else if(delta<-1) ++mMasterTime;
        else mMasterTime-=delta;
    }
    switch(State) {
    case OLS_LOBBY_IN_LOBBY:
        if(!NetworkUseLobbies && SkipFE && NetworkCore::Instance().IsOnline()==true) {
            FEDatabase->GetOnlineSettings()->RankedGame=false;
            StartOnlineRace();
        }
        pcRaceTimeupRequested=false;
        pcRaceControlState=0;
        break;
    case OLS_RACE_START_LINE:
        if(!OnlineIsServer) {
            const unsigned int tick=bGetTicker();
            if(bGetTickerDifference(static_cast<unsigned int>(m_ticker),tick)>125.0f) {
                m_ticker=static_cast<int>(tick);
                Client::SendStartRaceSyncMessage();
            }
        }
        if(TimeTrackLoaded.IsSet() && !mStartRaceIsSet &&
           !HasLostRaceConnection()) {
            if(OnlineIsServer) {
                const float wait=(RealTimer-TimeTrackLoaded).GetSeconds();
                if(wait>120.0f) { TimeTrackLoaded.ResetLow();Server::DisconnectLaggers(); }
            } else if((RealTimer-TimeTrackLoaded).GetSeconds()>140.0f) { TimeTrackLoaded.ResetLow();Online::Close(); }
        }
        if(GetStartRaceTime(bGetTicker())<=0) StartRace();
        break;
    case OLS_RACING: {
        if(!TheGameFlowManager.IsInGame()) break;
        if(HandleNetworkDisconnect()==true && !pcOnlineErrorPending) {
            ConnectionCore::Instance().SetCallback(0,0);
            EndOnlineRace(false);
            ShowOnlineConnectionError(0);
            break;
        }
        if(!ConnectionCore::Instance().GetNumConnectedPlayers() && !pLocalRacer->IsFinishedRacing())
            pLocalRacer->DriverDisconnect(OPS_DISCONNECTED,12);
        if(!ConnectionCore::Instance().GetNumConnectedPlayers() && !pLocalRacer->IsFinishedRacing())
            pLocalRacer->DriverDisconnect(OPS_DISCONNECTED,12);
        {
            bool all_finished=true;
            volatile bool all_disconnected=true;
            IPlayer** iter=IPlayer::GetList(PLAYER_ALL).begin();
            while(iter!=IPlayer::GetList(PLAYER_ALL).end()) {
                IPlayer* player=*iter;
                IOnlinePlayer* online=player->PcQueryInterface<IOnlinePlayer>();
                if(!online) break;
                OnlineRacer* racer=online->GetOnlineRacer();
                GRacerInfo* racerInfo=GRaceStatus::Get().GetRacerInfo(player->GetSimable());
                if(racer) {
                    if(!racerInfo->IsFinishedRacing() && !racer->IsFinishedRacing()) { all_finished=false;break; }
                    bool (OnlineRacer::*connected)()=&OnlineRacer::IsConnected;
                    if((racer->*connected)()) all_disconnected=false;
                }
                ++iter;
            }
            if(all_finished) {
                if(all_disconnected && RaceEndReason==OEND_RACE_FINISHED) RaceEndReason=OEND_NO_PLAYERS;
                EndOnlineRace(false);
                if(all_disconnected && !pcOnlineErrorPending) ShowOnlineConnectionError(0);
            } else {
                if(OnlineIsServer && !CountdownSyncAnims.CountDown(RealTimeElapsed)) {
                    SendSyncAnimations();
                    CountdownSyncAnims=Timer(1.0f);
                }
                if(!CountdownSendDataCRC.CountDown(RealTimeElapsed)) {
                    SendLocalPlayerDataCRC();
                    CountdownSendDataCRC=Timer(5.0f);
                }
                if((RealTimer-LastAntiCheatRealTimer).GetSeconds()>2.0f) {
                    CheckWorldTimerHacking();
                    LastAntiCheatRealTimer=RealTimer;
                }
            }
        }
        const eOnlineRacerState localState=pLocalRacer->GetState();
        if(localState!=OPS_LOST_CONNECTION && localState!=OPS_QUIT &&
           localState!=OPS_DISCONNECTED && localState!=OPS_DISCERROR) {
            pLocalRacer->UpdateLocal(WorldTimeElapsed);
            if((FEDatabase->GetOnlineSettings()->RankedGame || SkipFE) &&
               !TheOnlineManager.FrameRateIsTooLow && pLocalRacer->EndRaceCountdown<-3.0f) {
                for(int i=0;i<4;++i) {
                    OnlineRacer* racer=GetOnlineRacer(i);
                    if(racer && !racer->IsFinishedRacing()) {
                        racer->DetectedCheat(CHEAT_IGNORED_TIMEUP);
                        racer->DriverDisconnect(OPS_FINISHED,11);
                    }
                }
            }
        }
        break;
    }
    case OLS_RACE_END:
        RaceTimeup=false;
        if(!TimeRaceFinished.IsSet()) TimeRaceFinished=WorldTimer;
        break;
    default: break;
    }
    if(receive && Online::IsInitialized()) Online::ReadIncomingPackets();
}

bool OnlineManager::HasLostRaceConnection()
{
    if(NetworkCore::Instance().GetConnectionStatusPC()) return true;
    return ConnectionCore::Instance().GetNumConnectedPlayers()==0;
}

#include "../frontend/RaceStarter.hpp"
#include "../generated/attribsys/classes/pvehicle.h"
extern "C" int LobbyApiInfo(LobbyApiRefT* lobby,int kind);
unsigned int onlineCopMessageState=0;
extern const char* SkipFEPlayerCar;

#pragma inline_depth(1)
inline LobbyApiRefT* GetRaceLobbyRef()
{
    return LobbyCore::Instance().GetLobbyApiRef();
}

void OnlineManager::SetupRaceParams()
{
    OnlineRaceParameters* race=FEDatabase->GetOnlineSettings()->GetRaceSettings();
    const unsigned int seconds=static_cast<unsigned int>(LobbyApiInfo(GetRaceLobbyRef(),NET_TAG_SERVER_TIME));
    const unsigned int milliseconds=(seconds%3600u)*1000u;
    float phase=static_cast<float>(milliseconds)*5.555555731007189e-7f;
    if(!(phase<1.0f)) phase=2.0f-phase;
    race->SunPhase=phase;
    RaceStarter::SetupOnlineRace();
    onlineCopMessageState=0;
}
#pragma inline_depth()

void OnlineManager::StartOnlineRace()
{
    if(NetworkUseLobbies && static_cast<const volatile eOnlineState&>(State)!=OLS_LOBBY_IN_LOBBY) return;
    if(State!=OLS_LOBBY_IN_LOBBY) {
        const eOnlineState previous=State;
        State=OLS_LOBBY_IN_LOBBY;
        if(previous==OLS_RACING) {
            const unsigned int elapsed=NetworkCore::Instance().GetTime()-TheOnlineManager.mMasterTime;
            const float elapsedSeconds=static_cast<float>(elapsed)*0.001f;
            Scheduler::Get().Synchronize(Timer(elapsedSeconds));
        }
    }
    const bool server=OnlineIsServer!=0;
    const char* persona=FEDatabase->GetOnlineSettings()->GetLobbyPersona();
    CreateOnlineRacer(0,0,server,persona);
    if(!SkipFE && OnlineIsServer) SetupRaceParams();
    mStartRaceIsSet=false;
    mStartRaceTick=bGetTicker();
    mStartRaceTime=0;
    mMasterTime=NetworkCore::Instance().GetTime();
    const unsigned int elapsed=NetworkCore::Instance().GetTime()-mMasterTime;
    mServerTime=elapsed-NetworkCore::Instance().GetTime();
    mLastUpdateTime=NetworkCore::Instance().GetTime();
    TimeupStartTime.ResetLow();
    Online::Init();
    bOnlineRace=true;
    if(State!=OLS_RACE_DATA_SYNC) {
        const eOnlineState previous=State;
        State=OLS_RACE_DATA_SYNC;
        if(previous==OLS_RACING) {
            const unsigned int raceTime=NetworkCore::Instance().GetTime()-TheOnlineManager.mMasterTime;
            const float elapsedSeconds=static_cast<float>(raceTime)*0.001f;
            Scheduler::Get().Synchronize(Timer(elapsedSeconds));
        }
    }
}

void OnlineManager::ExportRaceParams(int server_driver_number,SmartBitStream& data)
{
    if(!pLocalRacer) {
        if(server_driver_number) { pRacers[server_driver_number]=pRacers[0];pRacers[0]=0; }
        pLocalRacer=pRacers[server_driver_number];
        pLocalRacer->DriverNumber=static_cast<signed char>(server_driver_number);
    }
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    OnlineRaceParameters* race=settings->GetRaceSettings();
    data.AddByte(static_cast<unsigned char>(settings->RaceMode));
    data.AddBool(settings->CollisionDetection);
    data.AddBool(settings->PerformanceMatching);
    data.AddBool(settings->UseNOS);
    data.AddByte(race->TrackDirection);
    data.AddShort(race->NumLaps);
    data.AddByte(race->CopDensity);
    data.AddFloat(race->SunPhase);
    data.AddByte(0);
}

void OnlineManager::ImportRaceParams(int local_driver_number,int server_driver_number,SmartBitStream& data)
{
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    OnlineRaceParameters* race=settings->GetRaceSettings();
    settings->RaceMode=static_cast<GRace::Type>(data.GetByte());
    settings->CollisionDetection=data.GetBool();
    settings->PerformanceMatching=data.GetBool();
    settings->UseNOS=data.GetBool();
    race->TrackDirection=data.GetByte();
    race->NumLaps=static_cast<unsigned char>(data.GetShort());
    race->CopDensity=data.GetByte();
    race->SunPhase=data.GetFloat();
    SetupRaceParams();
    if(local_driver_number) { pRacers[local_driver_number]=pRacers[0];pRacers[0]=0; }
    pLocalRacer=pRacers[local_driver_number];
    pLocalRacer->DriverNumber=static_cast<signed char>(local_driver_number);
    CreateOnlineRacer(server_driver_number,0,true,0);
    data.GetByte();
}

void OnlineManager::ExportDriverInfo(int driver_number,SmartBitStream& data)
{
    OnlineRacer* racer=GetOnlineRacer(driver_number);
    data.AddTerminatedString(racer->GetPersona());
    racer->IsCustomCar=false;
    const char* carType=SkipFEPlayerCar;
    if(!SkipFE || !carType || !carType[0]) {
        RaceSettings* settings=FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11));
        FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
        FECarRecord* record=stable->GetCarRecordByHandle(settings->GetSelectedCar(0));
        carType=record->GetDebugName();
        FECustomizationRecord* customization=stable->GetCustomizationRecordByHandle(record->Customization);
        if(customization) {
            racer->IsCustomCar=true;
            std::memcpy(&racer->CarCustomization,customization,sizeof(racer->CarCustomization));
        }
    }
    racer->CarTypeKey=Attrib::StringToKey(carType);
    data.AddRawData(reinterpret_cast<const char*>(&racer->CarTypeKey),sizeof(racer->CarTypeKey));
    data.AddBool(racer->IsCustomCar);
    if(racer->IsCustomCar) data.AddRawData(reinterpret_cast<const char*>(&racer->CarCustomization),sizeof(racer->CarCustomization));
}

void OnlineManager::ImportDriverInfo(int driver_number,SmartBitStream& data)
{
    char persona[16];
    data.GetTerminatedString(persona,sizeof(persona));
    CreateOnlineRacer(driver_number,0,false,persona);
    OnlineRacer* racer=pRacers[driver_number];
    data.GetRawData(reinterpret_cast<char*>(&racer->CarTypeKey),sizeof(racer->CarTypeKey));
    racer->IsCustomCar=data.GetBits(1)!=0;
    if(racer->IsCustomCar) data.GetRawData(reinterpret_cast<char*>(&racer->CarCustomization),sizeof(racer->CarCustomization));
    Attrib::Gen::pvehicle vehicle(racer->CarTypeKey,0,0);
}

#include "../frontend/fenginterfaces/FEngInterface.hpp"

void OnlineRacer::UpdateLocal(float t)
{
    if(!GRaceStatus::Exists()) return;
    BadnessReason=0;
    EndRaceCountdown=-1;
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    GRacerInfo* racerInfo=GRaceStatus::Get().GetRacerInfo(player->GetSimable());
    if(TheOnlineManager.RaceStartAborted() || !TheOnlineManager.TimeupStartTime.IsSet()) return;
    const unsigned int elapsed=NetworkCore::Instance().GetTime()-TheOnlineManager.mMasterTime;
    const float elapsedSeconds=static_cast<float>(elapsed)*0.001f;
    const Timer now(elapsedSeconds);
    EndRaceCountdown=TheOnlineManager.TimeupLength-(now-TheOnlineManager.TimeupStartTime).GetSeconds();
    if(!(EndRaceCountdown<=0) || racerInfo->IsFinishedRacing() || IsFinishedRacing()) return;
    if(cFEng::Get()->IsPackagePushed("Pause_Main.fng")) new EUnPause;
    Finish(racerInfo->GetRanking(),false,11);
}

void OnlineManager::ExportPositionData(int driver_number,SmartBitStream& data,ePosDataPriorityMask priority_mask)
{
    OnlineRacer* racer=pRacers[driver_number];
    if(racer && pCurrentWorld) racer->ExportStream(data,priority_mask);
}

void OnlineManager::ImportPositionData(int driver_number,SmartBitStream& data,ePosDataPriorityMask priority_mask)
{
    OnlineRacer* racer=pRacers[driver_number];
    if(racer && data.GetByteLengthRemaining()>1) racer->ImportStream(data,priority_mask);
}

#include "../Interfaces/simables/ISimable.h"
class EEngineBlown : public Event
{
public:
    struct StaticData : public Event::StaticData { HSIMABLE__* fhSimable; };
    EEngineBlown(HSIMABLE__* phSimable);
    virtual ~EEngineBlown();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
};

void OnlineManager::SignalDriverFinish(SmartBitStream& data)
{
    const unsigned char drivernum=data.GetByte();
    if(OnlineRacer* racer=GetOnlineRacer(drivernum)) racer->SignalFinish(data);
}

void OnlineRacer::SignalFinish(SmartBitStream& data)
{
    data.GetByte();
    data.GetByte();
    const unsigned char reason=data.GetByte();
    unsigned short tallies[16];
    data.GetRawData(reinterpret_cast<char*>(tallies),sizeof(tallies));
    ISimable* simable;
    GRacerInfo* racerInfo=FindRacerInfo(&simable);
    if(racerInfo) {
        switch(reason) {
        case 8:
            if(simable) new EEngineBlown(simable->GetInstanceHandle());
            break;
        case 9:
            racerInfo->TotalVehicle();
            break;
        case 11:
            break;
        default:
            racerInfo->FinishRace();
            break;
        }
    }
    if(data.GetBool()) {
        if(racerInfo) {
            OnlineRacerStatisticsAccess::Read(*racerInfo,data);
            GRaceParameters* parameters=GRaceStatus::Get().GetRaceParameters();
            if(parameters && static_cast<int>(parameters->GetRaceType())==1) {
                for(int lap=0;lap<GRaceStatus::Get().GetRaceParameters()->GetNumLaps();++lap)
                    GRaceStatus::Get().SetLapTime(lap,racerInfo->GetIndex(),data.GetFloat());
            } else {
                for(int split=0;split<4;++split) {
                    racerInfo->mNativeProgressTimes[split]=data.GetFloat();
                    racerInfo->mNativeProgressPositions[split]=data.GetInt();
                }
            }
        } else {
            data.GetFloat();
            data.GetFloat();
            data.GetFloat();
            data.GetFloat();
            data.GetFloat();
            data.GetFloat();
            data.GetFloat();
            data.GetInt();
            for(int split=0;split<4;++split) { data.GetFloat();data.GetInt(); }
        }
    }
    for(int reasonIndex=0;reasonIndex<16;++reasonIndex) {
        const int previous=CheatTally[reasonIndex];
        const int received=tallies[reasonIndex];
        CheatTally[reasonIndex]=static_cast<unsigned short>(received<=previous?previous:received);
    }
    if(State!=OPS_FINISHED) State=OPS_FINISHED;
    TheOnlineManager.FinishDriver(racerInfo->GetIndex(),racerInfo->GetRanking(),false,reason);
}

void OnlineManager::ReadyStartLine()
{
    if (State != OLS_RACE_LOAD_TRACK)
        return;

    m_ticker = static_cast<int>(bGetTicker());
    State = OLS_RACE_START_LINE;
    TheAnimPlayer.PauseAll();
    if (pCurrentWorld)
    {
        TheAnimPlayer.BeginOnlinePause();
        OnlineTimer::GetTimer() = WorldTimer;
        NumWorldObjects = 0;
        for (int i = 0; i != 8; ++i)
            pAnimWorldObjects[i] = 0;
    }
    if (Online::IsInitialized())
        Online::SignalReady();
}

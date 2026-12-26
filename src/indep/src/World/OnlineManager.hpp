#pragma once
#include <cstddef>
#include "../misc/Timer.hpp"
#include "../online/intquantizer.hpp"
#include "../online/floatquantizer.hpp"
#include "ExtrapolatedCar.hpp"
#include "../frontend/database/VehicleDB.hpp"
#include "../frontend/database/RaceDB.hpp"
#include "../Gameplay/GRaceStatus.h"

class OnlineRacer;
class GRacerInfo;
class WorldObject;
class SmartBitStream;
class RideInfo;
class StyleMoment;
template<class T> class bTList;

enum eOnlineState
{
    OLS_DISCONNECTED,OLS_LOBBY_IN_LOBBY,OLS_RACE_DATA_SYNC,OLS_RACE_LOAD_TRACK,
    OLS_RACE_START_LINE,OLS_RACING,OLS_RACE_END,NUM_OLS_STATES
};
enum eOnlineRaceEndReason
{
    OEND_RACE_FINISHED,OEND_NO_PLAYERS,OEND_DISCONNECTED,OEND_REJECTED
};
enum eOnlineRacerState
{
    OPS_DISCONNECTED, OPS_CONNECTED, OPS_RACING, OPS_FINISHED,
    OPS_LOST_CONNECTION, OPS_DISCERROR, OPS_QUIT, NUM_OPS_STATES
};
enum eOnlineCheatReason
{
    CHEAT_NONE=-1, CHEAT_FALSESTART, CHEAT_TIMER_FUDGE, CHEAT_TOOSLOW,
    CHEAT_TOOMUCH_NOS, CHEAT_IGNORED_TIMEUP, CHEAT_DATA_TAMPER, CHEAT_RESERVED,
    CHEAT_TOOMUCH_SPEED, CHEAT_TELEPORT, CHEAT_TOOMUCH_ACCEL, CHEAT_DRIFTSCORE,
    CHEAT_NUMLAPS, CHEAT_STYLEMOMENTS, CHEAT_CODETAMPER, CHEAT_INVALIDRIDE,
    CHEAT_OTHER4, NUM_CHEAT_REASONS
};

class OnlineManager
{
    friend class Countdown;
    friend void GRaceStatus::StartMasterTimer();
    friend class OnlineRacer;
    friend class ExtrapolatedCar;
    friend float GetPrecipitationTime();
    friend class Client;
    friend class Server;
protected:
    eOnlineState State;
    OnlineRacer* pLocalRacer;
    OnlineRacer* pRacers[4];
    unsigned char NumRacers;
    bool bOnlineRace,bHasStalled;
    unsigned int mLastUpdateTime,mMasterTime,mStartTime,mServerTime;
    bool mStartRaceIsSet;
    unsigned int mStartRaceTick;
    float mStartRaceTime,mPostCountdownStartRaceTime;
    float mSimulationRaceStartTime;
    float mStartRacePing;
    unsigned int mSunPhaseTime;
    WorldObject* pAnimWorldObjects[8];
    unsigned char NumWorldObjects;
    Timer CountdownSyncAnims,CountdownSendDataCRC,LastSyncedWTTimeStamp,TimeRaceFinished,TimeTrackLoaded;
    char PersonaMap[4][16];
    unsigned int GameSeed;
    eOnlineRaceEndReason RaceEndReason;
    Timer LastAntiCheatWorldTimer,LastAntiCheatRealTimer;
    unsigned int SavedLocalPhysicsCRC;
    signed char GetAwayLeaderDriverNumber;
    Timer GetAwayLeaderCheckTimer,GetAwayFinishTime[4],GetAwayLeaderTime[4];
    Timer LastGetAwayLeaderChangeTime,RaceRestartTimer;
    bool GetAwayRaceTimedOut,FrameRateIsTooLow;
    Timer TimeupStartTime;
    float TimeupLength;
    bool RaceTimeup,RestartingRace,RestartRequested;
    int m_ticker;
    bool pcRaceTimeupRequested;
    unsigned char pcRaceControlState;
public:
    IntQuantizer QuantCarSlotID,QuantCarType,QuantCarPartIndex,QuantInt2Bit,QuantInt3Bit,QuantInt4Bit;
    FloatQuantizer QuantFloatTime,QuantFloatSimTime,PositionQuantizerX,PositionQuantizerY,PositionQuantizerZ;
    FloatQuantizer VelocityQuantizer,MatrixQuantizer,AngleQuantizer,AccelerationQuantizer,AVelocityQuantizer,ControlQuantizer;
    OnlineManager();
    ~OnlineManager();
    void Initialize(int argc,char** argv);
    void InitQuantizers();
    void InitForRace();
    void UninitForRace();
    void Disconnect(bool forceDisconnect);
protected:
    void DriverLeft(int driver_number,bool he_quit);
    void SetStartRaceTime(unsigned int tick,float startTime,float ping,unsigned int sunPhaseTime);
    void SignalLoad();
    void SetupStartingPositions();
    void SetupRaceParams();
    void StartRace();
    void SendLocalPlayerDataCRC();
    void CheckWorldTimerHacking();
    bool HasLostRaceConnection();
    bool HandleNetworkDisconnect();
    void CreateOnlineRacer(int driver_num,SmartBitStream* pdata,bool is_server,const char* persona);
    void SignalRestartLoad(int driver_num);
    void SignalDriverFinish(SmartBitStream& data);
    void SignalSyncAnimationMessage(SmartBitStream& data);
    void SignalScoreMessage(SmartBitStream& data);
    void SignalDataCRCMessage(SmartBitStream& data);
    void ImportRaceParams(int local_driver_number,int server_driver_number,SmartBitStream& data);
    void ExportRaceParams(int server_driver_number,SmartBitStream& data);
    void ImportDriverInfo(int driver_number,SmartBitStream& data);
    void ExportDriverInfo(int driver_number,SmartBitStream& data);
    void ImportPositionData(int driver_number,SmartBitStream& data,ePosDataPriorityMask priority_mask);
    void ExportPositionData(int driver_number,SmartBitStream& data,ePosDataPriorityMask priority_mask);
public:
    void Update(bool receive);
    float SyncWorldTimestep(float timestep);
    void StartSimFrame();
    void EndSimFrame();
    eOnlineState GetState();
    bool IsOnlineRace();
    bool IsOnline();
    bool IsServer();
    OnlineRacer* GetOnlineRacer(int index);
    OnlineRacer* GetOnlineRacer(const char* racerName);
    OnlineRacer* GetLocalRacer();
    bool IsValidRacer(int index);
    int GetNumRacers();
    void StartLobby();
    void StopLocalLobbyServer();
    void StartOnlineRace();
    void EndOnlineRace(bool forced);
    void TrackLoaded();
    void ReadyStartLine();
    bool FinishDriver(int driver_number, int nRank, bool bBlinkBlinkPoof, int raceFinishReason);
    bool IsRaceTimeup();
    bool IsRaceTimeupRequested() const { return pcRaceTimeupRequested; }
    void SetPostCountdownStartRaceTime(float updatedTime);
    void SetPlayerIDs(const char (*personas)[16]);
    void SetGameSeed(unsigned int seed);
    unsigned int GetGameSeed();
    unsigned int GetMasterTime();
    void SetServerTime(unsigned int time);
    unsigned int GetServerTime();
    float GetSynchronizedSunPhase();
    bool GetRestartingRace();
    void SetRestartingRace(bool restarting);
    bool IsRestartRequested();
    bool CanRestartRace();
    int RaceStartAborted();
    void SetRaceEndDisconnect();
    void UpdateOutgoing();
    void UpdateIncoming();
    void SendSyncAnimations();
protected:
    void ChangeState(eOnlineState newState);
    int GetNumConnectedRacers();
    OnlineRacer* GetServerRacer();
    float GetStartRaceTime(unsigned int fromtick);
    void ClearAnimWorldObjects();
    void BuildAnimWorldObjects();
    void MapRacers2PlayerIDs();
    void PrintQuantizersUsageReport();
    void CalculateFinishOrder();
    void SendEndOfRaceResults();
    void SetupRestartRace();
    void PurgeDisconnectedRacers();
};

class OnlineRacer : public ExtrapolatedCar
{
    friend class OnlineGame;
    friend bool OnlineManager::FinishDriver(int driver_number, int nRank, bool bBlinkBlinkPoof, int raceFinishReason);
    friend void OnlineManager::EndOnlineRace(bool bForced);
    friend void OnlineManager::Disconnect(bool forceDisconnect);
    friend void OnlineManager::DriverLeft(int driver_number,bool he_quit);
    friend OnlineRacer* OnlineManager::GetServerRacer();
    friend void OnlineManager::SignalRestartLoad(int driver_num);
    friend void OnlineManager::CreateOnlineRacer(int driver_num,SmartBitStream* pdata,bool is_server,const char* persona);
    friend void OnlineManager::ExportRaceParams(int server_driver_number,SmartBitStream& data);
    friend void OnlineManager::ImportRaceParams(int local_driver_number,int server_driver_number,SmartBitStream& data);
    friend void OnlineManager::SignalDataCRCMessage(SmartBitStream& data);
    friend void OnlineManager::SignalDriverFinish(SmartBitStream& data);
    friend void OnlineManager::MapRacers2PlayerIDs();
    friend void OnlineManager::StartRace();
    friend void OnlineManager::Update(bool receive);
    friend void OnlineManager::SendLocalPlayerDataCRC();
    friend void OnlineManager::CheckWorldTimerHacking();
    friend bool OnlineManager::HandleNetworkDisconnect();
    friend struct OnlineRacerDataAccess;
public:
    unsigned int CarTypeKey;
    bool IsCustomCar;
    FECustomizationRecord CarCustomization;
protected:
    eOnlineRacerState State;
    signed char DriverNumber, PlayerID;
    unsigned int Reputation;
    int RaceScore;
    bool bIsServer, bShouldRestart;
    char Persona[16];
    FinishedRaceStatsEntry FinishedRaceStats;
    unsigned int PhysicsDataCRC;
    unsigned short CheatTally[16];
    float LastSpamRealTime;
    unsigned int SyncScoreMsgID;
    Timer GraceCountdown, BadnessCountdown, DisconnectTime;
    int BadnessReason;
    float EndRaceCountdown;
    void ChangeState(eOnlineRacerState new_state);
    void DetectedCheat(eOnlineCheatReason reason);
    void UpdateLocal(float t);
    void SignalFinish(SmartBitStream& data);
    void Finish(int nRank, bool bBlinkBlinkPoof, int raceFinishReason);
    void DriverDisconnect(eOnlineRacerState new_state, int finish_reason);
private:
    GRacerInfo* FindRacerInfo(ISimable** simable);
public:
    static void* operator new(std::size_t size) throw();
    static void operator delete(void* memory) throw();
    OnlineRacer(signed char driver_number, bool is_server, const char* persona);
    ~OnlineRacer();
    eOnlineRacerState GetState();
    char* GetPersona();
    bool IsConnected();
    bool IsFinishedRacing();
    unsigned short GetCheatTally(eOnlineCheatReason reason);
    float GetEndRaceCountdown();
};

extern OnlineManager TheOnlineManager;

inline OnlineRacer* OnlineManager::GetLocalRacer() { return pLocalRacer; }
inline eOnlineState OnlineManager::GetState() { return State; }

inline bool OnlineManager::IsRaceTimeup() { return RaceTimeup; }

inline char* OnlineRacer::GetPersona() { return Persona; }
inline unsigned short OnlineRacer::GetCheatTally(eOnlineCheatReason reason)
{
    return CheatTally[reason];
}

inline eOnlineRacerState OnlineRacer::GetState() { return State; }
inline bool OnlineRacer::IsConnected()
{
    return State!=OPS_LOST_CONNECTION && State!=OPS_QUIT &&
           State!=OPS_DISCONNECTED && State!=OPS_DISCERROR;
}

inline void OnlineManager::SetPostCountdownStartRaceTime(float updatedTime)
{
    mPostCountdownStartRaceTime = updatedTime;
}

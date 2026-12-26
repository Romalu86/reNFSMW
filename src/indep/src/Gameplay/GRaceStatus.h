#pragma once
#include "GTimer.h"
#include "../../libs/support/utility/UCollections.h"
#include "GRaceDatabase.h"
#include "../interfaces/simactivities/IVehicleCache.h"
#include "../../libs/support/utility/UStandard.h"
#include "../../libs/support/utility/UMath.h"
class GActivity; class GCharacter; class ISimable; class GTrigger; class WorldModel;
class EmitterGroup; class GRuntimeInstance; class PidError;
struct HSIMABLE__;

class GRacerInfo
{
    friend class GRaceStatus;
    friend struct OnlineRacerStatisticsAccess;
    friend void Game_NotifyRaceFinished(ISimable* simable);
public:
    ~GRacerInfo();
    ISimable* GetSimable() const;
    GCharacter* GetGameCharacter() const;
    bool GetIsHuman() const;
    const char* GetName() const;
    int GetIndex() const;
    int GetRanking() const;
    int GetAiRanking() const;
    float GetPctRaceComplete() const;
    float GetHudPctRaceComplete() const;
    bool GetIsKnockedOut() const;
    bool GetIsTotalled() const;
    bool GetIsEngineBlown() const;
    bool GetIsBusted() const;
    bool GetChallengeComplete() const;
    bool GetCameraDetached() const;
    float GetPctLapComplete() const;
    int GetLapsCompleted() const;
    int GetChecksHitThisLap() const;
    int GetTollboothsCrossed() const;
    float GetDistToNextCheck() const;
    float GetDistDriven() const;
    float GetTopSpeed() const;
    float GetFinishingSpeed() const;
    float GetPoundsNOSUsed() const;
    float GetRaceTime() const;
    float GetLapTime() const;
    float GetCheckTime() const;
    int GetPerfectShifts() const;
    int GetTrafficCarsHit() const;
    float GetSpeedBreakerTime() const;
    float GetPointTotal() const;
    float GetZeroToSixtyTime() const;
    float GetQuarterMileTime() const;
    bool IsLoading() const;
    void GetPosition(UMath::Vector3& pos) const;
    void GetLinearVelocity(UMath::Vector3& vel) const;
    float CalcAverageSpeed() const;
    void SetSimable(ISimable* simable);
    void SetName(const char* name);
    void SetIndex(int index);
    void SetRanking(int ranking);
    void AddToPointTotal(float points);
    void KnockOut();
    void TotalVehicle();
    void BlowEngine();
    void Busted();
    void ChallengeComplete();
    void ForceStop();
    void EndForceStop();
    void Update(float dT);
    void SaveStartPosition();
    void RestoreStartPosition();
    void ForceStartPosition(const UMath::Vector3& position, const UMath::Vector3& direction);
    void StartRace();
    void StartLap(int lapIndexOneBased);
    void StartCheckpoint(int checkIndex);
    void FinishRace();
    bool IsFinishedRacing() const;
    bool HasPostRaceStatsPC() const;
    void DetachCamera();
    void IncPerfectShifts();
    void NotifyTrafficCollision();
    void NotifyTollboothCrossed(float time);

    void NotifySpeedTrapTriggered(int index, float speed);
    bool IsBehind(const GRacerInfo& rhs) const;
    IVehicle* CreateVehicle(unsigned int default_key);
    void FinalizeRaceStats();
    void ClearRaceStats();
private:
    GRacerInfo();
    void ClearAll();
    void PcRecordProgressSplit();
    void ChooseRandomName();
    bool ChooseBossName();
    bool ChooseRacerName();
    HSIMABLE__* mhSimable;
    GCharacter* mGameCharacter;
    const char* mName;
    int mIndex, mRanking, mAiRanking;
    float mPctRaceComplete;
    bool mKnockedOut, mTotalled, mEngineBlown, mBusted, mChallengeComplete;
    bool mFinishedRacing, mCameraDetached;
    float mPctLapComplete;
    int mLapsCompleted, mCheckpointsHitThisLap, mTollboothsCrossed;
    float mTimeRemainingToBooth[16];
    int mSpeedTrapsCrossed;
    float mSpeedTrapSpeed[16];
    int mSpeedTrapPosition[16];
    float mDistToNextCheckpoint, mDistanceDriven, mTopSpeed, mFinishingSpeed;
    float mPoundsNOSUsed, mTimeCrossedLastCheck, mTotalUpdateTime;
    int mNumPerfectShifts, mNumTrafficCarsHit;
    float mSpeedBreakerTime, mPointTotal, mZeroToSixtyTime, mQuarterMileTime;
public:

    float mNativeProgressTimes[4];
    int mNativeProgressPositions[4];
private:
    GTimer mRaceTimer, mLapTimer, mCheckTimer;
    UMath::Vector3 mSavedPosition;
    float mSavedHeatLevel;
    UMath::Vector3 mSavedDirection;
    float mSavedSpeed;
    bool mNativeIncompleteRace;
};

struct _type_ID_GRaceStatusTriggerList;

class GRaceStatus : public UTL::COM::Object, public IVehicleCache
{
public:
    const char* PcGetVehicleCacheName() const ;
    enum PlayMode { kPlayMode_Roaming, kPlayMode_Racing };
    typedef UTL::Std::vector<GTrigger*, _type_ID_GRaceStatusTriggerList> TriggerList;
    static void Init();
    static void Shutdown();
    static GRaceStatus& Get();
    static bool Exists();
    void FinalizeRaceStats();

    void PcUpdateAdaptiveOutcome(int reason, ISimable* currentSimable);
    eVehicleCacheResult OnQueryVehicleCache(const IVehicle* removethis,const IVehicleCache* whosasking) const ;
    void OnRemovedVehicleCache(IVehicle* ivehicle) ;
    void RaceAbandoned();
    void SyncronizeAdaptiveBonus();
    void RefreshBinWhileInGame();
    void QueueBinChangeAfterRaceMode();
    void PauseRaceMasterTimer(bool paused);
    void SetPendingRoamingWarpMarker(unsigned int markerKey);
    bool GetHasBeenWon() const;
    void SetHasBeenWon(bool won);
    void SetRoaming();
    void SetRacing();
    void NotifyScriptWhenLoaded();
    GRacerInfo* GetWinningPlayerInfo();
    PlayMode GetPlayMode() const;
    GRace::Context GetRaceContext() const;
    void SetRaceContext(GRace::Context context);
    void SetIsLoading(bool loading);
    bool GetIsLoading() const;
    GRace::Type GetRaceType() const;
    GRaceParameters* GetRaceParameters() const;
    GRaceBin* GetCurrentBin() const;
    static bool IsChallengeRace();
    static bool IsKnockoutRace();
    static bool IsSpeedTrapRace();
    static bool IsDragRace();
    static bool IsTollboothRace();
    bool GetActivelyRacing() const;
    void SetActivelyRacing(bool racing);
    void SetTaskTime(float seconds);
    bool GetIsSuddenDeath() const;
    void EnterSuddenDeath();
    void ClearTrafficPattern();
    void SetTrafficPattern(unsigned int pattern);
    unsigned int GetTrafficPattern() const;
    void SetTrafficDensity(int density);
    int GetTrafficDensity() const;
    void LockVehicleCache(bool lock);
    float GetBinHeatScale() const;
    float GetBinMaxHeat() const;
    float GetBinBaseHeat() const;
    bool GetIsScriptWaitingForLoading() const;
    float GetRaceLength();
    void DetermineRaceLength();
    bool GetRaceRouteError();
    bool GetIsTimeLimited() const;
    int GetNumRaceSpeedTraps();
    int GetNumRaceTollbooths();
    GTrigger* GetRaceSpeedTrap(int index);
    void CalculateRankings();
    void SortCheckPointRankings();
    GRacerInfo& GetRacerInfo(int index);
    GRacerInfo* GetRacerInfo(ISimable* simable);
    int GetRacerCount() const;
    void SetRaceActivity(GActivity* activity);
    void StartMasterTimer();
    void StopMasterTimer();
    float GetRaceTimeElapsed() const;
    float GetRaceTimeRemaining() const;
    void SetLapTime(int lap, int racer, float time);

    float GetLapTime(int lap, int racer, bool cumulative);
    int GetLapPosition(int lap, int racer, bool overall);
    void SetCheckpointTime(int lap, int checkpoint, int racer, float time);
    float GetCheckpointTime(int lap, int checkpoint, int racer, bool cumulative);
    int GetCheckpointPosition(int lap, int checkpoint, int racer);
    float GetFinishTimeBehind(int racerIndex);
    float GetBestLapTime(int racerIndex);
    float GetWorstLapTime(int racerIndex);
    int GetLapsLed(int racerIndex);
    void EnableBinBarriers();
    void EnableBarriers();
    void Update(float dT);
    void DisableBinBarriers();
    void DisableBarriers();
    void ClearRacers();
    void AddRacer(GRuntimeInstance* instance);
    GRacerInfo& AddSimablePlayer(ISimable* isim);
    bool IsLoading();
    bool IsAudioLoading();
    bool IsModelsLoading();
    void AddAvailableEventToMap(GRuntimeInstance* trigger, GRuntimeInstance* activity);
    void AddSpeedTrapToMap(GRuntimeInstance* trigger);
    void AddCheckpoint(GRuntimeInstance* trigger);
    void ClearCheckpoints();
    void SetNextCheckpointPos(GRuntimeInstance* trigger);
    int GetCheckpointCount();
    GTrigger* GetCheckpoint(int index);
    GTrigger* GetNextCheckpoint();
    float GetAdaptiveDifficutly() const;
    float GetFirstLapLength();
    float GetSubsequentLapLength();
    float GetLapLength(int lap);
    float GetSegmentLength(int segment, int lap);
    float GetBestSpeedTrapSpeed(int racerIndex);
    float GetWorstSpeedTrapSpeed(int racerIndex);
    float GetRaceSpeedTrapSpeed(int trapIndex, int racerIndex);
    int GetRaceSpeedTrapPosition(int trapIndex, int racerIndex);
    float GetRaceTollboothTime(int boothIndex, int racerIndex);
    void ClearTimes();
    void AwardBonusTime(float seconds);
    void MakeCatchUpData();

    bool ComputeCatchUpSkill(GRacerInfo* racer_info, PidError* pid, float* output, float* skill, bool nativeForceCatchUp);
    void MakeDefaultCatchUpData();
    void ParseCatchUpData(const char* skill, const char* spread);
    static void NotifyEmitterGroupDelete(void* object, EmitterGroup* emitter);
private:

    friend class AIPerpVehicle;
    friend class AIActionRace;
    friend void Game_WarpToMarkerWhenRoaming(GRuntimeInstance* marker);
    friend struct RaceDrivingBindings;
    friend struct VehicleFamilyBindings;
    friend struct CopManagerBindings;
    friend struct TrafficManagerBindings;
    bool PcCanReleaseCachedVehicle(const IVehicle* vehicle) const;
    float DetermineRaceSegmentLength(const UMath::Vector4* positions,
                                    const UMath::Vector4* directions, int start, int end);
    void EnterBin(unsigned int binNumber);
    GRaceStatus();
    ~GRaceStatus() ;
    static GRaceStatus* fObj;
    GRacerInfo mRacerInfo[16];
    int mRacerCount;
    bool mIsLoading;
    PlayMode mPlayMode;
    GRace::Context mRaceContext;
    GRaceParameters* mRaceParms;
    GRaceBin* mRaceBin;
    GTimer mRaceMasterTimer;
    bool mPauseRaceMasterTimer;
    float mBonusTime, mTaskTime;
    bool mSuddenDeathMode, mTimeExpiredMsgSent, mActivelyRacing;
    int mLastSecondTickSent;
    WorldModel* mCheckpointModel;
    EmitterGroup* mCheckpointEmitter;
    bool mQueueBinChange;
    unsigned int mPendingRoamingWarpMarkerKey;
    int mNumTollbooths;
    bool mScriptWaitingForLoad;
    bool mQueueBinChangeAfterRaceMode;
    TriggerList mCheckpoints;
    GTrigger* mNextCheckpoint;
    float mLapTimes[10][16];
    float mCheckTimes[10][16][16];
    float mSegmentLengths[18];
    float fRaceLength, fFirstLapLength, fSubsequentLapLength;
    bool mAdaptiveOutcomeProcessed;
    float fCatchUpIntegral, fCatchUpDerivative, fCatchUpAdaptiveBonus;
    float fAveragePercentComplete;
    int nCatchUpSkillEntries;
    float aCatchUpSkillData[11];
    int nCatchUpSpreadEntries;
    float aCatchUpSpreadData[11];
    int nSpeedTraps;
    GTrigger* aSpeedTraps[16];
    bool mVehicleCacheLocked, bRaceRouteError;
    int mTrafficDensity;
    unsigned int mTrafficPattern;
    bool mHasBeenWon;
};

inline GRaceStatus& GRaceStatus::Get()
{
    return *fObj;
}

inline bool GRaceStatus::Exists()
{
    return fObj != 0;
}

inline GRace::Type GRaceStatus::GetRaceType() const
{
    return mRaceParms ? mRaceParms->GetRaceType() : static_cast<GRace::Type>(-1);
}

inline bool GRaceStatus::IsChallengeRace()
{
    return Exists() && static_cast<int>(Get().GetRaceType()) == 8;
}

inline bool GRaceStatus::IsKnockoutRace()
{
    return Exists() && static_cast<int>(Get().GetRaceType()) == 3;
}

inline bool GRaceStatus::IsSpeedTrapRace()
{
    return Exists() && static_cast<int>(Get().GetRaceType()) == 5;
}

inline bool GRaceStatus::IsDragRace()
{
    return Exists() && static_cast<int>(Get().GetRaceType()) == 2;
}

inline bool GRaceStatus::IsTollboothRace()
{
    return Exists() && static_cast<int>(Get().GetRaceType()) == 4;
}

inline void GRaceStatus::SetIsLoading(bool loading)
{
    mIsLoading = loading;
}

inline GRaceBin* GRaceStatus::GetCurrentBin() const
{
    return mRaceBin;
}

inline float GRaceStatus::GetFirstLapLength()
{
    return fFirstLapLength;
}

inline float GRaceStatus::GetSubsequentLapLength()
{
    return fSubsequentLapLength;
}

inline float GRaceStatus::GetLapLength(int lap)
{
    return lap == 0 ? fFirstLapLength : fSubsequentLapLength;
}

inline bool GRacerInfo::IsFinishedRacing() const
{
    return mFinishedRacing;
}

inline bool GRacerInfo::GetIsKnockedOut() const
{
    return mKnockedOut;
}

inline bool GRacerInfo::GetIsTotalled() const
{
    return mTotalled;
}

inline bool GRacerInfo::GetIsEngineBlown() const
{
    return mEngineBlown;
}

inline bool GRacerInfo::GetIsBusted() const
{
    return mBusted;
}

inline ISimable* GRacerInfo::GetSimable() const
{
    return UTL::Collections::Instanceable<HSIMABLE__*, ISimable, 160>::FindInstance(mhSimable);
}

inline void GRacerInfo::DetachCamera()
{
    mCameraDetached = true;
}

inline float GRacerInfo::GetCheckTime() const
{
    return mCheckTimer.GetTime();
}

inline GRaceStatus::PlayMode GRaceStatus::GetPlayMode() const
{
    return mPlayMode;
}

inline GRace::Context GRaceStatus::GetRaceContext() const
{
    return mRaceContext;
}

inline GRaceParameters* GRaceStatus::GetRaceParameters() const
{
    return mRaceParms;
}

inline bool GRaceStatus::GetRaceRouteError()
{
    return bRaceRouteError;
}

inline float GRaceStatus::GetRaceLength()
{
    return fRaceLength;
}

inline float GRaceStatus::GetBinBaseHeat() const
{
    return mRaceBin ? mRaceBin->GetBaseOpenWorldHeat() : 0.0f;
}

inline float GRaceStatus::GetBinMaxHeat() const
{
    return mRaceBin ? mRaceBin->GetMaxOpenWorldHeat() : 10.0f;
}

inline float GRaceStatus::GetBinHeatScale() const
{
    return mRaceBin ? mRaceBin->GetScaleOpenWorldHeat() : 1.0f;
}

inline int GRaceStatus::GetTrafficDensity() const
{
    return mTrafficDensity;
}

inline unsigned int GRaceStatus::GetTrafficPattern() const
{
    return mTrafficPattern;
}

inline bool GRaceStatus::GetActivelyRacing() const
{
    return mActivelyRacing;
}

inline int GRaceStatus::GetNumRaceSpeedTraps()
{
    return nSpeedTraps;
}

inline GTrigger* GRaceStatus::GetRaceSpeedTrap(int n)
{
    return aSpeedTraps[n];
}

inline bool GRaceStatus::GetIsTimeLimited() const
{
    return mRaceParms && mRaceParms->GetTimeLimit() > 0.0f;
}

inline bool GRaceStatus::GetIsScriptWaitingForLoading() const
{
    return mScriptWaitingForLoad;
}

inline void GRaceStatus::LockVehicleCache(bool lock)
{
    mVehicleCacheLocked = lock;
}

inline void GRaceStatus::SetTrafficDensity(int density)
{
    mTrafficDensity = density;
}

inline void GRaceStatus::SetTrafficPattern(unsigned int key)
{
    mTrafficPattern = key;
}

inline void GRaceStatus::ClearTrafficPattern()
{
    mTrafficPattern = 0;
}

inline void GRaceStatus::EnterSuddenDeath()
{
    mSuddenDeathMode = true;
}

inline void GRaceStatus::SetTaskTime(float seconds)
{
    mTaskTime = seconds;
}

inline void GRaceStatus::SetActivelyRacing(bool racing)
{
    mActivelyRacing = racing;
}

inline bool GRaceStatus::GetIsSuddenDeath() const
{
    return mSuddenDeathMode;
}

inline GCharacter* GRacerInfo::GetGameCharacter() const
{
    return mGameCharacter;
}

inline bool GRacerInfo::GetIsHuman() const
{
    return mGameCharacter == 0;
}

inline const char* GRacerInfo::GetName() const
{
    return mName;
}

inline int GRacerInfo::GetIndex() const
{
    return mIndex;
}

inline int GRacerInfo::GetRanking() const
{
    return mRanking;
}

inline float GRacerInfo::GetPctRaceComplete() const
{
    return mPctRaceComplete;
}

inline bool GRacerInfo::GetChallengeComplete() const
{
    return mChallengeComplete;
}

inline bool GRacerInfo::GetCameraDetached() const
{
    return mCameraDetached;
}

inline int GRacerInfo::GetLapsCompleted() const
{
    return mLapsCompleted;
}

inline int GRacerInfo::GetChecksHitThisLap() const
{
    return mCheckpointsHitThisLap;
}

inline float GRacerInfo::GetDistDriven() const
{
    return mDistanceDriven;
}

inline float GRacerInfo::GetTopSpeed() const
{
    return mTopSpeed;
}

inline float GRacerInfo::GetPoundsNOSUsed() const
{
    return mPoundsNOSUsed;
}

inline float GRacerInfo::GetRaceTime() const
{
    return mRaceTimer.GetTime();
}

inline float GRacerInfo::GetLapTime() const
{
    return mLapTimer.GetTime();
}

inline float GRacerInfo::GetPointTotal() const
{
    return mPointTotal;
}

inline float GRacerInfo::GetZeroToSixtyTime() const
{
    return mZeroToSixtyTime;
}

inline float GRacerInfo::GetQuarterMileTime() const
{
    return mQuarterMileTime;
}

inline void GRacerInfo::IncPerfectShifts()
{
    ++mNumPerfectShifts;
}

inline void GRacerInfo::NotifyTrafficCollision()
{
    ++mNumTrafficCarsHit;
}

inline void GRacerInfo::NotifyTollboothCrossed(float time)
{
    mTimeRemainingToBooth[mTollboothsCrossed] = time;
    ++mTollboothsCrossed;
}

inline void GRacerInfo::ClearRaceStats()
{
    mRanking = 0;
    mAiRanking = 0;
    mPctRaceComplete = 0.0f;
    mKnockedOut = false;
    mTotalled = false;
    mEngineBlown = false;
    mBusted = false;
    mChallengeComplete = false;
    mFinishedRacing = false;
    mCameraDetached = false;
    mPctLapComplete = 0.0f;
    mLapsCompleted = 0;
    mCheckpointsHitThisLap = 0;
    mTollboothsCrossed = 0;
    mSpeedTrapsCrossed = 0;
    mDistToNextCheckpoint = 0.0f;
    mDistanceDriven = 0.0f;
    mTopSpeed = 0.0f;
    mFinishingSpeed = 0.0f;
    mPoundsNOSUsed = 0.0f;
    mTimeCrossedLastCheck = 0.0f;
    mTotalUpdateTime = 0.0f;
    mPointTotal = 0.0f;
    mZeroToSixtyTime = 0.0f;
    mQuarterMileTime = 0.0f;
    mNumPerfectShifts = 0;
    mNumTrafficCarsHit = 0;
    mSpeedBreakerTime = 0.0f;
    mNativeIncompleteRace = false;
    mRaceTimer.Stop();
    mRaceTimer.Reset(0.0f);
    mLapTimer.Stop();
    mLapTimer.Reset(0.0f);
    mCheckTimer.Stop();
    mCheckTimer.Reset(0.0f);
    for (int i = 0; i < 16; ++i) mTimeRemainingToBooth[i] = 0.0f;
    for (int i = 0; i < 16; ++i) {
        mSpeedTrapSpeed[i] = 0.0f;
        mSpeedTrapPosition[i] = -1;
    }
    for (int nativeProgressIndex = 0; nativeProgressIndex < 4; ++nativeProgressIndex) {
        mNativeProgressTimes[nativeProgressIndex] = 0.0f;
        mNativeProgressPositions[nativeProgressIndex] = 0;
    }
}

inline void GRacerInfo::ClearAll()
{
    mhSimable = 0;
    mGameCharacter = 0;
    mName = 0;
    mSavedHeatLevel = 0.0f;
    mSavedSpeed = 0.0f;
    mIndex = -1;
    mSavedPosition = UMath::Vector3::kZero;
    mSavedDirection = UMath::Vector3::kZero;
    ClearRaceStats();
}

inline GRacerInfo::GRacerInfo()
{
    ClearAll();
}

__declspec(noinline) inline bool GRacerInfo::HasPostRaceStatsPC() const
{
    return GRaceStatus::Get().GetRaceContext() != GRace::kRaceContext_Online
        || mFinishedRacing || mEngineBlown || mTotalled;
}

inline int GRaceStatus::GetNumRaceTollbooths()
{
    return mNumTollbooths;
}

inline int GRacerInfo::GetPerfectShifts() const
{
    return mNumPerfectShifts;
}

inline int GRacerInfo::GetTrafficCarsHit() const
{
    return mNumTrafficCarsHit;
}

inline GRacerInfo::~GRacerInfo()
{
}

inline int GRacerInfo::GetTollboothsCrossed() const
{
    return mTollboothsCrossed;
}

inline void GRaceStatus::QueueBinChangeAfterRaceMode()
{
    mQueueBinChangeAfterRaceMode = true;
}

inline bool GRaceStatus::GetHasBeenWon() const
{
    return mHasBeenWon;
}

inline void GRaceStatus::SetHasBeenWon(bool won)
{
    mHasBeenWon = won;
}

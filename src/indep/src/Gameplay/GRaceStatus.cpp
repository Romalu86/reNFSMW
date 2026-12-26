#include "../Identifiers/GameplayFlags.hpp"
#include "../Identifiers/WorldFlags.hpp"
#include "../Identifiers/Attributes.hpp"
#include "../Identifiers/Events.hpp"
#include "../Identifiers/Gameplay.hpp"
#include "../Identifiers/MenuText.hpp"
#include "../interfaces/simables/IAI.h"
#include "../world/WCollisionAssets.h"
#include "../world/WRoadNetwork.h"
#include "../misc/GameFlow.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../interfaces/simentities/IPlayer.h"
#include "GRaceStatus.h"
#include "../Sim/Simulation.h"
#include "GActivity.h"
#include "GCharacter.h"
#include "GManager.h"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simables/IVehicle.h"
#include "../interfaces/simables/IRigidBody.h"
#include "../Generated/Messages/MNotifyRaceTime.h"
#include "../Generated/Messages/MNotifyRaceTimeSecTick.h"
#include "../Generated/Messages/MNotifyRaceTimeExpired.h"
#include "../Generated/Messages/MLoadingComplete.h"
#include "GTrigger.h"
#include "../world/OnlineManager.hpp"
#include "../Misc/Table.hpp"
#include "../../bware/inc/bware.hpp"
#include "../eaxsound/EAXSound.hpp"
#include "../interfaces/simactivities/ICopMgr.h"
#include "../world/TrackStreamer.hpp"
#include "../world/Rain.hpp"
#include "../Main/Event.h"
#include "../Physics/PVehicle.h"
#include "../physics/PhysicsInfo.hpp"
#include "../generated/attribsys/classes/pvehicle.h"
#include "../frontend/database/VehicleDB.hpp"
#include "../../tools/attribsys/runtime/attribhash.h"
#include <cstring>
#include <algorithm>
#include <iterator>

inline float GTimer::ReadElapsedTime() const
{
    return mRunning ? Sim::GetTime() - mStartTime + mTotalTime : mTotalTime;
}

inline void GTimer::ResetElapsedTime(float time)
{
    mTotalTime = time;
    mStartTime = Sim::GetTime();
}

inline void GTimer::ResumeElapsedTime()
{
    mTotalTime = ReadElapsedTime();
    mStartTime = Sim::GetTime();
    mRunning = true;
}

inline void GTimer::FreezeElapsedTime()
{
    mTotalTime = ReadElapsedTime();
    mRunning = false;
}

namespace Attrib { class Vault; }
class LoggingAttribAllocator;
struct GObjectBlock;
struct AttribVaultPackEntry;
struct AttribVaultPackImage;
class GVault
{
    friend class GRaceParameters;
    friend class GManager;
    friend class GRaceDatabase;
    friend class GRaceCustom;
    friend class GRaceBin;
    friend class GRaceStatus;
public:
    GVault(AttribVaultPackEntry* packEntry, const char* vaultName);
    ~GVault();
    void LoadResident(AttribVaultPackImage* packImage);
    void PreloadTransient(AttribVaultPackImage* packImage, int pool_num);
    void LoadSyncTransient();
    void LoadAsyncTransient();
    void Unload();
    void CreateGameplayObjects();
    void DestroyGameplayObjects();
    unsigned int InitTransient(unsigned char* binData, unsigned char* vaultData);
    const char* GetName() const;
    Attrib::Vault* GetAttribVault() const { return mVault; }
    GObjectBlock* GetObjectBlock() const;
    unsigned int GetObjectCount() const;
    unsigned int GetFootprint() const { return mGameObjSize + mAttribObjSize + mBinSize; }
    unsigned int GetDataOffset() const;
    unsigned int GetDataSize() const;
    unsigned int GetLoadDataOffset() const;
    unsigned int GetLoadDataSize() const;
    bool IsLoaded() const;
    bool IsResident() const;
    bool IsTransient() const;
    bool IsRaceBin() const;
    void SetRaceBin();
private:
    Attrib::Vault* mVault;
    const char* mVaultName;
    unsigned int mFlags;
    unsigned char* mBinResidentData;
    unsigned int mBinOffset, mBinSize, mVltOffset, mVltSize;
    LoggingAttribAllocator* mAttribAllocator;
    unsigned int mAttribObjSize, mAttribAllocChecksum;
    unsigned char* mAttribTransientData;
    unsigned int mGameObjSize, mGameObjCount;
    GObjectBlock* mGameObjBlock;
    unsigned char* mGameObjData;
};

inline int GRaceParameters::ReadLapCount() const
{
    if (mIndex)
        return mIndex->mNumLaps;
    if (mParentVault && !mParentVault->mVault)
        GManager::Get().LoadVaultSync(mParentVault);
    if (mChildVault && !mChildVault->mVault)
        GManager::Get().LoadVaultSync(mChildVault);
    return mRaceRecord->NumLaps();
}

struct _type_ID_ROAD_SET;
struct _type_ID_PATH_SET;
typedef UTL::Std::set<short, _type_ID_ROAD_SET> ROAD_SET;
struct PathSegment
{
    float Length;
    ROAD_SET Roads;

    bool operator<(const PathSegment& rhs) const { return Length < rhs.Length; }
};
typedef UTL::Std::set<PathSegment, _type_ID_PATH_SET> PATH_SET;

#pragma bss_seg(".bss$271")
GRaceStatus* GRaceStatus::fObj;
#pragma bss_seg()

GRaceStatus::GRaceStatus()
    : UTL::COM::Object(1), IVehicleCache(this)
{
    const unsigned int currentBin = FEDatabase->GetCareerSettings()->CurrentBin;
    mNextCheckpoint = 0;
    mCheckpointModel = 0;
    mCheckpointEmitter = 0;
    mIsLoading = false;
    mActivelyRacing = false;
    mRaceParms = 0;
    mRacerCount = 0;
    nSpeedTraps = 0;
    mRaceContext = static_cast<GRace::Context>(2);
    mRaceBin = GRaceDatabase::Get().GetBinNumber(currentBin);
    mQueueBinChange = false;
    mNumTollbooths = 0;
    fRaceLength = 0.0f;
    fFirstLapLength = 0.0f;
    fSubsequentLapLength = 0.0f;
    mVehicleCacheLocked = false;
    bRaceRouteError = false;
    mTrafficDensity = 0;
    mTrafficPattern = 0;
    mScriptWaitingForLoad = false;
    mHasBeenWon = false;
    mPlayMode = kPlayMode_Racing;
    mQueueBinChangeAfterRaceMode = false;
    mPendingRoamingWarpMarkerKey = 0;
    mAdaptiveOutcomeProcessed = false;
    ClearTimes();
    SyncronizeAdaptiveBonus();
    MakeDefaultCatchUpData();
    if (!GRaceDatabase::Get().GetStartupRace())
    {
        EnterBin(currentBin);
        SetRoaming();
    }
}

void GRaceStatus::Init()
{
    fObj = new ("GRaceStatus", 0) GRaceStatus;
}

void GRaceStatus::StartMasterTimer()
{
    float startTime = mRaceParms ? mRaceParms->GetStartTime() : 0.0f;
    if (TheOnlineManager.IsOnlineRace())
        startTime = Sim::GetTime() - TheOnlineManager.mSimulationRaceStartTime - 3.0f;
    mRaceMasterTimer.ResetElapsedTime(startTime);
    mRaceMasterTimer.ResumeElapsedTime();
}

void GRaceStatus::Update(float elapsed)
{
    if (mPlayMode == kPlayMode_Racing && mQueueBinChangeAfterRaceMode)
    {
        mQueueBinChange = true;
        mQueueBinChangeAfterRaceMode = false;
    }
    if (mPlayMode == kPlayMode_Roaming && mQueueBinChange)
    {
        EnterBin(FEDatabase->GetCareerSettings()->CurrentBin);
        mQueueBinChange = false;
    }
    if (mPlayMode == kPlayMode_Roaming && mPendingRoamingWarpMarkerKey)
    {
        if (GManager::Get().WarpToMarker(mPendingRoamingWarpMarkerKey, false))
            mPendingRoamingWarpMarkerKey = 0;
    }
    if (mPlayMode == kPlayMode_Racing && mRacerCount > 0)
    {
        const int racerCount = mRacerCount;
        int computerRacers = 0;
        for (int index = 0; index < racerCount; ++index)
            if (mRacerInfo[index].mGameCharacter)
                ++computerRacers;
        float totalWeight = 0.0f;
        float weightedProgress = 0.0f;
        for (int index = 0; index < racerCount; ++index)
        {
            GRacerInfo& racer = mRacerInfo[index];
            racer.Update(elapsed);
            if (racer.mhSimable)
            {
                const float weight = !racer.mGameCharacter && computerRacers >= 1 ?
                    static_cast<float>(computerRacers) : 1.0f;
                weightedProgress = static_cast<float>(
                    static_cast<long double>(weight) * racer.mPctRaceComplete + weightedProgress);
                totalWeight += weight;
            }
        }
        fAveragePercentComplete = weightedProgress / (totalWeight < 1.0f ? 1.0f : totalWeight);
        CalculateRankings();
        for (int index = 0; index < racerCount; ++index)
            mRacerInfo[index].PcRecordProgressSplit();

        const bool timeLimited = GetIsTimeLimited();
        const float timeElapsed = GetRaceTimeElapsed();
        const float timeRemaining = GetRaceTimeRemaining();
        MNotifyRaceTime(timeElapsed, timeLimited, timeRemaining).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
        const float tickTime = GetRaceTimeElapsed();
        const int second = static_cast<int>(static_cast<long long>(tickTime));
        if (second > mLastSecondTickSent)
        {
            mLastSecondTickSent = second;
            MNotifyRaceTimeSecTick(tickTime).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
        }
        if (GetIsTimeLimited())
        {
            if (IsChallengeRace())
            {
                if (mPauseRaceMasterTimer == true)
                {
                    if (mRaceMasterTimer.mRunning) mRaceMasterTimer.Stop();
                }
                else if (!mRaceMasterTimer.mRunning)
                    mRaceMasterTimer.Start();
            }
            if (!mTimeExpiredMsgSent && GetRaceTimeRemaining() <= 0.0f)
            {
                MNotifyRaceTimeExpired().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
                mTimeExpiredMsgSent = true;
                for (int index = 0; index < mRacerCount; ++index)
                {
                    GRacerInfo& racer = mRacerInfo[index];
                    if (!racer.mGameCharacter && !racer.mFinishedRacing)
                    {
                        ISimable* simable = racer.GetSimable();
                        if (simable)
                            if (IVehicle* vehicle = simable->PcQueryInterface<IVehicle>())
                                vehicle->ForceStopOn(1);
                    }
                }
            }
        }
    }
    if (mScriptWaitingForLoad)
    {
        const bool resourcesLoading = IsAudioLoading() || IsModelsLoading() ||
            !GManager::Get().StockCarsLoaded();
        const bool trackLoading = TheTrackStreamer.IsLoadingInProgress();
        ICopMgr* copManager = ICopMgr::Get();
        const bool copLoading = copManager && copManager->IsCopSpawnPending();
        if (trackLoading)
        {
            if (resourcesLoading || copLoading) return;
            if (TheTrackStreamer.CurrentZoneFarLoad && TheTrackStreamer.IsLoadingInProgress()) return;
        }
        else if (resourcesLoading || copLoading)
            return;
        MLoadingComplete().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
        mScriptWaitingForLoad = false;
    }
}

void GRaceStatus::RaceAbandoned()
{
    if (static_cast<int>(mRaceContext) != 2 || !mRaceBin || !mRaceParms ||
        !mRaceParms->GetIsBossRace() || mRaceParms->PcUsesArrestSpeechCellCallRule())
        return;
    const unsigned int count = mRaceBin->GetBossRaceCount();
    for (unsigned int index = 0; index < count; ++index)
        GRaceDatabase::Get().ResetCareerCompleteFlag(mRaceBin->GetBossRaceHash(index));
    GManager::Get().RefreshEngageTriggerIcons();
}

void GRacerInfo::SaveStartPosition()
{
    mSavedHeatLevel = 0.0f;
    mSavedSpeed = 0.0f;
    mSavedPosition = UMath::Vector3::kZero;
    mSavedDirection = UMath::Vector3::kZero;
    ISimable* simable = GetSimable();
    if (!simable) return;
    IRigidBody* body = simable->GetRigidBody();
    if (body)
    {
        mSavedPosition = body->GetPosition();
        mSavedSpeed = body->GetSpeed();
        body->GetForwardVector(mSavedDirection);
        if (mSavedSpeed == 0.0f)
            mSavedSpeed = GRaceStatus::Get().GetRaceParameters()->GetInitialPlayerSpeed();
    }
    if (IPerpetrator* perpetrator = simable->PcQueryInterface<IPerpetrator>())
        mSavedHeatLevel = perpetrator->GetHeat();
}

void GRaceStatus::SetRaceContext(GRace::Context context)
{
    mRaceContext = context;
}

GRacerInfo& GRaceStatus::GetRacerInfo(int index)
{
    return mRacerInfo[index];
}

int GRaceStatus::GetRacerCount() const
{
    return mRacerCount;
}

void GRaceStatus::EnableBinBarriers()
{
    if (mRaceBin) mRaceBin->EnableBarriers();
}

void GRaceStatus::AddAvailableEventToMap(GRuntimeInstance* trigger, GRuntimeInstance* activity)
{

}

void GRaceStatus::AddSpeedTrapToMap(GRuntimeInstance* trigger)
{

}

#pragma inline_depth(0)
void GRaceStatus::AddCheckpoint(GRuntimeInstance* trigger)
{
    mCheckpoints.push_back(static_cast<GTrigger*>(trigger));
}
#pragma inline_depth()

int GRaceStatus::GetCheckpointCount()
{
    if (!mCheckpoints.data()) return 0;
    return static_cast<int>(mCheckpoints.end() - mCheckpoints.begin());
}

GTrigger* GRaceStatus::GetNextCheckpoint()
{
    return mNextCheckpoint;
}

void GRaceStatus::StopMasterTimer()
{
    mRaceMasterTimer.mTotalTime = (mRaceMasterTimer.mRunning ? Sim::GetTime() - mRaceMasterTimer.mStartTime + mRaceMasterTimer.mTotalTime : mRaceMasterTimer.mTotalTime);
    mRaceMasterTimer.mRunning = false;
}

float GRaceStatus::GetRaceTimeElapsed() const
{
    if (!mRaceParms) return 0.0f;
    return mRaceMasterTimer.ReadElapsedTime();
}

float GRaceStatus::GetRaceTimeRemaining() const
{
    if (mRaceParms)
    {
        const float limit = mRaceParms->GetTimeLimit() + mBonusTime;
        if (limit > 0.0f)
        {
            const float remaining=limit-mRaceMasterTimer.ReadElapsedTime();
            return remaining<0.0f ? 0.0f : remaining;
        }
    }
    return 0.0f;
}

float GRaceStatus::GetAdaptiveDifficutly() const
{
    return static_cast<int>(mRaceContext) == 2 ? fCatchUpAdaptiveBonus : 0.0f;
}

void GRaceStatus::SetLapTime(int lapIndex, int racerIndex, float time)
{
    mLapTimes[lapIndex][racerIndex] = time;
}

float GRaceStatus::GetLapTime(int lap, int racer, bool cumulative)
{
    if (cumulative)
    {
        float total = 0.0f;
        for (int index = 0; index <= lap; ++index)
        {
            float time = mLapTimes[index][racer];
            if (time > 0.0f) total += time;
            else { total = 0.0f; break; }
        }
        return total;
    }
    return mLapTimes[lap][racer];
}

int GRaceStatus::GetLapPosition(int lap, int racer, bool overall)
{
    float time = GetLapTime(lap, racer, overall);
    int position = 0;
    for (int index = 0; index < mRacerCount; ++index)
        if (index != racer)
        {
            float other = GetLapTime(lap, index, overall);
            if (other < time && other > 0.0f) ++position;
        }
    return ++position;
}

void GRaceStatus::SetCheckpointTime(int lapIndex, int checkIndex, int racerIndex, float time)
{
    mCheckTimes[lapIndex][checkIndex][racerIndex] = time;
}

float GRaceStatus::GetCheckpointTime(int lapIndex, int checkIndex, int racerIndex, bool bCumulative)
{
    if (!bCumulative) return mCheckTimes[lapIndex][checkIndex][racerIndex];
    unsigned int count = Get().GetRaceParameters()->GetNumCheckpoints();
    float total = 0.0f;
    for (unsigned int index = 1; index < count; ++index)
    {
        float time = mCheckTimes[lapIndex][index][racerIndex];
        if (!(time > 0.0f)) { total = 0.0f; break; }
        total += time;
        if (index == static_cast<unsigned int>(checkIndex)) break;
    }
    if (static_cast<unsigned int>(checkIndex) == count)
    {
        float time = mCheckTimes[lapIndex][0][racerIndex];
        if (time > 0.0f) total += time;
        else total = 0.0f;
    }
    return total;
}

int GRaceStatus::GetCheckpointPosition(int lapIndex, int checkIndex, int racerIndex)
{
    float time = GetCheckpointTime(lapIndex, checkIndex, racerIndex, true);
    int position = 0;
    for (int index = 0; index < mRacerCount; ++index)
        if (index != racerIndex)
        {
            float other = GetCheckpointTime(lapIndex, checkIndex, index, true);
            if (other < time && other > 0.0f) ++position;
        }
    return ++position;
}

float GRaceStatus::GetBestLapTime(int racerIndex)
{
    float result = mLapTimes[0][racerIndex];
    for (int lap = 1; lap < mRaceParms->ReadLapCount(); ++lap)
    {
        float time = mLapTimes[lap][racerIndex];
        if (time > 0.0f && time < result) result = time;
    }
    return result;
}

float GRaceStatus::GetWorstLapTime(int racerIndex)
{
    float result = mLapTimes[0][racerIndex];
    for (int lap = 1; lap < mRaceParms->ReadLapCount(); ++lap)
    {
        float time = mLapTimes[lap][racerIndex];
        if (time > 0.0f && time > result) result = time;
    }
    return result;
}

int GRaceStatus::GetLapsLed(int racerIndex)
{
    int result = 0;
    for (int lap = 0; lap < mRaceParms->ReadLapCount(); ++lap)
        if (GetLapPosition(lap, racerIndex, false) == 1) ++result;
    return result;
}

float GRaceStatus::GetRaceSpeedTrapSpeed(int trapIndex, int racerIndex)
{
    return mRacerInfo[racerIndex].mSpeedTrapSpeed[trapIndex];
}

int GRaceStatus::GetRaceSpeedTrapPosition(int trapIndex, int racerIndex)
{
    return mRacerInfo[racerIndex].mSpeedTrapPosition[trapIndex];
}

float GRaceStatus::GetRaceTollboothTime(int boothIndex, int racerIndex)
{
    return mRacerInfo[racerIndex].mTimeRemainingToBooth[boothIndex];
}

float GRaceStatus::GetBestSpeedTrapSpeed(int racerIndex)
{
    float result = mRacerInfo[racerIndex].mSpeedTrapSpeed[0];
    for (int index = 1; index < nSpeedTraps; ++index)
    {
        float speed = mRacerInfo[racerIndex].mSpeedTrapSpeed[index];
        if (speed > 0.0f && speed < result) result = speed;
    }
    return result;
}

float GRaceStatus::GetWorstSpeedTrapSpeed(int racerIndex)
{
    float result = mRacerInfo[racerIndex].mSpeedTrapSpeed[0];
    for (int index = 1; index < nSpeedTraps; ++index)
    {
        float speed = mRacerInfo[racerIndex].mSpeedTrapSpeed[index];
        if (speed > 0.0f && speed > result) result = speed;
    }
    return result;
}

void GRaceStatus::SortCheckPointRankings()
{
    for (int i = 0; i < 16; ++i)
    {
        GRacerInfo* sortedRacers[16];
        for (int idx = 0; idx < mRacerCount; ++idx) sortedRacers[idx] = &mRacerInfo[idx];
        for (int sort1 = mRacerCount - 1; sort1 > 0; --sort1)
            for (int sort2 = 0; sort2 < sort1; ++sort2)
            {
                const float spd1=sortedRacers[sort1]->mSpeedTrapSpeed[i];
                const float spd2=sortedRacers[sort2]->mSpeedTrapSpeed[i];
                if (spd2 < spd1)
                {
                    GRacerInfo* swap = sortedRacers[sort1];
                    sortedRacers[sort1] = sortedRacers[sort2];
                    sortedRacers[sort2] = swap;
                }
            }
        for (int rankIndex = 0; rankIndex < mRacerCount; ++rankIndex)
            sortedRacers[rankIndex]->mSpeedTrapPosition[i] = rankIndex + 1;
    }
}

float GRaceStatus::GetSegmentLength(int segment, int lap)
{
    float length = mSegmentLengths[segment];
    if (lap > 0 && segment == 0) length += fSubsequentLapLength - fFirstLapLength;
    return length;
}

void GRaceStatus::SetRaceActivity(GActivity* activity)
{
    mRaceParms = GRaceDatabase::Get().GetRaceFromKey(activity->GetCollection());
}

#pragma inline_depth(0)
#pragma inline_depth(1)
void GRaceStatus::AwardBonusTime(float seconds)
{
    for (int index = 0; index < mRacerCount; ++index)
        mRacerInfo[index].NotifyTollboothCrossed(Get().GetRaceTimeRemaining());
    mBonusTime += seconds;
}
#pragma inline_depth()
#pragma inline_depth()

void GRaceStatus::ClearTimes()
{
    memset(mLapTimes, 0, sizeof(mLapTimes));
    memset(mCheckTimes, 0, sizeof(mCheckTimes));
    float start = mRaceParms ? mRaceParms->GetStartTime() : 0.0f;
    mRaceMasterTimer.FreezeElapsedTime();
    mRaceMasterTimer.ResetElapsedTime(start);
    mBonusTime = 0.0f;
    mTaskTime = 0.0f;
    mTimeExpiredMsgSent = false;
    mSuddenDeathMode = false;
    mLastSecondTickSent = 0;
}

void GRaceStatus::NotifyEmitterGroupDelete(void* obj, EmitterGroup* group)
{
    GRaceStatus* raceStatus = static_cast<GRaceStatus*>(obj);
    if (group == raceStatus->mCheckpointEmitter) raceStatus->mCheckpointEmitter = 0;
}

void GRaceStatus::MakeDefaultCatchUpData()
{
    fCatchUpIntegral = 0.00005f;
    fCatchUpDerivative = 0.001f;
    nCatchUpSkillEntries = 2;
    aCatchUpSkillData[1] = 0.2f;
    aCatchUpSkillData[0] = 0.2f;
    nCatchUpSpreadEntries = 2;
    aCatchUpSpreadData[1] = 1000.0f;
    aCatchUpSpreadData[0] = 1000.0f;
}

void GRacerInfo::SetName(const char* name)
{
    mName = name;
}

void GRacerInfo::SetRanking(int ranking)
{
    mRanking = ranking;
}

void GRacerInfo::SetIndex(int index)
{
    mIndex = index;
}

void GRacerInfo::AddToPointTotal(float points)
{
    mPointTotal += points;
    mPointTotal = 0.0f > mPointTotal ? 0.0f : mPointTotal;
}

float GRacerInfo::CalcAverageSpeed() const
{
    float time = (mRaceTimer.mRunning ? Sim::GetTime() - mRaceTimer.mStartTime + mRaceTimer.mTotalTime : mRaceTimer.mTotalTime);
    return time > 0.0f ? mDistanceDriven / time : 0.0f;
}

void GRacerInfo::KnockOut()
{
    if (!mFinishedRacing)
    {
        mKnockedOut = true;
        mRaceTimer.FreezeElapsedTime();
        mLapTimer.FreezeElapsedTime();
        mCheckTimer.FreezeElapsedTime();
        GRaceStatus::Get().CalculateRankings();
    }
}

void GRacerInfo::TotalVehicle()
{
    if (!mFinishedRacing)
    {
        mTotalled = true;
        mRaceTimer.FreezeElapsedTime();
        mLapTimer.FreezeElapsedTime();
        mCheckTimer.FreezeElapsedTime();
        GRaceStatus::Get().CalculateRankings();
    }
}

void GRacerInfo::Busted()
{
    if (!mFinishedRacing)
    {
        mBusted = true;
        mRaceTimer.FreezeElapsedTime();
        mLapTimer.FreezeElapsedTime();
        mCheckTimer.FreezeElapsedTime();
        GRaceStatus::Get().CalculateRankings();
    }
}

void GRacerInfo::BlowEngine()
{
    if (!mFinishedRacing)
    {
        mEngineBlown = true;
        mRaceTimer.FreezeElapsedTime();
        mLapTimer.FreezeElapsedTime();
        mCheckTimer.FreezeElapsedTime();
        GRaceStatus::Get().CalculateRankings();
    }
}

void GRacerInfo::ChallengeComplete()
{
    mChallengeComplete = true;
}

void GRacerInfo::ForceStartPosition(const UMath::Vector3& position, const UMath::Vector3& direction)
{
    mSavedPosition = position;
    mSavedDirection = direction;
}

#pragma inline_depth(0)
float GRacerInfo::GetHudPctRaceComplete() const
{
    float start = GRaceStatus::Get().GetRaceParameters()->GetStartPercent();
    if (!(start > 0.0f)) start = 0.0f;
    else if (start > 1.0f) start = 1.0f;
    return start * 100.0f + (1.0f - start) * mPctRaceComplete;
}
#pragma inline_depth()

void GRacerInfo::StartCheckpoint(int checkIndex)
{
    if (checkIndex == mCheckpointsHitThisLap + 1) ++mCheckpointsHitThisLap;
    float time = 0.0f;
    if (TheOnlineManager.IsOnlineRace() && mLapsCompleted == 0 && checkIndex == 0)
        time = GRaceStatus::Get().GetRaceTimeRemaining();
    mCheckTimer.ResetElapsedTime(time);
    mCheckTimer.ResumeElapsedTime();
    mTimeCrossedLastCheck = mRaceTimer.ReadElapsedTime();
    mDistToNextCheckpoint = 0.0f;
}

void GRacerInfo::StartLap(int lapIndexOneBased)
{
    mLapsCompleted = lapIndexOneBased - 1;
    mCheckpointsHitThisLap = 0;
    float time = 0.0f;
    if (TheOnlineManager.IsOnlineRace() && mLapsCompleted == 0)
        time = GRaceStatus::Get().GetRaceTimeRemaining();
    mLapTimer.ResetElapsedTime(time);
    mLapTimer.ResumeElapsedTime();
    StartCheckpoint(0);
}

void GRacerInfo::StartRace()
{
    GRaceParameters* parameters = GRaceStatus::Get().GetRaceParameters();
    float time = parameters ? parameters->GetStartTime() : 0.0f;
    if (TheOnlineManager.IsOnlineRace()) time = GRaceStatus::Get().GetRaceTimeRemaining();
    mRaceTimer.ResetElapsedTime(time);
    mRaceTimer.ResumeElapsedTime();
    StartLap(1);
}

void GRacerInfo::NotifySpeedTrapTriggered(int index, float speed)
{
    if (mSpeedTrapSpeed[mSpeedTrapsCrossed] == 0.0f) ++mSpeedTrapsCrossed;
    mSpeedTrapSpeed[index] = speed;
    mSpeedTrapPosition[index] = mRanking;
}

int NotNumeric(char c)
{
    if(c=='-') return 0;
    if(c=='.') return 0;
    int value=c;
    int clamped=value<=static_cast<int>('0') ? static_cast<int>('0')
        : value>static_cast<int>('9') ? static_cast<int>('9') : value;
    return value!=clamped;
}

int SplitChars(char* text, char*** array, int (*isDelimiter)(char))
{
    while (*text && isDelimiter(*text)) ++text;
    int count = 0;
    char* scan = text;
    while (*scan)
    {
        if (!isDelimiter(*scan))
        {
            ++count;
            while (*scan && !isDelimiter(*scan)) ++scan;
        }
        else ++scan;
    }
    *array = new char*[count];
    for (int index = 0; index < count; ++index)
    {
        (*array)[index] = text;
        while (*text && !isDelimiter(*text)) ++text;
        char* end = text;
        while (*text && isDelimiter(*text)) ++text;
        *end = 0;
    }
    return count;
}

float ParseFloat(char* word)
{
    if (*word == '-') ++word;
    float result = 0.0f;
    float multiplier = 1.0f;
    bool fractional = false;
    while (*word)
    {
        char character = *word++;
        if (character == '.') fractional = true;
        else
        {
            if (fractional) multiplier *= 0.1f;
            else result *= 10.0f;
            int digit = character - '0';
            if (digit < 0) digit = 0;
            else if (digit > 9) digit = 9;
            result += digit * multiplier;
        }
    }
    return result;
}

int ParseArray(const char* text, float* output, int capacity)
{
    int size = bStrLen(text) + 1;
    char* buffer = new char[size];
    memcpy(buffer, text, size);
    char** parts;
    int count = SplitChars(buffer, &parts, NotNumeric);
    if (count > capacity)
    {
        float* values = new float[count];
        for (int index = 0; index < count; ++index) values[index] = ParseFloat(parts[index]);
        Table table(values, count, 0.0f, static_cast<float>(capacity - 1));
        for (int index = 0; index < capacity; ++index) output[index] = table.GetValue(static_cast<float>(index));
        delete[] values;
        count = capacity;
    }
    else
    {
        for (int index = 0; index < count; ++index) output[index] = ParseFloat(parts[index]);
        if (count == 1)
        {
            output[1] = output[0];
            count = 2;
        }
    }
    delete[] parts;
    delete[] buffer;
    return count;
}

void GRaceStatus::ParseCatchUpData(const char* skill, const char* spread)
{
    nCatchUpSkillEntries = ParseArray(skill, aCatchUpSkillData, 11);
    nCatchUpSpreadEntries = ParseArray(spread, aCatchUpSpreadData, 11);
}

void GRaceStatus::MakeCatchUpData()
{
    GRaceParameters* parameters=mRaceParms;
    if (parameters)
    {
        fCatchUpIntegral = parameters->GetCatchUpIntegral();
        fCatchUpDerivative = parameters->GetCatchUpDerivative();
        const char* spread = parameters->GetCatchUpSpread();
        const char* skill = parameters->GetCatchUpSkill();
        ParseCatchUpData(skill, spread);
    }
    else MakeDefaultCatchUpData();
}

char* GetLocalizedString(unsigned int key);
bool DoesStringExist(unsigned int key);
void RedoTopologyAndSceneryGroups();
float rsqrt(float value);

GRacerInfo* GRaceStatus::GetRacerInfo(ISimable* isim)
{
    for (int index = 0; index < mRacerCount; ++index)
    {
        GRacerInfo* racer = &mRacerInfo[index];
        if (racer->GetSimable() == isim) return racer;
    }
    return 0;
}

void GRacerInfo::SetSimable(ISimable* simable)
{
    mhSimable = simable ? simable->GetInstanceHandle() : 0;
}

GTrigger* GRaceStatus::GetCheckpoint(int index)
{
    GTrigger* volatile* checkpoint=&mCheckpoints[index];
    return *checkpoint;
}

bool GRaceStatus::IsLoading()
{
    return IsAudioLoading() || IsModelsLoading() || !GManager::Get().StockCarsLoaded();
}

void GRaceStatus::ClearRacers()
{
    for (IVehicle** it = IVehicle::GetList(VEHICLE_RACERS).begin();
         it != IVehicle::GetList(VEHICLE_RACERS).end(); ++it)
    {
        ISimable* simable = (*it)->GetSimable();
        if (simable && !simable->IsPlayer()) simable->Kill();
    }
    mRacerCount = 0;
}

void GRaceStatus::DisableBarriers()
{
    RedoTopologyAndSceneryGroups();
    WRoadNetwork::Get().ResetBarriers();
    WRoadNetwork::Get().ResetRaceSegments();
}

void GRaceStatus::DisableBinBarriers()
{
    if (mRaceBin)
    {
        RedoTopologyAndSceneryGroups();
        WRoadNetwork::Get().ResetBarriers();
        WRoadNetwork::Get().ResetRaceSegments();
    }
}

float GRaceStatus::GetFinishTimeBehind(int racerIndex)
{
    float time = mRacerInfo[racerIndex].GetRaceTime();
    float best = time;
    for (int index = 0; index < mRacerCount; ++index)
        if (index != racerIndex && mRacerInfo[index].GetRaceTime() < best)
            best = mRacerInfo[index].GetRaceTime();
    return time - best;
}

void GRacerInfo::FinishRace()
{
    mRaceTimer.FreezeElapsedTime();
    mFinishedRacing = true;
    ISimable* simable = GetSimable();
    if (simable)
    {
        UMath::Vector3 velocity;
        simable->GetLinearVelocity(velocity);
        float square = (velocity.x * velocity.x + velocity.z * velocity.z) + velocity.y * velocity.y;
        mFinishingSpeed = rsqrt(square);
    }
}

void GRacerInfo::ChooseRandomName()
{
    if (!DoesStringExist(bStringHash("RACERNAME_000")))
    {
        mName = "UNKNOWN";
        return;
    }
    for (;;)
    {
        char key[32];
        bSPrintf(key, "RACERNAME_%03d", bRandom(150));
        const char* name = GetLocalizedString(bStringHash(key));
        bool used = false;
        for (int index = 0; index < GRaceStatus::Get().GetRacerCount(); ++index)
        {
            const char* existing = GRaceStatus::Get().GetRacerInfo(index).GetName();
            if (existing && bStrCmp(name, existing) == 0) { used = true; break; }
        }
        if (!used) { mName = name; return; }
    }
}

bool GRacerInfo::ChooseBossName()
{
    if (GRaceStatus::Exists() && static_cast<int>(GRaceStatus::Get().GetRaceContext()) == 2)
    {
        GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
        if (race && race->GetIsBossRace())
        {
            char key[32];
            bSNPrintf(key, 32, "BLACKLIST_RIVAL_%02d_LEADERBOARD",
                      GRaceStatus::Get().GetCurrentBin()->GetBinNumber());
            mName = GetLocalizedString(bStringHash(key));
            return true;
        }
    }
    return false;
}

void GRaceStatus::AddRacer(GRuntimeInstance* instance)
{
    GRacerInfo& racer = mRacerInfo[mRacerCount++];
    racer.ClearAll();
    racer.mGameCharacter = static_cast<GCharacter*>(instance);
    racer.SetIndex(mRacerCount - 1);
    if (!racer.ChooseBossName() && !racer.ChooseRacerName()) racer.ChooseRandomName();
}

bool GRacerInfo::ChooseRacerName()
{
    if (GRaceStatus::Exists() && static_cast<int>(GRaceStatus::Get().GetRaceContext()) == 2)
    {
        unsigned int key = mGameCharacter->GetName();
        if (key) { mName = GetLocalizedString(key); return true; }
    }
    return false;
}

void GRaceStatus::CalculateRankings()
{
    GRacerInfo* ranked[16];
    for (int index = 0; index < mRacerCount; ++index) ranked[index] = &mRacerInfo[index];
    bool points = mRaceParms->GetRankPlayersByPoints();
    for (int last = mRacerCount - 1; last > 0; --last)
        for (int index = 0; index < last; ++index)
        {
            GRacerInfo* racerInfo = ranked[index];
            GRacerInfo* second = ranked[last];
            bool behind;
            if (points && racerInfo->GetPointTotal() + second->GetPointTotal() > 1.0f)
                behind = racerInfo->GetPointTotal() < second->GetPointTotal();
            else
                behind = racerInfo->IsBehind(*second);
            if (behind)
            {
                ranked[last] = racerInfo;
                ranked[index] = second;
            }
        }
    int humans = 0;
    for (int index = 0; index < mRacerCount; ++index)
    {
        ranked[index]->SetRanking(index + 1);
        if (ranked[index]->GetIsHuman())
        {
            ranked[index]->mAiRanking = 0;
            ++humans;
        }
        else ranked[index]->mAiRanking = index + 1 - humans;
    }
}

GRacerInfo* GRaceStatus::GetWinningPlayerInfo()
{
    IPlayer* player=IPlayer::First(PLAYER_ALL);
    while (player)
    {
        GRacerInfo* racerInfo=GetRacerInfo(player->GetSimable());
        if (racerInfo && racerInfo->IsFinishedRacing() && racerInfo->GetRanking()==1) return racerInfo;
        player=player->Next(PLAYER_ALL);
    }
    return 0;
}

void GRaceStatus::SyncronizeAdaptiveBonus()
{
    fCatchUpAdaptiveBonus=FEDatabase->GetUserProfile(0)->GetCareer()->GetAdaptiveDifficulty();
}

void GRaceStatus::RefreshBinWhileInGame() { mQueueBinChange=true; }

void GRaceStatus::PauseRaceMasterTimer(bool paused)
{
    mPauseRaceMasterTimer = paused;
}

void GRaceStatus::SetPendingRoamingWarpMarker(unsigned int markerKey)
{
    mPendingRoamingWarpMarkerKey = markerKey;
}

class EReloadHud : public Event
{
public:
    struct StaticData : public Event::StaticData {};
    EReloadHud();
    virtual ~EReloadHud();
    virtual const char* GetEventName() const;
};

void GRaceStatus::SetRoaming()
{
    bool suppressHudReload = false;
    if (mRaceParms && bStrCmp(mRaceParms->GetEventID(), "16.2.1") == 0)
        suppressHudReload = true;
    if (!mRaceParms || mRaceParms->mRaceRecord->PostRaceActivity().GetCollectionKey() == 0)
        g_pEAXSound->StartNewGamePlay();

    mPlayMode = kPlayMode_Roaming;
    mRaceContext = static_cast<GRace::Context>(2);
    mRaceParms = 0;
    mIsLoading = false;
    WRoadNetwork::Get().ResetShortcuts();
    for (IPlayer* player = IPlayer::First(PLAYER_ALL); player;
         player = player->Next(PLAYER_ALL))
    {
        if (player->InGameBreaker())
            player->ToggleGameBreaker();
        ISimable* simable = player->GetSimable();
        IVehicle* vehicle;
        if (simable && simable->PcQueryInterface(&vehicle))
        {
            vehicle->ForceStopOff(vehicle->GetForceStop());
            IVehicleAI* vehicleAI = vehicle->PcQueryInterface<IVehicleAI>();
            if (vehicleAI && !vehicleAI->GetPursuit())
                ICopMgr::Get()->LockoutCops(true);
        }
    }

    if (!suppressHudReload && !GManager::Get().HasPendingWorldReload())
        new EReloadHud;
    new EAutoSave;
    if (!mRaceParms || !mRaceParms->GetIsDDayRace())
        SetOverRideRainIntensity(0.0f);
    GManager::Get().SpawnAllLoadedSectionIcons();
    ICopMgr::mDisableCops = 0;
}

void GRaceStatus::SetRacing()
{
    mPlayMode = kPlayMode_Racing;
    ClearTimes();
    for (IPlayer* player = IPlayer::First(PLAYER_ALL); player;
         player = player->Next(PLAYER_ALL))
        if (player->InGameBreaker())
            player->ToggleGameBreaker();

    mNumTollbooths = 0;
    for (GObjectIterator<GTrigger> trigger(GAME_TRIGGER_TIME_BONUS_CHECKPOINT); trigger.IsValid(); trigger.Advance())
        if (trigger.GetInstance()->IsEnabled())
            ++mNumTollbooths;

    if ((mRaceParms && mRaceParms->GetIsDDayRace() &&
         bStrCmp(mRaceParms->GetEventID(), "16.1.0") != 0) ||
        FEDatabase->IsFinalEpicChase())
        new EAutoSave;
    new EReloadHud;
    mAdaptiveOutcomeProcessed = false;
}

void GRaceStatus::NotifyScriptWhenLoaded()
{
    const bool resourcesLoading = IsAudioLoading() || IsModelsLoading() ||
        !GManager::Get().StockCarsLoaded();
    const bool trackLoading = TheTrackStreamer.IsLoadingInProgress();
    ICopMgr* copManager = ICopMgr::Get();
    const bool copLoading = copManager && copManager->IsCopSpawnPending();
    bool fadeScreen;
    if (trackLoading)
    {
        if (resourcesLoading || copLoading)
            fadeScreen = true;
        else
            fadeScreen = TheTrackStreamer.CurrentZoneFarLoad &&
                TheTrackStreamer.IsLoadingInProgress();
    }
    else
        fadeScreen = resourcesLoading || copLoading;
    if (fadeScreen)
        new EFadeScreenOn(false);
    mScriptWaitingForLoad = true;
}

void GRaceStatus::EnableBarriers()
{
    if (!mRaceParms) return;
    for (unsigned int onBarrier=0; ; ++onBarrier)
    {
        const GRaceParameters* parameters=mRaceParms;
        if (parameters->mParentVault && !parameters->mParentVault->mVault)
            GManager::Get().LoadVaultSync(parameters->mParentVault);
        if (parameters->mChildVault && !parameters->mChildVault->mVault)
            GManager::Get().LoadVaultSync(parameters->mChildVault);
        if (onBarrier >= parameters->mRaceRecord->Num_Barriers()) break;
        const char* barrierName=mRaceParms->GetBarrierName(onBarrier);
        const bool flipped=mRaceParms->GetBarrierIsFlipped(onBarrier);
        EnableBarrierSceneryGroup(barrierName,flipped);
    }
    WCollisionAssets::Get().SetExclusionFlags();
    WRoadNetwork::Get().ResolveBarriers();
}

extern Table Tweak_GlueSpreadTable_Low;
extern Table Tweak_GlueSpreadTable_High;
extern Table Tweak_GlueStrengthTable_Low;
extern Table Tweak_GlueStrengthTable_High;

bool GRaceStatus::ComputeCatchUpSkill(GRacerInfo* racer_info, PidError* pid, float* output, float* skill, bool nativeForceCatchUp)
{
    bool use_race_override = false;
    bool nativeBossRace = false;
    float glue_level;
    if (nativeForceCatchUp) {
        glue_level = 1.0f;
    } else if (static_cast<int>(mRaceContext) == 2) {
        const float nativeAdaptiveLevel =
            (static_cast<float>(fCatchUpAdaptiveBonus) + 1.0f) * 0.5f;
        glue_level = static_cast<float>(nativeAdaptiveLevel);
        if (nativeAdaptiveLevel < 1.0f) {
            if (0.0f > glue_level) glue_level = 0.0f;
        } else glue_level = 1.0f;
        const float t = glue_level;
        GRaceParameters* parameters = mRaceParms;
        if (parameters) {
            if (parameters->GetCatchUpOverride()) use_race_override = true;
            if (mRaceParms->GetIsBossRace()) {
                nativeBossRace = true;
                glue_level = static_cast<float>((1.0f - t) * 0.5f + t);
            }
        }
    } else if (static_cast<int>(mRaceContext) == 0) {
        GRaceParameters* parameters = mRaceParms;
        if (!parameters) return false;
        if (!parameters->GetCatchUp()) return false;
        static const float nativeQuickRaceGlueLevels[3] = {0.0f, 0.5f, 1.0f};
        glue_level = nativeQuickRaceGlueLevels[static_cast<int>(mRaceParms->GetDifficulty())];
    } else return false;

    const float percent_complete = racer_info->GetPctRaceComplete();
    const float glue_integral = pid->GetErrorIntegral();
    const float glue_derivative = pid->GetErrorDerivative();
    float glue_spread, glue_skill;
    float nativeIntegralTerm, nativeDerivativeTerm;
    if (!use_race_override) {
        const float nativeHighSpread = Tweak_GlueSpreadTable_High.GetValue(percent_complete);
        const float nativeLowSpread = Tweak_GlueSpreadTable_Low.GetValue(percent_complete);
        glue_spread = static_cast<float>((nativeHighSpread - nativeLowSpread) * glue_level + nativeLowSpread);
        const float nativeHighSkill = Tweak_GlueStrengthTable_High.GetValue(percent_complete);
        const float nativeLowSkill = Tweak_GlueStrengthTable_Low.GetValue(percent_complete);
        glue_skill = static_cast<float>((nativeHighSkill - nativeLowSkill) * glue_level + nativeLowSkill);
        const float nativeZeroScaledLevel = (glue_level) * 0.0f;
        glue_level = static_cast<float>(nativeZeroScaledLevel);
        nativeIntegralTerm = (nativeZeroScaledLevel + 0.00005f) * glue_integral;
        nativeDerivativeTerm = ((glue_level) + 0.01f) * glue_derivative;
    } else {
        {
            Table table(aCatchUpSkillData, nCatchUpSkillEntries, 0.0f, 100.0f);
            glue_skill = table.GetValue(percent_complete);
        }
        {
            Table table(aCatchUpSpreadData, nCatchUpSpreadEntries, 0.0f, 100.0f);
            glue_spread = table.GetValue(percent_complete);
        }
        nativeIntegralTerm = (glue_integral) * fCatchUpIntegral;
        nativeDerivativeTerm = (glue_derivative) * fCatchUpDerivative;
    }
    const float nativeSpread = 100.0f > glue_spread ? 100.0f : glue_spread;
    volatile float glue_error = static_cast<float>((2.0f / nativeSpread) * pid->GetError() +
        nativeDerivativeTerm + nativeIntegralTerm);
    if (!(glue_error > -1.0f)) glue_error = -1.0f;
    else if (1.0f < glue_error) glue_error = 1.0f;
    *skill = static_cast<float>((glue_error) * glue_skill);
    *output = nativeBossRace ? 1.0f : glue_error;
    return true;
}

void GRacerInfo::FinalizeRaceStats()
{
    if (mFinishedRacing) return;
    const float currentTime = mRaceTimer.GetTime();
    const float nativePct = mPctRaceComplete;
    float time_now = currentTime;
    if (nativePct > 0.1f)
        time_now = static_cast<float>((currentTime) /
            ((nativePct) * 0.01f));
    GRaceParameters* nativeRaceParms = GRaceStatus::Get().GetRaceParameters();
    if (nativeRaceParms && static_cast<int>(nativeRaceParms->GetRaceType()) == 2 &&
        (mTotalled || mEngineBlown || nativePct < 0.4f)) {
        time_now = 0.0f;
        mNativeIncompleteRace = true;
    }
    nativeRaceParms = GRaceStatus::Get().GetRaceParameters();
    if (nativeRaceParms && static_cast<int>(nativeRaceParms->GetRaceType()) == 5 && mGameCharacter) {
        nativeRaceParms = GRaceStatus::Get().GetRaceParameters();
        if (nativeRaceParms) {
            const float penalty = static_cast<float>(nativeRaceParms->GetGameplayObj()->OvertimePenaltyPerSec());
            const float time_left = (time_now) - currentTime;
            if (time_left > 0.0f) {
                const float point_loss = static_cast<float>(-(time_left * penalty));
                AddToPointTotal(point_loss);
            }
        }
    }
    const bool nativeLooping = GRaceStatus::Get().GetRaceParameters()->GetIsLoopingRace();
    if (!nativeLooping || mGameCharacter) {
        if (nativeLooping) {
            const int nativeLapCount = GRaceStatus::Get().GetRaceParameters()->GetNumLaps();
            long double nativeLapSum = 0.0L;
            int nativeLap = mLapsCompleted;
            GRaceStatus& nativeStatus = GRaceStatus::Get();
            if (nativeLapCount > 0) {
                const int nativeRacer = mIndex;
                for (int nativeLapIndex = 0; nativeLapIndex < nativeLapCount; ++nativeLapIndex) {
                    const float nativePreviousLap = nativeStatus.GetLapTime(nativeLapIndex, nativeRacer, false);
                    if (nativePreviousLap == 0.0f) {
                        nativeLap = nativeLapIndex;
                        break;
                    }
                    nativeLapSum += nativePreviousLap;
                }
            }
            nativeStatus.SetLapTime(nativeLap, mIndex,
                static_cast<float>((time_now) - nativeLapSum));
        }
        if (mGameCharacter) {
            const float nativeProgress = mNativeIncompleteRace ? nativePct : 1.0f;
            const float nativeThresholds[4] = {0.2f, 0.4f, 0.6f, 0.8f};
            for (int nativeIndex = 0; nativeIndex < 4; ++nativeIndex) {
                const bool nativeReached = nativeProgress >= nativeThresholds[nativeIndex];
                if (mNativeProgressTimes[nativeIndex] == 0.0f) {
                    if (nativeReached)
                        mNativeProgressTimes[nativeIndex] = static_cast<float>((time_now) * nativeThresholds[nativeIndex]);
                    else mNativeProgressTimes[nativeIndex] = 0.0f;
                }
                if (mNativeProgressPositions[nativeIndex] == 0)
                    mNativeProgressPositions[nativeIndex] = mRanking;
            }
        }
    }
    if (!mNativeIncompleteRace) {
        mRaceTimer.SetTime(time_now);
        FinishRace();
    }
}

void GRacerInfo::ForceStop()
{
    IVehicle* vehicle;
    ISimable* simable=GetSimable();
    if (simable)
        if (simable->PcQueryInterface(&vehicle))
            vehicle->ForceStopOn(1);
}

void GRacerInfo::RestoreStartPosition()
{
    ISimable* simable=GetSimable();
    if (!simable) return;
    IRacer* racer;
    simable->PcQueryInterface(&racer);
    if (!racer) return;
    RacePreparationInfo info;
    info.Position.x=0.0f; info.Position.y=0.0f; info.Position.z=0.0f;
    info.Speed=0.0f;
    info.Direction.x=0.0f; info.Direction.y=0.0f; info.Direction.z=0.0f;
    info.HeatLevel=0.0f; info.Flags=0;
    info.Direction=mSavedDirection;
    info.HeatLevel=mSavedHeatLevel;
    info.Speed=mSavedSpeed;
    info.Position=mSavedPosition;
    info.Flags=1;
    racer->PrepareForRace(info);
}

#include "../interfaces/simables/IAudible.h"
#include "../interfaces/simables/IRenderable.h"
#include <new>

bool GRaceStatus::IsAudioLoading()
{
    const int count=mRacerCount;
    for(int i=0;i<count;++i)
    {
        ISimable* simable=mRacerInfo[i].GetSimable();
        if(simable)
        {
            IAudible* audible;
            simable->PcQueryInterface<IAudible>(&audible);
            if(audible && !audible->IsAudible()) return true;
        }
    }
    return false;
}

bool GRaceStatus::IsModelsLoading()
{
    const int count=mRacerCount;
    for(int i=0;i<count;++i)
    {
        ISimable* simable=mRacerInfo[i].GetSimable();
        if(simable)
        {
            IRenderable* renderable;
            simable->PcQueryInterface<IRenderable>(&renderable);
            if(renderable && !renderable->IsRenderable()) return true;
        }
    }
    return false;
}

void GRaceStatus::ClearCheckpoints()
{
    mCheckpoints.~TriggerList();
    ::new (static_cast<void*>(&mCheckpoints)) TriggerList;
}

void GRacerInfo::PcRecordProgressSplit()
{
    int split;
    if(mPctRaceComplete>=80.0f && mNativeProgressTimes[3]==0.0f) split=3;
    else if(mPctRaceComplete>=60.0f && mNativeProgressTimes[2]==0.0f) split=2;
    else if(mPctRaceComplete>=40.0f && mNativeProgressTimes[1]==0.0f) split=1;
    else if(mPctRaceComplete>=20.0f && mNativeProgressTimes[0]==0.0f) split=0;
    else return;
    mNativeProgressTimes[split]=(mRaceTimer.mRunning ? Sim::GetTime() - mRaceTimer.mStartTime + mRaceTimer.mTotalTime : mRaceTimer.mTotalTime);
    mNativeProgressPositions[split]=mRanking;
}

#include "../interfaces/simables/Iengine.h"

unsigned int pcRacerPerformanceConstantsInitialized;
float pcRacerQuarterMileDistance;
float pcRacerSixtyMphSpeed;

bool GRacerInfo::IsLoading() const
{
    ISimable* simable=GetSimable();
    if(!simable) return false;
    IVehicle* vehicle;
    simable->PcQueryInterface<IVehicle>(&vehicle);
    return vehicle ? vehicle->IsLoading() : false;
}

GRacerInfo& GRaceStatus::AddSimablePlayer(ISimable* isim)
{
    GRacerInfo& info=mRacerInfo[mRacerCount++];
    info.ClearAll();
    info.SetSimable(isim);
    info.SetIndex(mRacerCount-1);
    if(Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN)
        info.SetName(GetLocalizedString(mRacerCount==1 ? GAMEPLAY_SYMBOL_COMMON_PLAYER1 : GAMEPLAY_SYMBOL_COMMON_PLAYER2));
    else
    {
        UserProfile* profile=FEDatabase->GetUserProfile(isim->GetPlayer()->GetSettingsIndex());
        info.SetName(profile ? profile->GetProfileName() : GetLocalizedString(FE_TEXT_PLAYER));
    }
    return info;
}

void GRacerInfo::Update(float dT)
{
    if(mFinishedRacing || mEngineBlown || mTotalled || mKnockedOut) return;
    ISimable* simable=GetSimable();
    if(!simable) return;
    GRaceStatus& raceStatus=GRaceStatus::Get();
    IEngine* engine=simable->PcQueryInterface<IEngine>();
    if(engine && engine->IsNOSEngaged())
        mPoundsNOSUsed=static_cast<float>((engine->GetNOSFlowRate())*dT+mPoundsNOSUsed);
    IPlayer* player=simable->GetPlayer();
    if(player && player->InGameBreaker())
        mSpeedBreakerTime=static_cast<float>((dT)+mSpeedBreakerTime);
    UMath::Vector3 linearVelocity;
    simable->GetLinearVelocity(linearVelocity);
    const float speed=PcMagnitudeUMathVector3(linearVelocity);
    const float distance=static_cast<float>((dT)*speed);
    if(speed>mTopSpeed) mTopSpeed=static_cast<float>(speed);
    const float distanceDriven=(distance)+mDistanceDriven;
    mDistanceDriven=static_cast<float>(distanceDriven);
    mTotalUpdateTime=static_cast<float>((dT)+mTotalUpdateTime);
    if(mQuarterMileTime==0.0f)
    {
        if(!(pcRacerPerformanceConstantsInitialized&1u))
        {
            pcRacerPerformanceConstantsInitialized|=1u;
            pcRacerQuarterMileDistance=402.334991455078125f;
        }
        if(distanceDriven>=pcRacerQuarterMileDistance) mQuarterMileTime=GetRaceTime();
    }
    if(mZeroToSixtyTime==0.0f)
    {
        if(!(pcRacerPerformanceConstantsInitialized&2u))
        {
            pcRacerPerformanceConstantsInitialized|=2u;
            pcRacerSixtyMphSpeed=26.82180023193359375f;
        }
        if(mTopSpeed>=pcRacerSixtyMphSpeed) mZeroToSixtyTime=GetRaceTime();
    }
    const float race_length=raceStatus.GetRaceLength();
    IVehicleAI* ai=simable->PcQueryInterface<IVehicleAI>();
    const float distanceToCheck=ai ? ai->GetPathDistanceRemaining() : 0.0f;
    mDistToNextCheckpoint=distanceToCheck;
    if(!(race_length>0.0f)) return;
    const int laps_completed=mLapsCompleted;
    float race_distance_completed=0.0f;
    if(laps_completed>0) race_distance_completed=raceStatus.GetFirstLapLength();
    if(laps_completed>1)
        race_distance_completed=static_cast<float>(static_cast<float>(laps_completed-1)*raceStatus.GetSubsequentLapLength()+race_distance_completed);
    const int checkpoints_completed=mCheckpointsHitThisLap;
    float lap_distance_completed=0.0f;
    for(int i=0;i<checkpoints_completed;++i)
        lap_distance_completed=static_cast<float>((raceStatus.GetSegmentLength(i,laps_completed))+lap_distance_completed);
    if(distanceToCheck==0.0f) return;
    const float current_distance_completed=(raceStatus.GetSegmentLength(checkpoints_completed,laps_completed))-distanceToCheck+lap_distance_completed;
    lap_distance_completed=static_cast<float>(current_distance_completed);
    race_distance_completed=static_cast<float>(current_distance_completed+race_distance_completed);
    const float lap=raceStatus.GetLapLength(laps_completed);
    if(lap>0.0f)
        mPctLapComplete=static_cast<float>(static_cast<float>(PcClampScalar(static_cast<float>((lap_distance_completed)/lap),0.0f,1.0f))*100.0f);
    else mPctLapComplete=100.0f;
    mPctRaceComplete=static_cast<float>(static_cast<float>(PcClampScalar(static_cast<float>((race_distance_completed)/race_length),0.0f,1.0f))*100.0f);
}

#include "../interfaces/simactivities/ICopMgr.h"
#include "../interfaces/simactivities/ITrafficMgr.h"
namespace Sim { float DistanceToCamera(const UMath::Vector3& v); }

bool GRaceStatus::PcCanReleaseCachedVehicle(const IVehicle* vehicle) const
{
    if(!vehicle->IsActive()) return true;
    for(int index=0;index<mRacerCount;++index)
    {
        ISimable* simable=mRacerInfo[index].GetSimable();
        if(simable && PcCompareCOMIdentity(simable,vehicle))
        {
            if(vehicle->GetOffscreenTime()<4.0f) return false;
            if (!(!(Sim::DistanceToCamera(vehicle->GetPosition())<100.0f))) return false;
            return true;
        }
    }
    if (!(true)) return false;
    return true;
}

#pragma optimize("y", off)
eVehicleCacheResult GRaceStatus::OnQueryVehicleCache(const IVehicle* removethis,const IVehicleCache* whosasking) const
{
    if(mPlayMode!=kPlayMode_Racing && !mVehicleCacheLocked)
    {
        if(PcCompareCOMIdentity(whosasking,ICopMgr::Get()) || PcCompareCOMIdentity(whosasking,ITrafficMgr::Get()))
            if(!PcCanReleaseCachedVehicle(removethis)) return VCR_WANT;
        return VCR_DONTCARE;
    }
    for(int index=0;index<mRacerCount;++index)
        if(PcCompareCOMIdentity(mRacerInfo[index].GetSimable(),removethis)) return VCR_WANT;
    return VCR_DONTCARE;
}
#pragma optimize("", on)

void GRaceStatus::EnterBin(unsigned int binNumber)
{
    if(mRaceBin)
    {
        RedoTopologyAndSceneryGroups();
        WRoadNetwork::Get().ResetBarriers();
        WRoadNetwork::Get().ResetRaceSegments();
    }
    mRaceBin=GRaceDatabase::Get().GetBinNumber(static_cast<int>(binNumber));
    if(mRaceBin)
    {
        mRaceBin->EnableBarriers();
        GVault* childVault=mRaceBin->GetChildVault();
        if(childVault && !(childVault->mVault != 0)) GManager::Get().LoadVaultSync(childVault);
    }
    if(GManager::Get().GetInGameplay())
    {
        GManager::Get().PcRunAutomaticActivities(true);
        if(mRaceBin)
        {
            GActivity* activity=static_cast<GActivity*>(GManager::Get().FindInstance(mRaceBin->GetCollectionKey()));
            if(!activity->GetIsRunning()) activity->Run();
        }
        GManager::Get().RefreshEngageTriggerIcons();
        GManager::Get().RefreshSpeedTrapIcons();
    }
}

void GRacerInfo::GetPosition(UMath::Vector3& pos) const
{
    ISimable* simable=GetSimable();
    if(simable) pos=simable->GetPosition();
    else pos=UMath::Vector3::kZero;
}

void GRacerInfo::GetLinearVelocity(UMath::Vector3& vel) const
{
    ISimable* simable=GetSimable();
    if(simable) simable->GetLinearVelocity(vel);
    else vel=UMath::Vector3::kZero;
}

void GRacerInfo::EndForceStop()
{
    ISimable* simable=GetSimable();
    if(simable)
    {
        IVehicle* vehicle;
        simable->PcQueryInterface<IVehicle>(&vehicle);
        if(vehicle) vehicle->ForceStopOff(vehicle->GetForceStop());
    }
}

const char* GRaceStatus::PcGetVehicleCacheName() const
{
    return "GRaceStatus";
}

bool GRacerInfo::IsBehind(const GRacerInfo& rhs) const
{
    if(mFinishedRacing && rhs.mFinishedRacing)
    {
        const float ownTime=GetRaceTime();
        return ownTime>rhs.GetRaceTime();
    }
    if(mFinishedRacing) return false;
    if(rhs.mFinishedRacing) return true;
    if(mKnockedOut && rhs.mKnockedOut)
    {
        const float ownTime=GetRaceTime();
        return rhs.GetRaceTime()>ownTime;
    }
    if(mEngineBlown && rhs.mEngineBlown)
    {
        const float ownTime=GetRaceTime();
        return rhs.GetRaceTime()>ownTime;
    }
    if(mTotalled && rhs.mTotalled)
    {
        const float ownTime=GetRaceTime();
        return rhs.GetRaceTime()>ownTime;
    }
    if(mNativeIncompleteRace && rhs.mNativeIncompleteRace)
        return mPctRaceComplete>rhs.mPctRaceComplete;
    if(mKnockedOut || mEngineBlown || mTotalled) return true;
    if(rhs.mKnockedOut || rhs.mEngineBlown || rhs.mTotalled) return false;
    if(mLapsCompleted!=rhs.mLapsCompleted) return mLapsCompleted<rhs.mLapsCompleted;
    return mPctRaceComplete<rhs.mPctRaceComplete;
}

void GRaceStatus::OnRemovedVehicleCache(IVehicle* ivehicle)
{
    (void)ivehicle;
}

#include "../world/WorldModel.hpp"
#include "../ecstasy/EmitterSystem.h"

GRaceStatus::~GRaceStatus()
{
    if(mCheckpointModel)
    {
        delete mCheckpointModel;
        mCheckpointModel=0;
    }
    if(mCheckpointEmitter)
    {
        mCheckpointEmitter->UnSubscribe();
        delete mCheckpointEmitter;
        mCheckpointEmitter=0;
    }
}

void GRaceStatus::Shutdown()
{
    delete fObj;
    fObj=0;
}

void GRaceStatus::SetNextCheckpointPos(GRuntimeInstance* trigger)
{
    GTrigger* gtrigger = static_cast<GTrigger*>(trigger);
    mNextCheckpoint = gtrigger;
    const bool checkpointVisible = mRaceParms ? mRaceParms->GetCheckpointsVisible() : false;
    if (gtrigger && checkpointVisible)
    {
        if (!mCheckpointModel) mCheckpointModel = new WorldModel(GAMEPLAY_ATTRIBUTE_KEY_CHECKPOINT_BEAM, 0, false);
        UMath::Vector3 triggerPos;
        gtrigger->GetPosition(triggerPos);
        bVector3 triggerPosSwiz;
        triggerPosSwiz.x = triggerPos.z;
        triggerPosSwiz.y = -triggerPos.x;
        triggerPosSwiz.z = triggerPos.y;
        bMatrix4 mat = {{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
        mat.v3.x = triggerPosSwiz.x;
        mat.v3.y = triggerPosSwiz.y;
        mat.v3.z = triggerPosSwiz.z;
        mCheckpointModel->SetMatrix(&mat);
        if (mCheckpointEmitter) mCheckpointEmitter->SetLocalWorld(&mat);
    }
    else
    {
        delete mCheckpointModel;
        mCheckpointModel = 0;
        if (mCheckpointEmitter)
        {
            mCheckpointEmitter->UnSubscribe();
            delete mCheckpointEmitter;
            mCheckpointEmitter = 0;
        }
    }
}

void GRaceStatus::FinalizeRaceStats()
{
    if (static_cast<int>(GRaceStatus::Get().GetRaceContext()) == 1) return;
    const int racerCount = mRacerCount;
    for (int currentIndex = 0; currentIndex < racerCount; ++currentIndex)
        mRacerInfo[currentIndex].FinalizeRaceStats();
    PcUpdateAdaptiveOutcome(2, 0);
}

float GRaceStatus::DetermineRaceSegmentLength(const UMath::Vector4* positions,
                                            const UMath::Vector4* directions,
                                            int start, int end)
{
    WRoadNav nav;
    nav.SetDecisionFilter(true);
    nav.SetNavType(WRoadNav::kTypeDirection);
    nav.SetPathType(WRoadNav::kPathRaceRoute);
    (void)mRaceParms->GetNumCheckpoints();

    const long double delta_x = static_cast<long double>(positions[start].x) - positions[end].x;
    const long double delta_y = static_cast<long double>(positions[start].y) - positions[end].y;
    const long double delta_z = static_cast<long double>(positions[start].z) - positions[end].z;
    float distance = rsqrt(static_cast<float>((delta_x * delta_x + delta_z * delta_z)
                                            + delta_y * delta_y));
    nav.InitAtPoint(reinterpret_cast<const UMath::Vector3&>(positions[start]),
                    reinterpret_cast<const UMath::Vector3&>(directions[start]), true, 1.0f);
    if (!nav.IsValid())
    {
        bRaceRouteError = true;
        (void)mRaceParms->GetNumCheckpoints();
        return distance;
    }

    float extra_distance = 0.0f;
    if (start == end)
    {
        const short old_segment_number = nav.GetSegmentInd();
        const float old_segment_length = WRoadNetwork::Get().GetSegment(old_segment_number)->GetLength();
        do
        {
            const long double remaining_segment =
                (1.0f - static_cast<long double>(nav.GetSegmentTime())) * old_segment_length;
            const float index = 0.01f > remaining_segment ? 0.01f : static_cast<float>(remaining_segment);
            nav.IncNavPosition(index, reinterpret_cast<const UMath::Vector3&>(directions[start]), 0.0f);
            extra_distance = static_cast<float>(static_cast<long double>(index) + extra_distance);
        }
        while (old_segment_number == nav.GetSegmentInd());
    }

    PATH_SET path_set;
    char shortcut_allowed[32];
    std::memset(shortcut_allowed, 1, sizeof(shortcut_allowed));
    bool shortcut_free = true;
    WRoadNetwork& network = WRoadNetwork::Get();
    int num_paths;
    for (;;)
    {
        nav.SetNumPathSegments(0);
        nav.SetNavType(WRoadNav::kTypeDirection);
        nav.FindPathNow(reinterpret_cast<const UMath::Vector3*>(&positions[end]),
                        reinterpret_cast<const UMath::Vector3*>(&directions[end]), shortcut_allowed);
        const bool found_path = nav.GetNavType() == WRoadNav::kTypePath;
        if (!found_path)
        {
            num_paths = shortcut_free ? static_cast<int>(path_set.size()) : 0;
            break;
        }

        network.AddRaceSegments(&nav);
        distance = nav.GetPathDistanceRemaining();
        const unsigned char shortcut_number = nav.FirstShortcutInPath();
        shortcut_free = shortcut_number == 255;
        if (!shortcut_free)
            shortcut_allowed[shortcut_number] = 0;
        {
            PathSegment path_segment;
            path_segment.Length = distance;
            const int num_segments = nav.GetNumPathSegments();
            for (int i = 0; i < num_segments; ++i)
            {
                const WRoadSegment* segment = network.GetSegment(nav.GetPathSegment(i));
                if (!segment->IsDecision())
                    path_segment.Roads.insert(segment->fRoadID);
            }
            path_set.insert(path_segment);
        }
        if (shortcut_free)
        {
            num_paths = static_cast<int>(path_set.size());
            break;
        }
    }

    distance = static_cast<float>(static_cast<long double>(extra_distance) + distance);
    if (num_paths == 0)
        bRaceRouteError = true;
    else if (num_paths > 1)
    {
        const PathSegment* path_segments[32];
        int n = 0;
        for (PATH_SET::const_iterator it = path_set.begin(); it != path_set.end(); ++it)
            path_segments[n++] = &*it;
        for (int k = 1; k < num_paths; ++k)
        {
            const PathSegment* shorter_path = path_segments[k - 1];
            const PathSegment* longer_path = path_segments[k];
            ROAD_SET unique_roads;
            std::set_difference(shorter_path->Roads.begin(), shorter_path->Roads.end(),
                                longer_path->Roads.begin(), longer_path->Roads.end(),
                                std::inserter(unique_roads, unique_roads.begin()));
            const float longer_by = static_cast<float>(static_cast<long double>(longer_path->Length)
                                                       - shorter_path->Length);
            long double unique_length = 0.0f;
            for (ROAD_SET::const_iterator it = unique_roads.begin(); it != unique_roads.end(); ++it)
                unique_length += static_cast<long double>(network.GetRoad(*it)->nLength)
                                 * 0.061036087572574615f;
            if (unique_length > 0.0f && !unique_roads.empty())
            {
                const long double road_scale = (static_cast<long double>(longer_by) + unique_length)
                                               / unique_length;
                const int scale = static_cast<int>(static_cast<long long>(road_scale * 65536.0f)) >> 8;
                for (ROAD_SET::const_iterator it = unique_roads.begin(); it != unique_roads.end(); ++it)
                    network.GetRoadNonConst(*it)->nScale = static_cast<unsigned short>(scale);
            }
        }
    }
    return distance;
}

void GRaceStatus::DetermineRaceLength()
{
    nSpeedTraps = 0;
    fRaceLength = 0.0f;
    fFirstLapLength = 0.0f;
    fSubsequentLapLength = 0.0f;
    std::memset(mSegmentLengths, 0, sizeof(mSegmentLengths));
    bRaceRouteError = false;
    WRoadNetwork::Get().ResolveShortcuts();
    GRaceParameters* race_parameters = mRaceParms;
    if (!race_parameters || !race_parameters->HasFinishLine())
        return;

    WRoadNetwork::Get().SetRaceFilterValid(true);
    const int num_checkpoints = static_cast<int>(race_parameters->GetNumCheckpoints());
    const int num_path_points = num_checkpoints + 2;
    UMath::Vector4 positions[18];
    UMath::Vector4 directions[18];
    race_parameters->GetStartPosition(reinterpret_cast<UMath::Vector3&>(positions[0]));
    race_parameters->GetStartDirection(reinterpret_cast<UMath::Vector3&>(directions[0]));
    race_parameters->GetFinishPosition(reinterpret_cast<UMath::Vector3&>(positions[num_path_points - 1]));
    race_parameters->GetFinishDirection(reinterpret_cast<UMath::Vector3&>(directions[num_path_points - 1]));
    for (int i = 0; i < num_checkpoints; ++i)
    {
        race_parameters->GetCheckpointPosition(i, reinterpret_cast<UMath::Vector3&>(positions[i + 1]));
        race_parameters->GetCheckpointDirection(i, reinterpret_cast<UMath::Vector3&>(directions[i + 1]));
    }

    float total_distance = 0.0f;
    const bool race_loops = race_parameters->GetIsLoopingRace();
    const int num_segment_lengths = race_loops ? num_path_points : num_path_points - 1;
    for (int i = 0; i < num_segment_lengths; ++i)
    {
        const float distance = DetermineRaceSegmentLength(positions, directions, i,
                                                          i % (num_path_points - 1) + 1);
        mSegmentLengths[i] = distance;
        total_distance = static_cast<float>((distance) + total_distance);
    }
    if (!race_loops)
        fRaceLength = fFirstLapLength = fSubsequentLapLength = total_distance;
    else
    {
        fSubsequentLapLength = static_cast<float>((total_distance) - mSegmentLengths[0]);
        fFirstLapLength = static_cast<float>((total_distance)
                                           - mSegmentLengths[num_path_points - 1]);
        fRaceLength = static_cast<float>(static_cast<float>(race_parameters->ReadLapCount() - 1)
                                        * fSubsequentLapLength + fFirstLapLength);
    }

    WRoadNav nav;
    nav.SetDecisionFilter(true);
    nav.SetNavType(WRoadNav::kTypeDirection);
    nav.SetPathType(WRoadNav::kPathRaceRoute);
    nav.InitAtPoint(reinterpret_cast<const UMath::Vector3&>(positions[num_path_points - 1]),
                    reinterpret_cast<const UMath::Vector3&>(directions[num_path_points - 1]), true, 1.0f);
    if (nav.IsValid())
    {
        const UMath::Vector3 zero_direction = {};
        for (int i = 0; i < 100; ++i)
        {
            nav.IncNavPosition(1.0f, zero_direction, 0.0f);
            WRoadSegment* segment = WRoadNetwork::Get().GetSegmentNonConst(nav.GetSegmentInd());
            segment->fFlags |= ROAD_SEGMENT_IN_RACE;
            if (nav.GetNodeInd() == 1)
                segment->fFlags |= 4;
            else
                segment->fFlags &= ~4;
        }
    }
    int num_speed_traps = 0;
    for (GObjectIterator<GTrigger> iter(GAME_TRIGGER_SPEED_TRAP); iter.IsValid(); iter.Advance())
        if (!iter.GetInstance()->OpenWorldSpeedTrap())
            aSpeedTraps[num_speed_traps++] = iter.GetInstance();
    nSpeedTraps = num_speed_traps;
}

void GRaceStatus::PcUpdateAdaptiveOutcome(int reason, ISimable* currentSimable)
{
    if (mAdaptiveOutcomeProcessed || static_cast<int>(mRaceContext) != 2 || mRacerCount < 2
        || static_cast<int>(Sim::GetUserMode()) != 0 || mPlayMode != kPlayMode_Racing
        || (mRaceParms && mRaceParms->GetNoPostRaceScreen()) || fRaceLength <= 0.0f)
        return;

    float difficulty = fCatchUpAdaptiveBonus;
    GRacerInfo* human_winner = 0;
    GRacerInfo* ai_winner = 0;
    GRacerInfo* knocked_out_human = 0;
    const int racer_count = mRacerCount;
    for (int i = 0; i < racer_count; ++i)
    {
        GRacerInfo& racer = mRacerInfo[i];
        if (!racer.mGameCharacter)
        {
            if (racer.mBusted)
                return;
            if (racer.mFinishedRacing && racer.mRanking == 1)
                human_winner = &racer;
            else if (static_cast<int>(GetRaceType()) == 3 && racer.mKnockedOut)
                knocked_out_human = &racer;
        }
        else if (racer.mFinishedRacing && racer.mRanking == 1)
            ai_winner = &racer;
    }

    if (reason == 0 || reason == 1)
    {
        if (!currentSimable || !currentSimable->IsPlayer())
            return;
        float human_progress = 0.0f;
        float ai_progress = 0.0f;
        for (int i = 0; i < racer_count; ++i)
        {
            const GRacerInfo& racer = mRacerInfo[i];
            if (!racer.mKnockedOut)
            {
                if (!racer.mGameCharacter)
                    human_progress = PcScalarMaximum(human_progress, racer.mPctRaceComplete);
                else
                    ai_progress = PcScalarMaximum(ai_progress, racer.mPctRaceComplete);
            }
        }
        if (ai_progress > human_progress && human_progress > 0.0f)
        {
            const float distance = static_cast<float>((static_cast<long double>(ai_progress)
                                                       - human_progress) * fRaceLength * 0.01f);
            difficulty = PcClampScalar(static_cast<float>(
                static_cast<double>(PcClampedRangeFraction(distance, 0.0f, 300.0f) * -0.4f)
                * human_progress * 0.01f + difficulty), -1.0f, 1.0f);
        }
    }
    else if (reason == 5)
    {
        float human_progress = 0.0f;
        float ai_progress = 0.0f;
        for (int i = 0; i < racer_count; ++i)
        {
            const GRacerInfo& racer = mRacerInfo[i];
            if (!racer.mKnockedOut && !racer.mTotalled && !racer.mEngineBlown)
            {
                if (!racer.mGameCharacter)
                    human_progress = PcScalarMaximum(human_progress, racer.mPctRaceComplete);
                else
                    ai_progress = PcScalarMaximum(ai_progress, racer.mPctRaceComplete);
            }
        }
        if (ai_progress > human_progress && human_progress > 0.0f)
        {
            const float distance = static_cast<float>((static_cast<long double>(ai_progress)
                                                       - human_progress) * fRaceLength * 0.01f);
            difficulty = PcClampScalar(static_cast<float>(
                static_cast<double>(PcClampedRangeFraction(distance, 0.0f, 300.0f) * -0.4f)
                * human_progress * 0.01f + difficulty), -1.0f, 1.0f);
        }
    }
    else if (static_cast<int>(GetRaceType()) == 5)
    {
        float ai_points = 0.0f;
        float human_points = 0.0f;
        for (int i = 0; i < racer_count; ++i)
        {
            const GRacerInfo& racer = mRacerInfo[i];
            if (!racer.mFinishedRacing)
                return;
            if (racer.mGameCharacter)
                ai_points = PcScalarMaximum(ai_points, racer.mPointTotal);
            else
                human_points = racer.mPointTotal;
        }
        const float maximum_points = PcScalarMaximum(human_points, ai_points);
        if (!(maximum_points > 0.0f) || !(ai_points > 0.0f) || !(human_points > 0.0f))
            return;
        const long double relative_margin_wide =
            (static_cast<long double>(human_points) - ai_points) / maximum_points;
        const float relative_margin = static_cast<float>(relative_margin_wide);
        if (relative_margin_wide > 0.0f)
            difficulty = PcClampScalar(static_cast<float>(
                static_cast<long double>(PcClampedRangeFraction(relative_margin, 0.05f, 0.2f))
                * 0.2f + difficulty), -1.0f, 1.0f);
        else
            difficulty = PcClampScalar(static_cast<float>(
                static_cast<long double>(PcClampedRangeFraction(-relative_margin, 0.0f, 0.2f))
                * -0.2f + difficulty), -1.0f, 1.0f);
    }
    else if (human_winner)
    {
        float other_progress = 0.0f;
        for (int i = 0; i < racer_count; ++i)
        {
            const GRacerInfo& racer = mRacerInfo[i];
            if (&racer != human_winner && !racer.mFinishedRacing
                && !racer.mTotalled && !racer.mEngineBlown)
                other_progress = PcScalarMaximum(other_progress, racer.mPctRaceComplete);
        }
        const long double distance_wide =
            (100.0f - static_cast<long double>(other_progress)) * fRaceLength * 0.01f;
        const float distance = static_cast<float>(distance_wide);
        if (distance_wide > 0.0f && other_progress > 0.0f)
            difficulty = PcClampScalar(static_cast<float>(
                static_cast<long double>(PcClampedRangeFraction(distance, 200.0f, 750.0f))
                * 0.4f + difficulty), -1.0f, 1.0f);
    }
    else if (ai_winner)
    {
        bool outcome_processed = false;
        for (int i = 0; i < racer_count; ++i)
        {
            const GRacerInfo& racer = mRacerInfo[i];
            if (!racer.mGameCharacter && !racer.mFinishedRacing)
            {
                const float human_progress = racer.mPctRaceComplete;
                const long double distance_wide =
                    (100.0f - static_cast<long double>(human_progress)) * fRaceLength * 0.01f;
                const float distance = static_cast<float>(distance_wide);
                if (distance_wide > 0.0f)
                {
                    difficulty = PcClampScalar(static_cast<float>(
                        (static_cast<long double>(PcClampedRangeFraction(distance, 0.0f, 300.0f))
                         * -0.3f - 0.1f) * human_progress * 0.01f + difficulty), -1.0f, 1.0f);
                    outcome_processed = true;
                }
            }
        }
        if (!outcome_processed)
            return;
    }
    else
    {
        if (!knocked_out_human)
            return;
        int num_laps = mRaceParms->GetNumLaps();
        if (num_laps <= 1)
            num_laps = 1;
        const float distance = static_cast<float>(
            (100.0f - static_cast<long double>(knocked_out_human->mPctRaceComplete))
            * fRaceLength * 0.01f);
        const float lap_length = static_cast<float>(static_cast<long double>(fRaceLength) / num_laps);
        const float lap_distance = UMath::Mod(distance, lap_length);
        if (!(lap_distance > 0.0f))
            return;
        difficulty = PcClampScalar(static_cast<float>(
            (static_cast<long double>(PcClampedRangeFraction(lap_distance, 0.0f, 300.0f))
             * -0.3f - 0.1f) * knocked_out_human->mPctRaceComplete * 0.01f + difficulty), -1.0f, 1.0f);
    }

    mAdaptiveOutcomeProcessed = true;
    FEDatabase->GetUserProfile(0)->GetCareer()->SetAdaptiveDifficulty(difficulty);
    fCatchUpAdaptiveBonus = difficulty;
}

extern int SkipFE;
extern const char* SkipFEOpponentPresetRide;

IVehicle* GRacerInfo::CreateVehicle(unsigned int default_key)
{
    GCharacter* racerChar = GetGameCharacter();
    if (!racerChar)
        return 0;
    const char* carName = racerChar->CarType();

    if (!racerChar->GetAttributePointer(GAMEPLAY_SYMBOL_CHARACTER_SPAWN_PARAMETER, 0))
        Attrib::DefaultDataArea(4);
    const char* presetRide = racerChar->PresetRide();
    FECustomizationRecord customizations;
    if (SkipFE && bStrLen(SkipFEOpponentPresetRide) > 0)
        presetRide = SkipFEOpponentPresetRide;

    unsigned int vehicle_key = 0;
    if (presetRide)
    {
        PresetCar* preset = FindFEPresetCar(bStringHashUpper(presetRide));
        if (preset)
        {
            customizations.BecomePreset(preset);
            vehicle_key = static_cast<unsigned int>(preset->VehicleKey);
        }
    }
    if (!vehicle_key)
    {
        if (carName && *carName)
            vehicle_key = Attrib::StringKey(carName).GetHash32();
        if (!vehicle_key)
            vehicle_key = default_key;
    }

    Attrib::Gen::pvehicle attributes(vehicle_key, 0, 0);
    if (!attributes.IsValid())
        return 0;
    if (!customizations.IsPreset())
    {
        RideInfo ride;
        ride.Init(CarPartDB.GetCarType(bStringHashUpper(attributes.MODEL().GetString())),
                  static_cast<CarRenderUsage>(2), 0, 0);
        ride.SetRandomParts();
        customizations.WriteRideIntoRecord(&ride);
    }

    Physics::Info::Performance ai_performance;
    ai_performance.TopSpeed = 1.0f;
    ai_performance.Handling = 1.0f;
    ai_performance.Acceleration = 1.0f;
    IVehicleCache* cache = &GRaceStatus::Get();
    const UMath::Vector3 direction = {0.0f, 0.0f, 1.0f};
    VehicleParams params(cache, DRIVER_RACER, vehicle_key, direction, UMath::Vector3::kZero,
                         9, &customizations, &ai_performance);
    ISimable* result = ISimable::CreateInstance(UCrc32("PVehicle"), params);
    if (result)
    {
        IVehicle* vehicle = result->PcQueryInterface<IVehicle>();
        if (vehicle)
        {
            mhSimable = result->GetInstanceHandle();
            return vehicle;
        }
    }
    return 0;
}

static const float Tweak_GlueSpreadData_Low[5]={1000.0f,900.0f,750.0f,600.0f,800.0f};
#pragma data_seg(push, ".data$950")
Table Tweak_GlueSpreadTable_Low(Tweak_GlueSpreadData_Low,5,0.0f,100.0f);
static const float Tweak_GlueSpreadData_High[5]={300.0f,275.0f,250.0f,150.0f,250.0f};
Table Tweak_GlueSpreadTable_High(Tweak_GlueSpreadData_High,5,0.0f,100.0f);
static const float Tweak_GlueStrengthData_Low[5]={0.75f,0.75f,0.75f,0.5f,0.25f};
Table Tweak_GlueStrengthTable_Low(Tweak_GlueStrengthData_Low,5,0.0f,100.0f);
static const float Tweak_GlueStrengthData_High[5]={0.75f,0.75f,0.75f,0.75f,0.25f};
Table Tweak_GlueStrengthTable_High(Tweak_GlueStrengthData_High,5,0.0f,100.0f);
#pragma data_seg(pop)

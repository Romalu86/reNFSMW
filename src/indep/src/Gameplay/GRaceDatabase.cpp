#include "../Identifiers/MemoryFlags.hpp"
#include "../Identifiers/Attributes.hpp"
#include "../Identifiers/Gameplay.hpp"
#include "GSpeedTrap.h"
#include "GMilestone.h"
#include "../frontend/hud/FeMinimap.hpp"
#include "../world/WCollisionAssets.h"
#include "../world/WRoadNetwork.h"
#include "../misc/GameFlow.hpp"
#include "GRaceDatabase.h"
#include "GRuntimeInstance.h"
#include "GRaceStatus.h"
#include "GManager.h"
#include <new>
#include <algorithm>
#include "GActivity.h"
#include <cstring>
#include "../../bware/inc/bware.hpp"

namespace Attrib { class Vault; }
class LoggingAttribAllocator;
struct GObjectBlock;
struct AttribVaultPackEntry;
struct AttribVaultPackImage;

#pragma bss_seg(".bss$272")
GRaceDatabase* GRaceDatabase::mObj;
#pragma bss_seg(MW_ZERO_SECTION)
const char GRaceDatabase::sDDayRaces[5][8] = {
    "16.1.0", "16.2.2", "16.2.3", "16.1.1", "16.2.1"
};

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

float GRaceParameters::GetRaceLengthMeters() const
{
    if (mIndex)
        return mIndex->mLength;
    EnsureLoaded();
    return mRaceRecord->RaceLength();
}

int GRaceParameters::GetReputation() const
{
    if (mIndex)
        return static_cast<int>(mIndex->mReputation);
    EnsureLoaded();
    return mRaceRecord->Reputation();
}

float GRaceParameters::GetCashValue() const
{
    if (mIndex) {
        const float cash = mIndex->mCash;
        return cash;
    }
    EnsureLoaded();
    return mRaceRecord->CashValue();
}

int GRaceParameters::GetLocalizationTag() const
{
    if (mIndex)
        return mIndex->mLocalizationTag;
    EnsureLoaded();
    return mRaceRecord->LocalizationTag();
}

int GRaceParameters::GetNumLaps() const
{
    if (mIndex)
        return mIndex->mNumLaps;
    EnsureLoaded();
    return mRaceRecord->NumLaps();
}

const char* GRaceParameters::GetEventID() const
{
    if (mIndex)
        return mIndex->mEventID;
    EnsureLoaded();
    return mRaceRecord->EventID();
}

float GRaceParameters::GetRivalBestTime() const
{
    if (mIndex)
        return static_cast<float>(mIndex->mRivalBest);
    EnsureLoaded();
    return mRaceRecord->RivalBestTime();
}

float GRaceParameters::GetChallengeGoal() const
{
    if (mIndex) {
        const float goal = mIndex->mChallengeGoal;
        return goal;
    }
    EnsureLoaded();
    return mRaceRecord->ThreshholdValue();
}

bool GRaceParameters::GetInitiallyUnlockedQuickRace() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_QUICK_RACE_UNLOCKED) != 0;
    EnsureLoaded();
    return mRaceRecord->AvailableQR();
}

bool GRaceParameters::GetInitiallyUnlockedOnline() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_ONLINE_UNLOCKED) ? true : false;
    EnsureLoaded();
    return mRaceRecord->AvailableOnline();
}

bool GRaceParameters::GetInitiallyUnlockedChallenge() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_CHALLENGE_UNLOCKED) ? true : false;
    EnsureLoaded();
    return mRaceRecord->InitiallyUnlocked();
}

bool GRaceParameters::GetIsDDayRace() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_D_DAY) ? true : false;
    EnsureLoaded();
    return mRaceRecord->DDayRace();
}

bool GRaceParameters::GetIsBossRace() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_BOSS) ? true : false;
    EnsureLoaded();
    return mRaceRecord->BossRace();
}

bool GRaceParameters::GetIsMarkerRace() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_MARKER) ? true : false;
    EnsureLoaded();
    return mRaceRecord->IsMarkerRace();
}

bool GRaceParameters::GetIsPursuitRace() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_PURSUIT) ? true : false;
    EnsureLoaded();
    return mRaceRecord->PursuitRace();
}

bool GRaceParameters::GetIsLoopingRace() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_LOOPING) ? true : false;
    EnsureLoaded();
    return mRaceRecord->IsLoopingRace();
}

bool GRaceParameters::GetRankPlayersByPoints() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_RANK_BY_POINTS) ? true : false;
    EnsureLoaded();
    return mRaceRecord->RankPlayersByPoints();
}

bool GRaceParameters::GetRankPlayersByDistance() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_RANK_BY_DISTANCE) ? true : false;
    EnsureLoaded();
    return mRaceRecord->RankPlayersByDistance();
}

bool GRaceParameters::GetCopsEnabled() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_COPS_ENABLED) ? true : false;
    EnsureLoaded();
    return mRaceRecord->CopsInRace();
}

bool GRaceParameters::GetScriptedCopsInRace() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_SCRIPTED_COPS) ? true : false;
    EnsureLoaded();
    return mRaceRecord->ScriptedCopsInRace();
}

bool GRaceParameters::GetNeverInQuickRace() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_NEVER_IN_QUICK_RACE) ? true : false;
    EnsureLoaded();
    return mRaceRecord->NeverInQuickRace();
}

bool GRaceParameters::GetIsChallengeSeriesRace() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_CHALLENGE_SERIES) ? true : false;
    EnsureLoaded();
    return mRaceRecord->ChallengeSeriesRace();
}

float GRaceParameters::GetTimeLimit() const
{
    EnsureLoaded();
    return mRaceRecord->TimeLimit();
}

bool GRaceParameters::GetNoPostRaceScreen() const
{
    EnsureLoaded();
    return mRaceRecord->NoPostRaceScreen();
}

bool GRaceParameters::GetUseWorldHeatInRace() const
{
    EnsureLoaded();
    return mRaceRecord->UseWorldHeat();
}

float GRaceParameters::GetForceHeatLevel() const
{
    EnsureLoaded();
    return static_cast<float>(mRaceRecord->ForceHeatLevel());
}

float GRaceParameters::GetInitialPlayerSpeed() const
{
    EnsureLoaded();
    return mRaceRecord->InitialPlayerSpeed();
}

bool GRaceParameters::GetIsRollingStart() const
{
    EnsureLoaded();
    return mRaceRecord->RollingStart();
}

const char* GRaceParameters::GetPlayerCarType() const
{
    EnsureLoaded();
    return mRaceRecord->PlayerCarType();
}

float GRaceParameters::GetPlayerCarPerformance() const
{
    EnsureLoaded();
    return mRaceRecord->PlayerCarPerformance();
}

int GRaceParameters::GetBustedLives() const
{
    EnsureLoaded();
    return mRaceRecord->BustedLives();
}

int GRaceParameters::GetKnockoutsPerLap() const
{
    EnsureLoaded();
    return mRaceRecord->KnockoutsPerLap();
}

float GRaceParameters::GetTimedKnockout() const
{
    EnsureLoaded();
    return mRaceRecord->KnockoutTime();
}

bool GRaceParameters::GetCatchUp() const
{
    EnsureLoaded();
    return mRaceRecord->CatchUp();
}

bool GRaceParameters::GetCatchUpOverride() const
{
    EnsureLoaded();
    return mRaceRecord->CatchUpOverride();
}

const char* GRaceParameters::GetCatchUpSkill() const
{
    EnsureLoaded();
    return mRaceRecord->CatchUpSkill();
}

const char* GRaceParameters::GetCatchUpSpread() const
{
    EnsureLoaded();
    return mRaceRecord->CatchUpSpread();
}

float GRaceParameters::GetCatchUpIntegral() const
{
    EnsureLoaded();
    return mRaceRecord->CatchUpIntegral();
}

float GRaceParameters::GetCatchUpDerivative() const
{
    EnsureLoaded();
    return mRaceRecord->CatchUpDerivative();
}

bool GRaceParameters::GetPhotofinish() const
{
    EnsureLoaded();
    return mRaceRecord->DoPhotofinish();
}

bool GRaceParameters::GetCheckpointsVisible() const
{
    EnsureLoaded();
    return mRaceRecord->CheckpointsVisible();
}

const char* GRaceParameters::GetTrafficPattern() const
{
    EnsureLoaded();
    return mRaceRecord->TrafficPattern();
}

const char* GRaceParameters::GetPhotoFinishCamera() const
{
    EnsureLoaded();
    return mRaceRecord->FinishCamera();
}

const char* GRaceParameters::GetPhotoFinishTexture() const
{
    EnsureLoaded();
    return mRaceRecord->PostRaceScreenTexture();
}

float GRaceParameters::GetTimeOfDay() const
{
    EnsureLoaded();
    return mRaceRecord->TOD();
}

float GRaceParameters::GetStartTime() const
{
    EnsureLoaded();
    return mRaceRecord->StartTime();
}

float GRaceParameters::GetStartPercent() const
{
    EnsureLoaded();
    return mRaceRecord->StartPercent();
}

const char* GRaceParameters::GetSpeedTrapCamera() const
{
    EnsureLoaded();
    return mRaceRecord->SpeedTrapCamera();
}

int GRaceParameters::GetTrafficDensity() const
{
    EnsureLoaded();
    return mRaceRecord->TrafficLevel();
}

unsigned int GRaceParameters::GetNumCheckpoints() const
{
    EnsureLoaded();
    return mRaceRecord->Num_Checkpoint();
}

unsigned int GRaceParameters::GetNumShortcuts() const
{
    EnsureLoaded();
    return mRaceRecord->Num_Shortcuts();
}

unsigned int GRaceParameters::GetNumBarrierExemptions() const
{
    EnsureLoaded();
    return mRaceRecord->Num_BarrierExemptions();
}

unsigned int GRaceParameters::GetBarrierCount() const
{
    EnsureLoaded();
    return mRaceRecord->Num_Barriers();
}

void GRaceParameters::EnsureLoaded() const
{
    if (mParentVault && !mParentVault->mVault)
        GManager::Get().LoadVaultSync(mParentVault);
    if (mChildVault && !mChildVault->mVault)
        GManager::Get().LoadVaultSync(mChildVault);
}

GRace::Difficulty GRaceParameters::GetDifficulty() const
{
    EnsureLoaded();
    int difficulty = mRaceRecord->DifficultyLevel();
    if (difficulty < 34)
        return static_cast<GRace::Difficulty>(0);
    return static_cast<GRace::Difficulty>(difficulty < 67 ? 1 : 2);
}

unsigned int GRaceParameters::GetChallengeType() const
{
    if (mIndex)
        return mIndex->mChallengeType;
    EnsureLoaded();
    const char* name = mRaceRecord->MilestoneName();
    return name && *name ? Attrib::StringHash32(name) : 0;
}

unsigned int GRaceParameters::GetEventHash() const
{
    if (mIndex)
        return mIndex->mRaceHash;
    EnsureLoaded();
    return Attrib::StringHash32(mRaceRecord->EventID());
}

Attrib::Gen::gameplay* GRaceBin::GetGameplayObj() const
{
    return const_cast<Attrib::Gen::gameplay*>(&mBinRecord);
}

int GRaceBin::GetBinNumber() const
{
    return mBinRecord.BinIndex();
}

int GRaceBin::GetBossReputation() const
{
    return mBinRecord.BossReputation();
}

float GRaceBin::GetBaseOpenWorldHeat() const
{
    return mBinRecord.BaseOpenWorldHeat();
}

float GRaceBin::GetMaxOpenWorldHeat() const
{
    return mBinRecord.MaxOpenWorldHeat();
}

float GRaceBin::GetScaleOpenWorldHeat() const
{
    return mBinRecord.ScaleOpenWorldHeat();
}

unsigned int GRaceBin::GetBossKey() const
{
    return mBinRecord.Boss();
}

int GRaceBin::GetRequiredBounty() const
{
    return mBinRecord.RequiredBounty();
}

int GRaceBin::GetRequiredChallenges() const
{
    return mBinRecord.RequiredChallenges();
}

int GRaceBin::GetRequiredRaceWins() const
{
    return mBinRecord.RequiredRacesWon();
}

unsigned int GRaceBin::GetBossRaceCount() const
{
    return mBinRecord.Num_BossRaces();
}

unsigned int GRaceBin::GetWorldRaceCount() const
{
    return mBinRecord.Num_WorldRaces();
}

unsigned int GRaceBin::GetJumpRaceCount() const
{
    return mBinRecord.Num_JumpRaces();
}

unsigned int GRaceBin::GetBaselineUnlockCount() const
{
    return mBinRecord.Num_BaselineUnlocks();
}

unsigned int GRaceBin::GetBarrierCount() const
{
    return mBinRecord.Num_Barriers();
}

unsigned int GRaceBin::GetBaselineUnlock(unsigned int index) const
{
    return mBinRecord.BaselineUnlocks(index);
}

const char* GRaceBin::GetBarrierName(unsigned int index) const
{
    const char* name = mBinRecord.Barriers(index);
    if (name && *name == '*')
        ++name;
    return name;
}

unsigned int GRaceBin::GetBarrierHash(unsigned int index) const
{
    return bStringHash(GetBarrierName(index));
}

bool GRaceBin::GetBarrierIsFlipped(unsigned int index) const
{
    const char* name = mBinRecord.Barriers(index);
    if (name)
        return *name == '*';
    return false;
}

int GRaceBin::GetCompletedChallenges() const
{
    return mStats.mChallengesCompleted;
}

int GRaceBin::GetAwardedRaceWins() const
{
    return mStats.mRacesWon;
}

unsigned int GRaceBin::Serialize(unsigned char* dest)
{
    *reinterpret_cast<BinStats*>(dest) = mStats;
    return sizeof(BinStats);
}

unsigned int GRaceBin::Deserialize(unsigned char* src)
{
    mStats = *reinterpret_cast<const BinStats*>(src);
    return sizeof(BinStats);
}

void GRaceBin::SetCompletedChallenges(int numChallenges)
{
    mStats.mChallengesCompleted = static_cast<unsigned short>(numChallenges);
}

void GRaceBin::SetRacesWon(int numRaces)
{
    mStats.mRacesWon = static_cast<unsigned short>(numRaces);
}

unsigned int GRaceParameters::GetCollectionKey() const
{
    if (mIndex)
        return mIndex->mKey;
    EnsureLoaded();
    return mRaceRecord->GetCollection();
}

Attrib::Gen::gameplay* GRaceParameters::GetGameplayObj() const
{
    return mRaceRecord;
}

void GRaceParameters::BlockUntilLoaded()
{
    EnsureLoaded();
}

bool GRaceParameters::GetCanBeReversed() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_REVERSIBLE) ? true : false;
    EnsureLoaded();
    return false;
}

int GRaceParameters::GetNumOpponents() const
{
    EnsureLoaded();
    return mRaceRecord->Num_Opponents();
}

bool GRaceParameters::HasFinishLine() const
{
    EnsureLoaded();
    return static_cast<unsigned int>(mRaceRecord->racefinish()) != 0;
}

const char* GRaceParameters::GetBarrierName(unsigned int index) const
{
    EnsureLoaded();
    const char* name = mRaceRecord->Barriers(index);
    if (name && *name == '*')
        ++name;
    return name;
}

unsigned int GRaceParameters::GetBarrierHash(unsigned int index) const
{
    EnsureLoaded();
    return bStringHash(GetBarrierName(index));
}

bool GRaceParameters::GetBarrierIsFlipped(unsigned int index) const
{
    EnsureLoaded();
    const char* name = mRaceRecord->Barriers(index);
    if (name)
        return *name == '*';
    return false;
}

GMarker* GRaceParameters::GetShortcut(unsigned int index) const
{
    EnsureLoaded();
    return GRuntimeInstance::FindObject<GMarker>(mRaceRecord->Shortcuts(index));
}

GMarker* GRaceParameters::GetBarrierExemption(unsigned int index) const
{
    EnsureLoaded();
    return GRuntimeInstance::FindObject<GMarker>(mRaceRecord->BarrierExemptions(index));
}

GCharacter* GRaceParameters::GetOpponentChar(unsigned int index) const
{
    EnsureLoaded();
    if (GetIsBossRace() && GRaceStatus::Get().GetRaceContext() != static_cast<GRace::Context>(2))
        return GRuntimeInstance::FindObject<GCharacter>(Attrib::StringToLowerCaseKey("character_smart"));
    return GRuntimeInstance::FindObject<GCharacter>(mRaceRecord->Opponents(index));
}

GActivity* GRaceParameters::GetActivity() const
{
    return GRuntimeInstance::FindObject<GActivity>(GetCollectionKey());
}

void GRaceParameters::GetStartPosition(UMath::Vector3& pos) const
{
    EnsureLoaded();
    UMath::Vector3 value = UMath::Vector3::kZero;
    unsigned int key = mRaceRecord->racestart();
    if (key) {
        Attrib::Gen::gameplay object(key, 0, 0);
        ExtractPosition(object, value);
    }
    pos = value;
}

void GRaceParameters::GetStartDirection(UMath::Vector3& dir) const
{
    EnsureLoaded();
    UMath::Vector3 value = UMath::Vector3::kZero;
    unsigned int key = mRaceRecord->racestart();
    if (key) {
        Attrib::Gen::gameplay object(key, 0, 0);
        ExtractDirection(object, value, 0.0f);
    }
    dir = value;
}

void GRaceParameters::GetFinishPosition(UMath::Vector3& pos) const
{
    EnsureLoaded();
    UMath::Vector3 value = UMath::Vector3::kZero;
    unsigned int key = mRaceRecord->racefinish();
    if (key) {
        Attrib::Gen::gameplay object(key, 0, 0);
        ExtractPosition(object, value);
    }
    pos = value;
}

void GRaceParameters::GetFinishDirection(UMath::Vector3& dir) const
{
    EnsureLoaded();
    UMath::Vector3 value = UMath::Vector3::kZero;
    unsigned int key = mRaceRecord->racefinish();
    if (key) {
        Attrib::Gen::gameplay object(key, 0, 0);
        ExtractDirection(object, value, 0.0f);
    }
    dir = value;
}

void GRaceParameters::GetCheckpointPosition(unsigned int index, UMath::Vector3& pos) const
{
    EnsureLoaded();
    UMath::Vector3 value = UMath::Vector3::kZero;
    unsigned int key = mRaceRecord->Checkpoint(index);
    if (key) {
        Attrib::Gen::gameplay object(key, 0, 0);
        ExtractPosition(object, value);
    }
    pos = value;
}

void GRaceParameters::GetCheckpointDirection(unsigned int index, UMath::Vector3& dir) const
{
    EnsureLoaded();
    UMath::Vector3 value = UMath::Vector3::kZero;
    unsigned int key = mRaceRecord->Checkpoint(index);
    if (key) {
        Attrib::Gen::gameplay object(key, 0, 0);
        ExtractDirection(object, value, 0.0f);
    }
    dir = value;
}

void GRaceParameters::ExtractPosition(Attrib::Gen::gameplay& collection, UMath::Vector3& pos) const
{
    const UMath::Vector3& position = collection.Position();
    const UMath::Vector3 value = { -position.y, position.z, position.x };
    pos = value;
}

GRace::CopDensity GRaceParameters::GetCopDensity() const
{
    if (mIndex)
        return static_cast<GRace::CopDensity>(mIndex->mCopDensity);
    EnsureLoaded();
    int density = mRaceRecord->CopDensity();
    if (density == 0 && !GetCopsEnabled())
        return static_cast<GRace::CopDensity>(0);
    if (density < 34)
        return static_cast<GRace::CopDensity>(1);
    return static_cast<GRace::CopDensity>(density < 67 ? 2 : 3);
}

GRace::Type GRaceParameters::GetRaceType() const
{
    if (mIndex)
        return static_cast<GRace::Type>(mIndex->mRaceType);
    EnsureLoaded();
    static struct { const char* mTypeName; GRace::Type mType; } typeTable[] = {
        {"circuit", static_cast<GRace::Type>(1)},
        {"p2p", static_cast<GRace::Type>(0)},
        {"drag", static_cast<GRace::Type>(2)},
        {"knockout", static_cast<GRace::Type>(3)},
        {"tollbooth", static_cast<GRace::Type>(4)},
        {"speedtrap", static_cast<GRace::Type>(5)},
        {"cashgrab", static_cast<GRace::Type>(7)},
        {"checkpointrace", static_cast<GRace::Type>(6)},
        {"challenge", static_cast<GRace::Type>(8)},
        {"speedtrapjump", static_cast<GRace::Type>(9)},
        {"milestonejump", static_cast<GRace::Type>(10)}
    };
    const char* name = mRaceRecord->EventIconType();
    for (int i = 0; i < 11; ++i) {
        if (bStrCmp(name, typeTable[i].mTypeName) == 0)
            return typeTable[i].mType;
    }
    return static_cast<GRace::Type>(-1);
}

GRace::Region GRaceParameters::GetRegion() const
{
    if (mIndex)
        return static_cast<GRace::Region>(mIndex->mRegion);
    EnsureLoaded();
    static struct { const char* mRegionName; GRace::Region mRegion; } regionTable[] = {
        {"college", static_cast<GRace::Region>(0)},
        {"coastal", static_cast<GRace::Region>(1)},
        {"city", static_cast<GRace::Region>(2)}
    };
    const char* name = mRaceRecord->Region();
    for (int i = 0; i < 3; ++i) {
        if (bStrCmp(name, regionTable[i].mRegionName) == 0)
            return regionTable[i].mRegion;
    }
    return static_cast<GRace::Region>(-1);
}

void GRaceParameters::NotifyParentVaultUnloading()
{
    if (mRaceRecord) {
        delete mRaceRecord;
        mRaceRecord = 0;
    }
}

void SetTimeOfDay(float time);
extern bool UnlockAllThings;

unsigned int GRaceDatabase::GetRaceCount()
{
    return mRaceCountStatic + mRaceCountDynamic;
}

GRaceParameters* GRaceDatabase::GetRaceParameters(unsigned int index)
{
    if (index < mRaceCountStatic)
        return &mRaceParameters[index];
    return mRaceCustom[index - mRaceCountStatic];
}

unsigned int GRaceDatabase::GetBinCount()
{
    return mBinCount;
}

GRaceCustom* GRaceDatabase::GetStartupRace()
{
    return mStartupRace;
}

GRace::Context GRaceDatabase::GetStartupRaceContext()
{
    return mStartupRaceContext;
}

void GRaceDatabase::ReleaseScoreList()
{
    if (mRaceScoreInfo) {
        bFree(mRaceScoreInfo);
        mRaceScoreInfo = 0;
    }
}

GRaceSaveInfo* GRaceDatabase::GetScoreInfo(unsigned int eventHash)
{
    GRaceSaveInfo* score = mRaceScoreInfo;
    for (unsigned int index = 0; index < mRaceCountStatic; ++score, ++index) {
        if (!score->mRaceHash)
            break;
        if (score->mRaceHash == eventHash)
            return score;
    }
    score->mRaceHash = eventHash;
    return score;
}

bool GRaceDatabase::CheckRaceScoreFlags(unsigned int eventHash, ScoreFlags mask)
{
    GRaceSaveInfo* score = mRaceScoreInfo;
    for (unsigned int index = 0; index < mRaceCountStatic; ++score, ++index) {
        if (!score->mRaceHash)
            break;
        if (score->mRaceHash == eventHash)
            return (score->mFlags & mask) != 0;
    }
    score->mRaceHash = eventHash;
    return (score->mFlags & mask) != 0;
}

void GRaceDatabase::ResetCareerCompleteFlag(unsigned int eventHash)
{
    GetScoreInfo(eventHash)->mFlags &= ~static_cast<unsigned int>(kCompleted_ContextCareer);
}

GRaceBin* GRaceDatabase::GetBinNumber(int number)
{
    for (unsigned int index = 0; index < mBinCount; ++index)
        if (mBins[index].GetBinNumber() == number)
            return &mBins[index];
    return 0;
}

GRaceParameters* GRaceDatabase::GetRaceFromHash(unsigned int hash)
{
    for (unsigned int index = 0; index < GetRaceCount(); ++index) {
        GRaceParameters* race = GetRaceParameters(index);
        if (race->GetEventHash() == hash)
            return race;
    }
    return 0;
}

GRaceParameters* GRaceDatabase::GetRaceFromKey(unsigned int key)
{
    for (unsigned int index = 0; index < GetRaceCount(); ++index) {
        GRaceParameters* race = GetRaceParameters(index);
        if (race->GetCollectionKey() == key)
            return race;
    }
    return 0;
}

GRaceParameters* GRaceDatabase::GetRaceFromActivity(GActivity* activity)
{
    return GetRaceFromKey(activity->GetCollection());
}

unsigned int GRaceDatabase::SerializeBins(unsigned char* dest)
{
    unsigned char* begin = dest;
    *reinterpret_cast<unsigned int*>(dest) = mBinCount;
    dest += sizeof(unsigned int);
    for (unsigned int index = 0; index < mBinCount; ++index) {
        *reinterpret_cast<unsigned short*>(dest) = static_cast<unsigned short>(mBins[index].GetBinNumber());
        dest += sizeof(unsigned short);
        unsigned short* size = reinterpret_cast<unsigned short*>(dest);
        dest += sizeof(unsigned short);
        unsigned int written = mBins[index].Serialize(dest);
        dest += written;
        *size = static_cast<unsigned short>(written);
    }
    return static_cast<unsigned int>(dest - begin);
}

unsigned int GRaceDatabase::DeserializeBins(unsigned char* src)
{
    unsigned char* begin = src;
    unsigned int count = *reinterpret_cast<unsigned int*>(src);
    src += sizeof(unsigned int);
    while (count-- > 0) {
        unsigned short number = *reinterpret_cast<unsigned short*>(src);
        src += sizeof(unsigned short);
        unsigned short size = *reinterpret_cast<unsigned short*>(src);
        src += sizeof(unsigned short);
        GRaceBin* bin = GetBinNumber(number);
        if (bin)
            bin->Deserialize(src);
        src += size;
    }
    return static_cast<unsigned int>(src - begin);
}

void GRaceDatabase::RefreshBinProgress()
{
    for (unsigned int index = 0; index < mBinCount; ++index)
        mBins[index].RefreshProgress();
}

void GRaceDatabase::NotifyVaultLoaded(GVault* vault)
{
    for (unsigned int index = 0; index < GetRaceCount(); ++index) {
        GRaceParameters* race = GetRaceParameters(index);
        if (race->GetParentVault() == vault)
            race->NotifyParentVaultLoaded();
    }
}

void GRaceDatabase::NotifyVaultUnloading(GVault* vault)
{
    for (unsigned int index = 0; index < GetRaceCount(); ++index) {
        GRaceParameters* race = GetRaceParameters(index);
        if (race->GetParentVault() == vault)
            race->NotifyParentVaultUnloading();
    }
    if (mStartupRace && vault == mStartupRace->GetParentVault())
        ClearStartupRace();
}

void GRaceDatabase::LoadBestScores(GRaceSaveInfo* saveInfo, unsigned int numEntries)
{
    memset(mRaceScoreInfo, 0, mRaceCountStatic * sizeof(GRaceSaveInfo));
    GRaceSaveInfo* dest = mRaceScoreInfo;
    unsigned int added = 0;
    for (unsigned int index = 0; index < numEntries; ++saveInfo, ++index) {
        if (added == mRaceCountStatic)
            break;
        if (saveInfo->mRaceHash && GetRaceFromHash(saveInfo->mRaceHash)) {
            *dest = *saveInfo;
            ++added;
            ++dest;
        }
    }
}

bool GRaceParameters::GetIsLoaded() const
{
    if (mParentVault && !mParentVault->mVault)
        return false;
    if (mChildVault && !mChildVault->mVault)
        return false;
    return true;
}

void GRaceParameters::NotifyParentVaultLoaded()
{
    if (!mRaceRecord)
        mRaceRecord = new Attrib::Gen::gameplay(mIndex->mKey, 0, 0);
}

GRaceParameters::~GRaceParameters()
{
    if (mRaceRecord) {
        delete mRaceRecord;
        mRaceRecord = 0;
    }
    mIndex = 0;
}

void GRaceDatabase::DestroyCustomRace(GRaceCustom* custom)
{
    delete custom;
    for (unsigned int index = 0; index < 4; ++index) {
        if (mRaceCustom[index] == custom) {
            if (index < mRaceCountDynamic - 1)
                mRaceCustom[index] = mRaceCustom[mRaceCountDynamic - 1];
            --mRaceCountDynamic;
            mRaceCustom[mRaceCountDynamic] = 0;
            return;
        }
    }
}

void GRaceDatabase::ClearStartupRace()
{
    if (mStartupRace && mStartupRace->GetFreedByOwner())
        DestroyCustomRace(mStartupRace);
    mStartupRace = 0;
    mStartupRaceContext = static_cast<GRace::Context>(0);
}

void GRaceDatabase::FreeCustomRace(GRaceCustom* custom)
{
    if (custom) {
        if (custom == mStartupRace)
            custom->SetFreedByOwner();
        else
            DestroyCustomRace(custom);
    }
}

void GRaceDatabase::SetStartupRace(GRaceCustom* custom, GRace::Context context)
{
    if (mStartupRace)
        ClearStartupRace();
    mStartupRace = custom;
    mStartupRaceContext = context;
    if (custom && context == static_cast<GRace::Context>(2) && custom->GetTimeOfDay() >= 0.0f)
        SetTimeOfDay(custom->GetTimeOfDay());
}

bool GRaceDatabase::CollectionIsRaceActivity(Attrib::Gen::gameplay& instanceObj)
{
    Attrib::Gen::gameplay raceTemplate(GAMEPLAY_ATTRIBUTE_KEY_RACE, 0, 0);
    if (!instanceObj.Template()) {
        unsigned int parentKey = instanceObj.GetParent();
        while (parentKey) {
            Attrib::Gen::gameplay parent(parentKey, 0, 0);
            if (parent.GetCollection() == raceTemplate.GetCollection())
                return true;
            parentKey = parent.GetParent();
        }
    }
    return false;
}

bool GRaceDatabase::CollectionIsRaceBin(Attrib::Gen::gameplay& instanceObj)
{
    unsigned int parentKey = instanceObj.GetParent();
    Attrib::Gen::gameplay binTemplate(GAMEPLAY_ATTRIBUTE_KEY_RACE_BIN, 0, 0);
    Attrib::Gen::gameplay parent(parentKey, 0, 0);
    if (parent.GetCollection() == binTemplate.GetCollection())
        return true;
    return false;
}

unsigned int GRaceDatabase::StoreBinList(GRaceBin* list)
{
    unsigned int count = 0;
    unsigned int key = mGameplayClass->GetFirstCollection();
    while (key) {
        Attrib::Gen::gameplay object(key, 0, 0);
        if (CollectionIsRaceBin(object)) {
            if (list)
                new (&list[count]) GRaceBin(key);
            ++count;
        }
        key = mGameplayClass->GetNextCollection(key);
    }
    return count;
}

unsigned int GRaceDatabase::StoreRaceList(GRaceParameters* list)
{
    unsigned int count = 0;
    unsigned int key = mGameplayClass->GetFirstCollection();
    while (key) {
        Attrib::Gen::gameplay object(key, 0, 0);
        if (CollectionIsRaceActivity(object)) {
            if (list)
                new (&list[count]) GRaceParameters(key, &mRaceIndex[count]);
            ++count;
        }
        key = mGameplayClass->GetNextCollection(key);
    }
    return count;
}

void GRaceDatabase::BuildRaceList()
{
    mRaceCountStatic = StoreRaceList(0);
    mRaceCountDynamic = 0;
    const unsigned int indexSize = mRaceCountStatic * sizeof(GRaceIndexData);
    mRaceIndex = static_cast<GRaceIndexData*>(bMalloc(indexSize, 0));
    const unsigned int parameterSize = mRaceCountStatic * sizeof(GRaceParameters);
    mRaceParameters = static_cast<GRaceParameters*>(bMalloc(parameterSize, 0));
    for (unsigned int index = 0; index < 4; ++index)
        mRaceCustom[index] = 0;
    StoreRaceList(mRaceParameters);
}

void GRaceDatabase::BuildBinList()
{
    mBinCount = StoreBinList(0);
    mBins = static_cast<GRaceBin*>(::operator new[](mBinCount * sizeof(GRaceBin)));
    StoreBinList(mBins);
}

void GRaceDatabase::BuildScoreList()
{
    mRaceScoreInfo = static_cast<GRaceSaveInfo*>(bMalloc(mRaceCountStatic * sizeof(GRaceSaveInfo), B_MEMORY_ALIGN_32));
    ClearRaceScores();
}

GRaceDatabase::GRaceDatabase()
{
    mRaceCountStatic = 0;
    mRaceCountDynamic = 0;
    mRaceIndex = 0;
    mRaceParameters = 0;
    mBinCount = 0;
    mBins = 0;
    mGameplayClass = Attrib::Database::Get()->GetClass(Attrib::Gen::gameplay::ClassKey());
    mStartupRace = 0;
    mStartupRaceContext = static_cast<GRace::Context>(0);
    mRaceScoreInfo = 0;
    BuildBinList();
    BuildRaceList();
    BuildScoreList();
}

void GRaceDatabase::Init()
{
    mObj = new ("GRaceDatabase", 0) GRaceDatabase;
}

void GRaceDatabase::ClearRaceScores()
{
    if (!mRaceScoreInfo)
        return;
    memset(mRaceScoreInfo, 0, mRaceCountStatic * sizeof(GRaceSaveInfo));
    for (unsigned int index = 0; index < mRaceCountStatic; ++index) {
        GRaceParameters* race = &mRaceParameters[index];
        if (race->GetIsDDayRace())
            continue;
        bool quickRace = race->GetInitiallyUnlockedQuickRace();
        bool online = race->GetInitiallyUnlockedOnline();
        bool challenge = race->GetInitiallyUnlockedChallenge();
        if (race->GetIsBossRace())
            challenge = false;
        if (quickRace || online || challenge) {
            GRaceSaveInfo* score = GetScoreInfo(race->GetEventHash());
            if (quickRace || challenge)
                score->mFlags |= kUnlocked_QuickRace;
            if (online)
                score->mFlags |= kUnlocked_Online;
        }
    }
}

GRaceParameters::GRaceParameters(unsigned int collectionKey, GRaceIndexData* index)
{
    mIndex = 0;
    mRaceRecord = new Attrib::Gen::gameplay(collectionKey, 0, 0);
    mParentVault = 0;
    mChildVault = 0;
    GenerateIndex(index);
    mIndex = index;
    const char* vaultName = mRaceRecord->gameplayvault();
    if (vaultName) {
        mChildVault = GManager::Get().FindVault(vaultName);
        mRaceRecord->Num_Children();
    }
    mParentVault = GManager::Get().FindVaultContaining(mRaceRecord->GetCollection());
}

GRaceBin::GRaceBin(unsigned int collectionKey)
    : mBinRecord(collectionKey, 0, 0), mChildVault(0)
{
    std::memset(&mStats, 0, sizeof(mStats));
    const char* vaultName = mBinRecord.gameplayvault();
    if (vaultName) {
        mChildVault = GManager::Get().FindVault(vaultName);
        mChildVault->mFlags |= 2u;
    }
}

unsigned int GRaceBin::GetBossRaceHash(unsigned int index) const
{
    GRaceParameters* race = GRaceDatabase::Get().GetRaceFromKey(mBinRecord.BossRaces(index));
    return race ? race->GetEventHash() : 0;
}

unsigned int GRaceBin::GetWorldRaceHash(unsigned int index) const
{
    GRaceParameters* race = GRaceDatabase::Get().GetRaceFromKey(mBinRecord.WorldRaces(index));
    return race ? race->GetEventHash() : 0;
}

unsigned int GRaceBin::GetJumpRaceHash(unsigned int index) const
{
    GRaceParameters* race = GRaceDatabase::Get().GetRaceFromKey(mBinRecord.JumpRaces(index));
    return race ? race->GetEventHash() : 0;
}

bool GRaceParameters::GetIsAvailable(GRace::Context context) const
{

    typedef bool (GRaceDatabase::*RaceQuery)(unsigned int);
    const RaceQuery IsQuickRaceUnlocked = &GRaceDatabase::IsQuickRaceUnlocked;
    const RaceQuery IsOnlineRaceUnlocked = &GRaceDatabase::IsOnlineRaceUnlocked;
    const RaceQuery IsCareerRaceUnlocked = &GRaceDatabase::IsCareerRaceUnlocked;
    const RaceQuery IsCareerRaceComplete = &GRaceDatabase::IsCareerRaceComplete;

    if (UnlockAllThings)
        return true;
    switch (context) {
    case GRace::kRaceContext_QuickRace:
        if (GetNeverInQuickRace())
            return false;
        return (GRaceDatabase::Get().*IsQuickRaceUnlocked)(GetEventHash());
    case GRace::kRaceContext_Online:
        return (GRaceDatabase::Get().*IsOnlineRaceUnlocked)(GetEventHash());
    case GRace::kRaceContext_Career:
        return (GRaceDatabase::Get().*IsCareerRaceUnlocked)(GetEventHash()) &&
               !(GRaceDatabase::Get().*IsCareerRaceComplete)(GetEventHash());
    default:
        return false;
    }
}

void GRaceCustom::SetReversed(bool isReverseDir)
{
    mReversed = isReverseDir;
}

void GRaceCustom::SetNumOpponents(int numOpponents)
{
    mNumOpponents = numOpponents;
}

GRaceCustom::~GRaceCustom()
{
    if (mRaceActivity) {
        delete mRaceActivity;
        mRaceActivity = 0;
    }
}

void GRaceCustom::SetPositionalKnockout(bool enabled, int knockoutsPerLap)
{
    if (!enabled) knockoutsPerLap = 0;
    SetAttribute(GAMEPLAY_ATTRIBUTE_KEY_KNOCKOUTS_PER_LAP, knockoutsPerLap, 0);
}

void GRaceCustom::SetTimedKnockout(bool enabled, float secondsBehindLeader)
{
    if (!enabled) secondsBehindLeader = 0.0f;
    SetAttribute(GAMEPLAY_ATTRIBUTE_KEY_KNOCKOUT_TIME, secondsBehindLeader, 0);
}

void GRaceCustom::SetNumLaps(int numLaps)
{
    SetAttribute(GAMEPLAY_ATTRIBUTE_KEY_NUM_LAPS, numLaps, 0);
}

void GRaceCustom::SetBustedLives(int bustedLives)
{
    SetAttribute(GAMEPLAY_ATTRIBUTE_KEY_BUSTED_LIVES, bustedLives, 0);
}

void GRaceCustom::SetCatchUp(bool catchUpEnabled)
{
    SetAttribute(GAMEPLAY_ATTRIBUTE_KEY_CATCH_UP, catchUpEnabled, 0);
}

void GRaceCustom::SetCopsEnabled(bool copsEnabled)
{
    SetAttribute(GAMEPLAY_ATTRIBUTE_KEY_COPS_IN_RACE, copsEnabled, 0);
}

void GRaceCustom::SetTrafficDensity(int density)
{
    if (density < 0) density = 0;
    else if (density > 100) density = 100;
    SetAttribute(GAMEPLAY_ATTRIBUTE_KEY_TRAFFIC_LEVEL, density, 0);
}

void GRaceCustom::SetDifficulty(GRace::Difficulty difficulty)
{
    int value;
    switch (static_cast<int>(difficulty))
    {
    case 0: value = 33; break;
    case 1: value = 66; break;
    case 2: value = 100; break;
    default: value = 0; break;
    }
    SetAttribute(GAMEPLAY_ATTRIBUTE_KEY_DIFFICULTY_LEVEL, value, 0);
}

GActivity* GRaceCustom::GetRaceActivity() const
{
    return mRaceActivity;
}

void GRaceCustom::GetCheckpointPosition(unsigned int index, UMath::Vector3& pos) const
{
    if (mReversed) index = GetNumCheckpoints() - index - 1;
    GRaceParameters::GetCheckpointPosition(index, pos);
}

void GRaceCustom::GetCheckpointDirection(unsigned int index, UMath::Vector3& dir) const
{
    if (mReversed) index = GetNumCheckpoints() - index - 1;
    UMath::Vector3 direction = UMath::Vector3::kZero;
    unsigned int key = mRaceRecord->Checkpoints(index);
    if (key)
    {
        Attrib::Gen::gameplay checkpoint(key, 0, 0);
        ExtractDirection(checkpoint, direction, mReversed ? 180.0f : 0.0f);
    }
    dir = direction;
}

GRaceCustom* GRaceDatabase::AllocCustomRace(GRaceParameters* parms)
{
    if (!parms) return 0;
    parms->BlockUntilLoaded();
    unsigned int index = mRaceCountDynamic++;
    mRaceCustom[index] = new GRaceCustom(*parms);
    return mRaceCustom[index];
}

float GRaceDatabase::GetBestTime(unsigned int eventHash)
{
    GRaceSaveInfo* score = GetScoreInfo(eventHash);
    if (score->mFlags & 3u)
        return score->mHighScores.mBestTime;
    return 0.0f;
}

float GRaceDatabase::GetBestSpeed(unsigned int eventHash)
{
    GRaceSaveInfo* score = GetScoreInfo(eventHash);
    if (score->mFlags & 3u)
        return score->mHighScores.mBestSpeed;
    return 0.0f;
}

unsigned int GRaceDatabase::GetBestCheckPoints(unsigned int eventHash)
{
    GRaceSaveInfo* score = GetScoreInfo(eventHash);
    if (score->mFlags & 3u)
        return score->mHighScores.mBestPoints;
    return 0u;
}

float GRaceDatabase::GetBestCash(unsigned int eventHash)
{
    GRaceSaveInfo* score = GetScoreInfo(eventHash);
    if (score->mFlags & 3u)
        return score->mHighScores.mBestCash;
    return 0.0f;
}

float GRaceParameters::GetMaxHeatLevel() const
{
    EnsureLoaded();
    return mRaceRecord->MaxHeatLevel();
}

float GRaceParameters::GetMaxRaceHeatLevel() const
{
    EnsureLoaded();
    return mRaceRecord->MaxHeatLevel();
}

const char* GRaceDatabase::GetNextDDayRace()
{
    for (unsigned int index = 0; index < 5; ++index) {
        unsigned int hash = Attrib::StringHash32(sDDayRaces[index]);
        GRaceParameters* race = GetRaceFromHash(hash);
        GRaceSaveInfo* score = GetScoreInfo(race->GetEventHash());
        if ((score->mFlags & kCompleted_ContextCareer) == 0)
            return sDDayRaces[index];
    }
    return 0;
}

template<class T>
void GRaceCustom::SetAttribute(unsigned int key, const T& value, unsigned int index)
{
    mRaceRecord->Add(key, 1);
    Attrib::Attribute attribute = mRaceRecord->Get(key);
    void* pointer = attribute.mDataPointer;
    if (pointer) {
        if (index != 0)
            pointer = 0;
    } else {
        pointer = attribute.GetInternalPointer(index);
    }
    if (pointer)
        *static_cast<T*>(pointer) = value;
}

void GRaceBin::EnableBarriers()
{
    for (unsigned int onBarrier=0;onBarrier<GetBarrierCount();++onBarrier)
    {
        const char* barrierName=GetBarrierName(onBarrier);
        EnableBarrierSceneryGroup(barrierName,GetBarrierIsFlipped(onBarrier));
    }
    WCollisionAssets::Get().SetExclusionFlags();
    WRoadNetwork::Get().ResolveBarriers();
}

void GRaceParameters::GetBoundingBox(UMath::Vector2& topLeft,UMath::Vector2& botRight) const
{
    if (mIndex)
    {
        topLeft.x=mIndex->mMapX1*0.0039215688593685626983642578125f;
        topLeft.y=mIndex->mMapY1*0.0039215688593685626983642578125f;
        botRight.x=mIndex->mMapX2*0.0039215688593685626983642578125f;
        botRight.y=mIndex->mMapY2*0.0039215688593685626983642578125f;
        return;
    }
    EnsureLoaded();
    UMath::Vector3 pos;
    GetStartPosition(pos);
    float x1=pos.z, x2=pos.z;
    float y1=-pos.x, y2=-pos.x;
    if (HasFinishLine())
    {
        GetFinishPosition(pos);
        x1 = (std::min)(x1, pos.z);
        x2 = (std::max)(x2, pos.z);
        y1 = (std::min)(y1, -pos.x);
        y2 = (std::max)(y2, -pos.x);
    }
    for (unsigned int onCheck=0;onCheck<GetNumCheckpoints();++onCheck)
    {
        GetCheckpointPosition(onCheck,pos);
        x1 = (std::min)(x1, pos.z);
        x2 = (std::max)(x2, pos.z);
        y1 = (std::min)(y1, -pos.x);
        y2 = (std::max)(y2, -pos.x);
    }
    TrackInfo* trackInfo=TrackInfo::GetTrackInfo(2000);
    bVector2 topLeftWorld(x1, y1);
    bVector2 botRightWorld(x2, y2);
    bVector2 topLeftMap,botRightMap;
    Minimap::ConvertPos(topLeftWorld,topLeftMap,trackInfo);
    Minimap::ConvertPos(botRightWorld,botRightMap,trackInfo);
    topLeft.x=topLeftMap.x;
    topLeft.y=topLeftMap.y;
    botRight.x=botRightMap.x;
    botRight.y=botRightMap.y;
}

void GRaceBin::DisableBarriers()
{
    RedoTopologyAndSceneryGroups();
    WRoadNetwork::Get().ResetBarriers();
    WRoadNetwork::Get().ResetRaceSegments();
}

#pragma optimize("y", off)
void GRaceBin::RefreshProgress()
{
    int numRaces = 0;
    int numChallenges = 0;
    for (unsigned int onRace = 0; onRace < GetWorldRaceCount(); ++onRace) {
        const unsigned int nativeRaceHash = GetWorldRaceHash(onRace);
        if (GRaceDatabase::Get().IsCareerRaceComplete(nativeRaceHash))
            numRaces = static_cast<int>(static_cast<unsigned int>(numRaces) + 1u);
    }
    GMilestone* binMilestone = GManager::Get().GetFirstMilestone(false, GetBinNumber());
    while (binMilestone) {
        if (binMilestone->GetIsAwarded())
            numChallenges = static_cast<int>(static_cast<unsigned int>(numChallenges) + 1u);
        binMilestone = GManager::Get().GetNextMilestone(binMilestone, false, GetBinNumber());
    }
    GSpeedTrap* binSpeedTrap = GManager::Get().GetFirstSpeedTrap(false, GetBinNumber());
    while (binSpeedTrap) {
        if (binSpeedTrap->GetIsCompleted())
            numChallenges = static_cast<int>(static_cast<unsigned int>(numChallenges) + 1u);
        binSpeedTrap = GManager::Get().GetNextSpeedTrap(binSpeedTrap, false, GetBinNumber());
    }
    SetCompletedChallenges(numChallenges);
    SetRacesWon(numRaces);
}
#pragma optimize("", on)

void GRaceDatabase::UpdateRaceScore(bool setComplete)
{
    GRaceParameters* nativeRaceParameters = GRaceStatus::Get().GetRaceParameters();
    const unsigned int eventHash = nativeRaceParameters->GetEventHash();
    GRacerInfo* racerInfo = GRaceStatus::Get().GetWinningPlayerInfo();
    if (!racerInfo) return;
    GRaceSaveInfo* saveInfo = GetScoreInfo(eventHash);
    const float nativeTopSpeed = racerInfo->GetTopSpeed();
    const long double nativePriorTop = static_cast<float>(saveInfo->mTopSpeed);
    float result = nativeTopSpeed > nativePriorTop ? nativeTopSpeed : static_cast<float>(nativePriorTop);
    saveInfo->mTopSpeed = udecfix16(result);
    const float nativePriorAverage = static_cast<float>(saveInfo->mAverageSpeed);
    const long double nativeAverage = racerInfo->CalcAverageSpeed();
    result = nativeAverage > nativePriorAverage ? static_cast<float>(nativeAverage) : nativePriorAverage;
    saveInfo->mAverageSpeed = udecfix16(result);
    switch (static_cast<int>(nativeRaceParameters->GetRaceType())) {
    case 1:
    case 3:
        if (!(saveInfo->mFlags & 3u) ||
            GRaceStatus::Get().GetBestLapTime(racerInfo->GetIndex()) < saveInfo->mHighScores.mBestTime)
            saveInfo->mHighScores.mBestTime = GRaceStatus::Get().GetBestLapTime(racerInfo->GetIndex());
        break;
    case 0:
    case 2:
    case 4:
    case 9:
    case 10:
        if (!(saveInfo->mFlags & 3u) || racerInfo->GetRaceTime() < saveInfo->mHighScores.mBestTime)
            saveInfo->mHighScores.mBestTime = racerInfo->GetRaceTime();
        break;
    case 5:
        if (!(saveInfo->mFlags & 3u) || racerInfo->GetPointTotal() > saveInfo->mHighScores.mBestSpeed)
            saveInfo->mHighScores.mBestSpeed = racerInfo->GetPointTotal();
        break;
    case 6: {
        const unsigned int score = static_cast<unsigned int>(static_cast<long long>(racerInfo->GetPointTotal()));
        if (!(saveInfo->mFlags & 3u) || score > saveInfo->mHighScores.mBestPoints)
            saveInfo->mHighScores.mBestPoints = score;
        break;
    }
    case 7:
        if (!(saveInfo->mFlags & 3u) || racerInfo->GetPointTotal() > saveInfo->mHighScores.mBestCash)
            saveInfo->mHighScores.mBestCash = racerInfo->GetPointTotal();
        break;
    default:
        break;
    }
    if (setComplete) {
        if (static_cast<int>(GRaceStatus::Get().GetRaceContext()) == 2)
            saveInfo->mFlags |= kCompleted_ContextCareer;
        else saveInfo->mFlags |= kCompleted_ContextQuickRace;
        RefreshBinProgress();
    }
}

GRaceCustom::GRaceCustom(const GRaceParameters& other)
    : GRaceParameters(other.GetCollectionKey(), 0), mRaceActivity(0),
      mNumOpponents(0), mReversed(false), mFreedByOwner(false),
      mNativeForceHeatOverride(-1)
{
    const unsigned int nativeCollectionKey = mRaceRecord->GenerateUniqueKey("GRaceCustom", true);
    mRaceRecord->Modify(nativeCollectionKey, 0);
    const unsigned int nativeParentKey = other.GetGameplayObj()->GetCollection();
    mRaceRecord->SetParent(nativeParentKey);
    mNumOpponents = mRaceRecord->Num_Opponents();
}

bool GRaceParameters::PcUsesArrestSpeechCellCallRule() const
{
    EnsureLoaded();
    return mRaceRecord->PcReadArrestSpeechFlag();
}

bool GRaceParameters::PcIsCollectorsEditionRace() const
{
    if (mIndex)
        return (mIndex->mFlags & RACE_INDEX_FLAG_COLLECTORS_EDITION) ? true : false;
    EnsureLoaded();
    const void* value=mRaceRecord->GetAttributePointer(GAMEPLAY_SYMBOL_COLLECTORS_EDITION_ONLY,0);
    if (!value) value=Attrib::DefaultDataArea(1);
    return *static_cast<const bool*>(value);
}

extern "C" void MATRIX4_multyrot(const UMath::Matrix4* m4, float angle, UMath::Matrix4* resultm);

void GRaceParameters::ExtractDirection(Attrib::Gen::gameplay& collection, UMath::Vector3& dir, float rotate) const
{
    UMath::Matrix4 transform = UMath::Matrix4::kIdentity;
    UMath::Vector3 direction;
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 1.0f;
    const float angle = static_cast<float>(((rotate) + collection.Rotation()) * -0.00277777784503996372222900390625f);
    MATRIX4_multyrot(&transform, angle, &transform);
    PcRotateVector3ByMatrix4(direction, transform, direction);
    dir = direction;
}

struct GObjectBlock
{
    GVault* mVault;
    unsigned char* mObjectBuffer;
    unsigned int mObjectCount[6];
    unsigned int mObjectSize[6];
    GRuntimeInstance* mObjectList[6];
    GObjectBlock(GVault* vault, unsigned char* buffer);
    ~GObjectBlock();
    void Initialize(unsigned int bufferSize);
    static unsigned int CalcSpaceRequired(GVault* vault, unsigned int* outObjCount);
    static bool CollectionIsInstanceOfTemplate(Attrib::Gen::gameplay& instanceObj, Attrib::Gen::gameplay& templateObj);
    static unsigned int CalcNumConnections(unsigned int collectionKey);
    template<class T> unsigned int CreateObjects(GVault* vault, unsigned char* buffer);
    template<class T> void DeleteObjects();
};

void GRaceCustom::CreateRaceActivity()
{
    if (mReversed)
    {
        if (GetCanBeReversed())
        {
            const GCollectionKey reverseStart = mRaceRecord->racestartReverse();
            const GCollectionKey reverseFinish = mRaceRecord->racefinishReverse();
            mRaceRecord->Set_racestart(reverseStart);
            mRaceRecord->Set_racefinish(reverseFinish);
        }
        else
        {
            mReversed = false;
        }
    }
    if (mParentVault && !(mParentVault->mVault != 0))
        GManager::Get().LoadVaultSync(mParentVault);
    if (mChildVault && !(mChildVault->mVault != 0))
        GManager::Get().LoadVaultSync(mChildVault);
    unsigned int originalCount = mRaceRecord->Num_Opponents();
    bool replaceBossOpponents = false;
    if (GRaceStatus::Get().GetRaceContext() != static_cast<GRace::Context>(2) && GetIsBossRace())
    {
        replaceBossOpponents = true;
        originalCount = 0;
    }
    if (mNumOpponents != originalCount)
    {
        unsigned int opponents[16];
        unsigned int copiedCount = 0;
        if (!replaceBossOpponents)
        {
            copiedCount = mRaceRecord->Num_Opponents();
            for (unsigned int index = 0; index < copiedCount; ++index)
                opponents[index] = mRaceRecord->Opponents(index);
        }
        const unsigned int wantedCount = mNumOpponents;
        if (wantedCount > copiedCount)
        {
            if (copiedCount == 0)
            {
                for (unsigned int index = 0; index < wantedCount; ++index)
                    opponents[index] = GAMEPLAY_ATTRIBUTE_KEY_CHARACTER_SMART;
            }
            else
            {
                for (unsigned int index = copiedCount; index < mNumOpponents; ++index)
                    opponents[index] = opponents[index % copiedCount];
            }
        }
        mRaceRecord->Add(GAMEPLAY_ATTRIBUTE_KEY_OPPONENTS, wantedCount);
        Attrib::Attribute attribute = mRaceRecord->Get(GAMEPLAY_ATTRIBUTE_KEY_OPPONENTS);
        for (unsigned int index = 0; index < mNumOpponents; ++index)
        {
            const unsigned int opponent = opponents[index];
            void* pointer = attribute.mDataPointer;
            if (pointer)
            {
                if (index != 0)
                    pointer = 0;
            }
            else
            {
                pointer = attribute.GetInternalPointer(index);
            }
            if (pointer)
                *static_cast<unsigned int*>(pointer) = opponent;
        }
    }
    const int forceHeat = mNativeForceHeatOverride;
    if (forceHeat != -1)
    {
        if (forceHeat == 0)
            SetAttribute(GAMEPLAY_ATTRIBUTE_KEY_COPS_IN_RACE, false, 0);
        else
            SetAttribute(GAMEPLAY_ATTRIBUTE_KEY_FORCE_HEAT_LEVEL, forceHeat, 0);
    }
    mRaceActivity = new GActivity(mRaceRecord->GetCollection());
    const unsigned int connections = GObjectBlock::CalcNumConnections(mRaceRecord->GetCollection());
    mRaceActivity->AllocateConnectionBuffer(connections);
}

void GRaceParameters::GenerateIndex(GRaceIndexData* index)
{
    if (!index)
        return;
    index->mKey = GetCollectionKey();
    index->mRaceHash = GetEventHash();
    index->mLocalizationTag = static_cast<short>(GetLocalizationTag());
    index->mLength = GetRaceLengthMeters();
    index->mRivalBest = udecfix16(GetRivalBestTime());
    const decimal16 reputation(static_cast<float>(GetReputation()));
    index->mReputation = reputation;
    const decimal16 cash(GetCashValue());
    index->mCash = cash;
    index->mChallengeType = GetChallengeType();
    const decimal16 challengeGoal(GetChallengeGoal());
    index->mChallengeGoal = challengeGoal;
    index->mNumLaps = static_cast<unsigned char>(GetNumLaps());
    index->mCopDensity = static_cast<signed char>(GetCopDensity());
    index->mRaceType = static_cast<signed char>(GetRaceType());
    index->mRegion = static_cast<unsigned char>(GetRegion());
    index->mFlags = 0;
    index->mFlags |= GetInitiallyUnlockedQuickRace() ? RACE_INDEX_FLAG_QUICK_RACE_UNLOCKED : 0u;
    index->mFlags |= GetInitiallyUnlockedOnline() ? RACE_INDEX_FLAG_ONLINE_UNLOCKED : 0u;
    index->mFlags |= GetInitiallyUnlockedChallenge() ? RACE_INDEX_FLAG_CHALLENGE_UNLOCKED : 0u;
    index->mFlags |= GetCanBeReversed() ? RACE_INDEX_FLAG_REVERSIBLE : 0u;
    index->mFlags |= GetIsDDayRace() ? RACE_INDEX_FLAG_D_DAY : 0u;
    index->mFlags |= GetIsBossRace() ? RACE_INDEX_FLAG_BOSS : 0u;
    index->mFlags |= GetIsMarkerRace() ? RACE_INDEX_FLAG_MARKER : 0u;
    index->mFlags |= GetIsPursuitRace() ? RACE_INDEX_FLAG_PURSUIT : 0u;
    index->mFlags |= GetIsLoopingRace() ? RACE_INDEX_FLAG_LOOPING : 0u;
    index->mFlags |= GetRankPlayersByPoints() ? RACE_INDEX_FLAG_RANK_BY_POINTS : 0u;
    index->mFlags |= GetRankPlayersByDistance() ? RACE_INDEX_FLAG_RANK_BY_DISTANCE : 0u;
    index->mFlags |= GetCopsEnabled() ? RACE_INDEX_FLAG_COPS_ENABLED : 0u;
    index->mFlags |= GetScriptedCopsInRace() ? RACE_INDEX_FLAG_SCRIPTED_COPS : 0u;
    index->mFlags |= GetTimeOfDay() > 0.8f ? RACE_INDEX_FLAG_NIGHT : 0u;
    index->mFlags |= GetNeverInQuickRace() ? RACE_INDEX_FLAG_NEVER_IN_QUICK_RACE : 0u;
    index->mFlags |= GetIsChallengeSeriesRace() ? RACE_INDEX_FLAG_CHALLENGE_SERIES : 0u;
    index->mFlags |= PcIsCollectorsEditionRace() ? RACE_INDEX_FLAG_COLLECTORS_EDITION : 0u;
    if (GetTimeOfDay() >= 0.8f)
        index->mFlags |= RACE_INDEX_FLAG_NIGHT;
    else if (GetTimeOfDay() >= 0.0f)
        index->mFlags |= RACE_INDEX_FLAG_DAY;
    std::memset(index->mEventID, 0, sizeof(index->mEventID));
    bSafeStrCpy(index->mEventID, GetEventID(), sizeof(index->mEventID));
    UMath::Vector2 topLeft;
    UMath::Vector2 botRight;
    GetBoundingBox(topLeft, botRight);
    index->mMapX1 = static_cast<unsigned char>(static_cast<long long>(static_cast<float>(topLeft.x) * 255.0f));
    index->mMapY1 = static_cast<unsigned char>(static_cast<long long>(static_cast<float>(topLeft.y) * 255.0f));
    index->mMapX2 = static_cast<unsigned char>(static_cast<long long>(static_cast<float>(botRight.x) * 255.0f));
    index->mMapY2 = static_cast<unsigned char>(static_cast<long long>(static_cast<float>(botRight.y) * 255.0f));
}

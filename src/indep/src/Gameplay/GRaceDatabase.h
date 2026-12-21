#pragma once
#include "../Generated/attribsys/classes/gameplay.h"
#include "../Misc/PackedDecimal.h"
#include "../../libs/support/utility/FastMem.h"

class GActivity;
class GMarker;
class GCharacter;
class GVault;
namespace GRace {
enum Context { kRaceContext_QuickRace=0,kRaceContext_Online=1,kRaceContext_Career=2,kRaceContext_Count=3 };
enum Type; enum Region; enum Difficulty; enum CopDensity;
static_assert(sizeof(Type) == 4 && sizeof(Region) == 4, "Race type widths");
static_assert(sizeof(Context) == 4 && sizeof(Difficulty) == 4 && sizeof(CopDensity) == 4, "Race option widths");
}

// PC index layout differs from PS2: the event string starts at +4, the
// challenge goal is decimal16 at +0xE, and flags occupy 32 bits at +0x18.
struct GRaceIndexData
{
    unsigned int mKey;
    char mEventID[10];
    decimal16 mChallengeGoal;
    unsigned int mChallengeType;
    unsigned int mRaceHash;
    unsigned int mFlags;
    float mLength;
    short mLocalizationTag;
    decimal16 mCash;
    decimal16 mReputation;
    udecfix16 mRivalBest;
    unsigned char mNumLaps;
    unsigned char mRegion;
    signed char mCopDensity;
    signed char mRaceType;
    unsigned char mMapX1, mMapY1, mMapX2, mMapY2;
};

typedef union
{
    float mBestTime;
    float mBestCash;
    unsigned int mBestPoints;
    float mBestSpeed;
} GHighScoresUnion;

struct GRaceSaveInfo
{
    unsigned int mRaceHash;
    unsigned int mFlags;
    GHighScoresUnion mHighScores;
    udecfix16 mTopSpeed;
    udecfix16 mAverageSpeed;
};

class GRaceDatabase;
class GRaceCustom;

class GRaceParameters
{
public:
    float GetRaceLengthMeters() const;
    void GetBoundingBox(UMath::Vector2&,UMath::Vector2&) const;
    int GetReputation() const;
    float GetCashValue() const;
    int GetLocalizationTag() const;
    int GetNumLaps() const;
    const char* GetEventID() const;
    float GetRivalBestTime() const;
    float GetChallengeGoal() const;
    bool GetIsDDayRace() const;
    bool GetIsBossRace() const;
    bool GetIsMarkerRace() const;
    bool GetIsPursuitRace() const;
    bool PcUsesArrestSpeechCellCallRule() const;
    bool GetIsLoopingRace() const;
    bool GetRankPlayersByPoints() const;
    bool GetRankPlayersByDistance() const;
    bool GetCopsEnabled() const;
    bool GetScriptedCopsInRace() const;
    bool GetNeverInQuickRace() const;
    bool GetIsChallengeSeriesRace() const;
    bool PcIsCollectorsEditionRace() const;
    float GetTimeLimit() const;
    bool GetNoPostRaceScreen() const;
    bool GetUseWorldHeatInRace() const;
    float GetForceHeatLevel() const;
    float GetInitialPlayerSpeed() const;
    bool GetIsRollingStart() const;
    const char* GetPlayerCarType() const;
    float GetPlayerCarPerformance() const;
    int GetBustedLives() const;
    int GetKnockoutsPerLap() const;
    float GetTimedKnockout() const;
    bool GetCatchUp() const;
    bool GetCatchUpOverride() const;
    const char* GetCatchUpSkill() const;
    const char* GetCatchUpSpread() const;
    float GetCatchUpIntegral() const;
    float GetCatchUpDerivative() const;
    bool GetPhotofinish() const;
    bool GetCheckpointsVisible() const;
    const char* GetTrafficPattern() const;
    const char* GetPhotoFinishCamera() const;
    const char* GetPhotoFinishTexture() const;
    float GetTimeOfDay() const;
    float GetStartTime() const;
    float GetStartPercent() const;
    const char* GetSpeedTrapCamera() const;
    int GetTrafficDensity() const;
    unsigned int GetNumCheckpoints() const;
    unsigned int GetNumShortcuts() const;
    unsigned int GetNumBarrierExemptions() const;
    unsigned int GetBarrierCount() const;
    GRace::Difficulty GetDifficulty() const;
    unsigned int GetChallengeType() const;
    unsigned int GetEventHash() const;
    unsigned int GetCollectionKey() const;
    Attrib::Gen::gameplay* GetGameplayObj() const;
    GVault* GetChildVault() const;
    GVault* GetParentVault() const;
    void BlockUntilLoaded();
    bool GetCanBeReversed() const;
    int GetNumOpponents() const;
    bool HasFinishLine() const;
    const char* GetBarrierName(unsigned int index) const;
    unsigned int GetBarrierHash(unsigned int index) const;
    bool GetBarrierIsFlipped(unsigned int index) const;
    GMarker* GetShortcut(unsigned int index) const;
    GMarker* GetBarrierExemption(unsigned int index) const;
    GCharacter* GetOpponentChar(unsigned int index) const;
    GActivity* GetActivity() const;
    void GetStartPosition(UMath::Vector3& result) const;
    void GetStartDirection(UMath::Vector3& result) const;
    void GetFinishPosition(UMath::Vector3& result) const;
    void GetFinishDirection(UMath::Vector3& result) const;
    virtual void GetCheckpointPosition(unsigned int index, UMath::Vector3& result) const;
    virtual void GetCheckpointDirection(unsigned int index, UMath::Vector3& result) const;
    GRace::CopDensity GetCopDensity() const;
    GRace::Type GetRaceType() const;
    GRace::Region GetRegion() const;
    bool GetIsAvailable(GRace::Context context) const;
    bool GetIsLoaded() const;
    float GetMaxHeatLevel() const;
    float GetMaxRaceHeatLevel() const;
protected:
    friend class GRaceDatabase;
    friend class GRaceStatus;
    inline int ReadLapCount() const;
    GRaceParameters(unsigned int key, GRaceIndexData* index);
    virtual ~GRaceParameters();
    bool GetInitiallyUnlockedQuickRace() const;
    bool GetInitiallyUnlockedOnline() const;
    bool GetInitiallyUnlockedChallenge() const;
    void EnsureLoaded() const;
    void ExtractPosition(Attrib::Gen::gameplay& object, UMath::Vector3& result) const;
    void NotifyParentVaultUnloading();
    void NotifyParentVaultLoaded();
    void GenerateIndex(GRaceIndexData* index);
    void ExtractDirection(Attrib::Gen::gameplay& object, UMath::Vector3& result, float rotation) const;
    GRaceIndexData* mIndex;
    Attrib::Gen::gameplay* mRaceRecord;
    GVault* mParentVault;
    GVault* mChildVault;
};

class GRaceBin
{
public:
    unsigned int GetCollectionKey() const;
    Attrib::Gen::gameplay* GetGameplayObj() const;
    GVault* GetChildVault() const;
    int GetBinNumber() const;
    int GetBossReputation() const;
    float GetBaseOpenWorldHeat() const;
    float GetMaxOpenWorldHeat() const;
    float GetScaleOpenWorldHeat() const;
    unsigned int GetBossKey() const;
    int GetRequiredBounty() const;
    int GetRequiredChallenges() const;
    int GetRequiredRaceWins() const;
    unsigned int GetBossRaceCount() const;
    unsigned int GetWorldRaceCount() const;
    unsigned int GetJumpRaceCount() const;
    unsigned int GetBaselineUnlockCount() const;
    unsigned int GetBarrierCount() const;
    unsigned int GetBaselineUnlock(unsigned int index) const;
    const char* GetBarrierName(unsigned int index) const;
    unsigned int GetBarrierHash(unsigned int index) const;
    bool GetBarrierIsFlipped(unsigned int index) const;
    int GetCompletedChallenges() const;
    int GetAwardedRaceWins() const;
    ~GRaceBin();
    unsigned int GetBossRaceHash(unsigned int index) const;
    unsigned int GetWorldRaceHash(unsigned int index) const;
    unsigned int GetJumpRaceHash(unsigned int index) const;
    void EnableBarriers();
    void DisableBarriers();
    void RefreshProgress();
protected:
    friend class GRaceDatabase;
    GRaceBin(unsigned int key);
    unsigned int Serialize(unsigned char* buffer);
    unsigned int Deserialize(unsigned char* buffer);
    void SetCompletedChallenges(int count);
    void SetRacesWon(int count);
    struct BinStats
    {
        unsigned short mChallengesCompleted;
        unsigned short mRacesWon;
    };
    Attrib::Gen::gameplay mBinRecord;
    GVault* mChildVault;
    BinStats mStats;
};

// PC retains a further signed DWORD at +0x20. Its original spelling is
// unavailable; the registered temporary field records the native -1 sentinel
// and ForceHeatLevel/CopsInRace override consumer, without claiming a PS2 field.
class GRaceCustom : public GRaceParameters
{
public:
    void GetCheckpointPosition(unsigned int index, UMath::Vector3& result) const ;
    void GetCheckpointDirection(unsigned int index, UMath::Vector3& result) const ;
    void SetNumLaps(int count);
    void SetBustedLives(int count);
    void SetPositionalKnockout(bool enabled, int count);
    void SetTimedKnockout(bool enabled, float time);
    void SetCopsEnabled(bool enabled);
    void SetCopDensity(GRace::CopDensity density)
    { mNativeForceHeatOverride = static_cast<int>(density); }
    void SetTrafficDensity(int density);
    void SetDifficulty(GRace::Difficulty difficulty);
    void SetReversed(bool reversed);
    void SetCatchUp(bool enabled);
    void SetNumOpponents(int count);
    void CreateRaceActivity();
    GActivity* GetRaceActivity() const;
private:
    friend class GRaceDatabase;
    GRaceCustom(const GRaceParameters& source);
    ~GRaceCustom() ;
    static void* operator new(size_t size);
    static void operator delete(void* memory, size_t size);
    void SetFreedByOwner();
    bool GetFreedByOwner();
    template<class T> void SetAttribute(unsigned int key, const T& value, unsigned int index);
    GActivity* mRaceActivity;
    unsigned int mNumOpponents;
    bool mReversed;
    bool mFreedByOwner;
    int mNativeForceHeatOverride;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(GRaceCustom) == 36, "PC custom-race layout");
#endif

class GRaceDatabase
{
public:
    enum ScoreFlags
    {
        kCompleted_ContextQuickRace = 1,
        kCompleted_ContextCareer = 2,
        kCompleted_ContextAny = 3,
        kUnlocked_QuickRace = 4,
        kUnlocked_Career = 8,
        kUnlocked_Online = 16
    };
    static GRaceDatabase& Get();
    static bool Exists();
    static void Init();
    static void Shutdown();
    unsigned int GetRaceCount();
    GRaceParameters* GetRaceParameters(unsigned int index);
    GRaceParameters* GetRaceFromActivity(GActivity* activity);
    GRaceParameters* GetRaceFromHash(unsigned int hash);
    GRaceParameters* GetRaceFromKey(unsigned int key);
    GRaceParameters* GetRaceFromName(const char* name);
    unsigned int SerializeBins(unsigned char* buffer);
    unsigned int DeserializeBins(unsigned char* buffer);
    unsigned int GetBinCount();
    GRaceBin* GetBin(unsigned int index);
    GRaceBin* GetBinNumber(int number);
    void RefreshBinProgress();
    GRaceCustom* AllocCustomRace(GRaceParameters* source);
    void FreeCustomRace(GRaceCustom* custom);
    void ClearStartupRace();
    void SetStartupRace(GRaceCustom* custom, GRace::Context context);
    GRaceCustom* GetStartupRace();
    GRace::Context GetStartupRaceContext();
    void NotifyVaultUnloading(GVault* vault);
    void NotifyVaultLoaded(GVault* vault);
    void UpdateRaceScore(bool completed);
    void ClearRaceScores();
    GRaceSaveInfo* GetScoreInfo();
    unsigned int GetScoreInfoCount();
    void LoadBestScores(GRaceSaveInfo* entries, unsigned int count);
    GRaceSaveInfo* GetScoreInfo(unsigned int hash);
    bool CheckRaceScoreFlags(unsigned int hash, ScoreFlags flags);
    bool IsCareerRaceComplete(unsigned int hash);
    bool IsQuickRaceComplete(unsigned int hash);
    bool IsCareerRaceUnlocked(unsigned int hash);
    bool IsQuickRaceUnlocked(unsigned int hash);
    bool IsOnlineRaceUnlocked(unsigned int hash);
    float GetBestTime(unsigned int hash);
    float GetBestSpeed(unsigned int hash);
    unsigned int GetBestCheckPoints(unsigned int hash);
    float GetBestCash(unsigned int hash);
    float GetTopSpeed(unsigned int hash);
    float GetAverageSpeed(unsigned int hash);
    const char* GetDDayStartRace() const;
    const char* GetDDayEndRace() const;
    const char* GetNextDDayRace();
    const char* GetFinalBossRace() const;
    const char* GetFinalEpicChaseRace() const;
    void ResetCareerCompleteFlag(unsigned int hash);
private:
    friend class GManager;
    GRaceDatabase();
    ~GRaceDatabase();
    void BuildBinList();
    unsigned int StoreBinList(GRaceBin* bins);
    void ReleaseBinList();
    void BuildRaceList();
    unsigned int StoreRaceList(GRaceParameters* races);
    void ReleaseRaceList();
    void DestroyCustomRace(GRaceCustom* custom);
    void FindInitialRaceUnlocks();
    void BuildScoreList();
    void ReleaseScoreList();
    bool CollectionIsRaceActivity(Attrib::Gen::gameplay& object);
    bool CollectionIsRaceBin(Attrib::Gen::gameplay& object);
    static GRaceDatabase* mObj;
    static const char sDDayRaces[5][8];
    unsigned int mRaceCountStatic;
    unsigned int mRaceCountDynamic;
    GRaceIndexData* mRaceIndex;
    GRaceParameters* mRaceParameters;
    GRaceCustom* mRaceCustom[4];
    unsigned int mBinCount;
    GRaceBin* mBins;
    const Attrib::Class* mGameplayClass;
    GRaceCustom* mStartupRace;
    GRace::Context mStartupRaceContext;
    unsigned int mNumInitialUnlocks;
    unsigned int* mInitialUnlockHash;
    GRaceSaveInfo* mRaceScoreInfo;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(GRaceSaveInfo) == 16, "PC race-score layout");
static_assert(sizeof(GRaceDatabase) == 64, "PC race-database layout");
static_assert(sizeof(GRaceIndexData) == 48, "PC race-index layout");
static_assert(sizeof(GRaceParameters) == 20, "PC race-parameter layout");
static_assert(sizeof(GRaceBin) == 28, "PC race-bin layout");
#endif

// R09 final connected source definitions.
inline void* GRaceCustom::operator new(size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}

inline void GRaceCustom::operator delete(void* memory, size_t size)
{
    if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
}

inline void GRaceCustom::SetFreedByOwner()
{
    mFreedByOwner = true;
}

inline bool GRaceCustom::GetFreedByOwner()
{
    return mFreedByOwner;
}

// R24 native effect and original own header definition scope.
inline GRaceDatabase& GRaceDatabase::Get()
{
    return *mObj;
}

inline bool GRaceDatabase::Exists()
{
    return mObj != 0;
}

inline GRaceSaveInfo* GRaceDatabase::GetScoreInfo()
{
    return mRaceScoreInfo;
}

inline unsigned int GRaceDatabase::GetScoreInfoCount()
{
    return mRaceCountStatic;
}

inline GRaceParameters* GRaceDatabase::GetRaceFromName(const char* nativeRaceName)
{
    return GetRaceFromHash(Attrib::StringHash32(nativeRaceName));
}

// R24 native effect and original own header definition scope.
#pragma inline_depth(0)
inline bool GRaceDatabase::IsCareerRaceComplete(unsigned int nativeEventHash)
{
    return CheckRaceScoreFlags(nativeEventHash, kCompleted_ContextCareer);
}
#pragma inline_depth()

// R24 native effect and original own header definition scope.
inline bool GRaceDatabase::IsQuickRaceComplete(unsigned int nativeEventHash)
{
    return CheckRaceScoreFlags(nativeEventHash, kCompleted_ContextQuickRace);
}

// R24 native effect and original own header definition scope.
#pragma inline_depth(0)
inline bool GRaceDatabase::IsCareerRaceUnlocked(unsigned int nativeEventHash)
{
    return CheckRaceScoreFlags(nativeEventHash, kUnlocked_Career);
}
#pragma inline_depth()

// R24 native effect and original own header definition scope.
#pragma inline_depth(0)
inline bool GRaceDatabase::IsQuickRaceUnlocked(unsigned int nativeEventHash)
{
    return CheckRaceScoreFlags(nativeEventHash, kUnlocked_QuickRace);
}
#pragma inline_depth()

// R24 native effect and original own header definition scope.
#pragma inline_depth(0)
inline bool GRaceDatabase::IsOnlineRaceUnlocked(unsigned int nativeEventHash)
{
    return CheckRaceScoreFlags(nativeEventHash, kUnlocked_Online);
}
#pragma inline_depth()

// R24 native effect and original own header definition scope.
inline const char* GRaceDatabase::GetDDayStartRace() const
{
    return "16.1.0";
}

// R24 native effect and original own header definition scope.
inline const char* GRaceDatabase::GetDDayEndRace() const
{
    return "16.2.1";
}

// R24 native effect and original own header definition scope.
inline const char* GRaceDatabase::GetFinalBossRace() const
{
    return "1.2.3";
}

inline unsigned int GRaceBin::GetCollectionKey() const
{
    return mBinRecord.GetCollection();
}

inline GVault* GRaceParameters::GetParentVault() const
{
    return mParentVault;
}

inline GVault* GRaceParameters::GetChildVault() const
{
    return mChildVault;
}

inline GRaceBin* GRaceDatabase::GetBin(unsigned int index)
{
    return &mBins[index];
}

inline GVault* GRaceBin::GetChildVault() const
{
    return mChildVault;
}

#pragma once
#include "../interfaces/simactivities/IVehicleCache.h"
#include "../../libs/support/utility/UStandard.h"
#include "GTimer.h"
#include "GIcon.h"
#include "GMilestone.h"

namespace Attrib { class Class; namespace Gen { class gameplay; } }
class GIcon;
class GRuntimeInstance;
class GCharacter;
class GActivity;
class ISimable; class IPlayer; class IPursuit; class IPerpetrator;
class GVault;
class TrackPositionMarker;
class GMilestone;
class GSpeedTrap;
struct AttribVaultPackImage;
class bFile;
struct _type_ID_AttribKeyList;
typedef UTL::Std::list<unsigned int, _type_ID_AttribKeyList> AttribKeyList;
struct _type_ID_GCharacterList;
struct _type_ID_StockCarMap;
struct _type_ID_MilestoneInfoMap;
struct _type_ID_ObjectStateMap;

struct ObjectStateBlockHeader
{
    unsigned int mKey;
    unsigned int mSize;
};

typedef UTL::Std::vector<GCharacter*, _type_ID_GCharacterList> GCharacterList;
typedef UTL::Std::map<unsigned int, ISimable*, _type_ID_StockCarMap> StockCarMap;
typedef UTL::Std::map<unsigned int, MilestoneTypeInfo, _type_ID_MilestoneInfoMap> MilestoneInfoMap;
typedef UTL::Std::map<unsigned int, ObjectStateBlockHeader*, _type_ID_ObjectStateMap> ObjectStateMap;

// Original members use the actual PC container layouts. Additional PC fields
// retain their separately recorded descriptive names; no size filler is used.
class GManager : public UTL::COM::Object, public IVehicleCache
{
    friend struct VehicleFamilyBindings;
    friend struct CopManagerBindings;
    friend float GMilestone::GetCurrentValue() const;
    // QuickGame::IsStateDone consumes and clears the pending-pursuit fields directly.
    friend class QuickGame;
public:
    const char* PcGetVehicleCacheName() const ;
    void ResetAllGameplayData();
    bool SaveGameplayData(unsigned char* buffer, unsigned int size);
    bool LoadGameplayData(unsigned char* buffer, unsigned int size);
    static GManager& Get() { return *mObj; }
    static bool Exists() { return mObj != 0; }
    static void Init(const char* packFileName);
    void InitializeRaceStreaming();
    static void Shutdown();
    void RefreshWorldParticleEffects();
    unsigned int GetRespawnMarker();
    void GetRespawnLocation(UMath::Vector3& startLoc,UMath::Vector3& initialVec);
    bool CalcMapCoordsForMarker(unsigned int markerKey,bVector2& outPos,float& outRotDeg);
    void SuspendAllActivities();
    void StartRaceFromInGame(unsigned int raceHash);
    bool WarpToMarker(unsigned int markerKey,bool startPursuit);
    void BeginGameplay();
    void EndGameplay();
    void NotifyPursuitStarted();
    void NotifyPursuitEnded(bool evaded);
    void Update(float);

    GRuntimeInstance* FindInstance(unsigned int key) const;
    GVault* FindVault(const char* name);
    GVault* FindVaultContaining(unsigned int key);
    void LoadVaultSync(GVault* vault);
    void RegisterInstance(GRuntimeInstance* instance);
    void UnregisterInstance(GRuntimeInstance* instance);
    unsigned int Get32BitCollectionKey(unsigned int key) const { return key >> mCollectionKeyShiftTo32; }
    unsigned int Get24BitAttributeKey(unsigned int key) const { return key >> mAttributeKeyShiftTo24; }
    bool SetTimer(const char* name, float duration);
    void KillTimer(const char* name);
    bool GetIsIconVisible(GIcon* icon);
    int GatherVisibleIcons(GIcon**,IPlayer*);
    GIcon* AllocIcon(GIcon::Type type, const UMath::Vector3& position,
                    float rotation, bool disposable);
    void FreeIcon(GIcon* icon);
    void FreeDisposableIcons(GIcon::Type type);
    void SpawnAllLoadedSectionIcons();
    void SpawnSectionIcons(int section);
    void UnspawnSectionIcons(int section);
    void UnspawnAllIcons();
    void FreeAllIcons();
    void HidePursuitBreakerIcon(const UMath::Vector3& position, float radius);
    bool GetAllowEngageEvents() const { return mAllowEngageEvents; }
    bool GetAllowMenuGates() const { return mAllowMenuGates; }
    bool GetAllowEngageSafehouse() const { return mAllowEngageSafehouse; }
    bool GetInGameplay() const;
    bool GetIsWarping() const;
    bool HasPendingWorldReload() const;
    void SetPendingWorldReloadRace(unsigned int raceHash);
    void ApplyPendingWorldReload();
    void SetFreeRoamStartMarker(unsigned int key) { mFreeRoamStartMarker = key; }
    void OverrideFreeRoamStartMarker(unsigned int key);
    void QueueFreeRoamPursuit(float minimum_heat);
    void TrackValue(const char* name, float value);
    void TrackValue(const char* name, int value);
    void IncValue(const char* name);
    void AddSMS(int);
    bool GetHasPendingSMS() const
    {
        if (mPendingSMS.empty()) return false;
    return const_cast<GManager*>(this)->CanPlaySMS();
    }
    float GetValue(const char* name);
    float GetValue(unsigned int key);
    float GetBestValue(const char* name);
    float GetBestValue(unsigned int key);
    bool GetIsBiggerValueBetter(unsigned int key);
    unsigned int GetNumBountySpawnMarkers() const;
    unsigned int GetBountySpawnMarker(unsigned int index) const;
    int GetBountySpawnMarkerTag(unsigned int index) const;
    bool GetHidingSpotFound(unsigned int index);
    void SetHidingSpotFound(unsigned int index, bool found);
    unsigned int GetNumSpeedTraps();
    GSpeedTrap* GetSpeedTrap(unsigned int index);
    void AttachCharacter(GCharacter* character);
    void DetachCharacter(GCharacter* character);
    void UnspawnAllCharacters();
    void ClearStockCars();
    void NotifyWorldService();
    void PcRunAutomaticActivities(bool freeRoam);
    void PcShowPursuitBreakerIcons(int section);
    void ReserveStockCar(const char* carName);
    void PreloadStockCarsForActivity(GActivity* activity);
    ISimable* GetStockCar(const char* carName);
    ISimable* PcTakeFallbackStockCar();
    void ReleaseStockCar(const char* carName,ISimable* stockCar);
    void PcPreloadStockCarsForInstance(GRuntimeInstance* instance,bool preload);
    int PushSMSToInbox();
    void RefreshTrackMarkerIcons();
    bool StockCarsLoaded();
    void EnableBinMilestones(unsigned int bin);
    GSpeedTrap* GetFirstSpeedTrap(bool activeOnly, unsigned int bin);
    GSpeedTrap* GetNextSpeedTrap(GSpeedTrap* trap, bool activeOnly, unsigned int bin);
    void EnableBinSpeedTraps(unsigned int bin);
    void RefreshSpeedTrapIcons();
    void RefreshEngageTriggerIcons();
    void RefreshZoneIcons();
    unsigned int GetNumMilestones();
    GMilestone* GetMilestone(unsigned int index);
    GMilestone* GetFirstMilestone(bool available_only, unsigned int bin);
    GMilestone* GetNextMilestone(GMilestone* milestone, bool available_only, unsigned int bin);
    void ClearObjectStateBlock(unsigned int key);
    void* AllocObjectStateBlock(unsigned int key, unsigned int size, bool persistent);
    void* GetObjectStateBlock(unsigned int key);
    virtual eVehicleCacheResult OnQueryVehicleCache(const IVehicle* vehicle,
                                                    const IVehicleCache* cache) const;
    virtual void OnRemovedVehicleCache(IVehicle* vehicle);
private:
    struct SavedGameplayDataHeader
    {
        unsigned char mChecksum[16];
        unsigned int mMagic;
        unsigned int mVersion;
        unsigned int mNumPersistent;
        unsigned int mNumSavedTimers;
        unsigned int mNumMilestoneTypes;
        unsigned int mNumMilestoneRecords;
        unsigned int mNumSpeedTrapRecords;
        unsigned int mNumUnlockedGates;
        unsigned int mNumHidingSpotFlags;
        unsigned int mNumBytesBinStats;
        unsigned int mNumPendingSMS;
    };
    static_assert(sizeof(SavedGameplayDataHeader) == 60, "PC gameplay save header");
    struct HashEntry
    {
        unsigned int mKey32;
        GRuntimeInstance* mInstance;
    };
    GManager(const char* packFileName);
    virtual ~GManager();
    void InitializeVaults();
    void AllocateObjectStateStorage();
    void ReleaseObjectStateStorage();
    void DefragObjectStateStorage();
    void ClearAllSessionData();
    static void NotifyCollisionPackLoaded(int section, bool loaded);
    void ServicePendingCharacters();
    void UnspawnUselessCharacters();
    void ResetMilestoneTrackingInfo();
    void GatherInstanceKeys(Attrib::Gen::gameplay& instance, AttribKeyList& keys, unsigned int base);
    void FindBountySpawnPoints();
    void AllocateMilestones();
    void ResetMilestones();
    void ResetSpeedTraps();
    void AllocateSpeedTraps();
    void LoadMilestoneInfo(MilestoneTypeInfo* info, unsigned int count);
    void LoadSMSInfo(int* info, unsigned int count);
    void LoadMilestones(GMilestone* info, unsigned int count);
    void LoadSpeedTraps(GSpeedTrap* src,unsigned int count);
    void PreloadTransientVaults(AttribVaultPackImage* image);
    void UpdateTimers(float deltaTime);
    void UpdatePursuit();
    // The original PS2 declaration carries dT. The complete PC body has no argument.
    void UpdatePendingSMS();
    bool CanPlaySMS();
    void DispatchSMSMessage(int smsID);
    void UpdateTriggerAvailability();
    void GetPlayerPursuitInterfaces(IPursuit*& pursuit, IPerpetrator*& perp);
    void UpdateIconVisibility();
    void StartActivities();

    void ResetTimers();
    unsigned int SaveTimerInfo(SavedTimerInfo* info);
    void LoadTimerInfo(SavedTimerInfo* info, unsigned int count);
    unsigned int FindUniqueKeyShift(unsigned int* keys, unsigned int count, unsigned int bits);
    void FindKeyReductionShifts();
    unsigned int GetStrippedNameKey(const char* name);
    void AllocateInstanceMap();
    void ReleaseInstanceMap();
    void ConnectRuntimeInstances();
    void ConnectInstanceReferences(GRuntimeInstance* instance, const Attrib::Gen::gameplay& attributes);
    void ConnectChildren(GRuntimeInstance* instance);
    void ReleaseMilestones();
    unsigned int SaveMilestones(GMilestone* info);
    void ReleaseSpeedTraps();
    unsigned int SaveMilestoneInfo(MilestoneTypeInfo* info);
    unsigned int SaveSMSInfo(int* info);
    unsigned int GetAvailableBinSlot();
    unsigned int GetAvailableRaceSlot();
    void UnloadCoreVault();
    void DestroyVaults();
    static bool AddIconForTrackMarker(TrackPositionMarker* marker,unsigned int tag);
    void UnloadTransientVaults();
    void ReleaseStreamingBuffers();
    void AllocateStreamingBuffers();
    void BuildVaultTable(AttribVaultPackImage* image);
    void AllocateIcons();
    void ReleaseIcons();
    void FreeIconAt(unsigned int index);

    static GManager* mObj;
    const char* mVaultPackFileName;
    bFile* mVaultPackFile;
    unsigned int mVaultCount;
    GVault* mVaults;
    const char* mVaultNameStrings;
    AttribVaultPackImage* mLoadingPackImage;
    unsigned int mBinSlotSize;
    unsigned char* mStreamedBinSlots;
    GVault* mBinVaultInSlot[1];
    unsigned int mRaceSlotSize;
    unsigned char* mStreamedRaceSlots;
    GVault* mRaceVaultInSlot[1];
    unsigned char* mTempLoadData;
    int mTransientPoolNumber;
    void* mTransientPoolMemory;
    const Attrib::Class* mGameplayClass;
    const Attrib::Class* mMilestoneClass;
    unsigned int mAttributeKeyShiftTo24;
    unsigned int mCollectionKeyShiftTo32;
    unsigned int mMaxObjects;
    void* mClassTempBuffer;
    unsigned int mInstanceHashTableSize;
    unsigned int mInstanceHashTableMask;
    unsigned int mWorstHashCollision;
    HashEntry* mKeyToInstanceMap;
    GCharacterList mActiveCharacters;
    StockCarMap mStockCars;
    MilestoneInfoMap mMilestoneTypeInfo;
    unsigned int mNumMilestones;
    GMilestone* mMilestones;
    unsigned int mNumSpeedTraps;
    GSpeedTrap* mSpeedTraps;
    unsigned int mNumBountySpawnPoints;
    unsigned int mBountySpawnPoint[20];
    unsigned int mFreeRoamStartMarker;
public:
    // Observed PC data fields10C/110; original spellings remain unconfirmed.
    // Their former private placement was provisional. Native Lua consumers
    // write these two fields; the confirmed original private fields stay private.
    unsigned int alternateFreeRoamStartMarker;
    bool useAlternateFreeRoamStartMarker;
private:
    bool mStartFreeRoamPursuit;
    float mQueuedPursuitMinHeat;
    bool mInGameplay;
    unsigned int mOverrideFreeRoamStartMarker;
    unsigned char* mObjectStateBuffer;
    unsigned char* mObjectStateBufferFree;
    unsigned int mObjectStateBufferSize;
    ObjectStateMap mPersistentStateBlocks;
    ObjectStateMap mSessionStateBlocks;
    GEventTimer mTimers[8];
    unsigned int mHidingSpotFound[16];
    UTL::Std::list<int> mPendingSMS;
    float mLastCouldSendTime;
    bool mWarping;
    bool mWarpStartPursuit;
    unsigned int mWarpTargetMarker;
    unsigned int mNumIcons;
    unsigned int mNumVisibleIcons;
    GIcon** mIcons;
    bool mPursuitBreakerIconsShown;
    bool mHidingSpotIconsShown;
    bool mEventIconsShown;
    bool mMenuGateIconsShown;
    bool mSpeedTrapIconsShown;
    bool additionalIconState;
    bool mAllowEngageEvents;
    bool mAllowEngageSafehouse;
    bool mAllowMenuGates;
    unsigned int pendingWorldReloadRaceHash;
};

inline void GManager::OverrideFreeRoamStartMarker(unsigned int markerKey)
{
    mOverrideFreeRoamStartMarker = markerKey;
}

inline void GManager::QueueFreeRoamPursuit(float minHeat)
{
    mStartFreeRoamPursuit = true;
    mQueuedPursuitMinHeat = minHeat;
}

inline void GManager::TrackValue(const char* valueName, int value)
{
    TrackValue(valueName, static_cast<float>(value));
}

inline bool GManager::GetIsWarping() const
{
    return mWarping;
}

inline bool GManager::HasPendingWorldReload() const
{
    return pendingWorldReloadRaceHash != 0;
}

inline void GManager::SetPendingWorldReloadRace(unsigned int raceHash)
{
    pendingWorldReloadRaceHash = raceHash;
}

#include "../Identifiers/EngineFlags.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include "../Identifiers/ProfileLayout.hpp"
#include "../Identifiers/Attributes.hpp"
#include "../Identifiers/Events.hpp"
#include "../Identifiers/Gameplay.hpp"
#include "../Identifiers/Sound.hpp"
#include "../interfaces/simactivities/INIS.h"
#include "../world/TrackPath.hpp"
#include "../world/TrackStreamer.hpp"
#include "../interfaces/simables/IAI.h"
#include "../world/TrackInfo.hpp"
#include "../Generated/Messages/MEnteringGameplay.h"
#include "../world/WCollisionAssets.h"
#include "../world/WRoadNetwork.h"
#include "../misc/GameFlow.hpp"
#include "../misc/AttribVaultPack.h"
#include "GManager.h"
#include "../../../pc/src/GameplayEncodedIntegers.h"
#include <cstdint>

void GManager::NotifyPursuitStarted()
{
    for (MilestoneInfoMap::iterator iterMile=mMilestoneTypeInfo.begin();
         iterMile!=mMilestoneTypeInfo.end();++iterMile)
    {
        if (iterMile->second.mFlags&2u)
        {
            iterMile->second.mBestValue=-1.0f;
            iterMile->second.mLastKnownValue=-1.0f;
        }
    }
}
#include "GRuntimeInstance.h"
#include "GCharacter.h"
#include "../interfaces/simables/ISimable.h"
#include "GSpeedTrap.h"
#include "GTrigger.h"
#include "GRaceStatus.h"
#include "../Generated/attribsys/classes/milestonetypes.h"
#include "../Generated/Messages/MNotifyMilestoneProgress.h"
#include "../misc/bFile.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../libs/support/miscellaneous/stringhash.h"
#include <cstring>
#include <algorithm>
#include <cstdlib>
#include "../interfaces/simentities/IPlayer.h"
#include "../Main/Event.h"

#pragma bss_seg(".bss$274")
GManager* GManager::mObj;
#pragma bss_seg(MW_ZERO_SECTION)

void GManager::RegisterInstance(GRuntimeInstance* instance)
{
    unsigned int key = Get32BitCollectionKey(instance->GetCollection());
    unsigned int slot = key & mInstanceHashTableMask;
    for (unsigned int collision = 0; collision < mInstanceHashTableSize; ++collision)
    {
        if (!mKeyToInstanceMap[slot].mInstance)
        {
            mWorstHashCollision = std::max(mWorstHashCollision, collision);
            mKeyToInstanceMap[slot].mKey32 = key;
            mKeyToInstanceMap[slot].mInstance = instance;
            return;
        }
        slot = (slot + 1) & mInstanceHashTableMask;
    }
}

void GManager::UnregisterInstance(GRuntimeInstance* instance)
{
    unsigned int key = Get32BitCollectionKey(instance->GetCollection());
    const unsigned int collision_limit=mWorstHashCollision;
    const unsigned int mask=mInstanceHashTableMask;
    HashEntry* entries=mKeyToInstanceMap;
    unsigned int slot = key & mask;
    unsigned int collision = 0;
    do
    {
        if (entries[slot].mKey32 == key)
        {
            entries[slot].mKey32 = 0;
            entries[slot].mInstance = 0;
            return;
        }
        slot = (slot + 1) & mask;
    } while (++collision <= collision_limit);
}

GRuntimeInstance* GManager::FindInstance(unsigned int key) const
{
    const unsigned int maxCollisions=mWorstHashCollision;
    const unsigned int key32=Get32BitCollectionKey(key);
    unsigned int index=mInstanceHashTableMask&key32;
    unsigned int onElem=0;
    do
    {
        const HashEntry& entry=mKeyToInstanceMap[index];
        if (entry.mKey32==key32) return entry.mInstance;
        index=(index+1)&mInstanceHashTableMask;
    } while(++onElem<=maxCollisions);
    return 0;
}

void GManager::Shutdown()
{
    delete mObj;
    mObj = 0;
}

void GManager::AllocateObjectStateStorage()
{
    mObjectStateBuffer = static_cast<unsigned char*>(bMalloc(GAME_OBJECT_STATE_BUFFER_SIZE, 0));
    mObjectStateBufferFree = mObjectStateBuffer;
    mObjectStateBufferSize = GAME_OBJECT_STATE_BUFFER_SIZE;
}

void* GManager::GetObjectStateBlock(unsigned int collectionKey)
{
    unsigned int reduced = Get32BitCollectionKey(collectionKey);
    for (unsigned int pass = 0; pass < 2; ++pass)
    {
        ObjectStateMap& blocks = pass ? mPersistentStateBlocks : mSessionStateBlocks;
        ObjectStateMap::iterator found = blocks.find(reduced);
        if (found != blocks.end())
            return found->second + 1;
    }
    return 0;
}

void GManager::ClearObjectStateBlock(unsigned int collectionKey)
{
    unsigned int reduced = Get32BitCollectionKey(collectionKey);
    for (unsigned int pass = 0; pass < 2; ++pass)
    {
        ObjectStateMap& blocks = pass ? mPersistentStateBlocks : mSessionStateBlocks;
        ObjectStateMap::iterator found = blocks.find(reduced);
        if (found != blocks.end())
            blocks.erase(found);
    }
}

void* GManager::AllocObjectStateBlock(unsigned int collectionKey, unsigned int size, bool persistent)
{
    ObjectStateMap& blocks = persistent ? mPersistentStateBlocks : mSessionStateBlocks;
    unsigned int reduced = Get32BitCollectionKey(collectionKey);
    ObjectStateMap::iterator found = blocks.find(reduced);
    if (found != blocks.end())
    {
        ObjectStateBlockHeader* block = found->second;
        if (size <= block->mSize)
        {
            block->mSize = size;
            return block + 1;
        }
        ClearObjectStateBlock(collectionKey);
    }
    unsigned int allocationSize = (size + sizeof(ObjectStateBlockHeader) + 15u) & ~15u;
    for (unsigned int pass = 0; pass < 2; ++pass)
    {
        if (static_cast<unsigned int>(mObjectStateBufferFree - mObjectStateBuffer) +
                allocationSize > mObjectStateBufferSize)
        {
            if (pass)
                return 0;
            DefragObjectStateStorage();
        }
    }
    ObjectStateBlockHeader* block = reinterpret_cast<ObjectStateBlockHeader*>(mObjectStateBufferFree);
    mObjectStateBufferFree += allocationSize;
    if (persistent)
        std::memset(block, 0, allocationSize);
    block->mKey = collectionKey;
    block->mSize = size;
    blocks[reduced] = block;
    return block + 1;
}

#pragma optimize("s", on)
void GManager::DefragObjectStateStorage()
{
    ObjectStateBlockHeader* localBlocks[256];
    unsigned int count = static_cast<unsigned int>(mPersistentStateBlocks.size() +
                                                   mSessionStateBlocks.size());
    ObjectStateBlockHeader** blocks = localBlocks;
    if (count > 256)
        blocks = new ObjectStateBlockHeader*[count];
    unsigned int index = 0;
    for (ObjectStateMap::iterator item = mPersistentStateBlocks.begin();
         item != mPersistentStateBlocks.end(); ++item)
        blocks[index++] = item->second;
    for (ObjectStateMap::iterator item = mSessionStateBlocks.begin();
         item != mSessionStateBlocks.end(); ++item)
        blocks[index++] = item->second;
    std::sort(blocks, blocks + count);
    unsigned char* destination = mObjectStateBuffer;
    for (index = 0; index < count; ++index)
    {
        ObjectStateBlockHeader* source = blocks[index];
        unsigned int size = (source->mSize + sizeof(ObjectStateBlockHeader) + 15u) & ~15u;
        if (reinterpret_cast<unsigned char*>(source) != destination)
        {
            bMemCpy(destination, source, size);
            ObjectStateBlockHeader* moved = reinterpret_cast<ObjectStateBlockHeader*>(destination);
            unsigned int reduced = Get32BitCollectionKey(moved->mKey);
            for (unsigned int pass = 0; pass < 2; ++pass)
            {
                ObjectStateMap& map = pass ? mPersistentStateBlocks : mSessionStateBlocks;
                if (map.find(reduced) != map.end())
                    map[reduced] = moved;
            }
        }
        destination += size;
    }
    if (blocks != localBlocks)
        delete[] blocks;
    mObjectStateBufferFree = destination;
}
#pragma optimize("", on)

void GManager::ReleaseInstanceMap()
{
    if (mKeyToInstanceMap)
    {
        bFree(mKeyToInstanceMap);
        mKeyToInstanceMap = 0;
    }
    mInstanceHashTableSize = 0;
    mInstanceHashTableMask = 0;
}

void GManager::ReleaseObjectStateStorage()
{
    mPersistentStateBlocks.clear();
    mSessionStateBlocks.clear();
    if (mObjectStateBuffer)
        bFree(mObjectStateBuffer);
    mObjectStateBufferFree = 0;
    mObjectStateBufferSize = 0;
}

bool GManager::SetTimer(const char* name, float interval)
{
    unsigned int hash = bStringHash(name);
    int index = 0;
    GEventTimer* timer = mTimers;
    for (; index < 8; ++index, ++timer)
    {
        if (hash == timer->GetNameHash())
        {
            timer->mInterval = interval;
            timer->mElapsed = 0.0f;
            timer->mRunning = true;
            return true;
        }
    }
    GEventTimer* freeTimer = mTimers;
    for (int index = 0; index < 8; ++index, ++freeTimer)
    {
        if (!freeTimer->IsRunning())
        {
            bSafeStrCpy(freeTimer->mName, name, 19);
            freeTimer->mNameHash = bStringHash(freeTimer->mName);
            freeTimer->mInterval = interval;
            freeTimer->mElapsed = 0.0f;
            freeTimer->mRunning = true;
            return true;
        }
    }
    return false;
}

void GManager::KillTimer(const char* name)
{
    unsigned int hash = bStringHash(name);
    unsigned int index = 0;
    GEventTimer* timer = mTimers;
    for (; index < 8; ++index, ++timer)
        if (hash == timer->GetNameHash())
        {
            timer->mRunning = false;
            timer->mElapsed = 0.0f;
            return;
        }
}

void GManager::ResetTimers()
{
    for(unsigned int index=0;index<8;++index)
    {
        mTimers[index].mRunning=false;
        mTimers[index].mElapsed=0.0f;
        mTimers[index].mInterval=1.0f;
        mTimers[index].mNameHash=0;
        mTimers[index].mName[0]=0;
    }
}

void GManager::UpdateTimers(float deltaTime)
{
    for (unsigned int index = 0; index < 8; ++index)
        mTimers[index].Update(deltaTime);
}

unsigned int GManager::SaveTimerInfo(SavedTimerInfo* saveInfo)
{
    for (unsigned int index = 0; index < 8; ++index)
    {
        GEventTimer& timer = mTimers[index];
        SavedTimerInfo& saved = saveInfo[index];
        saved.mElapsed = timer.mElapsed;
        saved.mInterval = timer.mInterval;
        saved.mRunning = timer.mRunning;
        bSafeStrCpy(saved.mName, timer.mName, 19);
    }
    return 8;
}

void GManager::LoadTimerInfo(SavedTimerInfo* saveInfo, unsigned int count)
{
    for (unsigned int index = 0; index < count; ++index)
    {
        GEventTimer& timer = mTimers[index];
        SavedTimerInfo& saved = saveInfo[index];
        timer.mElapsed = saved.mElapsed;
        timer.mInterval = saved.mInterval;
        timer.mRunning = saved.mRunning;
        bSafeStrCpy(timer.mName, saved.mName, 19);
        timer.mNameHash = bStringHash(timer.mName);
    }
}

unsigned int GManager::GetStrippedNameKey(const char* name)
{
    const char* stripped = name;
    unsigned int length = bStrLen(name);
    while (length)
    {
        --length;
        if (name[length] == '/' || name[length] == '\\')
        {
            stripped = name + length + 1;
            break;
        }
    }
    return Attrib::StringToKey(stripped);
}

unsigned int GManager::FindUniqueKeyShift(unsigned int* keys, unsigned int numKeys,
                                         unsigned int uniqueBits)
{
    if (numKeys < 2)
        return 0;
    int shift = 32 - uniqueBits;
    unsigned int mask = ((1u << uniqueBits) - 1u) << shift;
    unsigned int preserveMask = ~0u;
    while (shift >= 0)
    {
        {
            for (unsigned int index = 0; index < numKeys; ++index)
                keys[index] &= preserveMask;
        }
        std::sort(keys, keys + numKeys);
        unsigned int index = 1;
        for (; index < numKeys; ++index)
            if ((keys[index - 1] & mask) == (keys[index] & mask))
                break;
        if (index == numKeys)
            return shift;
        preserveMask >>= 1;
        mask >>= 1;
        --shift;
    }
    return 0;
}

void GManager::FindKeyReductionShifts()
{
    unsigned int numCollections = mGameplayClass->GetNumCollections();
    unsigned int capacity = std::max(numCollections,
                                     numCollections + mGameplayClass->GetNumDefinitions());
    unsigned int* keys = new unsigned int[capacity];
    unsigned int* end = keys;
    mCollectionKeyShiftTo32 = 0;
    {
        for (unsigned int key = mGameplayClass->GetFirstDefinition(); key;
             key = mGameplayClass->GetNextDefinition(key))
            *end++ = key;
    }
    unsigned int key = mGameplayClass->GetFirstCollection();
    while (key)
    {
        Attrib::Gen::gameplay attributes(key, 0, 0);
        *end++ = GetStrippedNameKey(attributes.CollectionName());
        key = mGameplayClass->GetNextCollection(key);
    }
    std::sort(keys, end);
    end = std::unique(keys, end);
    mAttributeKeyShiftTo24 = FindUniqueKeyShift(keys,
        static_cast<unsigned int>(end - keys), 24);
    delete[] keys;
}

void GManager::ConnectInstanceReferences(GRuntimeInstance* runtimeInstance,
                                         const Attrib::Gen::gameplay& collection)
{
    Attrib::AttributeIterator iterator = collection.Iterator();
    while (iterator.mCurrentKey)
    {
        {
            unsigned int key = iterator.mCurrentKey;
            Attrib::Attribute attribute = collection.Get(key);
            if (key != GAMEPLAY_ATTRIBUTE_KEY_CHILDREN && attribute.IsValid() &&
                bStrCmp(Attrib::Database::Get()->GetTypeDesc(attribute.GetType())->mName,
                        "GCollectionKey") == 0)
            {
                const Attrib::Definition* definition =
                    mGameplayClass->GetDefinition(attribute.GetKey());
                int count = definition->GetFlag(1) ?
                    static_cast<int>(attribute.GetLength()) : 1;
                for (int index = 0; index < count; ++index)
                {
                    const GCollectionKey& reference = attribute.Get<GCollectionKey>(index);
                    GRuntimeInstance* target = FindInstance(reference.GetCollectionKey());
                    if (target)
                        runtimeInstance->ConnectToInstance(key, index, target);
                }
            }
        }
        iterator.Advance();
    }
}

void GManager::ConnectChildren(GRuntimeInstance* runtimeInstance)
{
    for (unsigned int index = 0; index < runtimeInstance->Num_Children(); ++index)
    {
        GRuntimeInstance* child = FindInstance(runtimeInstance->Children(index).GetCollectionKey());
        if (child)
        {
            unsigned int key = GetStrippedNameKey(child->CollectionName());
            runtimeInstance->ConnectToInstance(key, 0, child);
        }
    }
}

void GManager::ConnectRuntimeInstances()
{
    for (unsigned int index = 0; index < mInstanceHashTableSize; ++index)
    {
        GRuntimeInstance* instance = mKeyToInstanceMap[index].mInstance;
        if (!instance)
            continue;
        instance->ResetConnections();
        ConnectInstanceReferences(instance, *instance);
        unsigned int key = instance->GetParent();
        while (key)
        {
            Attrib::Gen::gameplay parent(key, 0, 0);
            ConnectInstanceReferences(instance, parent);
            key = parent.GetParent();
        }
        ConnectChildren(instance);
        instance->LockConnections();
    }
}

void GManager::AllocateIcons()
{
    mNumIcons = 0;
    mNumVisibleIcons = 0;
    mIcons = new GIcon*[200];
}

void GManager::ReleaseIcons()
{
    if (mIcons)
        delete[] mIcons;
    mNumIcons = 0;
    mNumVisibleIcons = 0;
    mIcons = 0;
}

GIcon* GManager::AllocIcon(GIcon::Type iconType, const UMath::Vector3& position,
                          float rotDeg, bool disposable)
{
    if (mNumIcons >= 200)
        return 0;
    GIcon* icon = new GIcon(iconType, position, rotDeg);
    if (icon)
    {
        mIcons[mNumIcons++] = icon;
        if (disposable)
            icon->MarkDisposable();
    }
    return icon;
}

bool GManager::GetIsIconVisible(GIcon* icon)
{
    for (unsigned int index = 0; index < mNumVisibleIcons; ++index)
        if (mIcons[index] == icon)
            return true;
    return false;
}

void GManager::SpawnSectionIcons(int section)
{
    for (unsigned int index = 0; index < mNumIcons; ++index)
    {
        GIcon* icon = mIcons[index];
        icon->FindSection();
        if (icon->GetSectionID() == section || icon->GetCombinedSectionID() == section)
            icon->Spawn();
    }
}

void GManager::UnspawnSectionIcons(int section)
{
    for (unsigned int index = 0; index < mNumIcons; ++index)
    {
        GIcon* icon = mIcons[index];
        icon->FindSection();
        if (icon->GetSectionID() == section || icon->GetCombinedSectionID() == section)
            icon->Unspawn();
    }
}

void GManager::UnspawnAllIcons()
{
    for (unsigned int index = 0; index < mNumIcons; ++index)
        mIcons[index]->Unspawn();
}

void GManager::FreeAllIcons()
{
    while (mNumIcons > 0)
        FreeIconAt(0);
}

void GManager::FreeDisposableIcons(GIcon::Type iconType)
{
    unsigned int index = 0;
    while (index < mNumIcons)
    {
        GIcon* icon = mIcons[index];
        if (icon->GetIsDisposable() && icon->GetType() == iconType)
            FreeIconAt(index);
        else
            ++index;
    }
}

void GManager::FreeIcon(GIcon* icon)
{
    for (unsigned int index = 0; index < mNumIcons; ++index)
        if (mIcons[index] == icon)
        {
            FreeIconAt(index);
            return;
        }
}

void GManager::HidePursuitBreakerIcon(const UMath::Vector3& position, float radius)
{
    UMath::Vector3 worldPosition;
    worldPosition.x = position.z;
    worldPosition.y = -position.x;
    worldPosition.z = position.y;
    for (unsigned int index = 0; index < mNumIcons; ++index)
    {
        GIcon* icon = mIcons[index];
        if (icon->GetType() == GIcon::kType_PursuitBreaker)
        {
            const UMath::Vector3& iconPosition = icon->GetPosition();
            float dz = worldPosition.z - iconPosition.z;
            float dy = worldPosition.y - iconPosition.y;
            float dx = worldPosition.x - iconPosition.x;
            if ((dx * dx + dy * dy) + dz * dz <= radius * radius)
                icon->HideUntilRespawn();
        }
    }
}

#include <new>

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
bool GManager::GetInGameplay() const
{
    return mInGameplay;
}

GVault* GManager::FindVault(const char* vaultName)
{
    int low = 0;
    int high = static_cast<int>(mVaultCount) - 1;
    while (low <= high) {
        int middle = (low + high) >> 1;
        const char* name = mVaults[middle].mVaultName;
        int result = bStrCmp(vaultName, name);
        if (result > 0)
            low = middle + 1;
        else if (result < 0)
            high = middle - 1;
        else
            return &mVaults[middle];
    }
    return 0;
}

GVault* GManager::FindVaultContaining(unsigned int collectionKey)
{
    for (unsigned int index = 0; index < mVaultCount; ++index) {
        GVault* vault = &mVaults[index];
        if (!(vault->mVault != 0))
            continue;
        Attrib::Vault* attribVault = vault->GetAttribVault();
        unsigned int count = attribVault->CountExports();
        unsigned int type = Attrib::StringToTypeID("Attrib::CollectionLoadData");
        for (unsigned int exportIndex = 0; exportIndex < count; ++exportIndex) {
            if (attribVault->GetExportType(exportIndex) == type) {
                Attrib::Collection* collection = static_cast<Attrib::Collection*>(attribVault->GetExportData(exportIndex));
                if (collection && collectionKey == Attrib::GetCollectionKey(collection))
                    return vault;
            }
        }
    }
    return 0;
}

void GManager::LoadVaultSync(GVault* vault)
{
    unsigned char* buffer;
    const unsigned char flags = static_cast<unsigned char>(vault->mFlags >> 1);
    if (flags & 1u) {
        if (mRaceVaultInSlot[0]) {
            mRaceVaultInSlot[0]->Unload();
            mRaceVaultInSlot[0] = 0;
        }
        if (mBinVaultInSlot[0]) {
            mBinVaultInSlot[0]->Unload();
            mBinVaultInSlot[0] = 0;
        }
        buffer = mStreamedBinSlots;
        mBinVaultInSlot[0] = vault;
    } else {
        if (mRaceVaultInSlot[0]) {
            mRaceVaultInSlot[0]->Unload();
            mRaceVaultInSlot[0] = 0;
        }
        buffer = mStreamedRaceSlots;
        mRaceVaultInSlot[0] = vault;
    }
    mVaultPackFile = bOpen(mVaultPackFileName, 1, 1);
    bSeek(mVaultPackFile, vault->mBinOffset, 0);
    bRead(mVaultPackFile, buffer, vault->mBinSize);
    bSeek(mVaultPackFile, vault->mVltOffset, 0);
    bRead(mVaultPackFile, mTempLoadData, vault->mVltSize);
    bClose(mVaultPackFile);
    mVaultPackFile = 0;
    vault->InitTransient(buffer, mTempLoadData);
    if (mInGameplay)
        ConnectRuntimeInstances();
}

float GManager::GetValue(const char* valueName)
{
    return GetValue(Attrib::StringToKey(valueName));
}

float GManager::GetValue(unsigned int valueKey)
{
    MilestoneInfoMap::iterator it = mMilestoneTypeInfo.find(valueKey);
    return it->second.mLastKnownValue;
}

float GManager::GetBestValue(const char* valueName)
{
    return GetBestValue(Attrib::StringToKey(valueName));
}

float GManager::GetBestValue(unsigned int valueKey)
{
    MilestoneInfoMap::iterator it = mMilestoneTypeInfo.find(valueKey);
    return it->second.mBestValue;
}

bool GManager::GetIsBiggerValueBetter(unsigned int valueKey)
{
    MilestoneInfoMap::iterator it = mMilestoneTypeInfo.find(valueKey);
    return (it->second.mFlags & 1) != 0;
}

unsigned int GManager::GetNumMilestones()
{
    return mNumMilestones;
}

GMilestone* GManager::GetMilestone(unsigned int index)
{
    return &mMilestones[index];
}

GMilestone* GManager::GetFirstMilestone(bool availOnly, unsigned int binNumber)
{
    return GetNextMilestone(mMilestones - 1, availOnly, binNumber);
}

GMilestone* GManager::GetNextMilestone(GMilestone* current, bool availOnly, unsigned int binNumber)
{
    GMilestone* end = mMilestones + mNumMilestones;
    for (;;)
    {
        if (++current >= end)
            return 0;
        if (availOnly && !current->GetIsAvailable() && !current->GetIsDonePendingEscape())
            continue;
        if (binNumber && current->GetBinNumber() != binNumber)
            continue;
        return current;
    }
}

void GManager::NotifyPursuitEnded(bool evaded)
{
    for (GMilestone* availMile = GetFirstMilestone(true, 0); availMile;
         availMile = GetNextMilestone(availMile, true, 0))
        availMile->NotifyPursuitOver(evaded);
    if (evaded && GRaceStatus::Get().GetPlayMode() == GRaceStatus::kPlayMode_Roaming)
        new EAutoSave;
}

unsigned int GManager::GetNumBountySpawnMarkers() const
{
    return mNumBountySpawnPoints;
}

unsigned int GManager::GetBountySpawnMarker(unsigned int index) const
{
    return index < mNumBountySpawnPoints ? mBountySpawnPoint[index] : 0;
}

void GManager::EnableBinMilestones(unsigned int binNumber)
{
    for (GMilestone* milestone = GetFirstMilestone(false, binNumber); milestone;
         milestone = GetNextMilestone(milestone, false, binNumber))
        milestone->Unlock();
}

void GManager::NotifyCollisionPackLoaded(int sectionID, bool loaded)
{
    if (Exists())
    {
        if (loaded) Get().SpawnSectionIcons(sectionID);
        else Get().UnspawnSectionIcons(sectionID);
    }
}

void NotifyGameZonesChanged()
{
    if (GManager::Exists()) GManager::Get().RefreshZoneIcons();
}

void GManager::ServicePendingCharacters()
{
    for (GCharacterList::iterator iterChar = mActiveCharacters.begin(); iterChar != mActiveCharacters.end(); ++iterChar)
    {
        GCharacter* character = *iterChar;
        if ((character->mState == 2 || character->mState == 3) && character->AttemptSpawn())
            break;
    }
}

void GManager::UnspawnUselessCharacters()
{
    for (GCharacterList::iterator it = mActiveCharacters.begin(); it != mActiveCharacters.end(); ++it)
    {
        GCharacter* character = *it;
        if (character->IsNoLongerUseful())
        {
            character->Unspawn();
            return;
        }
    }
}

void GManager::LoadMilestoneInfo(MilestoneTypeInfo* savedInfo, unsigned int count)
{
    ResetMilestoneTrackingInfo();
    for (unsigned int i = 0; i < count; ++i)
    {
        MilestoneInfoMap::iterator it = mMilestoneTypeInfo.find(savedInfo[i].mTypeKey);
        if (it != mMilestoneTypeInfo.end())
        {
            it->second.mBestValue = savedInfo[i].mBestValue;
            it->second.mLastKnownValue = savedInfo[i].mLastKnownValue;
        }
    }
}

#pragma optimize("s", on)
void GManager::LoadSMSInfo(int* loadInfo, unsigned int count)
{
    mPendingSMS.clear();
    for (unsigned int i = 0; i < count; ++i) mPendingSMS.push_back(loadInfo[i]);
}
#pragma optimize("", on)

void GManager::LoadMilestones(GMilestone* src, unsigned int count)
{
    for (; count>0; --count, ++src)
    {
        for (unsigned int j=0; j<mNumMilestones; ++j)
        {
            GMilestone& milestone=mMilestones[j];
            if (milestone.mChallengeKey == src->mChallengeKey)
            {
                milestone = *src;
                break;
            }
        }
    }
}

void GManager::PreloadTransientVaults(AttribVaultPackImage* packImage)
{
    mTransientPoolMemory = bMalloc(GAME_TRANSIENT_POOL_SIZE, B_MEMORY_POOL7_FROM_TOP);
    mTransientPoolNumber = bGetFreeMemoryPoolNum();
    bInitMemoryPool(mTransientPoolNumber, mTransientPoolMemory, GAME_TRANSIENT_POOL_SIZE, "GManager Temp");
    bSetMemoryPoolDebugTracing(mTransientPoolNumber, false);
    for (unsigned int i = 0; i < mVaultCount; ++i)
    {
        GVault& vault=mVaults[i];
        if (!vault.mVault)
            vault.PreloadTransient(packImage, mTransientPoolNumber);
    }
}

GSpeedTrap* GManager::GetNextSpeedTrap(GSpeedTrap* current, bool activeOnly, unsigned int binNumber)
{
    GSpeedTrap* end = mSpeedTraps + mNumSpeedTraps;
    for (;;)
    {
        if (++current >= end)
            return 0;
        if (activeOnly && !current->GetIsActive())
            continue;
        if (binNumber && current->GetBinNumber() != binNumber)
            continue;
        return current;
    }
}

GSpeedTrap* GManager::GetFirstSpeedTrap(bool activeOnly, unsigned int binNumber)
{
    return GetNextSpeedTrap(mSpeedTraps - 1, activeOnly, binNumber);
}

void GManager::EnableBinSpeedTraps(unsigned int binNumber)
{
    for (GSpeedTrap* trap = GetFirstSpeedTrap(false, binNumber); trap;
         trap = GetNextSpeedTrap(trap, false, binNumber))
    {
        trap->Unlock();
        trap->Activate();
    }
}

void GManager::RefreshSpeedTrapIcons()
{
    for (GSpeedTrap* trap = GetFirstSpeedTrap(false, 0); trap;
         trap = GetNextSpeedTrap(trap, false, 0))
    {
        GTrigger* trigger = trap->GetTrapTrigger();
        if (trigger)
        {
            if (trap->GetIsActive() && !trap->GetIsCompleted()) trigger->ShowIcon();
            else trigger->HideIcon();
        }
    }
}

bool GManager::GetHidingSpotFound(unsigned int index)
{
    if ((mHidingSpotFound[index >> 5] & (1u << (index & 31))) != 0)
        return true;
    return false;
}

void GManager::SetHidingSpotFound(unsigned int index, bool found)
{
    const unsigned int wordIndex=index>>5;
    const unsigned int bitMask=1u<<(index&31u);
    if (found) mHidingSpotFound[wordIndex] = mHidingSpotFound[wordIndex] | bitMask;
    else mHidingSpotFound[wordIndex] = mHidingSpotFound[wordIndex] & ~bitMask;
}

unsigned int GManager::GetNumSpeedTraps()
{
    return mNumSpeedTraps;
}

GSpeedTrap* GManager::GetSpeedTrap(unsigned int index)
{
    return mSpeedTraps + index;
}

void GManager::ReleaseMilestones()
{
    if (mMilestones) delete[] mMilestones;
    mMilestones = 0;
    mNumMilestones = 0;
}

unsigned int GManager::SaveMilestones(GMilestone* dest)
{
    std::memcpy(dest, mMilestones, mNumMilestones * sizeof(GMilestone));
    return mNumMilestones;
}

void GManager::ReleaseSpeedTraps()
{
    if (mSpeedTraps) delete[] mSpeedTraps;
    mSpeedTraps = 0;
    mNumSpeedTraps = 0;
}

unsigned int GManager::SaveMilestoneInfo(MilestoneTypeInfo* dest)
{
    for (MilestoneInfoMap::iterator it = mMilestoneTypeInfo.begin(); it != mMilestoneTypeInfo.end(); ++it)
        *dest++ = it->second;
    return static_cast<unsigned int>(mMilestoneTypeInfo.size());
}

unsigned int GManager::SaveSMSInfo(int* saveInfo)
{
    int count = static_cast<int>(mPendingSMS.size());
    UTL::Std::list<int>::iterator it = mPendingSMS.begin();
    for (int index = 0; index < count; ++index)
    {
        saveInfo[index++] = *it;
        ++it;
    }
    return static_cast<unsigned int>(count);
}

unsigned int GManager::GetAvailableBinSlot()
{
    if (mBinVaultInSlot[0])
    {
        mBinVaultInSlot[0]->Unload();
        mBinVaultInSlot[0] = 0;
    }
    return 0;
}

unsigned int GManager::GetAvailableRaceSlot()
{
    if (mRaceVaultInSlot[0])
    {
        mRaceVaultInSlot[0]->Unload();
        mRaceVaultInSlot[0] = 0;
    }
    return 0;
}

void GManager::UnloadCoreVault()
{
    FindVault("gpcore")->Unload();
}

void GManager::UnloadTransientVaults()
{
    for (unsigned int index = 0; index < mVaultCount; ++index)
        if (((mVaults[index].mFlags & 1u) == 0)) mVaults[index].Unload();
    bCloseMemoryPool(mTransientPoolNumber);
    bFree(mTransientPoolMemory);
    mTransientPoolMemory = 0;
    mTransientPoolNumber = 0;
}

void GManager::ReleaseStreamingBuffers()
{
    if (mStreamedBinSlots) { delete[] mStreamedBinSlots; mStreamedBinSlots = 0; }
    if (mStreamedRaceSlots) { delete[] mStreamedRaceSlots; mStreamedRaceSlots = 0; }
    if (mTempLoadData) { delete[] mTempLoadData; mTempLoadData = 0; }
}

void GManager::BuildVaultTable(AttribVaultPackImage* packImage)
{
    mVaultNameStrings = new char[packImage->mHeader.mStringBlockSize];
    std::memcpy(const_cast<char*>(mVaultNameStrings),
                reinterpret_cast<unsigned char*>(packImage) + packImage->mHeader.mStringBlockOffset,
                packImage->mHeader.mStringBlockSize);
    mVaultCount = packImage->mHeader.mNumEntries;
    mVaults = static_cast<GVault*>(bMalloc(mVaultCount * sizeof(GVault), B_MEMORY_ALIGN_64));
    for (unsigned int index = 0; index < mVaultCount; ++index)
        new (mVaults + index) GVault(&packImage->mEntry[index],
            mVaultNameStrings + packImage->mEntry[index].mVaultNameOffset);
}

void GManager::DetachCharacter(GCharacter* character)
{
    GCharacterList::iterator it = std::find(mActiveCharacters.begin(), mActiveCharacters.end(), character);
    if (it != mActiveCharacters.end()) mActiveCharacters.erase(it);
}

#pragma optimize("s", on)
void GManager::ClearStockCars()
{
    for (StockCarMap::iterator it = mStockCars.begin(); it != mStockCars.end(); ++it)
        it->second->Kill();
    mStockCars.clear();
}
#pragma optimize("", on)

#pragma inline_depth(0)
void GManager::TrackValue(const char* valueName, float value)
{
    MilestoneInfoMap::iterator it = mMilestoneTypeInfo.find(Attrib::StringToKey(valueName));
    MilestoneTypeInfo& info = it->second;
    info.mLastKnownValue = value;
    if (info.mBestValue != -1.0f)
    {
        if (info.mFlags & 1)
        {
            if (!(value > info.mBestValue)) return;
        }
        else if (!(value < info.mBestValue)) return;
    }
    info.mBestValue = value;
    MNotifyMilestoneProgress(valueName, value).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
    if (GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode() == GRaceStatus::kPlayMode_Roaming)
        for (GMilestone* milestone = GetFirstMilestone(true, 0); milestone;
             milestone = GetNextMilestone(milestone, true, 0))
            if (milestone->mTypeKey == info.mTypeKey) milestone->NotifyProgress(value);
}
#pragma inline_depth()

#pragma optimize("s", on)
void GManager::IncValue(const char* valueName)
{
    MilestoneTypeInfo& info = mMilestoneTypeInfo.find(Attrib::StringToKey(valueName))->second;
    TrackValue(valueName, info.mLastKnownValue == -1.0f ? 1.0f : info.mLastKnownValue + 1.0f);
}
#pragma optimize("", on)

void GManager::ResetMilestoneTrackingInfo()
{
    mMilestoneTypeInfo.clear();
    unsigned int collectionKey = mMilestoneClass->GetFirstCollection();
    while (collectionKey)
    {
        MilestoneTypeInfo info;
        info.mFlags = 0;
        Attrib::Gen::milestonetypes element(collectionKey, 0, 0);
        info.mTypeKey = collectionKey;
        info.mBestValue = -1.0f;
        info.mLastKnownValue = -1.0f;
        if (element.MilestoneType() != 2)
            info.mFlags = 1;
        if (element.ResetWhenPursuitStarts()) info.mFlags |= 2;
        mMilestoneTypeInfo[collectionKey] = info;
        collectionKey = mMilestoneClass->GetNextCollection(collectionKey);
    }
}

void GManager::GatherInstanceKeys(Attrib::Gen::gameplay& collection, AttribKeyList& list, unsigned int templateKey)
{
    unsigned int parent = collection.GetParent();
    while (parent)
    {
        if (parent == templateKey)
        {
            list.push_back(collection.GetCollection());
            break;
        }
        Attrib::Gen::gameplay attributes(parent, 0, 0);
        parent = attributes.GetParent();
    }
    for (unsigned int index = 0; index < collection.Num_Children(); ++index)
    {
        Attrib::Gen::gameplay child(collection.Children(index), 0, 0);
        GatherInstanceKeys(child, list, templateKey);
    }
}

void GManager::FindBountySpawnPoints()
{
    Attrib::Gen::gameplay attributes(GAMEPLAY_ATTRIBUTE_KEY_BOUNTY_JUMP, 0, 0);
    AttribKeyList keys;
    GatherInstanceKeys(attributes, keys, GAMEPLAY_COLLECTION_KEY_MARKER);
    mNumBountySpawnPoints = 0;
    for (AttribKeyList::iterator it = keys.begin(); it != keys.end(); ++it)
    {
        mBountySpawnPoint[mNumBountySpawnPoints++] = *it;
        if (mNumBountySpawnPoints >= 20) break;
    }
}

void GManager::AllocateMilestones()
{
    Attrib::Gen::gameplay attributes(GAMEPLAY_ATTRIBUTE_KEY_MILESTONES, 0, 0);
    AttribKeyList keys;
    GatherInstanceKeys(attributes, keys, GAMEPLAY_COLLECTION_KEY_MILESTONE);
    mNumMilestones = static_cast<unsigned int>(keys.size());
    mMilestones = new GMilestone[mNumMilestones];
    GMilestone* milestone = mMilestones;
    for (AttribKeyList::iterator it = keys.begin(); it != keys.end(); ++it, ++milestone)
        milestone->Init(*it);
}

void GManager::ResetMilestones()
{
    if (!mNumMilestones) return;
    Attrib::Gen::gameplay attributes(GAMEPLAY_ATTRIBUTE_KEY_MILESTONES, 0, 0);
    AttribKeyList keys;
    GatherInstanceKeys(attributes, keys, GAMEPLAY_COLLECTION_KEY_MILESTONE);
    GMilestone* milestone = mMilestones;
    for (AttribKeyList::iterator it = keys.begin(); it != keys.end(); ++it, ++milestone)
        milestone->Init(*it);
}

int GManager::GetBountySpawnMarkerTag(unsigned int index) const
{
    unsigned int markerKey = GetBountySpawnMarker(index);
    Attrib::Gen::gameplay markerInst(markerKey, 0, 0);
    return markerInst.LocalizationTag();
}

int GManager::GatherVisibleIcons(GIcon** iconArray, IPlayer* player)
{
    struct IconSort
    {
        GIcon* mIcon;
        int mDist;
        static int Compare(const void* a, const void* b)
        {
            return static_cast<const IconSort*>(a)->mDist
                 - static_cast<const IconSort*>(b)->mDist;
        }
    };
    UMath::Vector3 playerPos;
    playerPos.x = 0.0f;
    playerPos.y = 0.0f;
    playerPos.z = 0.0f;
    ISimable* simable = player ? player->GetSimable() : 0;
    if (simable)
    {
        const UMath::Vector3& nativePosition = simable->GetPosition();
        playerPos.x = nativePosition.z;
        playerPos.z = nativePosition.y;
    }
    IconSort iconSort[200];
    int numOnMap = 0;
    for (unsigned int onIcon = 0; onIcon < mNumVisibleIcons; ++onIcon)
    {
        GIcon* icon = mIcons[onIcon];
        if (icon->GetVisibleOnMap())
        {
            iconSort[numOnMap].mIcon = icon;
            if (simable)
            {
                long double z = static_cast<long double>(icon->GetPosition().z) - playerPos.z;
                long double x = static_cast<long double>(icon->GetPosition().x) - playerPos.x;
                iconSort[numOnMap].mDist = static_cast<int>(x * x + z * z);
            }
            else iconSort[numOnMap].mDist = 0;
            ++numOnMap;
        }
    }
    if (simable) std::qsort(iconSort, numOnMap, sizeof(IconSort), IconSort::Compare);
    for (int onCopy = 0; onCopy < numOnMap; ++onCopy)
        iconArray[onCopy] = iconSort[onCopy].mIcon;
    return numOnMap;
}

unsigned int GManager::GetRespawnMarker()
{
    Attrib::Gen::gameplay overrideMarker(mOverrideFreeRoamStartMarker,0,0);
    if (overrideMarker.IsValid()) return mOverrideFreeRoamStartMarker;
    unsigned int respawnKey=useAlternateFreeRoamStartMarker ? alternateFreeRoamStartMarker : mFreeRoamStartMarker;
    Attrib::Gen::gameplay normalMarker(respawnKey,0,0);
    if (!normalMarker.IsValid())
    {
        char markerName[32];
        bSPrintf(markerName,"career_start_%s",TrackInfo::LoadedTrackInfo->RegionName);
        respawnKey=Attrib::StringToLowerCaseKey(markerName);
        mFreeRoamStartMarker=respawnKey;
    }
    return respawnKey;
}

void GManager::Update(float dT)
{
    GRaceStatus::Get().Update(dT);
    UnspawnUselessCharacters();
    ServicePendingCharacters();
    UpdatePursuit();
    UpdateTimers(dT);
    UpdatePendingSMS();
    UpdateTriggerAvailability();
    UpdateIconVisibility();
}

#pragma inline_depth(0)
void GManager::BeginGameplay()
{
    for (unsigned int onVault=0;onVault<mVaultCount;++onVault)
        if ((mVaults[onVault].mVault != 0)) mVaults[onVault].CreateGameplayObjects();
    GRaceCustom* startupRace=GRaceDatabase::Get().GetStartupRace();
    if (startupRace) startupRace->CreateRaceActivity();
    ConnectRuntimeInstances();
    StartActivities();
    WCollisionAssets::Get().AddPackLoadCallback(&GManager::NotifyCollisionPackLoaded);
    mPursuitBreakerIconsShown=false;
    mHidingSpotIconsShown=false;
    mEventIconsShown=false;
    mMenuGateIconsShown=false;
    mSpeedTrapIconsShown=false;
    additionalIconState=false;
    RefreshEngageTriggerIcons();
    RefreshSpeedTrapIcons();
    SpawnAllLoadedSectionIcons();
    if (!startupRace) GRaceStatus::Get().EnableBinBarriers();
    MEnteringGameplay().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
    useAlternateFreeRoamStartMarker=false;
    mInGameplay=true;
}
#pragma inline_depth()

void GManager::RefreshWorldParticleEffects()
{
    GObjectIterator<GTrigger> iter(~0u);
    while (iter.IsValid())
    {
        iter.GetInstance()->RefreshParticleEffects();
        iter.Advance();
    }
    for (unsigned int onIcon=0;onIcon<mNumIcons;++onIcon) mIcons[onIcon]->RefreshEffects();
}

unsigned char forceShowWorldIcons=0;

void GManager::UpdateIconVisibility()
{
    mEventIconsShown=mAllowEngageEvents;
    mMenuGateIconsShown=mAllowMenuGates;
    mSpeedTrapIconsShown=mAllowEngageEvents;
    additionalIconState=GRaceStatus::IsSpeedTrapRace();
    const bool hideAll=INIS::Exists();
    const bool showAll=forceShowWorldIcons!=0;
    bool iconTypeVisible[17];
    for (unsigned int onFlag=0;onFlag<17;++onFlag) iconTypeVisible[onFlag]=showAll;
    if (!showAll && !hideAll)
    {
        iconTypeVisible[1]=mEventIconsShown;
        iconTypeVisible[2]=mEventIconsShown;
        iconTypeVisible[3]=mEventIconsShown;
        iconTypeVisible[4]=mEventIconsShown;
        iconTypeVisible[5]=mEventIconsShown;
        iconTypeVisible[6]=mEventIconsShown;
        iconTypeVisible[7]=mEventIconsShown;
        iconTypeVisible[8]=mAllowEngageSafehouse;
        iconTypeVisible[9]=mMenuGateIconsShown;
        iconTypeVisible[10]=mMenuGateIconsShown;
        iconTypeVisible[11]=mHidingSpotIconsShown;
        iconTypeVisible[12]=mPursuitBreakerIconsShown;
        iconTypeVisible[13]=mSpeedTrapIconsShown;
        iconTypeVisible[14]=additionalIconState;
        iconTypeVisible[15]=true;
    }
    mNumVisibleIcons=0;
    for (unsigned int onIcon=0;onIcon<mNumIcons;++onIcon)
    {
        GIcon* icon=mIcons[onIcon];
        const bool enabled=icon->IsFlagSet(8);
        const bool shouldBeVisible=icon->IsFlagSet(1) && iconTypeVisible[static_cast<unsigned int>(icon->GetType())];
        if (shouldBeVisible)
        {
            if (!enabled) icon->Enable();
            std::swap(mIcons[onIcon],mIcons[mNumVisibleIcons]);
            ++mNumVisibleIcons;
        }
        else if (enabled) icon->Disable();
    }
}

void GManager::UpdateTriggerAvailability()
{
    const bool roaming=GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming;
    bool inPursuit=false;
    bool inCooldown=false;
    IPursuit* pursuit=0;
    IPerpetrator* perp;
    GetPlayerPursuitInterfaces(pursuit,perp);
    if (pursuit)
    {
        inPursuit=true;
        inCooldown=pursuit->GetPursuitStatus()==PS_COOL_DOWN;
    }
    mAllowMenuGates=roaming && !inPursuit;
    mAllowEngageEvents=roaming && !inPursuit;
    mAllowEngageSafehouse=roaming && (!inPursuit || inCooldown);
}

void GManager::SpawnAllLoadedSectionIcons()
{
    for (unsigned int onIcon=0;onIcon<mNumIcons;++onIcon)
    {
        GIcon* icon=mIcons[onIcon];
        icon->FindSection();
        if (icon->GetSectionID()>=0)
        {
            TrackStreamingSection* section=TheTrackStreamer.FindSection(icon->GetSectionID());
            if (section && section->Status==TrackStreamingSection::ACTIVATED)
                icon->Spawn();
            else
            {
                section=TheTrackStreamer.FindSection(icon->GetCombinedSectionID());
                if (section && section->Status==TrackStreamingSection::ACTIVATED)
                    icon->Spawn();
            }
        }
    }
}

void GManager::RefreshZoneIcons()
{
    FreeDisposableIcons(GIcon::kType_HidingSpot);
    TrackPathZone* hidingZone=TheTrackPathManager.FindZone(0,static_cast<eTrackPathZoneType>(8),0);
    while (hidingZone)
    {
        const UMath::Vector3 c={hidingZone->Position.x,hidingZone->Position.y,hidingZone->Elevation};
        UMath::Vector3 pos=c;
        GIcon* icon=AllocIcon(GIcon::kType_HidingSpot,pos,0.0f,true);
        if (icon)
        {
            icon->Show();
            icon->ShowOnMap();
        }
        hidingZone=TheTrackPathManager.FindZone(0,static_cast<eTrackPathZoneType>(8),hidingZone);
    }
    if (GetInGameplay()) SpawnAllLoadedSectionIcons();
}

#include "../frontend/database/FEDatabase.hpp"

#pragma optimize("s", on)
void GManager::AddSMS(int smsID)
{
    if((smsID>9 && smsID<15) || smsID==95 || smsID==96) {
        DispatchSMSMessage(smsID);
        return;
    }
    SMSMessage* pc_sms_message=FEDatabase->GetCareerSettings()->GetSMSMessage(static_cast<unsigned int>(smsID));
    if(pc_sms_message && pc_sms_message->Flags) return;
    for(UTL::Std::list<int>::iterator it=mPendingSMS.begin();it!=mPendingSMS.end();++it)
        if(*it==smsID) return;
    mPendingSMS.push_back(smsID);
}
#pragma optimize("", on)

void GManager::ResetSpeedTraps()
{
    if(mNumSpeedTraps==0) return;
    Attrib::Gen::gameplay speedTrapRoot(GAMEPLAY_ATTRIBUTE_KEY_SPEED_TRAPS,0,0);
    AttribKeyList keys;
    GatherInstanceKeys(speedTrapRoot,keys,GAMEPLAY_COLLECTION_KEY_SPEED_TRAP);
    GSpeedTrap* speedTrap=mSpeedTraps;
    for(AttribKeyList::iterator iter=keys.begin();iter!=keys.end();++iter,++speedTrap)
        speedTrap->Init(*iter);
}

#pragma inline_depth(0)
void GManager::ResetAllGameplayData()
{
    mPersistentStateBlocks.clear();
    mSessionStateBlocks.clear();
    mObjectStateBufferFree=mObjectStateBuffer;
    ResetMilestoneTrackingInfo();
    ResetMilestones();
    ResetSpeedTraps();
    for(unsigned int index=0;index<16;++index) mHidingSpotFound[index]=0;
    ResetTimers();
    mFreeRoamStartMarker=0;
    mOverrideFreeRoamStartMarker=0;
    alternateFreeRoamStartMarker=0;
    useAlternateFreeRoamStartMarker=false;
    mPendingSMS.clear();
}
#pragma inline_depth()

#include "GActivity.h"

void GManager::SuspendAllActivities()
{
    for(unsigned int iter=0;iter<GRaceDatabase::Get().mBinCount;++iter)
    {
        GRaceBin* bin=GRaceDatabase::Get().GetBin(iter);
        if(!bin) continue;
        GActivity* activity=static_cast<GActivity*>(GManager::Get().FindInstance(bin->GetCollectionKey()));
        if(activity && activity->GetIsRunning())
        {
            activity->SerializeVars(false);
            activity->Suspend();
        }
    }
}

void GManager::StartRaceFromInGame(unsigned int raceHash)
{
    if(GRaceStatus::Get().GetPlayMode()!=GRaceStatus::kPlayMode_Roaming) return;
    GRaceParameters* parms=GRaceDatabase::Get().GetRaceFromHash(raceHash);
    if(!parms) return;
    GRaceBin* bin=GRaceStatus::Get().GetCurrentBin();
    if(bin && parms->GetParentVault()!=bin->GetChildVault())
    {
        SuspendAllActivities();
        GRaceStatus::Get().QueueBinChangeAfterRaceMode();
    }
    GVault* parent=parms->GetParentVault();
    if(parent && !(parent->mVault != 0)) GManager::Get().LoadVaultSync(parent);
    GVault* child=parms->GetChildVault();
    if(child && !(child->mVault != 0)) GManager::Get().LoadVaultSync(child);
    GActivity* activity=parms->GetActivity();
    activity->Reset();
    activity->Run();
}

void GManager::ApplyPendingWorldReload()
{
    if (!pendingWorldReloadRaceHash)
        return;
    GRaceParameters* parameters = GRaceDatabase::Get().GetRaceFromHash(pendingWorldReloadRaceHash);
    GRaceCustom* custom = GRaceDatabase::Get().AllocCustomRace(parameters);
    GRaceDatabase::Get().SetStartupRace(custom, static_cast<GRace::Context>(2));
    GRaceDatabase::Get().FreeCustomRace(custom);
    pendingWorldReloadRaceHash = 0;
}

#include "../misc/Joylog.hpp"

void GManager::AllocateSpeedTraps()
{
    Attrib::Gen::gameplay speedTrapRoot(GAMEPLAY_ATTRIBUTE_KEY_SPEED_TRAPS,0,0);
    AttribKeyList keys;
    GatherInstanceKeys(speedTrapRoot,keys,GAMEPLAY_COLLECTION_KEY_SPEED_TRAP);
    mNumSpeedTraps=static_cast<unsigned int>(keys.size());
    const unsigned int allocationCount=mNumSpeedTraps;
    GSpeedTrap* storage=static_cast<GSpeedTrap*>(::operator new[](allocationCount*static_cast<unsigned int>(sizeof(GSpeedTrap))));
    if(storage && static_cast<int>(allocationCount-1u)>=0)
        for(unsigned int index=0;index<allocationCount;++index) ::new (static_cast<void*>(storage+index)) GSpeedTrap;
    mSpeedTraps=storage;
    GSpeedTrap* speedTrap=mSpeedTraps;
    for(AttribKeyList::iterator iter=keys.begin();iter!=keys.end();++iter,++speedTrap)
        speedTrap->Init(*iter);
}

void GManager::PcRunAutomaticActivities(bool freeRoam)
{
    for(GObjectIterator<GActivity> iter(~0u);iter.IsValid();iter.Advance())
    {
        GActivity* activity=iter.GetInstance();
        const bool shouldRun=activity->AutoStart();
        const bool freeRoamOnly=activity->FreeRoamOnly();
        if((!freeRoamOnly || freeRoam) && shouldRun) activity->Run();
    }
}

extern int SkipFE;
void GManager::StartActivities()
{
    bool startCareerActivities=!SkipFE;
    bool differentBin=false;
    GRaceCustom* startupRace=GRaceDatabase::Get().GetStartupRace();
    GRaceBin* bin=GRaceStatus::Get().GetCurrentBin();
    if(startupRace)
    {
        startupRace->GetRaceActivity()->Run();
        const GRace::Context raceContext=GRaceDatabase::Get().GetStartupRaceContext();
        GRaceStatus::Get().SetRaceContext(raceContext);
        if(static_cast<int>(raceContext)!=2) startCareerActivities=false;
        if(bin && startupRace->GetParentVault()!=bin->GetChildVault())
        {
            differentBin=true;
            if(static_cast<int>(raceContext)==2) GRaceStatus::Get().QueueBinChangeAfterRaceMode();
        }
    }
    if(startCareerActivities)
    {
        PcRunAutomaticActivities(startupRace==0);
        if(!differentBin && bin)
        {
            GActivity* activity=static_cast<GActivity*>(GManager::Get().FindInstance(bin->GetCollectionKey()));
            if(!activity->GetIsRunning()) activity->Run();
        }
    }
}

void GManager::GetPlayerPursuitInterfaces(IPursuit*& pursuit,IPerpetrator*& perp)
{
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    ISimable* simable=player ? player->GetSimable() : 0;
    IVehicleAI* vehicleAI=QueryInterfaceOrNull<IVehicleAI>(simable);
    pursuit=vehicleAI ? vehicleAI->GetPursuit() : 0;
    perp=QueryInterfaceOrNull<IPerpetrator>(simable);
}

bool GManager::StockCarsLoaded()
{
    for(StockCarMap::iterator iter=mStockCars.begin();iter!=mStockCars.end();++iter)
    {
        ISimable* simable=iter->second;
        IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
        if(vehicle && vehicle->IsLoading()) return false;
    }
    return true;
}

#include "../Physics/PVehicle.h"
#include "../world/Track.hpp"
#include "../world/TrackStreamer.hpp"
#include "../interfaces/simactivities/INIS.h"
#include "../interfaces/IFengHud.h"
#include "../eaxsound/Stream/SpeechManager.hpp"
#include "../frontend/FEManager.hpp"
#include "GMarker.h"
#include "../Main/Event.h"
extern bool photoFinishActive_;
namespace Sim { void SetStream(const UMath::Vector3& location,bool blocking); }

void GManager::ReserveStockCar(const char* carName)
{
    if(!carName || !*carName) return;
    const unsigned int carHash=Attrib::StringHash32(carName);
    StockCarMap::iterator iterExisting=mStockCars.find(carHash);
    if(iterExisting!=mStockCars.end()) return;
    UMath::Vector3 pos; pos.x=0.0f; pos.y=0.0f; pos.z=0.0f;
    UMath::Vector3 dir; dir.x=0.0f; dir.y=0.0f; dir.z=1.0f;
    VehicleParams params(this,DRIVER_NONE,Attrib::StringToKey(carName),dir,pos,0,0,0);
    ISimable* simable=ISimable::CreateInstance(UCrc32("PVehicle"),params);
    if(simable)
    {
        IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
        if(vehicle) vehicle->Deactivate();
        mStockCars[carHash]=simable;
    }
}

extern bool gVerboseTesterOutput;

void GManager::PreloadStockCarsForActivity(GActivity* activity)
{
    ClearStockCars();
    if (!activity)
        return;
    bool preload = false;
    GRaceParameters* race = GRaceDatabase::Get().GetRaceFromKey(activity->GetCollection());
    if (race && race->GetRaceType() == static_cast<GRace::Type>(2)) preload = true;
    if (gVerboseTesterOutput && race)
        race->GetEventID();
    PcPreloadStockCarsForInstance(activity, preload);
}

void GManager::PcPreloadStockCarsForInstance(GRuntimeInstance* instance,bool preload)
{
    if(instance->GetType()==kGameplayObjType_Character)
    {
        const char* carName=instance->CarType();
        const void* unusedAttribute=instance->GetAttributePointer(GAMEPLAY_SYMBOL_CHARACTER_SPAWN_PARAMETER,0);
        if(!unusedAttribute) Attrib::DefaultDataArea(4);
        if(instance->ForcePreload() || preload) ReserveStockCar(carName);
    }
    for(unsigned int index=0;index<instance->Num_Children();++index)
    {
        GRuntimeInstance* child=FindInstance(instance->Children(index).GetCollectionKey());
        if(child) PcPreloadStockCarsForInstance(child,preload);
    }
}

bool GManager::CanPlaySMS()
{
    if(Speech::Manager::SpeechDisabled()) return false;
    if(TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING) return false;
    if(INIS::Get()) return false;
    if(photoFinishActive_) return false;
    if(!GRaceStatus::Exists() || GRaceStatus::Get().GetPlayMode()!=GRaceStatus::kPlayMode_Roaming) return false;
    if(!FEManager::IsOkayToRequestPauseSimulation(0,true,true)) return false;
    if(Speech::Manager::IsCopSpeechPlaying(static_cast<SPCHType_1_EventID>(COP_SPEECH_EVENT_CELL_CALL))) return false;
    IPlayer* player=IPlayer::First(PLAYER_LOCAL);
    if(!player) return false;
    ISimable* simable=player->GetSimable();
    if(!simable) return false;
    IHud* ihud=player->GetHud();
    if(!ihud || !ihud->IsHudVisible()) return false;
    IVehicle* vehicle=simable->PcQueryInterface<IVehicle>();
    if(!vehicle || vehicle->IsAnimating() || vehicle->IsStaging() || vehicle->IsLoading()) return false;
    IVehicleAI* ivehicleai=vehicle->GetAIVehiclePtr();
    return ivehicleai && !ivehicleai->GetPursuit();
}

int GManager::PushSMSToInbox()
{
    int voiceID=-1;
    for(UTL::Std::list<int>::iterator it=mPendingSMS.begin();it!=mPendingSMS.end();++it)
    {
        const int id=*it;
        SMSMessage* msg=FEDatabase->GetUserProfile(0)->GetCareer()->GetSMSMessage(id);
        if(msg)
        {
            if(msg->IsVoice() && voiceID==-1) voiceID=id;
            msg->Flags=2;
            msg->receivedOrder_=FEDatabase->GetUserProfile(0)->GetCareer()->PcNextSMSReceivedOrder();
        }
    }
    if(voiceID==-1 && !mPendingSMS.empty()) voiceID=mPendingSMS.front();
    mPendingSMS.clear();
    return voiceID;
}

bool GManager::WarpToMarker(unsigned int markerKey,bool startPursuit)
{
    if(!GRaceStatus::Exists() || GRaceStatus::Get().GetPlayMode()!=GRaceStatus::kPlayMode_Roaming || mWarping) return false;
    GMarker* marker=static_cast<GMarker*>(FindInstance(markerKey));
    if(!marker) return false;
    void* eventStorage=Event::operator new(sizeof(EFadeScreenOn));
    if(eventStorage) ::new (eventStorage) EFadeScreenOn(false);
    TheTrackStreamer.EnableZoneSwitching();
    Sim::SetStream(marker->GetPosition(),false);
    ISimable* simable=IPlayer::First(PLAYER_LOCAL)->GetSimable();
    IVehicle* vehicle;
    simable->PcQueryInterface(&vehicle);
    if(vehicle)
    {
        vehicle->SetVehicleOnGround(marker->GetPosition(),marker->GetDirection());
        vehicle->Deactivate();
    }
    mWarpStartPursuit=startPursuit;
    mWarpTargetMarker=markerKey;
    mWarping=true;
    return true;
}

bool GManager::AddIconForTrackMarker(TrackPositionMarker* marker,unsigned int tag)
{
    if(marker->NameHash==tag)
    {
        UMath::Vector3 pos; pos.x=marker->Position.x; pos.y=marker->Position.y; pos.z=marker->Position.z;
        GIcon* icon=GManager::Get().AllocIcon(GIcon::kType_PursuitBreaker,pos,0.0f,true);
        if(icon) { icon->Show();icon->ShowOnMap(); }
    }
    return true;
}

void GManager::RefreshTrackMarkerIcons()
{
    FreeDisposableIcons(GIcon::kType_PursuitBreaker);
    ForEachTrackPositionMarker(AddIconForTrackMarker,bStringHash("IconMarker"));
    if(mInGameplay) SpawnAllLoadedSectionIcons();
}

void NotifyTrackMarkersChanged()
{
    if(GManager::Exists()) GManager::Get().RefreshTrackMarkerIcons();
}

void GManager::DestroyVaults()
{
    if(mVaults)
    {
        for(unsigned int onVault=0;onVault<mVaultCount;++onVault)
        {
            GVault& vault=mVaults[onVault];
            if(vault.mVault) vault.Unload();
        }
        mVaultCount=0;
        bFree(mVaults);
        mVaults=0;
    }
    if(mVaultNameStrings)
    {
        ::operator delete[](const_cast<char*>(mVaultNameStrings));
        mVaultNameStrings=0;
    }
}

#include "../interfaces/simactivities/ICopMgr.h"
#include "../interfaces/simactivities/ITrafficMgr.h"
void World_RestoreProps();
void GPS_Disengage();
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

void GManager::NotifyWorldService()
{
    if(!mWarping || TheTrackStreamer.IsLoadingInProgress()) return;
    if(mWarpTargetMarker)
    {
        GMarker* marker=static_cast<GMarker*>(FindInstance(mWarpTargetMarker));
        ISimable* simable=IPlayer::First(PLAYER_LOCAL)->GetSimable();
        IVehicle* vehicle;
        simable->PcQueryInterface(&vehicle);
        if(vehicle)
        {
            vehicle->SetVehicleOnGround(marker->GetPosition(),marker->GetDirection());
            vehicle->Activate();
        }
        mWarpTargetMarker=0;
        if(mWarpStartPursuit)
        {
            World_RestoreProps();
            GPS_Disengage();
            ITrafficMgr::Get()->FlushAllTraffic(true);
            ICopMgr::Get()->ResetCopsForRestart(true);
            ICopMgr::Get()->LockoutCops(false);
            ICopMgr::Get()->PursueAtHeatLevel(1);
        }
    }
    if(mWarpStartPursuit)
    {
        if(!ICopMgr::Get()->PlayerPursuitHasCop())
        {
            ICopMgr::Get()->PursueAtHeatLevel(1);
            goto checkFade;
        }
        mWarpStartPursuit=false;
    }
    mWarping=false;
checkFade:
    if(!mWarping)
    {
        void* eventStorage=Event::operator new(sizeof(EFadeScreenOff));
        if(eventStorage) ::new(eventStorage) EFadeScreenOff(GAMEPLAY_SYMBOL_FADE_SCREEN_OFF);
    }
}

void GManager::PcShowPursuitBreakerIcons(int section)
{
    for(unsigned int index=0;index<mNumIcons;++index)
    {
        GIcon* icon=mIcons[index];
        if(icon->GetType()==GIcon::kType_PursuitBreaker &&
           (section==-1 || section==icon->GetSectionID() || section==icon->GetCombinedSectionID()))
            icon->Show();
    }
}

void GManager::RefreshEngageTriggerIcons()
{
    for(GObjectIterator<GTrigger> iter(GAMEPLAY_SYMBOL_TRIGGER_OBJECT_FILTER);iter.IsValid();iter.Advance())
    {
        static const unsigned int key = GAMEPLAY_ATTRIBUTE_KEY_TARGET_ACTIVITY;
        GActivity* activity = static_cast<GActivity*>(iter.GetInstance()->GetConnectedInstance(key, 0));
        if(activity)
        {
            GRaceParameters* raceParms=GRaceDatabase::Get().GetRaceFromKey(activity->GetCollection());
            const bool completed=GRaceDatabase::Get().CheckRaceScoreFlags(raceParms->GetEventHash(),GRaceDatabase::kCompleted_ContextCareer);
            const bool unlocked=GRaceDatabase::Get().CheckRaceScoreFlags(raceParms->GetEventHash(),GRaceDatabase::kUnlocked_Career);
            if(unlocked && !completed) iter.GetInstance()->ShowIcon();
            else iter.GetInstance()->HideIcon();
        }
    }
}

#include "../frontend/hud/FeMinimap.hpp"
#include "../world/TrackInfo.hpp"
extern "C" void MATRIX4_multyrot(const UMath::Matrix4* m4,float angle,UMath::Matrix4* resultm);

bool GManager::CalcMapCoordsForMarker(unsigned int markerKey,bVector2& outPos,float& outRotDeg)
{
    Attrib::Gen::gameplay marker(markerKey,0,0);
    if(!marker.mCollection) return false;
    const UMath::Vector3* position=static_cast<const UMath::Vector3*>(marker.GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_POSITION,0));
    if(!position) position=static_cast<const UMath::Vector3*>(Attrib::DefaultDataArea(12));
    TrackInfo* track=TrackInfo::GetTrackInfo(2000);
    bVector2 worldPos(position->x, position->y);
    Minimap::ConvertPos(worldPos,outPos,track);
    UMath::Matrix4 rotMat;
    UMath::Vector3 forwardVec; forwardVec.x=0.0f; forwardVec.y=0.0f; forwardVec.z=1.0f;
    rotMat=UMath::Matrix4::kIdentity;
    const float* rotation=static_cast<const float*>(marker.GetAttributePointer(GAMEPLAY_ATTRIBUTE_KEY_ROTATION,0));
    if(!rotation) rotation=static_cast<const float*>(Attrib::DefaultDataArea(4));
    const float angle=static_cast<float>(static_cast<float>(*rotation)*-0.00277777784503996372222900390625f);
    MATRIX4_multyrot(&rotMat,angle,&rotMat);
    PcRotateVector3ByMatrix4(forwardVec,rotMat,forwardVec);
    outRotDeg=static_cast<float>(static_cast<unsigned int>(bATan(-forwardVec.x,forwardVec.z))*0.0054931640625f);
    return true;
}

void GManager::GetRespawnLocation(UMath::Vector3& startLoc,UMath::Vector3& initialVec)
{
    const unsigned int markerKey=GetRespawnMarker();
    Attrib::Gen::gameplay marker(markerKey,0,0);
    const UMath::Vector3& position=marker.Position();
    const float x=position.x;
    const float z=position.z;
    const float y=position.y;
    startLoc.x=-y; startLoc.y=z; startLoc.z=x;
    UMath::Matrix4 rotMat=UMath::Matrix4::kIdentity;
    initialVec.x=0.0f; initialVec.y=0.0f; initialVec.z=1.0f;
    rotMat=UMath::Matrix4::kIdentity;
    const float angle=static_cast<float>((marker.Rotation())*-0.00277777784503996372222900390625f);
    MATRIX4_multyrot(&rotMat,angle,&rotMat);
    PcRotateVector3ByMatrix4(initialVec,rotMat,initialVec);
}

const char* GManager::PcGetVehicleCacheName() const
{
    return "GManager";
}

#pragma optimize("y", off)
eVehicleCacheResult GManager::OnQueryVehicleCache(const IVehicle* removethis,const IVehicleCache* whosasking) const
{
    StockCarMap& stockCars=const_cast<GManager*>(this)->mStockCars;
    for(StockCarMap::iterator iter=stockCars.begin();iter!=stockCars.end();++iter)
    {
        IVehicle* stockVehicle=iter->second->PcQueryInterface<IVehicle>();
        if(stockVehicle && stockVehicle==removethis)
        {
            if(PcCompareCOMIdentity(whosasking,INIS::Get()))
            {
                stockCars.erase(iter);
                return VCR_DONTCARE;
            }
            return VCR_WANT;
        }
    }
    GCharacter* character=0;
    for(GCharacterList::const_iterator iter=mActiveCharacters.begin();iter!=mActiveCharacters.end();++iter)
        if((*iter)->GetSpawnedVehicle()==removethis) { character=*iter; break; }
    if(!character) return VCR_DONTCARE;
    if(character->HasStockCar()) return VCR_WANT;
    if(PcCompareCOMIdentity(whosasking,ITrafficMgr::Get())) return VCR_WANT;
    if(removethis->GetOffscreenTime()!=0.0f)
    {
        GCharacter* first=mActiveCharacters.empty()?0:mActiveCharacters.front();
        return character==first ? VCR_DONTCARE : VCR_WANT;
    }
    return VCR_WANT;
}
#pragma optimize("", on)

void GManager::OnRemovedVehicleCache(IVehicle* ivehicle)
{
    for(StockCarMap::iterator iter=mStockCars.begin();iter!=mStockCars.end();++iter)
    {
        if(PcCompareCOMIdentity(iter->second,ivehicle))
        {
            mStockCars.erase(iter);
            return;
        }
    }
}

void GManager::AttachCharacter(GCharacter* character)
{
    GCharacterList::iterator iter=mActiveCharacters.begin();
    GCharacterList::iterator end=mActiveCharacters.end();
    while(iter!=end && *iter!=character) ++iter;
    if(iter==end) mActiveCharacters.push_back(character);
}

void GManager::ReleaseStockCar(const char* carName,ISimable* stockCar)
{
    (void)carName;
    mStockCars[stockCar->GetAttributes().GetCollection()]=stockCar;
}

void GManager::LoadSpeedTraps(GSpeedTrap* src,unsigned int count)
{
    for(unsigned int onLoading=0;onLoading<count;++onLoading)
    {
        GSpeedTrap* loading=src+onLoading;
        const unsigned int existingCount=mNumSpeedTraps;
        for(unsigned int onExisting=0;onExisting<existingCount;++onExisting)
        {
            GSpeedTrap* existing=mSpeedTraps+onExisting;
            if(existing->mSpeedTrapKey==loading->mSpeedTrapKey)
            {
                *existing=*loading;
                break;
            }
        }
    }
}

#include "../interfaces/simables/IArticulatedVehicle.h"

ISimable* GManager::GetStockCar(const char* carName)
{
    const unsigned int carHash = Attrib::StringHash32(carName);
    StockCarMap::iterator iterExisting = mStockCars.find(carHash);
    if (iterExisting == mStockCars.end())
        return 0;
    ISimable* simable = iterExisting->second;
    mStockCars.erase(iterExisting);
    return simable;
}

ISimable* GManager::PcTakeFallbackStockCar()
{
    GRaceParameters* activityRace = GRaceStatus::Get().GetRaceParameters();
    if (activityRace && static_cast<int>(activityRace->GetRaceType()) != 2)
        return 0;
    UTL::Std::vector<StockCarMap::iterator> candidates;
    candidates.reserve(mStockCars.size());
    for (StockCarMap::iterator stockCarEntry = mStockCars.begin();
         stockCarEntry != mStockCars.end(); ++stockCarEntry)
    {
        if (!stockCarEntry->second || !stockCarEntry->second->PcQueryInterface<IArticulatedVehicle>())
            candidates.push_back(stockCarEntry);
    }
    if (candidates.empty())
        return 0;
    StockCarMap::iterator selected = candidates[bRandom(static_cast<int>(candidates.size()))];
    ISimable* currentSimable = selected->second;
    mStockCars.erase(selected);
    return currentSimable;
}

void GManager::UnspawnAllCharacters()
{
    while (!mActiveCharacters.empty())
        mActiveCharacters.front()->Unspawn();
    mActiveCharacters.ReleaseStorage();
}

void GManager::AllocateStreamingBuffers()
{
    GVault* largestBinVault = 0;
    GVault* largestRaceVault = 0;
    for (unsigned int onBin = 0; onBin < GRaceDatabase::Get().GetBinCount(); ++onBin)
    {
        GVault* binVault = GRaceDatabase::Get().GetBin(onBin)->GetChildVault();
        if (binVault && !((binVault->mFlags & 1u) != 0) &&
            (!largestBinVault || binVault->GetFootprint() > largestBinVault->GetFootprint()))
            largestBinVault = binVault;
    }
    for (unsigned int onRace = 0; onRace < GRaceDatabase::Get().GetRaceCount(); ++onRace)
    {
        GVault* raceVault = GRaceDatabase::Get().GetRaceParameters(onRace)->GetChildVault();
        if (raceVault && !((raceVault->mFlags & 1u) != 0) &&
            (!largestRaceVault || raceVault->GetFootprint() > largestRaceVault->GetFootprint()))
            largestRaceVault = raceVault;
    }
    mBinSlotSize = largestBinVault ? largestBinVault->GetFootprint() : 0;
    mRaceSlotSize = largestRaceVault ? largestRaceVault->GetFootprint() : 0;
    mStreamedBinSlots = new unsigned char[mBinSlotSize];
    mStreamedRaceSlots = new unsigned char[mRaceSlotSize];
    unsigned int loadDataSize = 0;
    for (unsigned int onVault = 0; onVault < mVaultCount; ++onVault)
        if (((mVaults[onVault].mFlags & 1u) == 0) && loadDataSize <= mVaults[onVault].mVltSize)
            loadDataSize = mVaults[onVault].mVltSize;
    mTempLoadData = new unsigned char[loadDataSize];
}

void GManager::AllocateInstanceMap()
{
    mMaxObjects = 0;
    unsigned int maximumTransientObjects = 0;
    for (unsigned int onVault = 0; onVault < mVaultCount; ++onVault)
    {
        const GVault& vault = mVaults[onVault];
        if (((vault.mFlags & 1u) != 0))
            mMaxObjects += vault.mGameObjCount;
        else if (maximumTransientObjects < vault.mGameObjCount)
            maximumTransientObjects = vault.mGameObjCount;
    }
    mMaxObjects += 2u * maximumTransientObjects;
    const unsigned int minHashEntries = mMaxObjects + (mMaxObjects >> 1);
    unsigned int tableSize = 256;
    while (tableSize < minHashEntries)
        tableSize <<= 1;
    mInstanceHashTableSize = tableSize;
    mInstanceHashTableMask = tableSize - 1;
    const unsigned int tableBytes = tableSize * sizeof(HashEntry);
    mKeyToInstanceMap = static_cast<HashEntry*>(bMalloc(static_cast<int>(tableBytes), 0));
    std::memset(mKeyToInstanceMap, 0, tableBytes);
}

void GManager::InitializeRaceStreaming()
{
    AllocateStreamingBuffers();
    AllocateInstanceMap();
    UnloadTransientVaults();
    const unsigned int nodeCount = 3u * mMaxObjects;
    const unsigned int tableBytes = mGameplayClass->GetTableNodeSize() * nodeCount;
    const_cast<Attrib::Class*>(mGameplayClass)->SetTableBuffer(0, tableBytes);
    bFree(mClassTempBuffer);
    mClassTempBuffer = 0;
    bFree(mLoadingPackImage);
    mLoadingPackImage = 0;
}

#include "../frontend/menuscreens/Ingame/uiWorldMap.hpp"
#include "../world/Rain.hpp"

struct LZHeader
{
    unsigned int ID;
    unsigned char Version;
    unsigned char HeaderSize;
    unsigned short Flags;
    unsigned int UncompressedSize;
    unsigned int CompressedSize;
};
void LZByteSwapHeader(LZHeader* header);
unsigned int LZDecompress(unsigned char* source, unsigned char* destination);

class ECellCall : public Event
{
public:
    struct StaticData : public Event::StaticData { int fID; };
    ECellCall(int pID);
    virtual ~ECellCall();
    virtual const char* GetEventName() const;
private:
    int fID;
};

void GManager::Init(const char* vaultPackName)
{
    EncodedIntegerRegistration registration = {
        &gameplayIntegerMutation, &gameplayIntegerAllocation
    };
    const unsigned int registrationAddress = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&registration));
    unsigned int encoded = EncodeGameplayInteger(registrationAddress,
                                                 registrationAddress);
    ApplyGameplayEncodedCommand(GAMEPLAY_COMMAND_REGISTER_MANAGER, encoded);
    unsigned int value = MultiplyGameplayEncodedIntegers(GAMEPLAY_COMMAND_MANAGER_SCALE,
                                                        GAMEPLAY_COMMAND_MANAGER_MULTIPLIER);
    encoded = EncodeGameplayInteger(23u, 23u);
    ApplyGameplayEncodedCommand(GAMEPLAY_COMMAND_MANAGER_COMPARISON_VALUE, encoded);
    value = AddGameplayEncodedIntegers(value, GAMEPLAY_COMMAND_MANAGER_SCALE);
    encoded = EncodeGameplayInteger(2u, 2u);
    ApplyGameplayEncodedCommand(GAMEPLAY_COMMAND_SET_MANAGER_MODE, encoded);
    if (CompareGameplayEncodedIntegers(value, GAMEPLAY_COMMAND_MANAGER_COMPARISON_VALUE) == GAMEPLAY_COMMAND_SKIP_MANAGER_CREATION)
        return;
    mObj = new ("GManager", 0) GManager(vaultPackName);
    mObj->InitializeVaults();
}

GManager::GManager(const char* vaultPackName)
    : UTL::COM::Object(1), IVehicleCache(this),
      mVaultPackFileName(vaultPackName), mVaultPackFile(0), mVaultCount(0),
      mVaults(0), mVaultNameStrings(0), mLoadingPackImage(0),
      mBinSlotSize(0), mStreamedBinSlots(0),
      mRaceSlotSize(0), mStreamedRaceSlots(0), mTempLoadData(0),
      mTransientPoolNumber(0), mTransientPoolMemory(0),
      mGameplayClass(0), mMilestoneClass(0), mAttributeKeyShiftTo24(0),
      mCollectionKeyShiftTo32(0), mMaxObjects(0), mClassTempBuffer(0),
      mInstanceHashTableSize(0), mInstanceHashTableMask(0),
      mWorstHashCollision(0), mKeyToInstanceMap(0),
      mNumMilestones(0), mMilestones(0), mNumSpeedTraps(0), mSpeedTraps(0),
      mNumBountySpawnPoints(0), mFreeRoamStartMarker(0),
      alternateFreeRoamStartMarker(0), useAlternateFreeRoamStartMarker(false),
      mStartFreeRoamPursuit(false), mQueuedPursuitMinHeat(0.0f),
      mInGameplay(false), mOverrideFreeRoamStartMarker(0),
      mObjectStateBuffer(0), mObjectStateBufferFree(0), mObjectStateBufferSize(0),
      mWarping(false), mWarpStartPursuit(false), mWarpTargetMarker(0),
      mNumIcons(0), mNumVisibleIcons(0), mIcons(0),
      mPursuitBreakerIconsShown(false), mHidingSpotIconsShown(false),
      mEventIconsShown(false), mMenuGateIconsShown(false),
      mSpeedTrapIconsShown(false), additionalIconState(false),
      mAllowEngageEvents(false), mAllowEngageSafehouse(false), mAllowMenuGates(false),
      pendingWorldReloadRaceHash(0)
{
    mGameplayClass = Attrib::Database::Get()->GetClass(GAMEPLAY_ATTRIBUTE_KEY_GAMEPLAY);
    mMilestoneClass = Attrib::Database::Get()->GetClass(GAMEPLAY_ATTRIBUTE_KEY_MILESTONE_TYPES);
    mBinVaultInSlot[0] = 0;
    mRaceVaultInSlot[0] = 0;
    std::memset(mHidingSpotFound, 0, sizeof(mHidingSpotFound));
    std::memset(mBountySpawnPoint, 0, sizeof(mBountySpawnPoint));
    mActiveCharacters.reserve(16);
    AllocateObjectStateStorage();
    ResetAllGameplayData();
}

GManager::~GManager()
{
    mActiveCharacters.ReleaseStorage();
    ReleaseSpeedTraps();
    ReleaseMilestones();
    FreeAllIcons();
    ClearStockCars();
    UnloadCoreVault();
    ReleaseIcons();
    ReleaseInstanceMap();
    ReleaseStreamingBuffers();
    ReleaseObjectStateStorage();
    DestroyVaults();
    if (mVaultPackFile)
    {
        bClose(mVaultPackFile);
        mVaultPackFile = 0;
    }
}

void GManager::InitializeVaults()
{
    char filename[128];
    bStrCpy(filename, mVaultPackFileName);
    bStrCpy(const_cast<char*>(bStrIStr(filename, ".BIN")), ".LZC");
    unsigned char* compressed = static_cast<unsigned char*>(bGetFile(filename, 0, 0));
    LZByteSwapHeader(reinterpret_cast<LZHeader*>(compressed));
    const unsigned int imageSize = reinterpret_cast<LZHeader*>(compressed)->UncompressedSize;
    unsigned char* imageData = static_cast<unsigned char*>(bMalloc(imageSize, B_MEMORY_ALIGN_64_FROM_TOP));
    LZDecompress(compressed, imageData);
    bFree(compressed);
    mLoadingPackImage = reinterpret_cast<AttribVaultPackImage*>(imageData);
    const unsigned int tableBytes = mGameplayClass->GetTableNodeSize() << 14;
    mClassTempBuffer = bMalloc(tableBytes, B_MEMORY_FROM_TOP);
    const_cast<Attrib::Class*>(mGameplayClass)->SetTableBuffer(mClassTempBuffer, tableBytes);
    BuildVaultTable(mLoadingPackImage);
    FindVault("gpcore")->LoadResident(mLoadingPackImage);
    PreloadTransientVaults(mLoadingPackImage);
    FindKeyReductionShifts();
    AllocateIcons();
    AllocateMilestones();
    AllocateSpeedTraps();
    FindBountySpawnPoints();
    RefreshZoneIcons();
    FreeDisposableIcons(GIcon::kType_PursuitBreaker);
    ForEachTrackPositionMarker(&GManager::AddIconForTrackMarker, bStringHash("IconMarker"));
    if (mInGameplay)
        SpawnAllLoadedSectionIcons();
}

#pragma inline_depth(0)
void GManager::FreeIconAt(unsigned int index)
{
    if (mNumIcons <= 0)
        return;
    GIcon* icon = mIcons[index];
    if (icon)
    {
        if (icon == WorldMap::mGPSingIcon)
            WorldMap::ClearGPSing();
        delete mIcons[index];
        mIcons[index] = 0;
    }
    if (index + 1 < mNumIcons)
    {
        if (index + 1 < mNumVisibleIcons)
        {
            mIcons[index] = mIcons[mNumVisibleIcons - 1];
            if (mNumIcons > mNumVisibleIcons)
                mIcons[mNumVisibleIcons - 1] = mIcons[mNumIcons - 1];
        }
        else
        {
            mIcons[index] = mIcons[mNumIcons - 1];
        }
    }
    if (index < mNumVisibleIcons)
        --mNumVisibleIcons;
    --mNumIcons;
}
#pragma inline_depth()

void GManager::DispatchSMSMessage(int smsID)
{
    SMSMessage* message = FEDatabase->GetCareerSettings()->GetSMSMessage(smsID);
    if (message && message->Flags == 0)
    {
        message->Flags = 2;
        message->receivedOrder_ = FEDatabase->GetCareerSettings()->PcNextSMSReceivedOrder();
        new ECellCall(smsID);
    }
}

void GManager::UpdatePendingSMS()
{
    if (!mPendingSMS.empty() && CanPlaySMS())
    {
        const int smsID = PushSMSToInbox();
        if (smsID != -1)
            new EShowSMS(smsID);
        IPlayer* player = IPlayer::First(PLAYER_LOCAL);
        IHud* hud = player ? player->GetHud() : 0;
        IMenuZoneTrigger* trigger = 0;
        if (hud) hud->PcQueryInterface(&trigger);
        if (trigger)
            trigger->EnterTriggerForAutoSave();
    }
}

bool pursuitMilestoneLookupEnabled;
static const char* pursuitMilestoneLookupNames[] =
{
    "cops_damaged", "cops_destroyed_in_pursuit", "cost_to_state_in_pursuit",
    "pursuit_evasion_time", "pursuit_length", "roadblocks_dodged",
    "tire_spikes_dodged", "total_infractions", "bounty_in_pursuit"
};

void GManager::UpdatePursuit()
{
    const bool roaming = GRaceStatus::Get().GetPlayMode() == GRaceStatus::kPlayMode_Roaming;
    IPursuit* pursuit = 0;
    IPerpetrator* perp = 0;
    GetPlayerPursuitInterfaces(pursuit, perp);
    bool inPursuit = false;
    bool coolDown = false;
    if (pursuit)
    {
        const int pursuitCost = static_cast<int>(pursuit->CalcTotalCostToState());
        GManager::Get().TrackValue("cost_to_state_in_pursuit", static_cast<float>(pursuitCost));
        inPursuit = true;
        coolDown = pursuit->GetPursuitStatus() == PS_COOL_DOWN;
    }
    GRaceStatus::Get().PauseRaceMasterTimer(coolDown);
    if (perp)
    {
        const int costToState = perp->GetCostToState();
        GManager::Get().TrackValue("cost_to_state", static_cast<float>(costToState));
        const unsigned int destroyedCopPoints = static_cast<unsigned int>(perp->GetPendingRepPointsFromCopDestruction());
        const unsigned int normalPoints = static_cast<unsigned int>(perp->GetPendingRepPointsNormal());
        const int pursuitBounty = static_cast<int>(destroyedCopPoints + normalPoints);
        GManager::Get().TrackValue("bounty_in_pursuit", static_cast<float>(pursuitBounty));
    }
    GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
    const bool challenge = race && race->GetIsChallengeSeriesRace();
    mHidingSpotIconsShown = (roaming || challenge) && inPursuit && coolDown;
    mPursuitBreakerIconsShown = (roaming || challenge ||
        (GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters() &&
         GRaceStatus::Get().GetRaceParameters()->PcUsesArrestSpeechCellCallRule())) &&
        inPursuit && !coolDown;
    if (pursuitMilestoneLookupEnabled)
        for (int printMilestone = 0; printMilestone != 9; ++printMilestone)
            Attrib::StringToKey(pursuitMilestoneLookupNames[printMilestone]);
}

void GManager::ClearAllSessionData()
{
    mSessionStateBlocks.clear();
    DefragObjectStateStorage();
}

void GManager::EndGameplay()
{
    UnspawnAllCharacters();
    ClearStockCars();
    for (unsigned int onVault = 0; onVault < mVaultCount; ++onVault)
        if (mVaults[onVault].IsLoaded())
            mVaults[onVault].DestroyGameplayObjects();
    UnspawnAllIcons();
    ClearAllSessionData();
    WCollisionAssets::Get().RemovePackLoadCallback(&GManager::NotifyCollisionPackLoaded);
    GRaceDatabase::Get().ClearStartupRace();
    mWorstHashCollision = 0;
    mOverrideFreeRoamStartMarker = 0;
    mInGameplay = false;
    SetOverRideRainIntensity(0.0f);
}

#include "../Misc/MD5.hpp"
#include <cstdint>

bool GManager::SaveGameplayData(unsigned char* dest, unsigned int maxSize)
{
    std::memset(dest, 0, maxSize);
    unsigned char* destStart = dest;
    GObjectIterator<GActivity> activities(~0u);
    while (activities.IsValid())
    {
        activities.GetInstance()->SerializeVars(false);
        activities.Advance();
    }
    if (maxSize < 128)
        return false;
    SavedGameplayDataHeader* gameplayHeader = reinterpret_cast<SavedGameplayDataHeader*>(dest);
    gameplayHeader->mMagic = GAMEPLAY_SYMBOL_SAVE_HEADER_MAGIC;
    gameplayHeader->mVersion = 8;
    gameplayHeader->mNumPersistent = static_cast<unsigned int>(mPersistentStateBlocks.size());
    dest += 128;
    for (ObjectStateMap::iterator iter = mPersistentStateBlocks.begin();
         iter != mPersistentStateBlocks.end(); ++iter)
    {
        ObjectStateBlockHeader* header = iter->second;
        const unsigned int allocSize = (header->mSize + 23u) & ~15u;
        if (dest + allocSize > destStart + maxSize)
            return false;
        std::memcpy(dest, header, allocSize);
        dest += allocSize;
    }
    dest = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(dest) + 15u) & ~std::uintptr_t(15u));
    gameplayHeader->mNumSavedTimers = SaveTimerInfo(reinterpret_cast<SavedTimerInfo*>(dest));
    dest += gameplayHeader->mNumSavedTimers * sizeof(SavedTimerInfo);
    dest = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(dest) + 15u) & ~std::uintptr_t(15u));
    gameplayHeader->mNumMilestoneTypes = SaveMilestoneInfo(reinterpret_cast<MilestoneTypeInfo*>(dest));
    dest += gameplayHeader->mNumMilestoneTypes * sizeof(MilestoneTypeInfo);
    dest = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(dest) + 15u) & ~std::uintptr_t(15u));
    std::memcpy(dest, mMilestones, mNumMilestones * sizeof(GMilestone));
    gameplayHeader->mNumMilestoneRecords = mNumMilestones;
    dest += mNumMilestones * sizeof(GMilestone);
    dest = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(dest) + 15u) & ~std::uintptr_t(15u));
    std::memcpy(dest, mSpeedTraps, mNumSpeedTraps * sizeof(GSpeedTrap));
    gameplayHeader->mNumSpeedTrapRecords = mNumSpeedTraps;
    dest += mNumSpeedTraps * sizeof(GSpeedTrap);
    dest = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(dest) + 15u) & ~std::uintptr_t(15u));
    gameplayHeader->mNumHidingSpotFlags = 512;
    std::memcpy(dest, mHidingSpotFound, sizeof(mHidingSpotFound));
    dest += sizeof(mHidingSpotFound);
    dest = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(dest) + 15u) & ~std::uintptr_t(15u));
    gameplayHeader->mNumBytesBinStats = GRaceDatabase::Get().SerializeBins(dest);
    dest += gameplayHeader->mNumBytesBinStats;
    dest = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(dest) + 15u) & ~std::uintptr_t(15u));
    gameplayHeader->mNumPendingSMS = SaveSMSInfo(reinterpret_cast<int*>(dest));
    dest += gameplayHeader->mNumPendingSMS * sizeof(int);
    dest = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(dest) + 15u) & ~std::uintptr_t(15u));
    *reinterpret_cast<unsigned int*>(dest) = GManager::Get().mFreeRoamStartMarker;
    dest += sizeof(unsigned int);
    dest = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(dest) + 15u) & ~std::uintptr_t(15u));
    *reinterpret_cast<unsigned int*>(dest) = GManager::Get().alternateFreeRoamStartMarker;
    MD5 md5;
    md5.Update(destStart + sizeof(gameplayHeader->mChecksum), static_cast<int>(maxSize - sizeof(gameplayHeader->mChecksum)));
    const int checksumLength = md5.GetRawLength();
    const void* checksum = md5.GetRaw();
    std::memcpy(gameplayHeader->mChecksum, checksum, checksumLength);
    return true;
}

bool GManager::LoadGameplayData(unsigned char* src, unsigned int maxSize)
{
    if (maxSize < 128)
        return false;
    SavedGameplayDataHeader* gameplayHeader = reinterpret_cast<SavedGameplayDataHeader*>(src);
    unsigned char* cursor = src + 128;
    MD5 md5;
    md5.Update(src + sizeof(gameplayHeader->mChecksum), static_cast<int>(maxSize - sizeof(gameplayHeader->mChecksum)));
    const int checksumLength = md5.GetRawLength();
    const void* checksum = md5.GetRaw();
    if (std::memcmp(gameplayHeader->mChecksum, checksum, checksumLength) != 0 ||
        gameplayHeader->mMagic != GAMEPLAY_SYMBOL_SAVE_HEADER_MAGIC || gameplayHeader->mVersion < 8)
        return false;
    ResetAllGameplayData();
    for (unsigned int onBlock = 0; onBlock < gameplayHeader->mNumPersistent; ++onBlock)
    {
        ObjectStateBlockHeader* header = reinterpret_cast<ObjectStateBlockHeader*>(cursor);
        const unsigned int allocSize = (header->mSize + 23u) & ~15u;
        void* data = AllocObjectStateBlock(header->mKey, header->mSize, true);
        if (data)
            std::memcpy(data, header + 1, header->mSize);
        cursor += allocSize;
    }
    cursor = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(cursor) + 15u) & ~std::uintptr_t(15u));
    LoadTimerInfo(reinterpret_cast<SavedTimerInfo*>(cursor), gameplayHeader->mNumSavedTimers);
    cursor += gameplayHeader->mNumSavedTimers * sizeof(SavedTimerInfo);
    cursor = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(cursor) + 15u) & ~std::uintptr_t(15u));
    LoadMilestoneInfo(reinterpret_cast<MilestoneTypeInfo*>(cursor), gameplayHeader->mNumMilestoneTypes);
    cursor += gameplayHeader->mNumMilestoneTypes * sizeof(MilestoneTypeInfo);
    cursor = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(cursor) + 15u) & ~std::uintptr_t(15u));
    LoadMilestones(reinterpret_cast<GMilestone*>(cursor), gameplayHeader->mNumMilestoneRecords);
    cursor += gameplayHeader->mNumMilestoneRecords * sizeof(GMilestone);
    cursor = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(cursor) + 15u) & ~std::uintptr_t(15u));
    LoadSpeedTraps(reinterpret_cast<GSpeedTrap*>(cursor), gameplayHeader->mNumSpeedTrapRecords);
    cursor += gameplayHeader->mNumSpeedTrapRecords * sizeof(GSpeedTrap);
    cursor = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(cursor) + 15u) & ~std::uintptr_t(15u));
    const unsigned int hidingSpotBytes = (gameplayHeader->mNumHidingSpotFlags + 7u) >> 3;
    std::memcpy(mHidingSpotFound, cursor, hidingSpotBytes);
    cursor += hidingSpotBytes;
    cursor = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(cursor) + 15u) & ~std::uintptr_t(15u));
    cursor += GRaceDatabase::Get().DeserializeBins(cursor);
    cursor = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(cursor) + 15u) & ~std::uintptr_t(15u));
    LoadSMSInfo(reinterpret_cast<int*>(cursor), gameplayHeader->mNumPendingSMS);
    cursor += gameplayHeader->mNumPendingSMS * sizeof(int);
    cursor = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(cursor) + 15u) & ~std::uintptr_t(15u));
    const unsigned int respawnMarker = *reinterpret_cast<unsigned int*>(cursor);
    cursor += sizeof(unsigned int);
    cursor = reinterpret_cast<unsigned char*>((reinterpret_cast<std::uintptr_t>(cursor) + 15u) & ~std::uintptr_t(15u));
    Attrib::Gen::gameplay respawnAttributes(respawnMarker, 0, 0);
    if (respawnAttributes.GetConstCollection())
        GManager::Get().mFreeRoamStartMarker = respawnMarker;
    const unsigned int alternateMarker = *reinterpret_cast<unsigned int*>(cursor);
    Attrib::Gen::gameplay alternateAttributes(alternateMarker, 0, 0);
    if (alternateAttributes.GetConstCollection())
        GManager::Get().alternateFreeRoamStartMarker = alternateMarker;
    return true;
}

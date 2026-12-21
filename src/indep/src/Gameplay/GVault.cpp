#include "../misc/AttribVaultPack.h"
#include "GManager.h"
#include "GRaceDatabase.h"
#include "GRuntimeInstance.h"
#include "../world/WTrigger.h"
#include "../misc/AttribAlloc.h"
#include "../../libs/support/utility/FastMem.h"
#include "../../bware/inc/bware.hpp"
#include <cstring>
#include <new>

namespace Attrib { class Vault; }
class LoggingAttribAllocator;
struct GObjectBlock;
struct AttribVaultPackEntry;
struct AttribVaultPackImage;

// Original GVault declaration. There is no separate GVault header in the
// debug source inventory; the same declaration is retained in its callers.
class GVault
{
    friend class GRaceParameters;
    friend class GManager;
    friend class GRaceDatabase;
    friend class GRaceCustom;
    friend class GRaceBin;
    friend class GRaceStatus;
public:
    GVault(AttribVaultPackEntry* entry, const char* name);
    ~GVault();
    void LoadResident(AttribVaultPackImage* image);
    void PreloadTransient(AttribVaultPackImage* image, int pool);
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



#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(GVault) == 64, "PC vault layout");
static_assert(sizeof(AttribVaultPackEntry) == 20, "PC vault-pack entry layout");
#endif

GVault::GVault(AttribVaultPackEntry* entry, const char* name)
{
    mVault = 0;
    mVaultName = name;
    mFlags = 0;
    mBinResidentData = 0;
    mBinOffset = entry->mBinOffset;
    mBinSize = (entry->mBinSize + 15u) & ~15u;
    mVltOffset = entry->mVltOffset;
    mVltSize = (entry->mVltSize + 15u) & ~15u;
    mAttribAllocator = 0;
    mAttribObjSize = 0;
    mAttribAllocChecksum = 0;
    mAttribTransientData = 0;
    mGameObjSize = 0;
    mGameObjCount = 0;
    mGameObjBlock = 0;
    mGameObjData = 0;
}

GVault::~GVault()
{
    if (IsLoaded())
        Unload();
}

const char* GVault::GetName() const
{
    return mVaultName;
}


GObjectBlock* GVault::GetObjectBlock() const
{
    return mGameObjBlock;
}

unsigned int GVault::GetObjectCount() const
{
    return mGameObjCount;
}


unsigned int GVault::GetDataOffset() const
{
    return mBinOffset;
}

unsigned int GVault::GetDataSize() const
{
    return mBinSize;
}

unsigned int GVault::GetLoadDataOffset() const
{
    return mVltOffset;
}

unsigned int GVault::GetLoadDataSize() const
{
    return mVltSize;
}

bool GVault::IsLoaded() const
{
    return mVault != 0;
}

bool GVault::IsResident() const
{
    return (mFlags & 1u) != 0;
}

bool GVault::IsTransient() const
{
    return (mFlags & 1u) == 0;
}

bool GVault::IsRaceBin() const
{
    unsigned int flags = mFlags >> 1;
    return (flags & 1u) ? true : false;
}

void GVault::SetRaceBin()
{
    mFlags |= 2u;
}

void GVault::LoadSyncTransient()
{
    GManager::Get().LoadVaultSync(this);
}

// R09 vault and gameplay-object lifecycle.
bool AddDepFile(const char* name, void* data, unsigned int size);
Attrib::Vault* AddVault(const char* name, void* data, unsigned int size);
bool RemoveDepFile(const char* name);
void RemoveVault(const char* name);

struct _type_ID_AttribKeyList;
class GTrigger; class GMarker; class GCharacter; class GActivity; class GState; class GHandler;
struct GObjectBlock
{
    GVault* mVault;
    unsigned char* mObjectBuffer;
    unsigned int mObjectCount[6];
    unsigned int mObjectSize[6];
    GRuntimeInstance* mObjectList[6];
    GObjectBlock(GVault* vault, unsigned char* buffer);
    ~GObjectBlock();
    void Initialize(unsigned int size);
    static unsigned int CalcSpaceRequired(GVault* vault, unsigned int* count);
    static bool CollectionIsInstanceOfTemplate(Attrib::Gen::gameplay& object, Attrib::Gen::gameplay& objectTemplate);
    static unsigned int CalcNumConnections(unsigned int key);
    template<class T> unsigned int CreateObjects(GVault* vault, unsigned char* buffer);
    template<class T> void DeleteObjects();
};
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(GObjectBlock) == 80, "PC gameplay object-block layout");
#endif

class LoggingAttribAllocator : public IAttribAllocator
{
public:
    static void* operator new(size_t size);
    static void operator delete(void* memory, size_t size);
    virtual ~LoggingAttribAllocator();
    unsigned int GetChecksum() const;
    unsigned int GetByteCount() const;
protected:
    LoggingAttribAllocator();
    void LogAlloc(unsigned int bytes, const char* name);
    void LogFree(unsigned int bytes, const char* name);
    unsigned int mChecksum;
    unsigned int mAllocCount;
    unsigned int mAllocBytes;
    unsigned int mFreeCount;
    unsigned int mFreeBytes;
};
class PreloadingAttribAllocator : public LoggingAttribAllocator
{
public:
    PreloadingAttribAllocator(int pool);
    ~PreloadingAttribAllocator() ;
    void* Allocate(unsigned int bytes, const char* name) ;
    void Free(void* memory, unsigned int bytes, const char* name) ;
private:
    int mPoolNum;
};
class BlockLoadingAttribAllocator : public LoggingAttribAllocator
{
public:
    BlockLoadingAttribAllocator(unsigned char* buffer, unsigned int bytes, unsigned int checksum);
    ~BlockLoadingAttribAllocator() ;
    void* Allocate(unsigned int bytes, const char* name) ;
    void Free(void* memory, unsigned int bytes, const char* name) ;
    void VerifyAllocations();
private:
    unsigned char* mAllocPtr;
    unsigned int mAvailBytes;
    unsigned int mTargetChecksum;
};

LoggingAttribAllocator::LoggingAttribAllocator()
{
    mChecksum = 0xEA0FF1CEu;
    mAllocCount = 0;
    mAllocBytes = 0;
    mFreeCount = 0;
    mFreeBytes = 0;
}

PreloadingAttribAllocator::PreloadingAttribAllocator(int pool)
{
    mPoolNum = pool;
}

BlockLoadingAttribAllocator::BlockLoadingAttribAllocator(unsigned char* buffer, unsigned int bytes, unsigned int checksum)
{
    mAllocPtr = buffer;
    mAvailBytes = bytes;
    mTargetChecksum = checksum;
}

void LoggingAttribAllocator::LogAlloc(unsigned int bytes, const char* name )
{
    ++mAllocCount;
    mAllocBytes += bytes;
}

void LoggingAttribAllocator::LogFree(unsigned int bytes, const char* name )
{
    ++mFreeCount;
    mFreeBytes += bytes;
}

unsigned int LoggingAttribAllocator::GetChecksum() const
{
    return mChecksum;
}

unsigned int LoggingAttribAllocator::GetByteCount() const
{
    return mAllocBytes;
}

void* LoggingAttribAllocator::operator new(size_t size)
{
    return gFastMem.Alloc(size, 0);
}

void LoggingAttribAllocator::operator delete(void* memory, size_t size)
{
    gFastMem.Free(memory, size, 0);
}

LoggingAttribAllocator::~LoggingAttribAllocator()
{

}

PreloadingAttribAllocator::~PreloadingAttribAllocator()
{

}

BlockLoadingAttribAllocator::~BlockLoadingAttribAllocator()
{

}

void* PreloadingAttribAllocator::Allocate(unsigned int bytes, const char* name)
{
    bytes = (bytes + 15u) & ~15u;
    LogAlloc(bytes, name);
    return bMalloc(bytes, mPoolNum & 15);
}

void PreloadingAttribAllocator::Free(void* ptr, unsigned int bytes, const char* name)
{
    bytes = (bytes + 15u) & ~15u;
    LogFree(bytes, name);
    bFree(ptr);
}

void* BlockLoadingAttribAllocator::Allocate(unsigned int bytes, const char* name)
{
    bytes = (bytes + 15u) & ~15u;
    LogAlloc(bytes, name);
    unsigned char* result = mAllocPtr;
    mAllocPtr += bytes;
    mAvailBytes -= bytes;
    return result;
}

void BlockLoadingAttribAllocator::Free(void* memory , unsigned int bytes, const char* name)
{
    bytes = (bytes + 15u) & ~15u;
    LogFree(bytes, name);
    mAvailBytes += bytes;
}

void GVault::LoadResident(AttribVaultPackImage* packImage)
{
    unsigned char* binBlock = packImage->GetData(mBinOffset);
    unsigned char* vltBlock = packImage->GetData(mVltOffset);
    char binFileName[128], vltFileName[128], allocationName[128];
    bSPrintf(binFileName, "%s.bin", mVaultName);
    bSPrintf(vltFileName, "%s.vlt", mVaultName);
    bSPrintf(allocationName, "Gameplay resident data: %s", binFileName);
    mBinResidentData = static_cast<unsigned char*>(bMalloc(mBinSize, 0));
    memcpy(mBinResidentData, binBlock, mBinSize);
    AddDepFile(binFileName, mBinResidentData, mBinSize);
    mVault = AddVault(vltFileName, vltBlock, mVltSize);
    mGameObjSize = (GObjectBlock::CalcSpaceRequired(this, &mGameObjCount) + sizeof(GObjectBlock) + 15u) & ~15u;
    mGameObjData = static_cast<unsigned char*>(bMalloc(mGameObjSize, 0x400));
    mFlags |= 1u;
}

void GVault::PreloadTransient(AttribVaultPackImage* packImage, int pool_num)
{
    unsigned char* binBlock = packImage->GetData(mBinOffset);
    unsigned char* vltBlock = packImage->GetData(mVltOffset);
    char binFileName[128], vltFileName[128];
    bSPrintf(binFileName, "%s.bin", mVaultName);
    bSPrintf(vltFileName, "%s.vlt", mVaultName);
    PreloadingAttribAllocator* allocator = new PreloadingAttribAllocator(pool_num);
    IAttribAllocator* oldAllocator = AttribAlloc::OverrideAllocator(allocator);
    AddDepFile(binFileName, binBlock, mBinSize);
    mVault = AddVault(vltFileName, vltBlock, mVltSize);
    mAttribAllocator = allocator;
    mAttribAllocChecksum = allocator->GetChecksum();
    mAttribObjSize = allocator->GetByteCount();
    AttribAlloc::OverrideAllocator(oldAllocator);
    mGameObjSize = (GObjectBlock::CalcSpaceRequired(this, &mGameObjCount) + sizeof(GObjectBlock) + 15u) & ~15u;
}

unsigned int GVault::InitTransient(unsigned char* binBlock, unsigned char* vltBlock)
{
    char binFileName[128], vltFileName[128];
    bSPrintf(binFileName, "%s.bin", mVaultName);
    bSPrintf(vltFileName, "%s.vlt", mVaultName);
    mAttribTransientData = binBlock + mBinSize;
    mGameObjData = mAttribTransientData + mAttribObjSize;
    BlockLoadingAttribAllocator* allocator = new BlockLoadingAttribAllocator(mAttribTransientData, mAttribObjSize, mAttribAllocChecksum);
    IAttribAllocator* oldAllocator = AttribAlloc::OverrideAllocator(allocator);
    AddDepFile(binFileName, binBlock, mBinSize);
    mVault = AddVault(vltFileName, vltBlock, mVltSize);
    mAttribAllocator = allocator;
    AttribAlloc::OverrideAllocator(oldAllocator);
    if (GManager::Get().GetInGameplay())
        CreateGameplayObjects();
    GRaceDatabase::Get().NotifyVaultLoaded(this);
    return mGameObjSize + mBinSize + mAttribObjSize;
}

__forceinline GObjectBlock::GObjectBlock(GVault* vault, unsigned char* buffer)
{
    mVault = vault;
    mObjectBuffer = buffer;
    for (unsigned int type = 0; type < 6; ++type) {
        mObjectCount[type] = 0;
        mObjectSize[type] = 0;
        mObjectList[type] = 0;
    }
}

__forceinline GObjectBlock::~GObjectBlock()
{
    DeleteObjects<GTrigger>();
    DeleteObjects<GMarker>();
    DeleteObjects<GCharacter>();
    DeleteObjects<GActivity>();
    DeleteObjects<GState>();
    DeleteObjects<GHandler>();
    mVault = 0;
    mObjectBuffer = 0;
    if (WTriggerManager::Exists())
        WTriggerManager::Get().ClearAllFireOnExit();
}

void GVault::CreateGameplayObjects()
{
    new (mGameObjData) GObjectBlock(this, mGameObjData + sizeof(GObjectBlock));
    mGameObjBlock = reinterpret_cast<GObjectBlock*>(mGameObjData);
    mGameObjBlock->Initialize(mGameObjSize);
}

void GVault::DestroyGameplayObjects()
{
    mGameObjBlock->~GObjectBlock();
    mGameObjBlock = 0;
}

void GVault::Unload()
{
    GRaceDatabase::Get().NotifyVaultUnloading(this);
    IAttribAllocator* oldAllocator = 0;
    if (IsTransient())
        oldAllocator = AttribAlloc::OverrideAllocator(mAttribAllocator);
    if (mGameObjBlock)
        DestroyGameplayObjects();
    if (IsResident())
        bFree(mGameObjData);
    mGameObjData = 0;
    mVault->Deinitialize();
    mVault->Release();
    mVault = 0;
    char binFileName[128], vltFileName[128];
    bSPrintf(binFileName, "%s.bin", mVaultName);
    RemoveDepFile(binFileName);
    bSPrintf(vltFileName, "%s.vlt", mVaultName);
    RemoveVault(vltFileName);
    if (oldAllocator)
        AttribAlloc::OverrideAllocator(oldAllocator);
    if (IsTransient()) {
        delete mAttribAllocator;
        mAttribAllocator = 0;
    }
    if (IsResident()) {
        delete[] mBinResidentData;
        mBinResidentData = 0;
        mFlags &= ~1u;
    }
}

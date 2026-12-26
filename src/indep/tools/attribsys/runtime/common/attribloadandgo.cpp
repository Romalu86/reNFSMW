#include "../../../../src/Identifiers/EngineLimits.hpp"
#include "../../../../src/Identifiers/Attributes.hpp"
#include "attribprivate.h"
#include <algorithm>
#include <string.h>

namespace Attrib {

enum EPtrRefType {
    PtrEnd,
    PtrNull,
    PtrSetFixupTarget,
    PtrDepRelative,
    PtrExport,
    PtrString
};

struct PtrRef {
    unsigned int mFixupOffset;
    unsigned short mPtrType;
    unsigned short mIndex;
    union {
        unsigned int mExportID;
        unsigned int mOffset;
    };
};

void* ExportManager::operator new(size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, true);
    return bytes ? AttribAlloc::Allocate(bytes, 0) : 0;
}

void ExportManager::operator delete(void* memory, size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, false);
    if (memory && bytes > 0u)
        AttribAlloc::Free(memory, bytes, 0);
}

bool ExportManager::ExportPolicyPair::operator<(const ExportPolicyPair& other) const {
    return mType < other.mType;
}

void Vault::operator delete(void* memory, size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, false);
    if (memory && bytes > 0u)
        AttribAlloc::Free(memory, bytes, 0);
}

__declspec(noinline) bool Vault::Release() const {
    if (--mRefCount == 0) {
        delete this;
        return true;
    }
    return false;
}

unsigned int StringToAssetID(const char* assetName) {
    if (!assetName || !*assetName)
        return 0;
    return hash32(reinterpret_cast<const unsigned char *>(assetName),
                  static_cast<unsigned int>(strlen(assetName)), STRING_HASH32_SEED);
}

ExportManager::ExportManager(unsigned int reserve)
    : mExportPolicys(0), mReserve(reserve), mCount(0) {
    unsigned int size = reserve * 8u;
    AllocationAccounting(size, true);
    mExportPolicys = size > 0u ? static_cast<ExportPolicyPair *>(AttribAlloc::Allocate(size, 0)) : 0;
}

ExportManager::~ExportManager() {
    FreeAttributeData(mExportPolicys, mReserve * sizeof(ExportPolicyPair), 0);
}

void ExportManager::AddExportPolicy(unsigned int type, IExportPolicy *policy) {
    ExportPolicyPair &pair = mExportPolicys[mCount++];
    pair.mType = type;
    pair.mPolicy = policy;
}

void ExportManager::Seal() {
    std::sort(mExportPolicys, mExportPolicys + mCount);
}

IExportPolicy *ExportManager::GetExportPolicyByIndex(unsigned int index) const {
    if (index < mCount)
        return mExportPolicys[index].mPolicy;
    return 0;
}

unsigned int ExportManager::GetExportPolicyTypeByIndex(unsigned int index) const {
    if (index < mCount)
        return mExportPolicys[index].mType;
    return 0u;
}

unsigned int ExportManager::GetExportPolicyIndex(unsigned int type) const {
    ExportPolicyPair query(type, 0);
    const ExportPolicyPair *end = mExportPolicys + mCount;
    const ExportPolicyPair *found = std::lower_bound(static_cast<const ExportPolicyPair *>(mExportPolicys), end, query);
    if (found < end)
        return static_cast<unsigned int>(found - mExportPolicys);
    return ATTRIBUTE_INDEX_INVALID;
}

const unsigned int *Vault::GetDependencyList(unsigned int &count) const {
    count = mNumDependencies - 1u;
    return mDepIDs + 1;
}

const char *Vault::GetDependencyName(unsigned int index) const {
    const unsigned int *names = reinterpret_cast<const unsigned int *>(mDependencies + 1) + mDependencies->mCount;
    return reinterpret_cast<const char *>(mDependencies + 1) + mDependencies->mCount * 8u + names[index + 1u];
}

bool Vault::IsAssetDependency(unsigned int index) const {
    return mDepIDs[index + 1u] != 0;
}

void Vault::ResolveDependency(unsigned int index, void *data, unsigned int bytes, IGarbageCollector *collector) {
    DataBlock &block = mDepData[index + 1u];
    if (!block.mData)
        ++mResolvedCount;
    block.mSize = bytes;
    block.mData = data;
    block.mGC = collector;
}

bool Vault::HasUnresolvedDependency() const {
    return mResolvedCount < mNumDependencies;
}

void Vault::Clean() {
    for (unsigned int index = mNumExports; index > 0;) {
        --index;
        IExportPolicy *policy = mExportMgr->GetExportPolicyByIndex(mExportData[index].mPolicyIndex);
        if (policy) {
            unsigned int type = mExportMgr->GetExportPolicyTypeByIndex(mExportData[index].mPolicyIndex);
            policy->Clean(*this, type, mExportIDs[index]);
        }
    }
}

void Vault::Export(const unsigned int &id, void *data, unsigned int bytes) {
    DataBlock &block = mExportData[FindExportID(id)];
    block.mSize = bytes;
    block.mData = data;
    block.mGC = 0;
}

unsigned int Vault::CountExports() const {
    return mNumExports;
}

unsigned int Vault::FindExportID(unsigned int id) const {
    const unsigned int *found = std::find(mExportIDs, mExportIDs + mNumExports, id);
    unsigned int index = static_cast<unsigned int>(found - mExportIDs);
    if (index < mNumExports)
        return index;
    return ATTRIBUTE_INDEX_INVALID;
}

unsigned int Vault::GetExportID(unsigned int index) const {
    return mExportIDs[index];
}

unsigned int Vault::GetExportType(unsigned int index) const {
    if (mExports)
        return reinterpret_cast<const ExportEntry *>(mExports + 1)[index].mType;
    return mExportMgr->GetExportPolicyTypeByIndex(mExportData[index].mPolicyIndex);
}

const char *Vault::GetExportName(unsigned int index) const {
    if (mExports) {
        const ExportEntry *entries = reinterpret_cast<const ExportEntry *>(mExports + 1);
        return reinterpret_cast<const char *>(mExports) +
            (entries[index].mNameOffset + mNumExports * sizeof(ExportEntry) + sizeof(*mExports));
    }
    return 0;
}

void *Vault::GetExportData(unsigned int index) const {
    return mExportData[index].mData;
}

unsigned int Vault::GetExportSize(unsigned int index) const {
    return mExportData[index].mSize;
}

bool Vault::IsExportReferenced(unsigned int index) const {
    IExportPolicy *policy = 0;
    unsigned int type = 0;
    if (mExports) {
        type = reinterpret_cast<const ExportEntry *>(mExports + 1)[index].mType;
        policy = mExportMgr->GetExportPolicy(type);
    } else {
        unsigned int policyIndex = mExportData[index].mPolicyIndex;
        policy = mExportMgr->GetExportPolicyByIndex(policyIndex);
        type = mExportMgr->GetExportPolicyTypeByIndex(policyIndex);
    }
    if (policy)
        return policy->IsReferenced(*this, type, mExportIDs[index]);
    return false;
}

bool Vault::ExportsReferenced() const {
    for (unsigned int index = 0; index < mNumExports; ++index)
        if (IsExportReferenced(index))
            return true;
    return false;
}

bool Vault::ExportsCleared() const {
    for (unsigned int index = 0; index < mNumExports; ++index)
        if (mExportData[index].mData)
            return false;
    return true;
}

Vault::Vault(ExportManager &manager, unsigned int vaultId, void *data, unsigned int size, IGarbageCollector *collector)
    : mRefCount(1), mExportMgr(&manager), mDependencies(0), mDepData(0),
      mResolvedCount(0), mPointers(0), mTransientData(0), mStrings(0), mExports(0),
      mNumExports(0), mInited(false), mDeinited(false) {
    unsigned char *end = static_cast<unsigned char *>(data) + size;
    for (ChunkBlock *chunk = static_cast<ChunkBlock *>(data);
         reinterpret_cast<unsigned char *>(chunk) < end;
         chunk = reinterpret_cast<ChunkBlock *>(reinterpret_cast<unsigned char *>(chunk) + chunk->mSize)) {
        switch (chunk->mType) {
        case ATTRIBUTE_CHUNK_KEY_DEPENDENCIES: mDependencies = static_cast<DependencyNode *>(chunk); break;
        case ATTRIBUTE_CHUNK_KEY_EXPORTS: mExports = static_cast<ExportNode *>(chunk); break;
        case ATTRIBUTE_CHUNK_KEY_POINTERS: mPointers = static_cast<PointerNode *>(chunk); break;
        case ATTRIBUTE_CHUNK_KEY_STRINGS: mStrings = chunk; break;
        }
    }
    const char *text = static_cast<const char *>(mStrings->Data());
    const char *stringEnd = reinterpret_cast<const char *>(mStrings->Next());
    for (; text < stringEnd; text += strlen(text) + 1u) {}
    text = static_cast<const char *>(mStrings->Data());
    for (; text < stringEnd; text += strlen(text) + 1u) {}
    mTransientData = data;
    mNumDependencies = mDependencies->mCount;
    mNumExports = mExports->mCount;
    unsigned int bytes = (mNumDependencies + mNumExports) * 16u;
    AllocationAccounting(bytes, true);
    mDepData = bytes > 0u ? static_cast<DataBlock *>(AttribAlloc::Allocate(bytes, 0)) : 0;
    mExportData = mDepData + mNumDependencies;
    for (unsigned int index = 0; index < mNumExports + mNumDependencies; ++index) {
        DataBlock *block = mDepData + index;
        if (block) {
            block->mData = 0;
            block->mGC = 0;
            block->mPolicyIndex = ATTRIBUTE_INDEX_INVALID;
            block->mSize = 0;
        }
    }
    bytes = (mNumExports + mNumDependencies) * 4u;
    AllocationAccounting(bytes, true);
    mDepIDs = bytes > 0u ? static_cast<unsigned int *>(AttribAlloc::Allocate(bytes, 0)) : 0;
    mExportIDs = mDepIDs + mNumDependencies;
    for (unsigned int index = 0; index < mNumDependencies; ++index)
        mDepIDs[index] = reinterpret_cast<const unsigned int *>(mDependencies + 1)[index];
    DataBlock &block = mDepData[0];
    block.mSize = size;
    block.mData = data;
    block.mGC = collector;
    ++mResolvedCount;
}

void Vault::Initialize() {
    unsigned char *base = 0;
    bool finished = false;
    const PtrRef *record = reinterpret_cast<const PtrRef *>(mPointers->Data());
    do {
        void **destination = reinterpret_cast<void **>(
            reinterpret_cast<std::uintptr_t>(base) + record->mFixupOffset);
        switch (record->mPtrType) {
        case PtrNull:
        case PtrString:
            *destination = 0;
            break;
        case PtrSetFixupTarget:
            base = static_cast<unsigned char *>(mDepData[record->mIndex].mData);
            break;
        case PtrDepRelative:
            *destination = static_cast<unsigned char *>(mDepData[record->mIndex].mData) +
                           record->mOffset;
            break;
        case PtrExport: {
            Vault *vault = static_cast<Vault *>(mDepData[record->mIndex].mData);
            unsigned int index = vault->FindExportID(record->mExportID);
            if (index != ATTRIBUTE_INDEX_INVALID)
                *destination = vault->GetExportData(index);
            else
                *destination = 0;
            break;
        }
        default:
            finished = true;
            break;
        }
        ++record;
    } while (!finished);
    ExportEntry *exportTable = mExports->GetExports();
    const char *names = mExports->GetNames(mNumExports);
    mExports = 0;
    for (unsigned int index = 0; index < mNumExports; ++index) {
        unsigned int policyIndex = mExportMgr->GetExportPolicyIndex(exportTable[index].mType);
        DataBlock *exportData = mExportData;
        exportData[index].mPolicyIndex = policyIndex;
        IExportPolicy *policy = mExportMgr->GetExportPolicyByIndex(mExportData[index].mPolicyIndex);
        if (policy) {
            mExportIDs[index] = exportTable[index].mID;
            policy->Initialize(*this, exportTable[index].mType, exportTable[index].mID, names + exportTable[index].mNameOffset,
                static_cast<unsigned char *>(mTransientData) + exportTable[index].mDataOffset, exportTable[index].mDataBytes);
        }
    }
    DataBlock &block = mDepData[0];
    if (block.mData)
        block.mGC->ReleaseData(mDepIDs[0], block.mData, block.mSize);
    block.mSize = 0;
    block.mData = 0;
    block.mGC = 0;
    mDependencies = 0;
    mPointers = 0;
    mInited = true;
}

void Vault::Deinitialize() {
    Clean();
    for (unsigned int index = mNumExports; index > 0;) {
        --index;
        IExportPolicy *policy = mExportMgr->GetExportPolicyByIndex(mExportData[index].mPolicyIndex);
        if (policy) {
            unsigned int type = mExportMgr->GetExportPolicyTypeByIndex(mExportData[index].mPolicyIndex);
            policy->Deinitialize(*this, type, mExportIDs[index]);
        }
    }
    Database::sThis->CollectGarbage();
    mDeinited = true;
    for (unsigned int index = 1; index < mNumDependencies; ++index) {
        DataBlock &block = mDepData[index];
        if (block.mData)
            block.mGC->ReleaseData(mDepIDs[index], block.mData, block.mSize);
        block.mSize = 0;
        block.mData = 0;
        block.mGC = 0;
    }
}

Vault::~Vault() {
    if (mInited && !mDeinited)
        Deinitialize();
    ExportsCleared();
    FreeAttributeData(mDepData, (mNumDependencies + mNumExports) * sizeof(DataBlock), 0);
    FreeAttributeData(mDepIDs, (mNumDependencies + mNumExports) * sizeof(unsigned int), 0);
}

IExportPolicy *ExportManager::GetExportPolicy(unsigned int type) const {
    ExportPolicyPair query(type, 0);
    const ExportPolicyPair *end = mExportPolicys + mCount;
    const ExportPolicyPair *found = std::lower_bound(static_cast<const ExportPolicyPair *>(mExportPolicys), end, query);
    return found < end ? found->mPolicy : 0;
}

unsigned int StringToExportID(const char* exportName)
{
    if (!exportName || !*exportName)
        return 0;
    return hash32(reinterpret_cast<const unsigned char *>(exportName),
                  static_cast<unsigned int>(strlen(exportName)), STRING_HASH32_SEED);
}

unsigned int StringToTypeID(const char* typeName)
{
    if (!typeName || !*typeName)
        return 0;
    return hash32(reinterpret_cast<const unsigned char *>(typeName),
                  static_cast<unsigned int>(strlen(typeName)), STRING_HASH32_SEED);
}

}

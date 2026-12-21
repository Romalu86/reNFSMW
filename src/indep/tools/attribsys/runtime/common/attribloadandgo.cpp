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

// Class allocation in Database::GetExportPolicies at 00459B06..00459B2F.
void* ExportManager::operator new(size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, true);
    return bytes ? AttribAlloc::Allocate(bytes, 0) : 0;
}

// PC 00453E30..00453E70; constructor cleanup action 00869E10 supplies12bytes.
void ExportManager::operator delete(void* memory, size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, false);
    if (memory && bytes > 0u)
        AttribAlloc::Free(memory, bytes, 0);
}

// PC 004524A0..004524AF.
bool ExportManager::ExportPolicyPair::operator<(const ExportPolicyPair& other) const {
    return mType < other.mType;
}

// PC 00453E70..00453EB0; AddVault unwind action 0087A330 supplies60bytes.
void Vault::operator delete(void* memory, size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, false);
    if (memory && bytes > 0u)
        AttribAlloc::Free(memory, bytes, 0);
}

// PC 0045C490..0045C4D0. The return reports whether this release destroyed
// the vault; there is no added check for an already-zero reference count.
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
                  static_cast<unsigned int>(strlen(assetName)), 0xabcdef00u);
}

// PC 004548C0.
ExportManager::ExportManager(unsigned int reserve)
    : mExportPolicys(0), mReserve(reserve), mCount(0) {
    unsigned int size = reserve * 8u;
    AllocationAccounting(size, true);
    mExportPolicys = size > 0u ? static_cast<ExportPolicyPair *>(AttribAlloc::Allocate(size, 0)) : 0;
}

// PC 00454920.
ExportManager::~ExportManager() {
    FreeAttributeData(mExportPolicys, mReserve * sizeof(ExportPolicyPair), 0);
}

// PC 004524D0.
void ExportManager::AddExportPolicy(unsigned int type, IExportPolicy *policy) {
    ExportPolicyPair &pair = mExportPolicys[mCount++];
    pair.mType = type;
    pair.mPolicy = policy;
}

// PC 00459890.
void ExportManager::Seal() {
    std::sort(mExportPolicys, mExportPolicys + mCount);
}

// PC 004524F0.
IExportPolicy *ExportManager::GetExportPolicyByIndex(unsigned int index) const {
    if (index < mCount)
        return mExportPolicys[index].mPolicy;
    return 0;
}

// PC 00452510.
unsigned int ExportManager::GetExportPolicyTypeByIndex(unsigned int index) const {
    if (index < mCount)
        return mExportPolicys[index].mType;
    return 0u;
}

// PC 00457620. The PC uses lower_bound and does not check key equality.
unsigned int ExportManager::GetExportPolicyIndex(unsigned int type) const {
    ExportPolicyPair query(type, 0);
    const ExportPolicyPair *end = mExportPolicys + mCount;
    const ExportPolicyPair *found = std::lower_bound(static_cast<const ExportPolicyPair *>(mExportPolicys), end, query);
    if (found < end)
        return static_cast<unsigned int>(found - mExportPolicys);
    return 0xffffffffu;
}

// PC 00452680.
const unsigned int *Vault::GetDependencyList(unsigned int &count) const {
    count = mNumDependencies - 1u;
    return mDepIDs + 1;
}

// PC 004526A0.
const char *Vault::GetDependencyName(unsigned int index) const {
    const unsigned int *names = reinterpret_cast<const unsigned int *>(mDependencies + 1) + mDependencies->mCount;
    return reinterpret_cast<const char *>(mDependencies + 1) + mDependencies->mCount * 8u + names[index + 1u];
}

// PC 004526C0.
bool Vault::IsAssetDependency(unsigned int index) const {
    return mDepIDs[index + 1u] != 0;
}

// PC 004526E0.
void Vault::ResolveDependency(unsigned int index, void *data, unsigned int size, IGarbageCollector *collector) {
    DataBlock &block = mDepData[index + 1u];
    if (!block.mData)
        ++mResolvedCount;
    block.mSize = size;
    block.mData = data;
    block.mGC = collector;
}

// PC 00452710.
bool Vault::HasUnresolvedDependency() const {
    return mResolvedCount < mNumDependencies;
}

// PC 00452720.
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

// PC 00455F70.
void Vault::Export(const unsigned int &id, void *data, unsigned int bytes) {
    DataBlock &block = mExportData[FindExportID(id)];
    block.mSize = bytes;
    block.mData = data;
    block.mGC = 0;
}

// PC 00452790.
unsigned int Vault::CountExports() const {
    return mNumExports;
}

// PC 00454970.
unsigned int Vault::FindExportID(unsigned int id) const {
    const unsigned int *found = std::find(mExportIDs, mExportIDs + mNumExports, id);
    unsigned int index = static_cast<unsigned int>(found - mExportIDs);
    if (index < mNumExports)
        return index;
    return 0xffffffffu;
}

// PC 004527A0.
unsigned int Vault::GetExportID(unsigned int index) const {
    return mExportIDs[index];
}

// PC 004527B0.
unsigned int Vault::GetExportType(unsigned int index) const {
    if (mExports)
        return reinterpret_cast<const ExportEntry *>(mExports + 1)[index].mType;
    return mExportMgr->GetExportPolicyTypeByIndex(mExportData[index].mPolicyIndex);
}

// PC 004527F0.
const char *Vault::GetExportName(unsigned int index) const {
    if (mExports) {
        const ExportEntry *entries = reinterpret_cast<const ExportEntry *>(mExports + 1);
        return reinterpret_cast<const char *>(mExports) +
            (entries[index].mNameOffset + mNumExports * sizeof(ExportEntry) + sizeof(*mExports));
    }
    return 0;
}

// PC 00452820.
void *Vault::GetExportData(unsigned int index) const {
    return mExportData[index].mData;
}

// PC 00452830.
unsigned int Vault::GetExportSize(unsigned int index) const {
    return mExportData[index].mSize;
}

// PC 00457890.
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

// PC 00457950.
bool Vault::ExportsReferenced() const {
    for (unsigned int index = 0; index < mNumExports; ++index)
        if (IsExportReferenced(index))
            return true;
    return false;
}

// PC 00452850.
bool Vault::ExportsCleared() const {
    for (unsigned int index = 0; index < mNumExports; ++index)
        if (mExportData[index].mData)
            return false;
    return true;
}


// PC 00455D70. The asset argument is unused in this PC build.
Vault::Vault(ExportManager &manager, unsigned int, void *data, unsigned int size, IGarbageCollector *collector)
    : mRefCount(1), mExportMgr(&manager), mDependencies(0), mDepData(0),
      mResolvedCount(0), mPointers(0), mTransientData(0), mStrings(0), mExports(0),
      mNumExports(0), mInited(false), mDeinited(false) {
    unsigned char *end = static_cast<unsigned char *>(data) + size;
    for (ChunkBlock *chunk = static_cast<ChunkBlock *>(data);
         reinterpret_cast<unsigned char *>(chunk) < end;
         chunk = reinterpret_cast<ChunkBlock *>(reinterpret_cast<unsigned char *>(chunk) + chunk->mSize)) {
        switch (chunk->mType) {
        case 0x4465704eu: mDependencies = static_cast<DependencyNode *>(chunk); break;
        case 0x4578704eu: mExports = static_cast<ExportNode *>(chunk); break;
        case 0x5074724eu: mPointers = static_cast<PointerNode *>(chunk); break;
        case 0x5374724eu: mStrings = chunk; break;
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
            block->mPolicyIndex = 0xffffffffu;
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

// PC 00457670; switch table 00457878..0045788C is data, not code.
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
            if (index != 0xffffffffu)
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

// PC 0045C090.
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

// PC 0045C380.
Vault::~Vault() {
    if (mInited && !mDeinited)
        Deinitialize();
    ExportsCleared();
    FreeAttributeData(mDepData, (mNumDependencies + mNumExports) * sizeof(DataBlock), 0);
    FreeAttributeData(mDepIDs, (mNumDependencies + mNumExports) * sizeof(unsigned int), 0);
}


// PC 004575D0.
IExportPolicy *ExportManager::GetExportPolicy(unsigned int type) const {
    ExportPolicyPair query(type, 0);
    const ExportPolicyPair *end = mExportPolicys + mCount;
    const ExportPolicyPair *found = std::lower_bound(static_cast<const ExportPolicyPair *>(mExportPolicys), end, query);
    return found < end ? found->mPolicy : 0;
}


// PC 00454860..0045488E. Exact original emitted-name binding remains provisional.
unsigned int StringToExportID(const char* exportName)
{
    if (!exportName || !*exportName)
        return 0;
    return hash32(reinterpret_cast<const unsigned char *>(exportName),
                  static_cast<unsigned int>(strlen(exportName)), 0xabcdef00u);
}

// PC 00454890..004548BE; independently bound by GManager::FindVaultContaining.
unsigned int StringToTypeID(const char* typeName)
{
    if (!typeName || !*typeName)
        return 0;
    return hash32(reinterpret_cast<const unsigned char *>(typeName),
                  static_cast<unsigned int>(strlen(typeName)), 0xabcdef00u);
}

}

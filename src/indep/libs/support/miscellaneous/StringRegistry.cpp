#include "StringRegistry.h"
#include "../utility/FastMem.h"
#include "../utility/UStandard.h"
#include <algorithm>
#include <new>
#include <string.h>
#include <ctype.h>

// Original source uses the historical std::vector<StringStoreBlockPtr>.
// NativeVector preserves its observed PC allocator, growth, layout and lifetime contracts.

// Original FDR15 declaration010963F4. PC4096-byte block.
class StringStoreBlock
{
    unsigned int mRefCount;
    unsigned int mNextFreeByte;
    char mData[4088];
public:
    StringStoreBlock();
    ~StringStoreBlock();
    StringStoreBlock* AddRef();
    bool RmvRef();
    char* AllocateSpace(unsigned int bytes);
    unsigned int FreeSpace() const;
};

// Original FDR15 declaration01096448.
class StringStoreBlockPtr
{
    StringStoreBlock* mData;
    static UTL::Std::NativeVector<StringStoreBlockPtr, UTL::Std::StlAllocator<StringStoreBlockPtr> > sStringStoreBlockPtrCache;
    static bool sCacheInitialized;
public:
    StringStoreBlockPtr();
    StringStoreBlockPtr(const StringStoreBlockPtr& other);
    // Native assignments copy only mData; reference counts belong to copy construction/destruction.
    
    ~StringStoreBlockPtr();
    bool operator<(const StringStoreBlockPtr& other) const;
    char* AllocateSpace(unsigned int bytes);
    unsigned int FreeSpace() const;
    static void ReserveStringStoreBlockPtrs(int count);
    static void operator delete(void* memory, std::size_t size);
};

template<>
inline UTL::Std::NativeVector<StringStoreBlockPtr, UTL::Std::StlAllocator<StringStoreBlockPtr> >::NativeVector()
{
    AllocateStorage(0);
}

// Original nested type010964A8 derives historical vector type01096424.
class StringPool::StringStore : public UTL::Std::NativeVector<StringStoreBlockPtr, UTL::Std::StlAllocator<StringStoreBlockPtr> >
{
public:
    static void* operator new(std::size_t size);
    static void operator delete(void* memory, std::size_t size);
};

UTL::Std::NativeVector<StringStoreBlockPtr, UTL::Std::StlAllocator<StringStoreBlockPtr> > StringStoreBlockPtr::sStringStoreBlockPtrCache;
bool StringStoreBlockPtr::sCacheInitialized;
StringRegistry StringRegistry::fgThis;

// PC 005CD1C0..005CD1D0
StringStoreBlock::StringStoreBlock() : mRefCount(1), mNextFreeByte(0)
{
}

// PC 005CD1D0..005CD1D1
StringStoreBlock::~StringStoreBlock()
{
}

// PC 005CD1E0..005CD1E5
StringStoreBlock* StringStoreBlock::AddRef()
{
    ++mRefCount;
    return this;
}

// PC 005CD1F0..005CD1FB
bool StringStoreBlock::RmvRef()
{
    return --mRefCount == 0;
}

// PC 005CD200..005CD215
char* StringStoreBlock::AllocateSpace(unsigned int bytes)
{
    char* result = mData + mNextFreeByte;
    mNextFreeByte += bytes;
    return result;
}

// PC 005CD220..005CD22B
unsigned int StringStoreBlock::FreeSpace() const
{
    return 4088u - mNextFreeByte;
}

// PC 005CD280..005CD28D
unsigned int StringStoreBlockPtr::FreeSpace() const
{
    return mData->FreeSpace();
}

// PC 005D6430..005D64D1
StringStoreBlockPtr::StringStoreBlockPtr()
{
    if (sCacheInitialized && !sStringStoreBlockPtrCache.empty())
    {
        mData = sStringStoreBlockPtrCache.back().mData->AddRef();
        if (!sStringStoreBlockPtrCache.empty()) sStringStoreBlockPtrCache.pop_back();
    }
    else
        mData = new (__FILE__, __LINE__) StringStoreBlock;
}

// PC 005CD250..005CD25F
StringStoreBlockPtr::StringStoreBlockPtr(const StringStoreBlockPtr& other) : mData(other.mData->AddRef())
{
}

// PC 005CD260..005CD277
char* StringStoreBlockPtr::AllocateSpace(unsigned int bytes)
{
    return mData->AllocateSpace(bytes);
}

// PC 005D0FA0..005D0FC7
bool StringStoreBlockPtr::operator<(const StringStoreBlockPtr& other) const
{
    const unsigned int otherSpace = other.FreeSpace();
    return FreeSpace() < otherSpace;
}

// PC 005D83E0..005D84CC
void StringStoreBlockPtr::ReserveStringStoreBlockPtrs(int count)
{
    if (!sCacheInitialized)
    {
        sStringStoreBlockPtrCache.reserve(count);
        for (int i = 0; i < count; ++i)
            sStringStoreBlockPtrCache.push_back(StringStoreBlockPtr());
        sCacheInitialized = true;
    }
}

// PC 005D0F80..005D0F94
StringStoreBlockPtr::~StringStoreBlockPtr()
{
    if (mData->RmvRef()) delete mData;
}

// PC 005D0FD0..005D1002
void StringStoreBlockPtr::operator delete(void* mem, std::size_t size)
{
    if (!mem)
        return;
    if (size > 1024)
    {
        bFree(mem);
        return;
    }
    const unsigned int index = (static_cast<unsigned int>(size) - 1) >> 4;
    FastMem::FreeBlock* block = ::new (mem) FastMem::FreeBlock;
    block->mNext = gFastMem.mFreeLists[index];
    gFastMem.mFreeLists[index] = block;
}

// PC 005D0F40..005D0F72
void StringPool::StringStore::operator delete(void* mem, std::size_t size)
{
    if (!mem)
        return;
    if (size > 1024)
    {
        bFree(mem);
        return;
    }
    const unsigned int index = (static_cast<unsigned int>(size) - 1) >> 4;
    FastMem::FreeBlock* block = ::new (mem) FastMem::FreeBlock;
    block->mNext = gFastMem.mFreeLists[index];
    gFastMem.mFreeLists[index] = block;
}

// PC 005CD2B0..005CD2C0
StringPool::StringPool() : mStrings(0), mStorage(0)
{
}

// PC 005CD2C0..005CD2C1
StringPool::~StringPool()
{
}

// PC 005D1010..005D1020
StringRegistry::StringRegistry() : StringPool()
{
}

// PC 005D1020..005D1021
StringRegistry::~StringRegistry()
{
}

// PC 005CD2D0..005CD31C
unsigned int StringPool::Find(const Attrib::StringKey& key)
{
    const unsigned int mask = mHashMask;
    Attrib::StringKey* strings = mStrings;
    unsigned int index = key.mHash32 & mask;
    while (strings[index].mString)
    {
        if (strings[index].mHash64 == key.mHash64) break;
        index = (index + 1) & mask;
    }
    return index;
}

// PC 005CD320..005CD363
const char* StringPool::Search(UCrc32 hash)
{
    const unsigned int mask = mHashMask;
    Attrib::StringKey* strings = mStrings;
    unsigned int index = 0;
    do
    {
        if (strings[index].mString && strings[index].mHash32 == hash.GetValue())
        {
            const Attrib::StringKey& entry = strings[index];
            return entry.mString ? entry.mString : "";
        }
    } while (++index <= mask);
    return 0;
}

// PC 005CD370..005CD3C2
const char* StringPool::Search(unsigned long long key)
{
    const unsigned int mask = mHashMask;
    Attrib::StringKey* strings = mStrings;
    unsigned int index = 0;
    do
    {
        if (strings[index].mString && strings[index].mHash64 == key)
        {
            const Attrib::StringKey& entry = strings[index];
            return entry.mString ? entry.mString : "";
        }
    } while (++index <= mask);
    return 0;
}

// PC 005CD3D0..005CD41E
#pragma inline_depth(0)
void StringPool::RegisterStaticStrings(unsigned int count, const Attrib::StringKey* table)
{
    while (count > 0u)
    {
        const unsigned int index = Find(*table);
        Attrib::StringKey& destination = mStrings[index];
        if (!mStrings[index].mString)
        {
            destination.mString = table->mString;
            destination.mHash64 = table->mHash64;
            destination.mHash32 = table->mHash32;
            ++mNumStrings;
        }
        ++table;
        --count;
    }
}
#pragma inline_depth()

// PC 005D7710..005D774B
void StringPool::Shutdown()
{
    delete[] mStrings;
    mStrings = 0;
    StringStore* storage = mStorage;
    if (storage)
    {
        storage->~StringStore();
        FastMem::FreeBlock* block = ::new (static_cast<void*>(storage)) FastMem::FreeBlock;
        block->mNext = gFastMem.mFreeLists[0];
        gFastMem.mFreeLists[0] = block;
    }
    mStorage = 0;
}

// PC 005D84E0..005D865D
const Attrib::StringKey& StringPool::GetStringKey(const Attrib::StringKey& str)
{
    const unsigned int index = Find(str);
    if (!mStrings[index].mString)
    {
        const unsigned int bytes = static_cast<unsigned int>(strlen(str.GetString())) + 1;
        std::sort(mStorage->begin(), mStorage->end());
        StringStore::iterator sbIter = mStorage->begin();
        while (sbIter != mStorage->end() && sbIter->FreeSpace() < bytes) ++sbIter;
        if (sbIter == mStorage->end())
        {
            mStorage->push_back(StringStoreBlockPtr());
            sbIter = mStorage->end() - 1;
        }
        const char* src = str.GetString();
        char* ptr = sbIter->AllocateSpace(bytes);
        char* newptr = ptr;
        char c;
        do {
            c = *src++;
            *newptr++ = c;
        } while (c);
        const Attrib::StringKey key(str, ptr);
        Attrib::StringKey& entry = mStrings[index];
        entry.mString = key.mString;
        entry.mHash64 = key.mHash64;
        entry.mHash32 = key.mHash32;
        ++mNumStrings;
        const unsigned int naturalIndex = mHashMask & str.GetHash32();
        mNumCollisions += (index - naturalIndex) & mHashMask;
        if (mNumStrings > (mHashMask + mHashMask) / 3)
        {
            static int warned_already;
            ++warned_already;
        }
    }
    return mStrings[index];
}

// PC 005D86F0..005D87F5
void StringPool::Startup(unsigned int maxPoolSize)
{
    mNumStrings = 0;
    mNumCollisions = 0;
    mHashMask = maxPoolSize - 1;
    mStrings = new Attrib::StringKey[maxPoolSize];
    memset(mStrings, 0, maxPoolSize * sizeof(Attrib::StringKey));
    mStorage = new StringStore;
    StringStoreBlockPtr::ReserveStringStoreBlockPtrs(9);
}

// PC 005D8800..005D88E0
const Attrib::StringKey& StringPool::GetLowerCaseKey(const char* str)
{
    if (!str) str = "";
    const unsigned int length = static_cast<unsigned int>(strlen(str));
    char* buffer;
    if (!gFastMem.mFreeLists[63] && !gFastMem.AssignToFree(63))
    {
        bReleasePrintf("Out of Fastmem memory\n");
        bBreak();
        buffer = 0;
    }
    else
    {
        FastMem::FreeBlock* block = gFastMem.mFreeLists[63];
        gFastMem.mFreeLists[63] = gFastMem.mFreeLists[63]->mNext;
        buffer = reinterpret_cast<char*>(block);
        memset(buffer, 0, 1024);
    }
    for (unsigned int i = 0; i < length; ++i)
        buffer[i] = static_cast<char>(tolower(static_cast<signed char>(str[i])));
    buffer[length] = 0;
    Attrib::StringKey key;
    key.mHash64 = Attrib::StringHash64(buffer);
    key.mHash32 = Attrib::StringHash32(buffer);
    key.mString = buffer;
    const Attrib::StringKey& result = GetStringKey(key);
    FastMem::FreeBlock* block = ::new (static_cast<void*>(buffer)) FastMem::FreeBlock;
    block->mNext = gFastMem.mFreeLists[63];
    gFastMem.mFreeLists[63] = block;
    return result;
}

// PC 005D4670..005D4724
void StringPool::GetMetrics(unsigned int& stringStoreSize, unsigned int& freeStringStore, unsigned int& numStrings, unsigned int& totalStringSize)
{
    numStrings = mNumStrings;
    StringStore::iterator first = mStorage->begin();
    unsigned int count = first == StringStore::iterator() ? 0 : mStorage->end() - first;
    stringStoreSize = static_cast<unsigned int>(count) * 4088;
    freeStringStore = 0;
    for (StringStore::iterator block = mStorage->begin(); block != mStorage->end(); ++block)
        freeStringStore += block->FreeSpace();
    totalStringSize = 0;
    unsigned int i = 0;
    do
    {
        if (mStrings[i].mString)
            totalStringSize += static_cast<unsigned int>(strlen(mStrings[i].GetString())) + 1;
    } while (++i <= mHashMask);
}

// PC inline allocation in StringPool::Startup, 005D8770..005D87BA.
// This is the existing FastMem allocation contract, including its null failure result.
__forceinline void* StringPool::StringStore::operator new(std::size_t size)
{
    if (size > 1024) return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
    const unsigned int index = (static_cast<unsigned int>(size)-1) >> 4;
    FastMem::FreeBlock* block = gFastMem.mFreeLists[index];
    if (!block)
    {
        if (!gFastMem.AssignToFree(index))
        {
            bReleasePrintf("Out of Fastmem memory\n");
            bBreak();
            return 0;
        }
        block = gFastMem.mFreeLists[index];
    }
    gFastMem.mFreeLists[index] = block->mNext;
    bMemZero(block, size);
    return block;
}

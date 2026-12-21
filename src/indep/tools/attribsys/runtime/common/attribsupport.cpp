#include "attribprivate.h"
#include <ctype.h>
#include <cstring>

namespace Attrib {

// PC 0069B8DB..0069B8DE; the key does not resolve or retain the collection.
unsigned int RefSpec::GetCollectionKey() const {
    return mCollectionKey;
}

// PC 00452950.
RefSpec::RefSpec(const RefSpec &from)
    : mClassKey(from.mClassKey), mCollectionKey(from.mCollectionKey), mCollectionPtr(from.mCollectionPtr) {
    if (mCollectionPtr)
        ++mCollectionPtr->mRefCount;
}

// PC 0045A8A0; the source keys survive clearing the cached collection pointer.
void RefSpec::Clean() const {
    if (mCollectionPtr) {
        mCollectionPtr->Release();
        mCollectionPtr = 0;
    }
}


#pragma bss_seg(push, ".bss$661")
static unsigned int gPeakMemory;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$662")
static unsigned int gCurrMemory;
#pragma bss_seg(pop)

// PC 00452880. Unsigned accounting and the peak update follow both branches.
void AllocationAccounting(unsigned int bytes, bool add) {
    if (add)
        gCurrMemory += bytes;
    else
        gCurrMemory -= bytes;
    if (gCurrMemory > gPeakMemory)
        gPeakMemory = gCurrMemory;
}

// PC 004528B0.
unsigned int PeakMemory() { return gPeakMemory; }
// PC 004528C0.
unsigned int CurrMemory() { return gCurrMemory; }

// PC 00455FD0.
const Collection *FindCollection(unsigned int classKey, unsigned int collectionKey) {
    const Class *cls = Database::sThis->GetClass(classKey);
    return cls ? cls->GetCollection(collectionKey) : 0;
}

// PC 00456050.
const Collection *FindCollectionWithDefault(unsigned int classKey, unsigned int collectionKey) {
    const Class *cls = Database::sThis->GetClass(classKey);
    return cls ? cls->GetCollectionWithDefault(collectionKey) : 0;
}

// PC 004528D0.
unsigned int GetCollectionKey(const Collection *c) {
    unsigned __int64 key;
    if (c)
        key = c->mKey;
    else
        key = 0;
    return static_cast<unsigned int>(key);
}

// PC 004528F0.
unsigned int GetCollectionClassKey(const Collection *c) {
    unsigned __int64 key;
    if (c && c->mClass)
        key = c->mClass->mKey;
    else
        key = 0;
    return static_cast<unsigned int>(key);
}

// PC 00452920.
const Collection *GetCollectionParent(const Collection *collection) {
    return collection ? collection->mParent : 0;
}

// PC 004549B0. The fixed 256-byte local and absence of an added length guard
// reproduce the original routine's behavior.
unsigned int StringToLowerCaseKey(const char *str) {
    char temp[256];
    char *ptr = temp;
    while (*str) {
        *ptr++ = static_cast<char>(tolower(*str++));
    }
    *ptr = 0;
    if (temp[0])
        return hash32(reinterpret_cast<const unsigned char*>(temp), static_cast<unsigned int>(std::strlen(temp)), 0xabcdef00u);
    return 0;
}

// PC 00452930. This original build returns the argument without adjustment.
unsigned int AdjustHashTableSize(unsigned int requiredSize) { return requiredSize; }

// PC 00452940.
unsigned int Private::GetLength() const { return mData.mCount; }

// PC 004560A0.
const Class *RefSpec::GetClass() const {
    if (mCollectionPtr)
        return mCollectionPtr->mClass;
    return mClassKey ? Database::sThis->GetClass(mClassKey) : 0;
}

// PC 004560D0. A zero collection key rejects even an already cached pointer.
const Collection *RefSpec::GetCollection() const {
    if (!mCollectionKey)
        return 0;
    if (!mCollectionPtr) {
        const Class *cls = mClassKey ? Database::sThis->GetClass(mClassKey) : 0;
        if (!cls)
            return 0;
        mCollectionPtr = cls->GetCollection(mCollectionKey);
        if (mCollectionPtr)
            ++mCollectionPtr->mRefCount;
    }
    return mCollectionPtr;
}

// PC 00456120.
const Collection *RefSpec::GetCollectionWithDefault() const {
    if (!mCollectionPtr) {
        const Class *cls = mClassKey ? Database::sThis->GetClass(mClassKey) : 0;
        if (!cls)
            return 0;
        mCollectionPtr = cls->GetCollectionWithDefault(mCollectionKey);
        if (mCollectionPtr)
            ++mCollectionPtr->mRefCount;
    }
    return mCollectionPtr;
}


// PC 0045BEB0. Clean occurs before reading the source, including self-assignment.
RefSpec &RefSpec::operator=(const RefSpec &rhs) {
    Clean();
    mClassKey = rhs.mClassKey;
    mCollectionKey = rhs.mCollectionKey;
    mCollectionPtr = rhs.mCollectionPtr;
    if (mCollectionPtr)
        ++mCollectionPtr->mRefCount;
    return *this;
}

// PC 0045BF10. Passing null clears only the collection key after Clean().
void RefSpec::SetCollection(const Collection *collectionPtr) {
    Clean();
    if (collectionPtr) {
        mClassKey = collectionPtr->mClass ? collectionPtr->mClass->mKey : 0u;
        mCollectionKey = collectionPtr->mKey;
        mCollectionPtr = collectionPtr;
        ++collectionPtr->mRefCount;
    } else {
        mCollectionKey = 0;
    }
}

}

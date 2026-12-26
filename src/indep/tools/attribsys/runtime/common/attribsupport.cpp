#include "../../../../src/Identifiers/EngineLimits.hpp"
#include "attribprivate.h"
#include <ctype.h>
#include <cstring>

namespace Attrib {

unsigned int RefSpec::GetCollectionKey() const {
    return mCollectionKey;
}

RefSpec::RefSpec(const RefSpec &from)
    : mClassKey(from.mClassKey), mCollectionKey(from.mCollectionKey), mCollectionPtr(from.mCollectionPtr) {
    if (mCollectionPtr)
        ++mCollectionPtr->mRefCount;
}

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

void AllocationAccounting(unsigned int bytes, bool add) {
    if (add)
        gCurrMemory += bytes;
    else
        gCurrMemory -= bytes;
    if (gCurrMemory > gPeakMemory)
        gPeakMemory = gCurrMemory;
}

unsigned int PeakMemory() { return gPeakMemory; }

unsigned int CurrMemory() { return gCurrMemory; }

const Collection *FindCollection(unsigned int classKey, unsigned int collectionKey) {
    const Class *cls = Database::sThis->GetClass(classKey);
    return cls ? cls->GetCollection(collectionKey) : 0;
}

const Collection *FindCollectionWithDefault(unsigned int classKey, unsigned int collectionKey) {
    const Class *cls = Database::sThis->GetClass(classKey);
    return cls ? cls->GetCollectionWithDefault(collectionKey) : 0;
}

unsigned int GetCollectionKey(const Collection *c) {
    unsigned __int64 key;
    if (c)
        key = c->mKey;
    else
        key = 0;
    return static_cast<unsigned int>(key);
}

unsigned int GetCollectionClassKey(const Collection *c) {
    unsigned __int64 key;
    if (c && c->mClass)
        key = c->mClass->mKey;
    else
        key = 0;
    return static_cast<unsigned int>(key);
}

const Collection *GetCollectionParent(const Collection *collection) {
    return collection ? collection->mParent : 0;
}

unsigned int StringToLowerCaseKey(const char *str) {
    char temp[256];
    char *ptr = temp;
    while (*str) {
        *ptr++ = static_cast<char>(tolower(*str++));
    }
    *ptr = 0;
    if (temp[0])
        return hash32(reinterpret_cast<const unsigned char*>(temp), static_cast<unsigned int>(std::strlen(temp)), STRING_HASH32_SEED);
    return 0;
}

unsigned int AdjustHashTableSize(unsigned int requiredSize) { return requiredSize; }

unsigned int Private::GetLength() const { return mData.mCount; }

const Class *RefSpec::GetClass() const {
    if (mCollectionPtr)
        return mCollectionPtr->mClass;
    return mClassKey ? Database::sThis->GetClass(mClassKey) : 0;
}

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

RefSpec &RefSpec::operator=(const RefSpec &rhs) {
    Clean();
    mClassKey = rhs.mClassKey;
    mCollectionKey = rhs.mCollectionKey;
    mCollectionPtr = rhs.mCollectionPtr;
    if (mCollectionPtr)
        ++mCollectionPtr->mRefCount;
    return *this;
}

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

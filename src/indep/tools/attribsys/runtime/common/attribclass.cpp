#include "../../../../src/Identifiers/Attributes.hpp"
#include "attribprivate.h"
#include <algorithm>
#include <string.h>

namespace Attrib {

void* ClassPrivate::operator new(size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, true);
    return bytes > 0u ? AttribAlloc::Allocate(bytes, 0) : 0;
}

void ClassPrivate::operator delete(void* memory, size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, false);
    if (memory && bytes > 0u)
        AttribAlloc::Free(memory, bytes, 0);
}

ClassPrivate::ClassPrivate(const ClassLoadData& load, Vault* privates)
    : Class(load.mClass, *this),
      mLayoutTable(load.mLayoutCount, load.mLayoutKeyShift, true),
      mCollections(load.mCollectionReserve) {
    mLayoutSize = static_cast<unsigned short>(load.mLayoutSize);
    mNumDefinitions = static_cast<unsigned short>(load.mNumDefinitions);
    mDefinitions = load.mDefinitions;
    mSource = privates;
    ++mSource->mRefCount;
    for (unsigned int index = 0; index < mPrivates->mNumDefinitions; ++index) {
        const Definition& definition = mPrivates->mDefinitions[index];
        if ((definition.mFlags & 2u) != 0 && (definition.mFlags & 8u) == 0) {
            const unsigned char flags = static_cast<unsigned char>(
                ((definition.mFlags & 1u) | 8u) << 1);
            mPrivates->mLayoutTable.Add(definition.mKey, definition.mType,
                reinterpret_cast<void*>(static_cast<std::uintptr_t>(definition.mOffset)),
                false, flags, true, 0);
        }
    }
    mNamePtr = 0;
}

ClassPrivate::~ClassPrivate() {
    mLayoutTable.ClearForRelease();
    Vault* source = mSource;
    if (--source->mRefCount == 0) {
        source->Vault::~Vault();
        FreeAttributeData(source, sizeof(Vault), 0);
    }
}

Class::Class(unsigned int k, ClassPrivate &privates)
    : mKey(k), mRefCount(1), mPrivates(&privates) {
    Database::sThis->AddClass(this);
}

Class::~Class() {
    Database::sThis->RemoveClass(this);
}

const Definition *Class::GetDefinition(unsigned int key) const {
    Definition query;
    query.mKey = key;
    const Definition *end = mPrivates->mDefinitions + mPrivates->mNumDefinitions;
    const Definition *found = std::lower_bound(static_cast<const Definition *>(mPrivates->mDefinitions), end, query);
    if (found < end)
        return found;
    return 0;
}

unsigned int Class::GetNumDefinitions() const {
    return mPrivates->mNumDefinitions;
}

unsigned int Class::GetFirstDefinition() const {
    return mPrivates->mNumDefinitions > 0 ? mPrivates->mDefinitions[0].mKey : 0u;
}

unsigned int Class::GetNextDefinition(unsigned int prev) const {
    Definition query;
    query.mKey = prev;
    const Definition *begin = mPrivates->mDefinitions;
    const Definition *found = std::lower_bound(begin, begin + mPrivates->mNumDefinitions, query);
    unsigned int index = static_cast<unsigned int>(found - begin) + 1u;
    return index < mPrivates->mNumDefinitions ? mPrivates->mDefinitions[index].mKey : 0u;
}

const Collection *Class::GetCollection(unsigned int key) const {
    return mPrivates->mCollections.Find(key);
}

const Collection *Class::GetCollectionWithDefault(unsigned int key) const {
    const Collection *result = mPrivates->mCollections.Find(key);
    if (!result)
        result = mPrivates->mCollections.Find(ATTR_COLLECTION_DEFAULT_COLLECTION);
    return result;
}

unsigned int Class::GetNumCollections() const {
    return mPrivates->mCollections.Size();
}

unsigned int Class::GetTableNodeSize() const {
    return mPrivates->mCollections.GetTableNodeSize();
}

void Class::Reserve(unsigned int spaceForAdditionalCollections) {
    mPrivates->mCollections.RebuildTable(mPrivates->mCollections.Size() + spaceForAdditionalCollections);
}

void Class::SetTableBuffer(void *fixedAlloc, unsigned int bytes) {
    mPrivates->mCollections.SetTableBuffer(fixedAlloc, bytes);
}

bool Class::AddCollection(Collection *c) {
    const unsigned int key = c->GetKey();
    ClassPrivate::CollectionHashMap &table = mPrivates->mCollections;
    return table.Add(key, c);
}

bool Class::RemoveCollection(Collection *c) {
    const unsigned int key = c->GetKey();
    ClassPrivate::CollectionHashMap &table = mPrivates->mCollections;
    const unsigned int index=table.FindIndex(key);
    return table.RemoveIndex(index)!=0;
}

void Class::CopyLayout(void *srcLayout, void *dstLayout) const {
    if (mPrivates->mLayoutSize > 0)
        memcpy(dstLayout, srcLayout, mPrivates->mLayoutSize);
}

void Class::FreeLayout(void *layout) const {
    if (layout) {
        unsigned int size = mPrivates->mLayoutSize;
        AllocationAccounting(size, false);
        if (size > 0u)
            AttribAlloc::Free(layout, size, 0);
    }
}

unsigned int Class::GetFirstCollection() const {
    return ScanForValidKey(mPrivates->mCollections, ATTRIBUTE_INDEX_BEFORE_FIRST);
}

unsigned int Class::GetNextCollection(unsigned int prev) const {
    unsigned int index = mPrivates->mCollections.FindIndex(prev);
    if (mPrivates->mCollections.ValidIndex(index))
        return ScanForValidKey(mPrivates->mCollections, index);
    return 0;
}

void Class::Delete() const {

    delete mPrivates;
}

void *Class::AllocLayout() const {
    if (!mPrivates->mLayoutSize)
        return 0;
    unsigned int size = mPrivates->mLayoutSize;
    AllocationAccounting(size, true);
    void *layout = size > 0u ? AttribAlloc::Allocate(size, 0) : 0;
    memset(layout, 0, mPrivates->mLayoutSize);
    const Definition *definitions = mPrivates->mDefinitions;
    for (unsigned int index = 0; index < mPrivates->mNumDefinitions; ++index) {
        const Definition &definition = definitions[index];
        if ((definition.mFlags & 1u) != 0 && (definition.mFlags & 2u) != 0)
            Array::CreateInPlace(static_cast<unsigned char *>(layout) + definition.GetOffset(),
                                 definition.GetType(), 0, definition.GetMaxCount());
    }
    return layout;
}

void *Class::CloneLayout(void *srcLayout) const {
    if (!mPrivates->mLayoutSize)
        return 0;
    if (!srcLayout)
        return AllocLayout();
    unsigned int size = mPrivates->mLayoutSize;
    AllocationAccounting(size, true);
    void *layout = size > 0u ? AttribAlloc::Allocate(size, 0) : 0;
    CopyLayout(srcLayout, layout);
    return layout;
}

}

namespace Attrib {

void Class::AddRef() const { ++mRefCount; }
unsigned int Class::GetKey() const { return mKey; }
}

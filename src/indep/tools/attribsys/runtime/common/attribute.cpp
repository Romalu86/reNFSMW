#include "../../../../src/Identifiers/Attributes.hpp"
#include "attribprivate.h"

namespace Attrib {

Attribute::Attribute() : mInstance(0), mCollection(0), mInternal(0), mDataPointer(0) {}

Attribute::Attribute(const Attribute &from)
    : mInstance(from.mInstance), mCollection(from.mCollection),
      mInternal(from.mInternal), mDataPointer(from.mDataPointer) {
    if (mInstance)
        ++mInstance->mLocks;
}

Attribute::Attribute(const Instance &instance, const Collection *collection, Node *node)
    : mInstance(&instance), mCollection(collection), mInternal(node), mDataPointer(0) {
    if (node && !node->IsArray())
        mDataPointer = node->GetPointer(instance.mLayoutPtr);
    if (mInstance)
        ++mInstance->mLocks;
}

Attribute::~Attribute() {
    if (mInstance)
        --mInstance->mLocks;
}

Attribute &Attribute::operator=(const Attribute &from) {
    if (mInstance)
        --mInstance->mLocks;
    mInstance = from.mInstance;
    mCollection = from.mCollection;
    mInternal = from.mInternal;
    mDataPointer = from.mDataPointer;
    if (mInstance)
        ++mInstance->mLocks;
    return *this;
}

bool Attribute::operator==(const Attribute &rhs) const {
    return mInstance == rhs.mInstance && mCollection == rhs.mCollection &&
           mInternal == rhs.mInternal && mDataPointer == rhs.mDataPointer;
}

bool Attribute::IsValid() const { return mInternal != 0; }

bool Attribute::IsInherited() const {
    if (!mInternal || !mCollection)
        return true;
    if ((mInternal->mFlags & ATTRIBUTE_NODE_FLAG_LAID_OUT) != 0)
        return false;
    if (mInstance->IsDynamic())
        return mCollection != mInstance->GetDynamicCollection();
    return mCollection != mInstance->GetConstCollection();
}

bool Attribute::IsMutable() const {
    if (mCollection && mInternal) return mCollection->mSource == 0;
    return false;
}

bool Attribute::IsLocatable() const {
    if (mInternal) return ((~(static_cast<unsigned int>(mInternal->mFlags) >> 6)) & 1u) != 0;
    return false;
}

unsigned int Attribute::GetKey() const {
    if (mInternal && ((mInternal->mFlags & ATTRIBUTE_NODE_FLAG_LAID_OUT) != 0 || mInternal->mPtr != mInternal))
        return mInternal->mKey;
    return 0;
}

const Collection *Attribute::GetCollection() const { return mCollection; }

unsigned int Attribute::GetLength() const {
    if (mInternal) {
        void* layout = mInstance->mLayoutPtr;
        return mInternal->GetCount(layout);
    }
    return 0;
}

void *Attribute::GetInternalPointer(unsigned int index) const {
    if (mInternal) {
        if (mInternal->IsArray())
            return mInternal->GetArray(mInstance->mLayoutPtr)->GetData(index);
        if (index == 0)
            return mInternal->GetPointer(mInstance->mLayoutPtr);
    }
    return 0;
}

const Instance *Attribute::GetInstance() const { return mInstance; }

unsigned int Attribute::GetType() const {
    return mInternal ? Database::sThis->GetIndexedTypeDesc(mInternal->mTypeIndex)->mType : 0u;
}

unsigned int Attribute::GetSize() const {
    return mInternal ? mInternal->GetSize(mInstance->mLayoutPtr) : 0u;
}

bool Attribute::SetLength(unsigned int len) {
    if (IsValid() && IsMutable() && mInternal->IsArray()) {
        mInternal->GetArray(mInstance->mLayoutPtr)->SetCount(len);
        return true;
    }
    return false;
}

}

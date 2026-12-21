#include "attribprivate.h"

namespace Attrib {

// PC 00452B30.
Attribute::Attribute() : mInstance(0), mCollection(0), mInternal(0), mDataPointer(0) {}

// PC 00452B40.
Attribute::Attribute(const Attribute &from)
    : mInstance(from.mInstance), mCollection(from.mCollection),
      mInternal(from.mInternal), mDataPointer(from.mDataPointer) {
    if (mInstance)
        ++mInstance->mLocks;
}

// PC 00452B70.
Attribute::Attribute(const Instance &instance, const Collection *collection, Node *node)
    : mInstance(&instance), mCollection(collection), mInternal(node), mDataPointer(0) {
    if (node && !node->IsArray())
        mDataPointer = node->GetPointer(instance.mLayoutPtr);
    if (mInstance)
        ++mInstance->mLocks;
}

// PC 00452BD0.
Attribute::~Attribute() {
    if (mInstance)
        --mInstance->mLocks;
}

// PC 00452BE0. The original decrements before copying and increments afterward,
// including self-assignment; it does not add a separate self-assignment branch.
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

// PC 00452C20.
bool Attribute::operator==(const Attribute &rhs) const {
    return mInstance == rhs.mInstance && mCollection == rhs.mCollection &&
           mInternal == rhs.mInternal && mDataPointer == rhs.mDataPointer;
}

// PC 00452C50.
bool Attribute::IsValid() const { return mInternal != 0; }

// PC 00452C60. Invalid attributes are reported as inherited by this body.
bool Attribute::IsInherited() const {
    if (!mInternal || !mCollection)
        return true;
    if ((mInternal->mFlags & 0x10u) != 0)
        return false;
    if (mInstance->IsDynamic())
        return mCollection != mInstance->GetDynamicCollection();
    return mCollection != mInstance->GetConstCollection();
}

// PC 00452CC0.
bool Attribute::IsMutable() const {
    if (mCollection && mInternal) return mCollection->mSource == 0;
    return false;
}

// PC 00452CE0.
bool Attribute::IsLocatable() const {
    if (mInternal) return ((~(static_cast<unsigned int>(mInternal->mFlags) >> 6)) & 1u) != 0;
    return false;
}

// PC 00452D00.
unsigned int Attribute::GetKey() const {
    if (mInternal && ((mInternal->mFlags & 0x10u) != 0 || mInternal->mPtr != mInternal))
        return mInternal->mKey;
    return 0;
}

// PC 00452D30.
const Collection *Attribute::GetCollection() const { return mCollection; }

// PC 00452D40.
unsigned int Attribute::GetLength() const {
    if (mInternal) {
        void* layout = mInstance->mLayoutPtr;
        return mInternal->GetCount(layout);
    }
    return 0;
}

// PC 00454C30. A nonarray attribute accepts only index zero on this path.
void *Attribute::GetInternalPointer(unsigned int index) const {
    if (mInternal) {
        if (mInternal->IsArray())
            return mInternal->GetArray(mInstance->mLayoutPtr)->GetData(index);
        if (index == 0)
            return mInternal->GetPointer(mInstance->mLayoutPtr);
    }
    return 0;
}


// PC 00452D20.
const Instance *Attribute::GetInstance() const { return mInstance; }

// PC 00458660.
unsigned int Attribute::GetType() const {
    return mInternal ? Database::sThis->GetIndexedTypeDesc(mInternal->mTypeIndex)->mType : 0u;
}


// PC 00459070.
unsigned int Attribute::GetSize() const {
    return mInternal ? mInternal->GetSize(mInstance->mLayoutPtr) : 0u;
}

// PC 00459090.
bool Attribute::SetLength(unsigned int len) {
    if (IsValid() && IsMutable() && mInternal->IsArray()) {
        mInternal->GetArray(mInstance->mLayoutPtr)->SetCount(len);
        return true;
    }
    return false;
}

}

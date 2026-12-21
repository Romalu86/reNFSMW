#include "attribprivate.h"
#include <string.h>
#include <stdio.h>

namespace Attrib {

// PC 00452380.
Instance::Instance(const Collection *collection, unsigned int msgPort, UTL::COM::IUnknown *owner)
    : mOwner(owner), mCollection(collection), mLayoutPtr(0), mMsgPort(msgPort), mFlags(0), mLocks(0) {
    if (mCollection) {
        if (mCollection->mSource == 0)
            mFlags = 1;
        mLayoutPtr = mCollection->mLayout;
        ++mCollection->mRefCount;
    }
}

// PC 004523C0. Copying an instance resets its lock count; other flags survive.
Instance::Instance(const Instance &from)
    : mOwner(from.mOwner), mCollection(from.mCollection), mLayoutPtr(from.mLayoutPtr),
      mMsgPort(from.mMsgPort), mFlags(from.mFlags), mLocks(0) {
    if (mCollection) {
        if (mCollection->mSource == 0)
            mFlags |= 1;
        mLayoutPtr = mCollection->mLayout;
        ++mCollection->mRefCount;
    }
}

// PC 0045A430; original Collection::Release logic is inlined in the PC body.
Instance::~Instance() {
    if (mCollection)
        mCollection->Release();
}

// PC 0067C099..0067C0A6 and 0067C0BD..0067C0C2.
bool Instance::IsValid() const {
    return mCollection != 0;
}

// PC 0066B904..0066B90A; only the dynamic-instance bit is tested.
bool Instance::IsDynamic() const {
    return (mFlags & 1u) != 0;
}

// PC 00705174..00705181 preserves the original GetCollectionParent call.
const Collection* Instance::GetParentCollection() const {
    return GetCollectionParent(mCollection);
}

// PC 006ECBD1..006ECBF0; the original const operation fills a missing layout.
void Instance::SetDefaultLayout(unsigned int size) const {
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(size);
}

// PC 00452410.
unsigned int Instance::GetClass() const {
    return mCollection && mCollection->mClass ? mCollection->mClass->mKey : 0u;
}

// PC 00452430.
unsigned int Instance::GetCollection() const {
    return mCollection ? mCollection->mKey : 0u;
}

// PC 004546A0.
unsigned int Instance::GetParent() const {
    return mCollection && mCollection->mParent ? mCollection->mParent->mKey : 0u;
}


// PC 00452440.
unsigned int Instance::LocalAttribCount() const {
    return mCollection ? mCollection->Count() : 0u;
}

// PC 004546C0.
Attribute Instance::Get(unsigned int attributeKey) const {
    return mCollection ? mCollection->Get(*this, attributeKey) : Attribute();
}

// PC 00454760.
bool Instance::Lookup(unsigned int attributeKey, Attribute &attrib) const {
    if (mCollection) {
        attrib = mCollection->Get(*this, attributeKey);
        return attrib.IsValid();
    }
    return false;
}

// PC 004547D0.
bool Instance::Contains(unsigned int attributeKey) const {
    return mCollection ? mCollection->Contains(attributeKey) : false;
}

// PC 004547F0.
AttributeIterator Instance::Iterator() const {
    return AttributeIterator(mCollection);
}

// PC 00454810.
void *Instance::GetAttributePointer(unsigned int attribkey, unsigned int index) const {
    return mCollection ? mCollection->GetData(attribkey, index) : 0;
}

// PC 0045A470.
void Instance::SetParent(unsigned int parent) {
    if ((mFlags & 1u) != 0 && mCollection)
        const_cast<Collection *>(mCollection)->SetParent(parent);
}

// PC 00459040.
bool Instance::Add(unsigned int attributeKey, unsigned int count) {
    if ((mFlags & 1u) == 0)
        return false;
    if (const_cast<Collection *>(mCollection)->AddAttribute(attributeKey, count))
        return true;
    return false;
}

// PC 004596E0.
bool Instance::Remove(unsigned int attributeKey) {
    bool result = false;
    if (IsDynamic() && mCollection)
        result = const_cast<Collection *>(mCollection)->RemoveAttribute(attributeKey);
    return result;
}

// PC 0045A5D0.
void Instance::Unmodify() {
    if ((mFlags & 1u) != 0) {
        const Collection *previous = mCollection;
        mCollection = previous->mParent;
        if (mCollection) {
            mLayoutPtr = mCollection->mLayout;
            ++mCollection->mRefCount;
        } else {
            mLayoutPtr = 0;
        }
        previous->Release();
        mFlags &= static_cast<unsigned short>(~1u);
    }
}

// PC 0045A760.
void Instance::Change(const Collection *collection) {
    if (collection == mCollection)
        return;
    Unmodify();
    if (mCollection)
        mCollection->Release();
    mCollection = collection;
    bool dynamic = false;
    if (mCollection) {
        mCollection->AddRef();
        mLayoutPtr = mCollection->GetLayout();
        dynamic = mCollection->IsDynamic();
    }
    if (dynamic)
        mFlags |= 1u;
    else
        mFlags &= static_cast<unsigned short>(~1u);
}

// PC 0045A7E0.
void Instance::Change(const RefSpec &refspec) {
    Change(refspec.GetCollection());
}

// PC 0045A840.
void Instance::ChangeWithDefault(const RefSpec &refspec) {
    Change(refspec.GetCollectionWithDefault());
}


// PC 00456CB0.
Instance::Instance(const RefSpec &refspec, unsigned int msgPort, UTL::COM::IUnknown *owner)
    : mOwner(owner), mCollection(refspec.GetCollection()), mLayoutPtr(0),
      mMsgPort(msgPort), mFlags(0), mLocks(0) {
    if (mCollection) {
        if (!mCollection->mSource)
            mFlags = 1;
        mLayoutPtr = mCollection->mLayout;
        ++mCollection->mRefCount;
    }
}

// PC 00456D80. The PC dereferences the writable collection without a null guard.
void Instance::Reserve(unsigned int spaceForAdditionalAttributes) {
    Collection *collection = (mFlags & 1u) != 0 ? const_cast<Collection *>(mCollection) : 0;
    unsigned int capacity = collection->mClass->mPrivates->mLayoutTable.mNumEntries +
                            collection->mTable.mNumEntries + spaceForAdditionalAttributes;
    if (collection->mTable.mNumEntries < capacity)
        collection->mTable.RebuildTable(capacity);
}


// PC 0045BE30. Assignment retains this instance's lock count.
Instance &Instance::operator=(const Instance &rhs) {
    Change(rhs.mCollection);
    mOwner = rhs.mOwner;
    mMsgPort = rhs.mMsgPort;
    mFlags = rhs.mFlags;
    return *this;
}

// PC 0045A490. Existing writable instances return immediately.
bool Instance::ModifyInternal(unsigned int classKey, unsigned int dynamicCollectionKey, unsigned int reserve) {
    if (IsDynamic())
        return true;
    Class *cls = const_cast<Class *>(Database::Get()->GetClass(classKey));
    if (cls->GetCollection(dynamicCollectionKey))
        return false;
    const Collection *previous = mCollection;
    mCollection = new Collection(cls, previous, dynamicCollectionKey, reserve);
    if (previous)
        previous->Release();
    mLayoutPtr = mCollection->GetLayout();
    mFlags |= 1u;
    return true;
}

// PC 0045BE60. The original does not guard the second collection dereference.
bool Instance::Modify(unsigned int dynamicCollectionKey, unsigned int spaceForAdditionalAttributes) {
    unsigned int count = mCollection ? mCollection->Count() : 0u;
    const Class *cls = mCollection->mClass;
    return ModifyInternal(cls ? cls->mKey : 0u, dynamicCollectionKey, count + spaceForAdditionalAttributes);
}

// PC 00459700. Source layout bytes come from the supplied Instance throughout.
void Instance::MergeCollection(Collection *target, const Instance &src,
                               const Collection *c, bool recursive) {
    if (c) {
        if (recursive)
            MergeCollection(target, src, c->Parent(), recursive);
        c->ContainingClass()->CopyLayout(src.mLayoutPtr, target->GetLayout());
        if (target->mTable.Capacity() < c->mTable.Capacity())
            target->mTable.Reserve(c->mTable.Capacity());
        bool inLayout;
        unsigned int k = c->FirstKey(inLayout);
        while (k) {
            Attribute attrib = c->Get(src, k);
            bool locatable = false;
            if (attrib.IsValid())
                locatable = (attrib.mInternal->mFlags & 0x40u) == 0;
            if (locatable) {
                if (target->Contains(k))
                    target->RemoveAttribute(k);
                target->AddAttribute(k, attrib.mInternal->GetCount(
                    static_cast<const volatile Attribute &>(attrib).mInstance->mLayoutPtr));
                target->CopyAttribute(k, *c);
            }
            k = c->NextKey(k, inLayout);
        }
    }
}

// PC 0045A630.
void Instance::Flatten() {
    Collection *collection = (mFlags & 1u) != 0 ? const_cast<Collection *>(mCollection) : 0;
    Instance parent(collection->mParent, 0, 0);
    MergeCollection(collection, parent, parent.mCollection, true);
}

// PC 0045A700.
void Instance::Clone(const Instance &src) {
    Collection *collection = (mFlags & 1u) != 0 ? const_cast<Collection *>(mCollection) : 0;
    collection->Clear();
    MergeCollection(collection, src, src.mCollection, false);
    SetParent(src.GetParent());
}

// PC 00455C40. The generated name uses a 64-byte buffer.
// VC7.1 constraint: retain the native per-iteration loads of the callee-owned
// name argument slot, leaving Class* in a register. This does not assert that
// the historical source used a volatile qualifier.
#if defined(_MSC_VER) && _MSC_VER == 1310
unsigned int Instance::GUKeyInternal(unsigned int classKey, const char *volatile name, bool registerName) const {
#else
unsigned int Instance::GUKeyInternal(unsigned int classKey, const char *name, bool registerName) const {
#endif
    static unsigned int counter;
    char namebuffer[64];
    const Class *c = Database::sThis->GetClass(classKey);
    unsigned int k;
    do {
        sprintf(namebuffer, "%s_%08x", name, counter++);
        k = StringToKey(namebuffer);
    } while (c->GetCollection(k) || !k);
    if (registerName)
        k = RegisterString(namebuffer);
    return k;
}

// PC 00456D40.
unsigned int Instance::GenerateUniqueKey(const char *name, bool registerName) const {
    const Class *cls = mCollection->mClass;
    return GUKeyInternal(cls ? cls->mKey : 0u, name, registerName);
}


// PC 00459CA0..00459DB2. The source collection is not advanced in the native loop.
void Instance::Merge(const Instance& src)
{
    Collection* pcDestination = (mFlags & 1u) ? const_cast<Collection*>(mCollection) : 0;
    unsigned int count = 0;
    const Collection* c = src.GetConstCollection();
    bool inLayout;
    while (c) {
        unsigned int k = c->FirstKey(inLayout);
        while (k) {
            if (!pcDestination->Contains(k))
                ++count;
            k = c->NextKey(k, inLayout);
        }
    }
    pcDestination->Reserve(count);
    MergeCollection(pcDestination, src, src.GetConstCollection(), true);
}

}

#include "attribprivate.h"

namespace Attrib {

// CollectionExportPolicy::Initialize allocates44bytes at 00458587..004585B1.
void* Collection::operator new(size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, true);
    return bytes ? AttribAlloc::Allocate(bytes, 0) : 0;
}

// PC 00453F30..00453F70, selected by constructor-unwind action 00869CF0.
__forceinline void Collection::operator delete(void* memory, size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, false);
    if (memory && bytes > 0u)
        AttribAlloc::Free(memory, bytes, 0);
}

#pragma bss_seg(push, ".bss$654")
static unsigned int gSearchCacheLines;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$655")
static unsigned int gTotalAttribNodes;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$656")
static unsigned int gByValueBytes;
#pragma bss_seg(pop)

// PC 004516C0.
unsigned int CacheLineCount() { return gSearchCacheLines; }
// PC 004516D0.
unsigned int TotalAttribNodes() { return gTotalAttribNodes; }
// PC 004516E0.
unsigned int ByValueBytes() { return gByValueBytes; }

// PC 00454030.
Node *Collection::GetNode(unsigned int attributeKey, const Collection *&container) const {
    for (const Collection *collection = this; collection; collection = collection->mParent) {
        Node *node = collection->mTable.Find(attributeKey);
        if (node) {
            container = collection;
            return node;
        }
    }
    if (mLayout) {
        Node *node = mClass->mPrivates->mLayoutTable.Find(attributeKey);
        if (node) {
            container = this;
            return node;
        }
    }
    container = 0;
    return 0;
}

// PC 004540E0.
Attribute Collection::Get(const Instance &instance, unsigned int attributeKey) const {
    const Collection *owner;
    Node *node = GetNode(attributeKey, owner);
    return node ? Attribute(instance, owner, node) : Attribute();
}

// PC 00454190. The scalar path ignores index in this original body.
void *Collection::GetData(unsigned int attributeKey, unsigned int index) const {
    const Collection *owner;
    Node *node = GetNode(attributeKey, owner);
    if (node) {
        if (node->IsArray())
            return node->GetArray(owner->mLayout)->GetData(index);
        return node->GetPointer(owner->mLayout);
    }
    return 0;
}

// PC 004516F0.
unsigned int Collection::Count() const {
    return mTable.mNumEntries + mClass->mPrivates->mLayoutTable.mNumEntries;
}

// PC 00454210.
bool Collection::Contains(unsigned int k) const {
    return mTable.Find(k) || mClass->mPrivates->mLayoutTable.Find(k);
}

// PC 00454280.
unsigned int Collection::FirstKey(bool &inLayout) const {
    unsigned int key = ScanForValidKey(mTable, 0xffffffffu);
    if (!key) {
        key = ScanForValidKey(mClass->mPrivates->mLayoutTable, 0xffffffffu);
        inLayout = true;
    } else {
        inLayout = false;
    }
    return key;
}

// PC 004542C0.
unsigned int Collection::NextKey(unsigned int prev, bool &inLayout) const {
    unsigned int key = 0;
    if (!inLayout) {
        unsigned int index = mTable.FindIndex(prev);
        if (mTable.ValidIndex(index))
            key = ScanForValidKey(mTable, index);
        if (!key) {
            inLayout = true;
            key = ScanForValidKey(mClass->mPrivates->mLayoutTable, 0xffffffffu);
        }
    }
    else {
        const HashMap &table = mClass->mPrivates->mLayoutTable;
        unsigned int index = table.FindIndex(prev);
        if (table.ValidIndex(index))
            key = ScanForValidKey(table, index);
    }
    return key;
}

// PC 0045A220. Release precedes lookup even when the key is unchanged.
void Collection::SetParent(unsigned int parent) {
    if (mParent)
        mParent->Release();
    if (mClass)
        mParent = mClass->GetCollection(parent);
    else
        mParent = 0;
    if (mParent)
        mParent->AddRef();
}

// PC 00454360.
AttributeIterator::AttributeIterator(const Collection *c)
    : mCurrentKey(0), mCollection(c), mInLayout(false) {
    mCurrentKey = mCollection->FirstKey(mInLayout);
}

// PC 00451700.
AttributeIterator::AttributeIterator(const AttributeIterator &src)
    : mCurrentKey(src.mCurrentKey), mCollection(src.mCollection), mInLayout(src.mInLayout) {}

// PC 00451720.
AttributeIterator &AttributeIterator::operator=(const AttributeIterator &src) {
    mCurrentKey = src.mCurrentKey;
    mCollection = src.mCollection;
    mInLayout = src.mInLayout;
    return *this;
}

// PC 004543C0.
bool AttributeIterator::Advance() {
    return mCurrentKey && (mCurrentKey = mCollection->NextKey(mCurrentKey, mInLayout)) != 0;
}


// PC 0045AD10.
void Collection::Delete() const {
    static_assert(sizeof(Collection) == 44, "Collection layout");
    if (this) {
        Collection* collection = const_cast<Collection*>(this);
        collection->Collection::~Collection();
        Collection::operator delete(collection, sizeof(Collection));
    }
}


// PC 00458C10.
Collection::Collection(Class *aclass, const Collection *parent, unsigned int k, unsigned int reserveSize)
    : mTable(reserveSize, 0, false), mParent(parent), mClass(aclass), mLayout(0), mRefCount(1),
      mKey(k), mSource(0), mNamePtr(0) {
    if (mParent && !mClass)
        mClass = mParent->mClass;
    mClass->AddCollection(this);
    ++mClass->mRefCount;
    if (mParent) {
        ++mParent->mRefCount;
        mLayout = mClass->CloneLayout(mParent->mLayout);
    } else {
        mLayout = mClass->AllocLayout();
    }
    mNamePtr = 0;
}

// PC 0045A0C0. HashMap destruction follows the body automatically.
Collection::~Collection() {
    mClass->RemoveCollection(this);
    mClass->Release();
    if (mParent)
        mParent->Release();
    Clear();
    if (mSource)
        mSource->Release();
    else
        mClass->FreeLayout(mLayout);
}

// PC 00458D20.
bool Collection::AddAttribute(unsigned int attributeKey, unsigned int count) {
    if (Contains(attributeKey))
        return false;
    bool added = false;
    const Definition *definition = mClass->GetDefinition(attributeKey);
    if (definition) {
        if ((definition->mFlags & 1u) != 0) {
            Array *array = Array::Create(definition->GetType(), count);
            added = mTable.Add(attributeKey, definition->GetType(), array, true, 3u, false, mLayout);
            if (!added)
                Array::Destroy(array);
        } else {
            void *data;
            unsigned char flags;
            if (definition->mSize <= 4u) {
                data = 0;
                flags = 0x20u;
            } else {
                data = AllocateAttributeData(definition->mSize, "Attrib::attribute_data");
                flags = 1u;
                if (data)
                    memset(data, 0, definition->mSize);
            }
            added = mTable.Add(attributeKey, definition->GetType(), data, true, flags, false, mLayout);
            if (!added && (flags & 1u) != 0)
                FreeAttributeData(data, definition->mSize, "Attrib::attribute_data");
        }
    }
    return added;
}

// PC 00458E70.
bool Collection::CopyAttribute(unsigned int key, const Collection &src) {
    const Collection *owner;
    Node *source = src.GetNode(key, owner);
    Node *destination = GetNode(key, owner);
    if (!source || !destination)
        return false;
    if ((destination->mFlags & 2u) != 0) {
        source->GetCount(src.mLayout);
        destination->GetCount(mLayout);
        Array *fromArray = source->GetArray(src.mLayout);
        Array *toArray = destination->GetArray(mLayout);
        for (unsigned int index = 0; index < fromArray->mCount; ++index)
            toArray->CopyData(index, fromArray->GetData(index));
    } else {
        void *fromData = source->GetPointer(src.mLayout);
        void *toData = destination->GetPointer(mLayout);
        memcpy(toData, fromData, source->GetSize(src.mLayout));
    }
    return true;
}

// PC 00458F80.
void Collection::FreeNodeData(bool isArray, void *data, bool requiresRelease, const TypeDesc &typeDesc) {
    ITypeHandler *handler = typeDesc.mHandler;
    if (isArray) {
        Array *values = static_cast<Array *>(data);
        if (handler)
            for (unsigned int index = 0; index < values->mCount; ++index)
                handler->Release(values->GetData(index));
        if (requiresRelease)
            Array::Destroy(values);
    } else {
        if (handler)
            handler->Release(data);
        if (requiresRelease)
            FreeAttributeData(data, typeDesc.mSize, "Attrib::attribute_data");
    }
}

// PC 00459410.
bool Collection::RemoveAttribute(unsigned int attributeKey) {
    Node *node = mTable.Find(attributeKey);
    if (node) {
        bool array = (node->mFlags & 2u) != 0;
        bool release = (node->mFlags & 1u) != 0;
        const TypeDesc &type = *node->GetTypeDesc();
        void *data = mTable.Remove(node, mLayout, true);
        if ((node->mFlags & 0x10u) != 0) {
            const Collection *owner = 0;
            Node *inherited = GetNode(attributeKey, owner);
            if (inherited) {
                if (array)
                    *static_cast<Array *>(data) = *inherited->GetArray(owner->mLayout);
                else
                    memcpy(data, inherited->GetPointer(owner->mLayout), type.GetSize());
            } else if (array) {
                static_cast<Array *>(data)->SetCount(0);
            } else {
                memset(data, 0, type.GetSize());
            }
        } else if (data) {
            FreeNodeData(array, data, release, type);
        }
        return true;
    }
    return false;
}

// PC 004595C0. Flags remain unchanged when the table node is invalidated.
void Collection::Clear() {
    for (unsigned int index = mTable.GetNextValidIndex(0xffffffffu);
         mTable.ValidIndex(index); index = mTable.GetNextValidIndex(index)) {
        Node *node = mTable.GetNodeAtIndex(index);
        bool array = (node->mFlags & 2u) != 0;
        bool release = (node->mFlags & 1u) != 0;
        const TypeDesc *type = node->GetTypeDesc();
        void *data = mTable.Remove(node, mLayout, false);
        if (data)
            FreeNodeData(array, data, release, *type);
    }
}

// PC 00459250.
Collection::Collection(const Collection &src, unsigned int k)
    : mTable(0, src.mTable.mKeyShift, false), mParent(src.mParent), mClass(src.mClass),
      mLayout(0), mRefCount(1), mKey(k), mSource(0), mNamePtr(0) {
    mClass->AddCollection(this);
    ++mClass->mRefCount;
    if (mParent)
        ++mParent->mRefCount;
    mLayout = mClass->CloneLayout(src.mLayout);
    for (unsigned int index = src.mTable.GetNextValidIndex(0xffffffffu);
         src.mTable.ValidIndex(index); index = src.mTable.GetNextValidIndex(index)) {
        const Node *node = src.mTable.GetNodeAtIndex(index);
        if (AddAttribute(node->GetKey(), node->GetCount(src.mLayout)))
            CopyAttribute(node->GetKey(), src);
    }
}


// PC inline body 00456D8D..00456DB3 in Instance::Reserve; own PS2 procedure owner.
void Collection::Reserve(unsigned int count) {
    unsigned int capacity = mClass->mPrivates->mLayoutTable.mNumEntries + mTable.mNumEntries + count;
    if (mTable.mNumEntries < capacity)
        mTable.RebuildTable(capacity);
}

// PC 00458280. Both the visible-node pass and layout-definition pass are original.
void Collection::Clean() const {
    AttributeIterator iterator(this);
    while (iterator.Valid()) {
        const Collection *owner = this;
        Node *node = GetNode(iterator.GetKey(), owner);
        if (owner == this) {
            ITypeHandler *handler = Database::Get()->GetIndexedTypeDesc(static_cast<unsigned int>(node->mTypeIndex))->GetHandler();
            if (handler) {
                if (node->IsArray()) {
                    const Array *array = node->GetArray(mLayout);
                    for (unsigned int index = 0; index < array->GetCount(); ++index)
                        handler->Clean(array->GetData(index));
                } else {
                    handler->Clean(node->GetPointer(mLayout));
                }
            }
        }
        iterator.mCurrentKey = iterator.mCollection->NextKey(iterator.mCurrentKey, iterator.mInLayout);
    }
    if (mLayout) {
        const Definition *definitions = mClass->mPrivates->mDefinitions;
        const unsigned int count = mClass->GetNumDefinitions();
        for (unsigned int index = 0; index < count; ++index) {
            const Definition &definition = definitions[index];
            if (definition.GetFlag(8u)) {
                ITypeHandler *handler = Database::Get()->GetTypeDesc(definition.GetType())->GetHandler();
                if (handler) {
                    void *data = static_cast<unsigned char *>(mLayout) + definition.GetOffset();
                    if (definition.IsArray()) {
                        const Array *array = static_cast<const Array *>(data);
                        for (unsigned int element = 0; element < array->GetCount(); ++element)
                            handler->Clean(array->GetData(element));
                    } else {
                        handler->Clean(data);
                    }
                }
            }
        }
    }
}

}

namespace Attrib {

// R26 complete native constructor 00457F90..00458277.
Collection::Collection(const CollectionLoadData& loadData, Vault* v)
    : mTable(loadData.mTableReserve, loadData.mTableKeyShift, true), mParent(0),
      mClass(const_cast<Class*>(Database::sThis->GetClass(loadData.mClass))),
      mLayout(loadData.mLayout), mRefCount(1), mKey(loadData.mKey), mSource(v), mNamePtr(0)
{
    mSource->AddRef();
    mClass->AddCollection(this);
    mClass->AddRef();
    if (loadData.mParent)
    {
        mParent = mClass->GetCollection(loadData.mParent);
        mParent->AddRef();
    }
    const unsigned int* typeList = loadData.GetTypes();
    const CollectionLoadData::AttribEntry* entries = loadData.GetEntries();
    for (unsigned int i = 0; i < loadData.mNumEntries; ++i)
    {
        const CollectionLoadData::AttribEntry& entry = entries[i];
        if (entry.mNodeFlags & 0x20u)
        {
            const unsigned int size = Database::sThis->GetTypeDesc(typeList[entry.mType])->GetSize();
            if (size <= 4u)
                gByValueBytes += size;
        }
        mTable.Add(entry.mKey, typeList[entry.mType], entry.mData, false, entry.mNodeFlags, true, mLayout);
        gSearchCacheLines += mTable.CountSearchCacheLines(entry.mKey, 7u);
        ++gTotalAttribNodes;
    }
    bool inLayout;
    unsigned int k = FirstKey(inLayout);
    while (k)
    {
        const Collection* container = 0;
        Node* node = GetNode(k, container);
        if (this == container && node && node->IsArray())
        {
            node->GetArray(mLayout)->SetTypeIndex(node->GetTypeDesc()->GetIndex());
        }
        k = NextKey(k, inLayout);
    }
}

// R26 complete native emitted accessors; original native-to-name bindings provisional.
const Collection* Collection::Parent() const { return mParent; }
Class* Collection::ContainingClass() const { return mClass; }
void Collection::AddRef() const { ++mRefCount; }
bool Collection::IsReferenced() const { return mRefCount > 0; }
bool Collection::IsDynamic() const { return mSource == 0; }
unsigned int Collection::GetClass() const { return mClass ? mClass->GetKey() : 0u; }

}


// PC0045AC50. Compile the owning cleanup with complete Collection lifetime operations visible.
template<>
void VecHashMap<unsigned int, Attrib::Collection, Attrib::Class::TablePolicy, true, 40>::Clear()
{
    for (unsigned int index = 0; index < mTableSize && mNumEntries > 0; ++index) {
        if (mTable[index].IsValid()) {
            delete mTable[index].Get();
            --mNumEntries;
        }
    }
    if (!mFixedAlloc) {
        Attrib::Class::TablePolicy::Free(mTable, mTableSize * sizeof(Node));
        mTable = 0;
        mTableSize = 0;
    }
    mNumEntries = 0;
    mWorstCollision = 0;
}

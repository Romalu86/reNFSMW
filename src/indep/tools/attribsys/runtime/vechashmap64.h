#pragma once
#include <new>
#include <algorithm>
#include "../../../src/misc/AttribAlloc.h"

// Original global policy functions named by the Hermes map specialization.
// PC 0065CAD8..0065CAEA and00665786..0066579C; guards belong to callers.
inline void* DefaultTableAllocFunc(unsigned int bytes) {
    return AttribAlloc::Allocate(bytes, 0);
}
inline void DefaultTableFreeFunc(void* memory, unsigned int bytes) {
    AttribAlloc::Free(memory, bytes, 0);
}

// Original fixed-capacity policy template. These binding operations add no
// per-specialization credit; full/collision requests retain the same capacity.
template<void* (*AllocateFunction)(unsigned int), void (*FreeFunction)(void*, unsigned int)>
struct TablePolicy_Fixed {
    static void* Alloc(unsigned int bytes) { return AllocateFunction(bytes); }
    static void Free(void* memory, unsigned int bytes) { FreeFunction(memory, bytes); }
    static unsigned int GrowRequest(unsigned int entries, bool collisionOverflow ) { return entries; }
};

// Original VecHashMap declaration, with PC data members observed in its x86
// specializations. No replacement container implementation is supplied here.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
class VecHashMap {
public:
    class Node {
    public:
        TKey mKey;
        Value *mPtr;
        unsigned int mMax;
        Node();
        Node(TKey key, Value* value);
        bool IsValid() const;
        Value* Get() const;
        TKey Key() const;
        unsigned int MaxSearch() const;
        void ResetSearchLength(unsigned int length);
        void SetSearchLength(unsigned int length);
        void Invalidate();
        void Move(Node& source);
    };
    Node *mTable;
    unsigned int mTableSize;
    unsigned int mNumEntries;
    unsigned int mFixedAlloc : 1;
    unsigned int mWorstCollision : 31;

    VecHashMap(unsigned int capacity);
    ~VecHashMap();
    unsigned int FindIndex(TKey key) const;
    Value *Find(TKey key) const;
    bool ValidIndex(unsigned int index) const;
    TKey GetKeyAtIndex(unsigned int index) const;
    Value *GetPtrAtIndex(unsigned int index) const;
    unsigned int Size() const;
    unsigned int Capacity() const;
    unsigned int GetTableNodeSize() const;
    void Reserve(unsigned int capacity);
    void Clear();
    void DeleteIndex(unsigned int index);
    unsigned int GetNextValidIndex(unsigned int index) const;
    bool Add(TKey key, Value *value);
    Value *RemoveIndex(unsigned int index);
    void RebuildTable(unsigned int capacity);
    void SetTableBuffer(void *buffer, unsigned int size);
    void CopyFromOldTable(Node *oldTable, unsigned int oldSize, bool freeOld);
private:
    bool InternalAdd(TKey key, Value* value);
    unsigned int UpdateSearchLength(unsigned int start, unsigned int removed);
};

// PC 00454E70 is the Class specialization; Collection specializes at 00456390.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
void VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::RebuildTable(unsigned int capacity) {
    if (!capacity)
        return;
    --capacity;
    do {
        Node *oldTable = mTable;
        unsigned int oldSize = mTableSize;
        mTableSize = ++capacity;
        mNumEntries = 0;
        mWorstCollision = 0;
        mTable = static_cast<Node *>(Policy::Alloc(capacity * sizeof(Node)));
        CopyFromOldTable(oldTable, oldSize, true);
    } while (mWorstCollision > MaxCollision);
}

// PC 0045AC50 is the Collection specialization; Class specializes at 0045B2B0.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::~VecHashMap() {
    Clear();
}

// PC 00710051..00710077 supplies the nonowning case; the Collection
// specialization at0045AC50 supplies the owned-value destruction loop.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
void VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::Clear() {
    if (DeleteValues) {
        for (unsigned int index = 0; index < mTableSize && mNumEntries; ++index) {
            Node &node = mTable[index];
            if (static_cast<const void *>(node.mPtr) != &node) {
                delete node.mPtr;
                --mNumEntries;
            }
        }
    }
    if (!mFixedAlloc) {
        Policy::Free(mTable, mTableSize * sizeof(Node));
        mTable = 0;
        mTableSize = 0;
    }
    mNumEntries = 0;
    mWorstCollision = 0;
}

// Original64-bit-key wrapper, with the native forwarding constructor.
template<class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
class VecHashMap64 : public VecHashMap<unsigned __int64, Value, Policy, DeleteValues, MaxCollision> {
public:
    VecHashMap64(unsigned int reserve);
};

// PC 0070C444..0070C461; the explicit reserve is forwarded to the base.
template<class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
VecHashMap64<Value, Policy, DeleteValues, MaxCollision>::VecHashMap64(unsigned int reserve)
    : VecHashMap<unsigned __int64, Value, Policy, DeleteValues, MaxCollision>(reserve) {
}

// PC 0070E89C..0070E8A2 reads the table capacity before calculating highwater.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
unsigned int VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::Capacity() const {
    return mTableSize;
}

// R26 complete native VecHashMap boundary, one authored template body.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
bool VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::ValidIndex(unsigned int index) const
{
    return index < mTableSize && mTable[index].IsValid();
}

// R26 complete native VecHashMap boundary, one authored template body.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
unsigned int VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::FindIndex(Key key) const
{
    if (!mNumEntries)
        return mTableSize;
    const Node* table = mTable;
    unsigned int index = static_cast<unsigned int>(key) % mTableSize;
    const unsigned int length = table[index].MaxSearch();
    for (unsigned int distance = 0; distance < length; ++distance)
    {
        const Node& node = table[index];
        const Key found = node.Key();
        if (found == key)
            break;
        index = (index + 1u) % mTableSize;
    }
    const Node& node = table[index];
    const Key found = node.Key();
    return found == key ? index : mTableSize;
}

// R26 complete native VecHashMap boundary, one authored template body.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
Value* VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::Find(Key key) const
{
    if (key)
    {
        const unsigned int index = FindIndex(key);
        if (index < mTableSize && mTable[index].IsValid())
            return mTable[index].Get();
    }
    return 0;
}

// R26 complete native VecHashMap boundary, one authored template body.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
unsigned int VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::UpdateSearchLength(unsigned int start, unsigned int removed)
{
    if (start == removed)
    {
        if (mTable[removed].MaxSearch() > 0)
            start = removed;
        else
        {
            unsigned int distance = mWorstCollision;
            start = (mTableSize - distance + removed) % mTableSize;
            while (mTable[start].MaxSearch() < distance && distance > 0)
            {
                start = (start + 1u) % mTableSize;
                --distance;
            }
            if (!distance)
                return 0xFFFFFFFFu;
        }
    }
    const unsigned int oldLength = mTable[start].MaxSearch();
    const unsigned int last = (start + oldLength) % mTableSize;
    if (removed != last)
        mTable[removed].Move(mTable[last]);
    unsigned int length = 0;
    for (unsigned int distance = 1; distance < oldLength; ++distance)
    {
        const Node& node = mTable[(start + distance) % mTableSize];
        const Key key = node.Key();
        if (static_cast<unsigned int>(key) % mTableSize == start)
            length = distance;
    }
    mTable[start].ResetSearchLength(length);
    if (oldLength == mWorstCollision && mTable[removed].MaxSearch() < mWorstCollision && length < oldLength)
    {
        const unsigned int previousWorst = mWorstCollision;
        mWorstCollision = 0;
        for (unsigned int index = 0; index < mTableSize && mWorstCollision < previousWorst; ++index)
            if (mTable[index].MaxSearch() > mWorstCollision)
                mWorstCollision = mTable[index].MaxSearch();
    }
    return last;
}

// R26 complete native VecHashMap boundary, one authored template body.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
Value* VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::RemoveIndex(unsigned int index)
{
    if (!ValidIndex(index))
        return 0;
    Node& node = mTable[index];
    Value* result = node.Get();
    const Key key = node.Key();
    node.Invalidate();
    --mNumEntries;
    unsigned int moved = UpdateSearchLength(static_cast<unsigned int>(key) % mTableSize, index);
    while (moved < mTableSize)
        moved = UpdateSearchLength(moved, moved);
    return result;
}

// R26 complete native VecHashMap boundary, one authored template body.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
bool VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::InternalAdd(Key key, Value* value)
{
    if (mNumEntries == mTableSize)
        RebuildTable(Policy::GrowRequest(mTableSize, false));
    const unsigned int bucket = static_cast<unsigned int>(key) % mTableSize;
    unsigned int index = bucket;
    unsigned int collisions = 0;
    while (mTable[index].IsValid())
    {
        const Node& node = mTable[index];
        const Key found = node.Key();
        if (found == key)
            return false;
        index = (index + 1u) % mTableSize;
        ++collisions;
    }
    Node* node = mTable + index;
    if (node)
    {
        // Search length belongs to the bucket and survives replacement of its entry.
        const unsigned int length = node->MaxSearch();
        ::new (static_cast<void*>(node)) Node(key, value);
        node->ResetSearchLength(length);
    }
    mTable[bucket].SetSearchLength(collisions);
    if (collisions > mWorstCollision)
        mWorstCollision = collisions;
    ++mNumEntries;
    return true;
}

// R26 complete native VecHashMap boundary, one authored template body.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
void VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::CopyFromOldTable(Node* oldTable, unsigned int oldSize, bool freeOld)
{
    for (unsigned int index = 0; index < mTableSize; ++index)
    {
        Node* node = mTable + index;
        if (node)
        {
            ::new (static_cast<void*>(node)) Node();
        }
    }
    if (oldTable)
    {
        for (unsigned int index = 0; index < oldSize; ++index)
        {
            const Node& node = oldTable[index];
            if (node.IsValid())
                InternalAdd(node.Key(), node.Get());
        }
        if (freeOld)
            Policy::Free(oldTable, oldSize * sizeof(Node));
    }
}

// R26 complete native VecHashMap boundary, one authored template body.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
bool VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::Add(Key key, Value* value)
{
    const bool added = InternalAdd(key, value);
    if (mWorstCollision > MaxCollision)
        RebuildTable(Policy::GrowRequest(mTableSize, true));
    return added;
}

// R26 complete native VecHashMap boundary, one authored template body.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
void VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::SetTableBuffer(void* buffer, unsigned int size)
{
    const unsigned int capacity = static_cast<const volatile unsigned int&>(size) / sizeof(Node);
    Node* oldTable = mTable;
    const unsigned int oldSize = mTableSize;
    const bool freeOld = !mFixedAlloc;
    mNumEntries = 0;
    mWorstCollision = 0;
    mTableSize = capacity;
    if (!buffer)
    {
        mFixedAlloc = 0;
        mTable = static_cast<Node*>(Policy::Alloc(mTableSize * sizeof(Node)));
    }
    else
    {
        mFixedAlloc = 1;
        mTable = static_cast<Node*>(buffer);
    }
    CopyFromOldTable(oldTable, oldSize, freeOld);
}

// R26 original public Node operation; one generic source definition.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
VecHashMap<TKey, Value, Policy, DeleteValues, MaxCollision>::Node::Node()
{
    mKey = TKey(0);
    mPtr = reinterpret_cast<Value*>(this);
    mMax = 0;
}

// R26 original public Node operation; one generic source definition.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
VecHashMap<TKey, Value, Policy, DeleteValues, MaxCollision>::Node::Node(TKey key, Value* value)
{
    mKey = key;
    mPtr = value;
}

// R26 original public Node operation; one generic source definition.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
bool VecHashMap<TKey, Value, Policy, DeleteValues, MaxCollision>::Node::IsValid() const
{
    return static_cast<const void*>(mPtr) != this;
}

// R26 original public Node operation; one generic source definition.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
Value* VecHashMap<TKey, Value, Policy, DeleteValues, MaxCollision>::Node::Get() const
{
    return static_cast<const void*>(mPtr) != this ? mPtr : 0;
}

// R26 original public Node operation; one generic source definition.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
TKey VecHashMap<TKey, Value, Policy, DeleteValues, MaxCollision>::Node::Key() const
{
    return static_cast<const void*>(mPtr) != this ? mKey : TKey(0);
}

// R26 original public Node operation; one generic source definition.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
void VecHashMap<TKey, Value, Policy, DeleteValues, MaxCollision>::Node::Invalidate()
{
    mKey = TKey(0);
    mPtr = reinterpret_cast<Value*>(this);
}

// R26 original public Node operation; one generic source definition.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
void VecHashMap<TKey, Value, Policy, DeleteValues, MaxCollision>::Node::Move(Node& source)
{
    mKey = source.mKey;
    mPtr = source.mPtr;
    source.mKey = TKey(0);
    source.mPtr = reinterpret_cast<Value*>(&source);
}

// R26 original public Node operation; one generic source definition.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
unsigned int VecHashMap<TKey, Value, Policy, DeleteValues, MaxCollision>::Node::MaxSearch() const
{
    return mMax;
}

// R26 original public Node operation; one generic source definition.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
void VecHashMap<TKey, Value, Policy, DeleteValues, MaxCollision>::Node::ResetSearchLength(unsigned int length)
{
    mMax = length;
}

// R26 original public Node operation; one generic source definition.
template<class TKey, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
void VecHashMap<TKey, Value, Policy, DeleteValues, MaxCollision>::Node::SetSearchLength(unsigned int length)
{
    mMax = (std::max)(mMax, length);
}

template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::VecHashMap(unsigned int capacity)
{
    mTable = 0;
    mTableSize = 0;
    mNumEntries = 0;
    mFixedAlloc = 0;
    mWorstCollision = 0;
    if (capacity > mTableSize)
        RebuildTable(capacity);
}

// R26 original declared public operation; one generic definition.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
unsigned int VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::GetNextValidIndex(unsigned int index) const
{
    ++index;
    while (index < mTableSize && !mTable[index].IsValid())
        ++index;
    return index;
}

// R26 original declared public operation; one generic definition.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
Key VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::GetKeyAtIndex(unsigned int index) const
{
    return ValidIndex(index) ? mTable[index].Key() : Key(0);
}

// R26 original declared public operation; one generic definition.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
Value* VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::GetPtrAtIndex(unsigned int index) const
{
    return ValidIndex(index) ? mTable[index].Get() : 0;
}

// R26 original declared public operation; one generic definition.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
unsigned int VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::Size() const
{
    return mNumEntries;
}

// R26 original declared public operation; one generic definition.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
void VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::Reserve(unsigned int capacity)
{
    RebuildTable(mNumEntries + capacity);
}

// R26 original declared public operation; one generic definition.
template<class Key, class Value, class Policy, bool DeleteValues, unsigned int MaxCollision>
unsigned int VecHashMap<Key, Value, Policy, DeleteValues, MaxCollision>::GetTableNodeSize() const
{
    return sizeof(Node);
}

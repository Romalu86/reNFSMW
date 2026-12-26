#pragma once
#include "../../../../src/Identifiers/Attributes.hpp"
#include <stddef.h>
#include <new>
#include <string.h>
#include <cstdint>
#include <algorithm>

namespace Attrib {

class Array {
public:
    unsigned short mAlloc;
    unsigned short mCount;
    unsigned short mSize;
    unsigned short mEncodedTypePad;

    Array(unsigned int typesize, unsigned int count, unsigned int allocSize,
          unsigned int typeIndex, bool align16);
    ~Array();
    void SetData(unsigned int index, void *value);
    void CopyData(unsigned int index, void *value);
    static void *operator new(size_t size, void *placement);
    static void operator delete(void* memory, void* placementMemory);
    bool SetCount(unsigned int count);
    Array &operator=(const Array &from);
    static Array *Create(unsigned int type, unsigned int count);
    static Array *CreateInPlace(void *memory, unsigned int type, unsigned int count, unsigned int allocation);
    static void Destroy(Array *array);

    void SetTypeIndex(unsigned short typeIndex);
    bool IsReferences() const;
    unsigned short GetTypeIndex() const;
    unsigned int GetTypeSize() const;
    unsigned int GetElementSize() const;
    unsigned int GetCount() const;

    unsigned int GetPad() const { return (mEncodedTypePad >> 12) & 8u; }

    void *GetData(unsigned int index) const {
        if (index < mCount) {
            if (mSize == 0)
                return reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(const_cast<Array *>(this)) +
                    8u + GetPad())[index];
            return reinterpret_cast<unsigned char *>(const_cast<Array *>(this)) + 8u + GetPad() +
                static_cast<unsigned int>(mSize) * index;
        }
        return 0;
    }
};

class Node {
public:
    unsigned int mKey;
    union {
        void *mPtr;
        Array *mArray;
        unsigned int mValue;
        unsigned int mOffset;
    };
    unsigned short mTypeIndex;
    unsigned char mMax;
    unsigned char mFlags;

    Node();
    Node(unsigned int key, unsigned int type, void* ptr, bool rawPointer,
         unsigned char flags, void* layout);

    static void* operator new(size_t size, void* memory) { return memory; }
    unsigned int MaxSearch() const;
    void ResetSearchLength(unsigned int distance);

    void SetSearchLength(unsigned int distance) {
        mMax = (std::max)(mMax, static_cast<unsigned char>(distance));
    }
    void Move(Node& source);
    bool GetFlag(unsigned int mask) const;
    bool RequiresRelease() const;
    bool IsArray() const;

    bool IsLaidOut() const { return (mFlags & ATTRIBUTE_NODE_FLAG_LAID_OUT) != 0; }

    bool IsByValue() const;
    bool IsLocatable() const;
    void Invalidate();
    bool IsValid() const;
    void *GetPointer(void *layout) const;
    Array *GetArray(void *layout) const;
    unsigned int GetKey() const;
    const TypeDesc *GetTypeDesc() const;
    unsigned int GetSize(void *layout) const;
    unsigned int GetCount(void *layout) const;
};

class HashMap {
public:
    Node *mTable;
    unsigned int mTableSize;
    unsigned int mNumEntries;
    unsigned short mWorstCollision;
    unsigned short mKeyShift;

    HashMap(unsigned int capacity, unsigned int keyShift, bool exactAllocation);
    ~HashMap();

    bool Add(unsigned int key, unsigned int type, void *data, bool rawPointer,
             unsigned char flags, bool fixed, void *layout);
    void *Remove(Node *node, void *layout, bool adjustSearch);
    unsigned int FindIndex(unsigned int key) const;
    Node *Find(unsigned int key) const;
    Node* GetNodeAtIndex(unsigned int index) const;
    bool ValidIndex(unsigned int index) const;
    unsigned int GetKeyAtIndex(unsigned int index) const;
    unsigned int GetNextValidIndex(unsigned int index) const;
    void RebuildTable(unsigned int requestedCount);
    void Reserve(unsigned int count);
    unsigned int CountSearchCacheLines(unsigned int key, unsigned int cacheLineBits) const;
    unsigned int Count() const;
    unsigned int Capacity() const;
    unsigned int KeyShift() const;
    void ClearForRelease();
    unsigned int UpdateSearchLength(unsigned int targetIndex, unsigned int freeIndex);
    void Transfer(Node &source);

    unsigned int PreFlightAdd(unsigned int key, unsigned int targetIndex, unsigned int &searchLen) {
        searchLen = 0;
        while (mTable[targetIndex].IsValid()) {
            if (mTable[targetIndex].GetKey() == key)
                return ATTRIBUTE_INDEX_INVALID;
            targetIndex = (targetIndex + 1u) % mTableSize;
            ++searchLen;
        }
        return targetIndex;
    }

    void PostFlightAdd(unsigned int targetIndex, unsigned int searchLen) {
        mTable[targetIndex].SetSearchLength(searchLen);
        if (searchLen > mWorstCollision)
            mWorstCollision = static_cast<unsigned short>(searchLen);
        ++mNumEntries;
    }
};

inline void *Array::operator new(size_t size, void *placement) {
    return placement;
}

inline void Array::operator delete(void* memory, void* placementMemory) {}

inline Array::Array(unsigned int typesize, unsigned int count, unsigned int allocSize,
                    unsigned int typeIndex, bool align16)
    : mAlloc(static_cast<unsigned short>(allocSize)),
      mCount(static_cast<unsigned short>(count)),
      mSize(static_cast<unsigned short>(typesize)),
      mEncodedTypePad(static_cast<unsigned short>(typeIndex | ((align16 && typesize) ? ATTRIBUTE_NODE_FLAG_ALIGNED : 0u))) {
    for (unsigned int index = 0; index < count; ++index)
        SetData(index, 0);
}

inline Array::~Array() {
    if (mSize == 0) {
        ITypeHandler *handler = Database::sThis->GetIndexedTypeDesc(mEncodedTypePad & ATTRIBUTE_NODE_FLAG_TYPE_INDEX_MASK)->mHandler;
        void **data = reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(this) + 8u + GetPad());
        for (unsigned int index = 0; index < mCount; ++index)
            handler->Release(data[index]);
    }
}

inline void Array::SetData(unsigned int index, void *value) {
    if (mSize == 0) {
        ITypeHandler *handler = Database::sThis->GetIndexedTypeDesc(mEncodedTypePad & ATTRIBUTE_NODE_FLAG_TYPE_INDEX_MASK)->mHandler;
        handler->Release(GetData(index));
        void **values = reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(this) + 8u + GetPad());
        values[index] = handler->Retain(value);
    } else if (value) {
        memcpy(GetData(index), value, mSize);
    } else {
        memset(GetData(index), 0, mSize);
    }
}

inline void Array::CopyData(unsigned int index, void *value) {
    void *destination = GetData(index);
    if (mSize == 0) {
        ITypeHandler *handler = Database::sThis->GetIndexedTypeDesc(mEncodedTypePad & ATTRIBUTE_NODE_FLAG_TYPE_INDEX_MASK)->mHandler;
        handler->Release(destination);
        void **values = reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(this) + 8u + GetPad());
        values[index] = handler->Clone(value);
    } else if (value) {
        memcpy(destination, value, mSize);
    } else {
        memset(destination, 0, mSize);
    }
}

inline Array& Array::operator=(const Array& from) {
    for (unsigned int index = 0; index < mCount; ++index)
        SetData(index, 0);
    mAlloc = from.mAlloc;
    mCount = from.mCount;
    mSize = from.mSize;
    mEncodedTypePad = from.mEncodedTypePad;
    for (unsigned int index = 0; index < mCount; ++index)
        SetData(index, from.GetData(index));
    return *this;
}

inline bool Array::SetCount(unsigned int count) {
    if (count <= mAlloc) {
        if (mSize == 0) {
            for (unsigned int index = mCount; index < count; ++index)
                SetData(index, 0);
        }
        mCount = static_cast<unsigned short>(count);
        return true;
    }
    return false;
}

inline Array* Array::CreateInPlace(void* memory, unsigned int type,
                                 unsigned int count, unsigned int allocation) {
    const TypeDesc* description = Database::sThis->GetTypeDesc(type);
    const unsigned short typeIndex = description->mIndex;
    const unsigned int size = description->mSize;
    const bool aligned = size >= 16u;
    return new (memory) Array(size, count, allocation, typeIndex, aligned);
}

inline Array* Array::Create(unsigned int type, unsigned int count) {
    const TypeDesc* description = Database::sThis->GetTypeDesc(type);
    const unsigned int size = description->mSize;
    const unsigned short typeIndex = description->mIndex;
    const bool aligned = size >= 16u;
    const unsigned int elementSize = size == 0 ? 4u : size;
    const unsigned int headerBytes = (aligned ? 8u : 0u) + sizeof(Array);
    const unsigned int allocation =
        (((elementSize * count + headerBytes + 63u) & ~63u) - headerBytes) / elementSize;
    const unsigned int bytes = allocation * elementSize + headerBytes;
    AllocationAccounting(bytes, true);
    void* memory = bytes > 0u ? AttribAlloc::Allocate(bytes, 0) : 0;
    return new (memory) Array(size, count, allocation, typeIndex, aligned);
}

inline void Array::Destroy(Array* array) {
    const unsigned int elementSize = array->mSize == 0 ? 4u : array->mSize;
    const unsigned int bytes = array->mAlloc * elementSize + array->GetPad() + 8u;
    array->~Array();
    AllocationAccounting(bytes, false);
    if (bytes > 0u)
        AttribAlloc::Free(array, bytes, 0);
}

inline const TypeDesc *Node::GetTypeDesc() const {
    return Database::sThis->GetIndexedTypeDesc(mTypeIndex);
}

inline void HashMap::Transfer(Node &source) {
    unsigned int collisions = 0;
    unsigned int key = source.GetKey();
#if defined(_MSC_VER) && _MSC_VER == 1310
    unsigned int rotated = (key >> (32u - mKeyShift)) | (key << mKeyShift);
#else
    unsigned int rotated = (key >> ((32u - mKeyShift) & 31u)) | (key << (mKeyShift & 31u));
#endif
    unsigned int bucket = rotated % mTableSize;
    unsigned int index = PreFlightAdd(source.GetKey(), bucket, collisions);
    Node &destination = mTable[index];
    destination.Move(source);
    PostFlightAdd(bucket, collisions);
}

inline unsigned int HashMap::UpdateSearchLength(unsigned int targetIndex, unsigned int freeIndex) {
    if (targetIndex == freeIndex) {
        if (mTable[freeIndex].mMax > 0) {
            targetIndex = freeIndex;
        } else {
            unsigned int distance = mWorstCollision;
            targetIndex = (mTableSize - distance + freeIndex) % mTableSize;
            while (mTable[targetIndex].mMax < distance && distance > 0) {
                targetIndex = (targetIndex + 1u) % mTableSize;
                --distance;
            }
            if (!distance)
                return ATTRIBUTE_INDEX_INVALID;
        }
    }
    unsigned int oldLength = mTable[targetIndex].mMax;
    unsigned int last = (targetIndex + oldLength) % mTableSize;
    Node &source = mTable[last];
    if (freeIndex != last) {
        Node &destination = mTable[freeIndex];
        destination.Move(source);
    }
    unsigned int length = 0;
    for (unsigned int distance = 1; distance < oldLength; ++distance) {
        const Node &node = mTable[(targetIndex + distance) % mTableSize];
        unsigned int key = node.GetKey();
        #if defined(_MSC_VER) && _MSC_VER == 1310
        unsigned int rotated = (key >> (32u - mKeyShift)) | (key << mKeyShift);
#else
        unsigned int rotated = (key >> ((32u - mKeyShift) & 31u)) | (key << (mKeyShift & 31u));
#endif
        if (rotated % mTableSize == targetIndex)
            length = distance;
    }
    mTable[targetIndex].ResetSearchLength(length);
    if (oldLength == mWorstCollision && mTable[freeIndex].mMax < mWorstCollision && length < oldLength) {
        unsigned int previousWorst = mWorstCollision;
        mWorstCollision = 0;
        for (unsigned int index = 0; index < mTableSize && mWorstCollision < previousWorst; ++index)
            if (mTable[index].mMax > mWorstCollision)
                mWorstCollision = mTable[index].mMax;
    }
    return last;
}

inline void HashMap::RebuildTable(unsigned int requestedCount) {
    if (!requestedCount)
        return;
    Node *oldTable = mTable;
    unsigned int oldCapacity = mTableSize;
    mTableSize = requestedCount;
    mNumEntries = 0;
    mWorstCollision = 0;

    unsigned int bytes = requestedCount * sizeof(Node);
    AllocationAccounting(bytes, true);
    void *storage = bytes > 0u ? AttribAlloc::Allocate(bytes, 0) : 0;
    mTable = storage ? new (storage) Node() : 0;
    for (unsigned int index = 1; index < mTableSize; ++index) {
        Node *node = mTable + index;
        if (node)
            new (node) Node();
    }
    if (oldTable) {
        for (unsigned int index = 0; index < oldCapacity; ++index) {
            Node &node = oldTable[index];
            if (node.IsValid()) {
                node.mMax = 0;
                Transfer(node);
            }
        }
        bytes = oldCapacity * sizeof(Node);
        AllocationAccounting(bytes, false);
        if (bytes > 0u)
            AttribAlloc::Free(oldTable, bytes, 0);
    }
}

}

inline void Attrib::Array::SetTypeIndex(unsigned short typeIndex)
{
    mEncodedTypePad = static_cast<unsigned short>((mEncodedTypePad & ATTRIBUTE_NODE_FLAG_ALIGNED) | typeIndex);
}

inline bool Attrib::Array::IsReferences() const
{
    return mSize == 0;
}

inline unsigned short Attrib::Array::GetTypeIndex() const
{
    return static_cast<unsigned short>(mEncodedTypePad & ATTRIBUTE_NODE_FLAG_TYPE_INDEX_MASK);
}

inline unsigned int Attrib::Array::GetTypeSize() const
{
    return mSize;
}

inline unsigned int Attrib::Array::GetElementSize() const
{ if (!mSize) return 4; return mSize; }

inline unsigned int Attrib::Array::GetCount() const
{
    return mCount;
}

inline bool Attrib::Node::GetFlag(unsigned int mask) const
{
    return (mFlags & mask) != 0;
}

inline Attrib::Node::Node()
{
    mKey = 0;
    mPtr = this;
    mTypeIndex = 0;
    mMax = 0;
    mFlags = 0;
}

inline bool Attrib::Node::RequiresRelease() const
{
    return (mFlags & 1u) != 0;
}

inline bool Attrib::Node::IsArray() const
{
    return (mFlags & 2u) != 0;
}

inline bool Attrib::Node::IsByValue() const
{
    return (mFlags & ATTRIBUTE_NODE_FLAG_BY_VALUE) != 0;
}

inline bool Attrib::Node::IsLocatable() const
{
    return (mFlags & ATTRIBUTE_NODE_FLAG_NOT_LOCATABLE) == 0;
}

inline void Attrib::Node::Invalidate()
{
    mPtr = this;
    mKey = 0;
}

inline bool Attrib::Node::IsValid() const
{
    return IsLaidOut() || mPtr != this;
}

inline void* Attrib::Node::GetPointer(void* layout) const
{
    if (IsByValue())
        return const_cast<void*>(static_cast<const void*>(&mPtr));
    if (IsLaidOut())
        return static_cast<unsigned char*>(layout) + mOffset;
    return mPtr;
}

inline Attrib::Array* Attrib::Node::GetArray(void* layout) const
{
    if (IsLaidOut())
        return reinterpret_cast<Array*>(static_cast<unsigned char*>(layout) + mOffset);
    return mArray;
}

inline unsigned int Attrib::Node::GetKey() const
{
    if (IsValid()) return mKey;
    return 0u;
}

inline unsigned int Attrib::Node::GetCount(void* layout) const
{
    if (IsValid())
    {
        if (IsArray())
            return GetArray(layout)->GetCount();
        return 1;
    }
    return 0;
}

inline unsigned int Attrib::Node::MaxSearch() const
{
    return mMax;
}

inline void Attrib::Node::ResetSearchLength(unsigned int distance)
{
    mMax = static_cast<unsigned char>(distance);
}

inline void Attrib::Node::Move(Node& source)
{
    mKey = source.mKey;
    mTypeIndex = source.mTypeIndex;
    mPtr = source.mPtr;
    mFlags = source.mFlags;
    source.mPtr = &source;
    source.mFlags = 0;
    source.mKey = 0;
}

inline bool Attrib::HashMap::ValidIndex(unsigned int index) const
{
    return index < mTableSize && mTable[index].IsValid();
}

inline unsigned int Attrib::HashMap::GetKeyAtIndex(unsigned int index) const
{
    const Node& node = mTable[index];
    return node.GetKey();
}

inline Attrib::Node* Attrib::HashMap::GetNodeAtIndex(unsigned int index) const
{
    if (index >= mTableSize) return 0;
    Node* node = mTable + index;
    if (!(node->mFlags & ATTRIBUTE_NODE_FLAG_LAID_OUT) && node->mPtr == node) return 0;
    return node;
}

inline unsigned int Attrib::HashMap::GetNextValidIndex(unsigned int index) const
{
    ++index;
    for (; index < mTableSize; ++index)
    {
        const Node& node = mTable[index];
        if (node.IsValid())
            break;
    }
    return index;
}

inline Attrib::HashMap::~HashMap()
{
    if (mTable)
    {
        const unsigned int bytes = mTableSize * sizeof(Node);
        AllocationAccounting(bytes, false);
        if (bytes > 0u)
            AttribAlloc::Free(mTable, bytes, 0);
    }
}

inline unsigned int Attrib::HashMap::FindIndex(unsigned int key) const
{
    if (!mNumEntries || !key)
        return mTableSize;
    const Node* table = mTable;
    const unsigned int tableSize = mTableSize;
#if defined(_MSC_VER) && _MSC_VER == 1310
    const unsigned int rotated = (key >> (32u - mKeyShift)) | (key << mKeyShift);
#else
    const unsigned int rotated = (key >> ((32u - mKeyShift) & 31u)) | (key << (mKeyShift & 31u));
#endif
    unsigned int index = rotated % tableSize;
    const unsigned int length = table[index].mMax;
    for (unsigned int distance = 0; distance < length; ++distance)
    {
        const Node& node = table[index];
        const unsigned int found = node.GetKey();
        if (found == key)
            break;
        index = (index + 1u) % tableSize;
    }
    const Node& node = table[index];
    const unsigned int found = node.GetKey();
    return found == key ? index : tableSize;
}

inline Attrib::Node* Attrib::HashMap::Find(unsigned int key) const
{
    if (!key) return 0;
    key = FindIndex(key);
    if (key >= mTableSize) return 0;
    if (!(mTable[key].mFlags & ATTRIBUTE_NODE_FLAG_LAID_OUT) && mTable[key].mPtr == mTable + key) return 0;
    return mTable + key;
}

inline Attrib::HashMap::HashMap(unsigned int capacity, unsigned int keyShift, bool exactAllocation)
    : mTable(0), mTableSize(0), mNumEntries(0), mWorstCollision(0),
      mKeyShift(static_cast<unsigned short>(keyShift))
{
    if (capacity > 0u)
    {
        if (!exactAllocation)
            capacity = ((((capacity - 1u) * 20u) >> 4) + 3u) & ~3u;
        RebuildTable(capacity);
    }
}

inline void Attrib::HashMap::Reserve(unsigned int count)
{
    if (mNumEntries < count)
        RebuildTable(count);
}

inline unsigned int Attrib::HashMap::CountSearchCacheLines(unsigned int key, unsigned int cacheLineBits) const
{
#if !defined(_MSC_VER) || _MSC_VER != 1310
    cacheLineBits &= 31u;
#endif
    unsigned int result = 0;
    if (!mNumEntries || !key)
        return 0;
    unsigned int prevline = 0;
    const unsigned int tableSize = mTableSize;
    const Node *table = mTable;
    unsigned int searchLen = 0;
#if defined(_MSC_VER) && _MSC_VER == 1310
    const unsigned int rotated = (key >> (32u - mKeyShift)) | (key << mKeyShift);
#else
    const unsigned int rotated = (key >> ((32u - mKeyShift) & 31u)) | (key << (mKeyShift & 31u));
#endif
    unsigned int actualIndex = rotated % tableSize;
    const unsigned int maxSearchlen = table[actualIndex].mMax;
    unsigned int currline = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(mTable + actualIndex)) >> cacheLineBits;
    if (currline)
    {
        prevline = currline;
        result = 1;
    }
    for (; searchLen < maxSearchlen; ++searchLen)
    {
        const unsigned int k = GetKeyAtIndex(actualIndex);
        if (k == key)
            break;
        actualIndex = (actualIndex + 1u) % tableSize;
        currline = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(table + actualIndex)) >> cacheLineBits;
        if (currline != prevline)
        {
            prevline = currline;
            ++result;
        }
    }
    return result;
}

inline Attrib::Node::Node(unsigned int key, unsigned int type, void* ptr, bool rawPointer,
                          unsigned char flags, void* layout)
    : mKey(key), mPtr(ptr)
{
    mTypeIndex = Database::sThis->GetTypeDesc(type)->GetIndex();
    mFlags = flags;
    if (rawPointer && (flags & ATTRIBUTE_NODE_FLAG_LAID_OUT))
        mOffset = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(ptr)) -
                  static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(layout));
}

inline bool Attrib::HashMap::Add(unsigned int key, unsigned int type, void* data, bool rawPointer,
                                 unsigned char flags, bool fixed, void* layout)
{
    if (mNumEntries == mTableSize)
        RebuildTable((((mTableSize * 20u) >> 4) + 3u) & ~3u);
    unsigned int searchLen = 0;
    const unsigned int tableSize = mTableSize;
#if defined(_MSC_VER) && _MSC_VER == 1310
    const unsigned int rotated = (key >> (32u - mKeyShift)) | (key << mKeyShift);
#else
    const unsigned int rotated = (key >> ((32u - mKeyShift) & 31u)) | (key << (mKeyShift & 31u));
#endif
    const unsigned int bucket = rotated % mTableSize;
    const unsigned int actualIndex = PreFlightAdd(key, bucket, searchLen);
    if (actualIndex < tableSize) {
    new (mTable + actualIndex) Node(key, type, data, rawPointer, flags, layout);
    PostFlightAdd(bucket, searchLen);
    if (mWorstCollision > 16u && !fixed)
        RebuildTable((((mTableSize * 20u) >> 4) + 3u) & ~3u);
    return true;
    }
    return false;
}

inline unsigned int Attrib::HashMap::Count() const { return mNumEntries; }
inline unsigned int Attrib::HashMap::Capacity() const { return mTableSize; }
inline unsigned int Attrib::HashMap::KeyShift() const { return mKeyShift; }
inline void Attrib::HashMap::ClearForRelease() { mNumEntries = 0; }

inline void* Attrib::HashMap::Remove(Node* node, void* layout, bool adjustSearch)
{
    const unsigned int key = node->GetKey();
    void* data = node->GetPointer(layout);
    node->Invalidate();
    --mNumEntries;
    if (adjustSearch)
    {
        const unsigned int removed = static_cast<unsigned int>(node - mTable);
#if defined(_MSC_VER) && _MSC_VER == 1310
        unsigned int index = UpdateSearchLength(
            ((key >> (32u - mKeyShift)) | (key << mKeyShift)) % mTableSize,
            removed);
#else
        unsigned int index = UpdateSearchLength(
            ((key >> ((32u - mKeyShift) & 31u)) | (key << (mKeyShift & 31u))) % mTableSize,
            removed);
#endif
        while (index < mTableSize)
            index = UpdateSearchLength(index, index);
    }
    else
        node->mMax = 0;
    return data;
}

inline unsigned int Attrib::Node::GetSize(void* layout) const
{
    if (IsValid()) {
        if (IsArray())
            return GetArray(layout)->GetTypeSize();
        return GetTypeDesc()->GetSize();
    }
    return 0;
}

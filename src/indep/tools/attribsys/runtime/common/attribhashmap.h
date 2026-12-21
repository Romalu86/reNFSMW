#pragma once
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

    Array(unsigned int size, unsigned int count, unsigned int allocation,
          unsigned int typeIndex, bool aligned);
    ~Array();
    void SetData(unsigned int index, void *data);
    void CopyData(unsigned int index, void *data);
    static void *operator new(size_t size, void *placement);
    static void operator delete(void*, void*);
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

    // PC 00451180; original individual owner: attribhashmap.h.
    unsigned int GetPad() const { return (mEncodedTypePad >> 12) & 8u; }

    // PC 00453890; original individual owner: attribhashmap.h.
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
    // Original class placement allocation boundary; observed unchanged destination.
    // PC 004511C0..004511C5. Placement allocation returns the supplied destination.
    static void* operator new(size_t, void* memory) { return memory; }
    unsigned int MaxSearch() const;
    void ResetSearchLength(unsigned int distance);
    // Original PS2 Node declaration: SetSearchLength(unsigned int).
    void SetSearchLength(unsigned int distance) {
        mMax = (std::max)(mMax, static_cast<unsigned char>(distance));
    }
    void Move(Node& source);
    bool GetFlag(unsigned int mask) const;
    bool RequiresRelease() const;
    bool IsArray() const;

    // PC 00451220; original individual owner: attribhashmap.h.
    bool IsLaidOut() const { return (mFlags & 0x10u) != 0; }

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
    void RebuildTable(unsigned int capacity);
    void Reserve(unsigned int count);
    unsigned int CountSearchCacheLines(unsigned int key, unsigned int cacheLineBits) const;
    unsigned int Count() const;
    unsigned int Capacity() const;
    unsigned int KeyShift() const;
    void ClearForRelease();
    unsigned int UpdateSearchLength(unsigned int start, unsigned int removed);
    void Transfer(Node &source);

    // PC 00451490; original individual owner: attribhashmap.h.
    unsigned int PreFlightAdd(unsigned int key, unsigned int targetIndex, unsigned int &searchLen) {
        searchLen = 0;
        while (mTable[targetIndex].IsValid()) {
            if (mTable[targetIndex].GetKey() == key)
                return 0xffffffffu;
            targetIndex = (targetIndex + 1u) % mTableSize;
            ++searchLen;
        }
        return targetIndex;
    }

    // PC 00453DB0; original individual owner: attribhashmap.h.
    void PostFlightAdd(unsigned int targetIndex, unsigned int searchLen) {
        mTable[targetIndex].SetSearchLength(searchLen);
        if (searchLen > mWorstCollision)
            mWorstCollision = static_cast<unsigned short>(searchLen);
        ++mNumEntries;
    }
};


// PC 00451190; original class placement allocation operator.
inline void *Array::operator new(size_t, void *placement) {
    return placement;
}

// PC 004511A0. The placement buffer remains owned by the caller on constructor failure.
inline void Array::operator delete(void*, void*) {}

// PC 00457C50.
inline Array::Array(unsigned int size, unsigned int count, unsigned int allocation,
                    unsigned int typeIndex, bool aligned)
    : mAlloc(static_cast<unsigned short>(allocation)),
      mCount(static_cast<unsigned short>(count)),
      mSize(static_cast<unsigned short>(size)),
      mEncodedTypePad(static_cast<unsigned short>(typeIndex | ((aligned && size) ? 0x8000u : 0u))) {
    for (unsigned int index = 0; index < count; ++index)
        SetData(index, 0);
}

// PC 00457CB0.
inline Array::~Array() {
    if (mSize == 0) {
        ITypeHandler *handler = Database::sThis->GetIndexedTypeDesc(mEncodedTypePad & 0x7fffu)->mHandler;
        void **data = reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(this) + 8u + GetPad());
        for (unsigned int index = 0; index < mCount; ++index)
            handler->Release(data[index]);
    }
}

// PC 00457AA0.
inline void Array::SetData(unsigned int index, void *data) {
    if (mSize == 0) {
        ITypeHandler *handler = Database::sThis->GetIndexedTypeDesc(mEncodedTypePad & 0x7fffu)->mHandler;
        handler->Release(GetData(index));
        void **values = reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(this) + 8u + GetPad());
        values[index] = handler->Retain(data);
    } else if (data) {
        memcpy(GetData(index), data, mSize);
    } else {
        memset(GetData(index), 0, mSize);
    }
}

// PC 00457B70.
inline void Array::CopyData(unsigned int index, void *data) {
    void *destination = GetData(index);
    if (mSize == 0) {
        ITypeHandler *handler = Database::sThis->GetIndexedTypeDesc(mEncodedTypePad & 0x7fffu)->mHandler;
        handler->Release(destination);
        void **values = reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(this) + 8u + GetPad());
        values[index] = handler->Clone(data);
    } else if (data) {
        memcpy(destination, data, mSize);
    } else {
        memset(destination, 0, mSize);
    }
}

// PC 00458760..00458810. The old elements are released before the header
// is copied, including when source and destination denote the same array.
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

// PC 00458810..00458852. Shrinking only changes the count. New reference
// slots pass through SetData while the old count is still installed.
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

// PC 00458860..004588E8.
inline Array* Array::CreateInPlace(void* memory, unsigned int type,
                                 unsigned int count, unsigned int allocation) {
    const TypeDesc* description = Database::sThis->GetTypeDesc(type);
    const unsigned short typeIndex = description->mIndex;
    const unsigned int size = description->mSize;
    const bool aligned = size >= 16u;
    return new (memory) Array(size, count, allocation, typeIndex, aligned);
}

// PC 004588F0..004589EB. Arithmetic wraps in the native unsigned word before
// the division; the allocated payload is rounded to a 64-byte boundary.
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

// PC 004589F0..00458A57. The allocation size is captured before destruction.
inline void Array::Destroy(Array* array) {
    const unsigned int elementSize = array->mSize == 0 ? 4u : array->mSize;
    const unsigned int bytes = array->mAlloc * elementSize + array->GetPad() + 8u;
    array->~Array();
    AllocationAccounting(bytes, false);
    if (bytes > 0u)
        AttribAlloc::Free(array, bytes, 0);
}

// PC 00457D90.
inline const TypeDesc *Node::GetTypeDesc() const {
    return Database::sThis->GetIndexedTypeDesc(mTypeIndex);
}


// PC 00455890.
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

// PC 00453BE0.
inline unsigned int HashMap::UpdateSearchLength(unsigned int start, unsigned int removed) {
    if (start == removed) {
        if (mTable[removed].mMax > 0) {
            start = removed;
        } else {
            unsigned int distance = mWorstCollision;
            start = (mTableSize - distance + removed) % mTableSize;
            while (mTable[start].mMax < distance && distance > 0) {
                start = (start + 1u) % mTableSize;
                --distance;
            }
            if (!distance)
                return 0xffffffffu;
        }
    }
    unsigned int oldLength = mTable[start].mMax;
    unsigned int last = (start + oldLength) % mTableSize;
    Node &source = mTable[last];
    if (removed != last) {
        Node &destination = mTable[removed];
        destination.Move(source);
    }
    unsigned int length = 0;
    for (unsigned int distance = 1; distance < oldLength; ++distance) {
        const Node &node = mTable[(start + distance) % mTableSize];
        unsigned int key = node.GetKey();
        #if defined(_MSC_VER) && _MSC_VER == 1310
        unsigned int rotated = (key >> (32u - mKeyShift)) | (key << mKeyShift);
#else
        unsigned int rotated = (key >> ((32u - mKeyShift) & 31u)) | (key << (mKeyShift & 31u));
#endif
        if (rotated % mTableSize == start)
            length = distance;
    }
    mTable[start].ResetSearchLength(length);
    if (oldLength == mWorstCollision && mTable[removed].mMax < mWorstCollision && length < oldLength) {
        unsigned int previousWorst = mWorstCollision;
        mWorstCollision = 0;
        for (unsigned int index = 0; index < mTableSize && mWorstCollision < previousWorst; ++index)
            if (mTable[index].mMax > mWorstCollision)
                mWorstCollision = mTable[index].mMax;
    }
    return last;
}

// PC 004569D0.
inline void HashMap::RebuildTable(unsigned int capacity) {
    if (!capacity)
        return;
    Node *oldTable = mTable;
    unsigned int oldCapacity = mTableSize;
    mTableSize = capacity;
    mNumEntries = 0;
    mWorstCollision = 0;
    static_assert(sizeof(Node) == 12, "Attribute node layout");
    unsigned int bytes = capacity * sizeof(Node);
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

// R26 native 00451100..00451118.
inline void Attrib::Array::SetTypeIndex(unsigned short typeIndex)
{
    mEncodedTypePad = static_cast<unsigned short>((mEncodedTypePad & 0x8000u) | typeIndex);
}

// R26 native 00451120..0045112A.
inline bool Attrib::Array::IsReferences() const
{
    return mSize == 0;
}

// R26 native 00451130..0045113C.
inline unsigned short Attrib::Array::GetTypeIndex() const
{
    return static_cast<unsigned short>(mEncodedTypePad & 0x7FFFu);
}

// R26 native 00451140..00451145.
inline unsigned int Attrib::Array::GetTypeSize() const
{
    return mSize;
}

// R26 native 00451150..00451163.
inline unsigned int Attrib::Array::GetElementSize() const
{ if (!mSize) return 4; return mSize; }

// R26 native 00451170..00451175.
inline unsigned int Attrib::Array::GetCount() const
{
    return mCount;
}

// R26 native 004511B0..004511C0.
inline bool Attrib::Node::GetFlag(unsigned int mask) const
{
    return (mFlags & mask) != 0;
}

// R26 native 004511E0..004511F4.
inline Attrib::Node::Node()
{
    mKey = 0;
    mPtr = this;
    mTypeIndex = 0;
    mMax = 0;
    mFlags = 0;
}

// R26 native 00451200..00451209.
inline bool Attrib::Node::RequiresRelease() const
{
    return (mFlags & 1u) != 0;
}

// R26 native 00451210..0045121B.
inline bool Attrib::Node::IsArray() const
{
    return (mFlags & 2u) != 0;
}

// R26 native 00451230..0045123C.
inline bool Attrib::Node::IsByValue() const
{
    return (mFlags & 0x20u) != 0;
}

// R26 native 00451240..0045124E.
inline bool Attrib::Node::IsLocatable() const
{
    return (mFlags & 0x40u) == 0;
}

// R26 native 00451250..0045125A.
inline void Attrib::Node::Invalidate()
{
    mPtr = this;
    mKey = 0;
}

// R26 native 00451260..00451274.
inline bool Attrib::Node::IsValid() const
{
    return IsLaidOut() || mPtr != this;
}

// R26 native 00451280..0045129B.
inline void* Attrib::Node::GetPointer(void* layout) const
{
    if (IsByValue())
        return const_cast<void*>(static_cast<const void*>(&mPtr));
    if (IsLaidOut())
        return static_cast<unsigned char*>(layout) + mOffset;
    return mPtr;
}

// R26 native 004512A0..004512B0.
inline Attrib::Array* Attrib::Node::GetArray(void* layout) const
{
    if (IsLaidOut())
        return reinterpret_cast<Array*>(static_cast<unsigned char*>(layout) + mOffset);
    return mArray;
}

// R26 native 004512B0..004512C1.
inline unsigned int Attrib::Node::GetKey() const
{
    if (IsValid()) return mKey;
    return 0u;
}

// R26 native 004512D0..00451305.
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

// R26 native 00451310..00451315.
inline unsigned int Attrib::Node::MaxSearch() const
{
    return mMax;
}

// R26 native 00451320..0045132A.
inline void Attrib::Node::ResetSearchLength(unsigned int distance)
{
    mMax = static_cast<unsigned char>(distance);
}

// R26 native 00451330..0045135C.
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

// R26 native 00451390..004513B9.
inline bool Attrib::HashMap::ValidIndex(unsigned int index) const
{
    return index < mTableSize && mTable[index].IsValid();
}

// R26 native 004513C0..004513E1.
inline unsigned int Attrib::HashMap::GetKeyAtIndex(unsigned int index) const
{
    const Node& node = mTable[index];
    return node.GetKey();
}

// R26 native 004513F0..00451411.
inline Attrib::Node* Attrib::HashMap::GetNodeAtIndex(unsigned int index) const
{
    if (index >= mTableSize) return 0;
    Node* node = mTable + index;
    if (!(node->mFlags & 0x10u) && node->mPtr == node) return 0;
    return node;
}

// R26 native 00451430..0045145C.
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

// R26 native 004539D0..00453A13.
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

// R26 native 00453A20..00453AC7.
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

// R26 native 00453AD0..00453AFF.
inline Attrib::Node* Attrib::HashMap::Find(unsigned int key) const
{
    if (!key) return 0;
    key = FindIndex(key);
    if (key >= mTableSize) return 0;
    if (!(mTable[key].mFlags & 0x10u) && mTable[key].mPtr == mTable + key) return 0;
    return mTable + key;
}

// R26 complete native constructor 00457330..00457378.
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

// R26 00456B60..00456B75: compare count with entries, not table capacity.
inline void Attrib::HashMap::Reserve(unsigned int count)
{
    if (mNumEntries < count)
        RebuildTable(count);
}

// R26 complete native method 00453B00..00453BDE.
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

// R26 00457D40..00457D8A. mMax is deliberately not initialized by this overload.
inline Attrib::Node::Node(unsigned int key, unsigned int type, void* ptr, bool rawPointer,
                          unsigned char flags, void* layout)
    : mKey(key), mPtr(ptr)
{
    mTypeIndex = Database::sThis->GetTypeDesc(type)->GetIndex();
    mFlags = flags;
    if (rawPointer && (flags & 0x10u))
        mOffset = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(ptr)) -
                  static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(layout));
}

// R26 complete native method 00457DB0..00457F04.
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

// R26 complete native 00451420/00451460/00451470/00451480.
inline unsigned int Attrib::HashMap::Count() const { return mNumEntries; }
inline unsigned int Attrib::HashMap::Capacity() const { return mTableSize; }
inline unsigned int Attrib::HashMap::KeyShift() const { return mKeyShift; }
inline void Attrib::HashMap::ClearForRelease() { mNumEntries = 0; }

// R26 complete native 004557D0..00455882.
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

// R26 complete native 00458A60..00458AB2.
inline unsigned int Attrib::Node::GetSize(void* layout) const
{
    if (IsValid()) {
        if (IsArray())
            return GetArray(layout)->GetTypeSize();
        return GetTypeDesc()->GetSize();
    }
    return 0;
}

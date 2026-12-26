#include "../../../src/Identifiers/CommonValues.hpp"
#include "../../../src/Identifiers/EngineFlags.hpp"
#include "../../../src/Identifiers/MemoryFlags.hpp"
#include "UGroup.h"
#include "UByteReverse.h"
#include "../../../bware/inc/bware.hpp"
#include <cstdint>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

static int gGroupDataMemoryType;

class UGroupResolverData
{
    unsigned int fNumParts;
    const unsigned int* fSizes;
    const void** fPointers;
    unsigned int fDeltaAddress;
public:
    UGroupResolverData(unsigned int parts, const unsigned int* sizes, const void** pointers, unsigned int delta);
    void* ConvertOffsetToPointer(const void* header, unsigned int offset, void* pointer) const;
};

UGroupResolverData::UGroupResolverData(unsigned int parts, const unsigned int* sizes, const void** pointers, unsigned int delta)
    : fNumParts(parts), fSizes(sizes), fPointers(pointers), fDeltaAddress(delta) {}

void* UGroupResolverData::ConvertOffsetToPointer(const void* header, unsigned int offset, void* pointer) const
{
    if (!fDeltaAddress) {
        unsigned int position = reinterpret_cast<unsigned int>(header) - reinterpret_cast<unsigned int>(fPointers[0]) + offset;
        unsigned int part = 0;
        for (unsigned int i = 1; i < fNumParts; ++i)
        {
            if (position < fSizes[part]) break;
            position -= fSizes[part];
            ++part;
        }
        return reinterpret_cast<void*>(reinterpret_cast<unsigned int>(fPointers[part]) + position);
    }
    return pointer ? reinterpret_cast<void*>(reinterpret_cast<unsigned int>(pointer) + fDeltaAddress) : 0;
}

void SetGroupDataMemoryType(int memtype) { gGroupDataMemoryType = memtype; }

int GroupCompare(const void* a, const void* b)
{
    const UGroup& left = *static_cast<const UGroup*>(a);
    const UGroup& right = *static_cast<const UGroup*>(b);
    return left < right ? -1 : (left == right ? 0 : 1);
}

int DataCompare(const void* a, const void* b)
{
    const UData& left = *static_cast<const UData*>(a);
    const UData& right = *static_cast<const UData*>(b);
    return left < right ? -1 : (left == right ? 0 : 1);
}

void UDataGroupEncodeTag(unsigned int tag, bool indexed, char* buffer)
{
    *buffer++ = '{';
    unsigned int value, remaining;
    if (indexed)
    {
        value = tag >> 16;
        remaining = 2;
    }
    else
    {
        value = tag;
        remaining = 4;
    }
    while (remaining)
    {
        --remaining;
        *buffer++ = static_cast<char>(value >> (remaining * 8));
    }
    if (indexed)
    {
        sprintf(buffer, "%04x", tag & UGROUP_TAG_INDEX_MASK);
        buffer += 4;
    }
    *buffer++ = '}';
    *buffer = 0;
}

unsigned int UDataGroupDecodeTag(const char* buffer)
{
    unsigned int tag = 0;
    if (strlen(buffer) > 5 && buffer[0] == '{' && (buffer[5] == '}' || buffer[7] == '}' || buffer[9] == '}'))
    {
        const char* current = buffer + 1;
        tag = static_cast<unsigned int>(static_cast<int>(static_cast<signed char>(*current++))) << 24;
        tag |= static_cast<unsigned int>(static_cast<int>(static_cast<signed char>(*current++))) << 16;
        if (buffer[7] != '}')
        {
            tag |= static_cast<unsigned int>(static_cast<int>(static_cast<signed char>(*current++))) << 8;
            tag |= static_cast<unsigned int>(static_cast<int>(static_cast<signed char>(*current++)));
        }
        else tag |= UGROUP_TAG_LOWERCASE_BITS;
        unsigned int index = 0;
        while (*current != '}')
        {
            signed char digit = static_cast<signed char>(*current++);
            int value;
            if (digit <= '9') value = digit - '0';
            else value = digit - 'W';
            index = (index << 4) + value;
        }
        if (current - buffer > 6 && index != ~0u)
            tag = (tag & UGROUP_TAG_TYPE_MASK) | index;
    }
    return tag;
}

struct TagStruct { unsigned int tag; unsigned int data[3]; };

static unsigned int SearchTagArray(const TagStruct*& array, unsigned int count, unsigned int tag)
{
    if (!count) return 0;
    const TagStruct* first = array;
    unsigned int remaining = count;
    while (remaining > 0)
    {
        unsigned int middle = remaining >> 1;
        const TagStruct* candidate = first + middle;
        if (candidate->tag > tag)
            remaining = middle;
        else if (candidate->tag < tag)
        {
            first = candidate + 1;
            remaining -= middle + 1;
        }
        else
        {
            while (middle > 0 && first[middle - 1].tag == tag)
                --middle;
            array = first + middle;
            return array->tag;
        }
    }
    unsigned int position = static_cast<unsigned int>(first - array);
    if (position < count)
    {
        if (first->tag < tag) ++position;
        array += position;
        if (position < count) return array->tag;
    }
    else
        array = first;
    return 0;
}

static unsigned int SearchTagArray(const UData*& array, unsigned int count, unsigned int tag)
{
    const TagStruct*& tags = reinterpret_cast<const TagStruct*&>(array);
    return SearchTagArray(tags, count, tag);
}

static unsigned int SearchTagArray(const UGroup*& array, unsigned int count, unsigned int tag)
{
    const TagStruct*& tags = reinterpret_cast<const TagStruct*&>(array);
    return SearchTagArray(tags, count, tag);
}

UData::UData(const UData& data)
{
    fTag = data.fTag;
    fIndexed = data.fIndexed;
    fEmbedded = 0;
    fAllocated = data.fAllocated;
    fSection = data.fSection;
    fSize = data.fSize;
    fCount = data.fCount;
    fPointer = 0;
    if (fAllocated)
    {
        unsigned int bytes = fSize;
        int params = 0;
        if (gGroupDataMemoryType) params = B_MEMORY_FROM_TOP;
        fPointer = bMalloc(bytes, params);
        memcpy(fPointer, data.fPointer, fSize);
    }
    else fPointer = const_cast<void*>(data.GetDataConst());
}

UData::UData(const void* data, unsigned int size, unsigned int count, unsigned int type, unsigned int index, unsigned int section)
{
    fTag = index == ~0u ? type : ((type & UGROUP_TAG_TYPE_MASK) | index);
    fIndexed = index != ~0u;
    fEmbedded = 0;
    fAllocated = 1;
    fSection = section;
    fSize = size;
    fCount = count;
    fPointer = 0;
    unsigned int bytes = fSize;
    int params = 0;
    if (gGroupDataMemoryType) params = B_MEMORY_FROM_TOP;
    fPointer = bMalloc(bytes, params);
    if (data) memcpy(fPointer, data, fSize);
}

UData::~UData()
{
    if (fAllocated && fPointer) bFree(fPointer);
}

UData* UData::ConstCast() const { return IsConst() ? 0 : const_cast<UData*>(this); }

void UData::ReplaceData(const void* data, unsigned int size, unsigned int count)
{
    if (fSize < size || fSize - size > UDATA_MAX_UNUSED_BYTES)
    {
        if (fAllocated && fPointer) bFree(fPointer);
        fAllocated = 1;
        int params = 0;
        if (gGroupDataMemoryType) params = B_MEMORY_FROM_TOP;
        fPointer = bMalloc(size, params);
    }
    memcpy(fPointer, data, size);
    fSize = size;
    fCount = count;
}

void UData::AdoptData(void* data, unsigned int size, unsigned int count, bool isConst)
{
    if (fAllocated && fPointer) bFree(fPointer);
    fPointer = data;
    fEmbedded = 0;
    fAllocated = isConst;
    fSize = size;
    fCount = count;
}

void UData::SetDataCount(unsigned int newCount) { fCount = newCount; }

UData::UData(const UData& data, void* srcData)
{
    fTag = data.fTag;
    fIndexed = data.fIndexed;
    fEmbedded = 0;
    fAllocated = 0;
    fSection = data.fSection;
    fSize = data.fSize;
    fCount = data.fCount;
    fPointer = 0u < fSize ? srcData : 0;
}

void UData::ResolveOffsets(const UGroupResolverData& resolverData) const
{
    UData* item = const_cast<UData*>(this);
    item->fPointer = resolverData.ConvertOffsetToPointer(this, fOffset, fPointer);
    item->fEmbedded = 0;
}

UGroup::UGroup(unsigned int type, unsigned int index)
{
    fTag = index == ~0u ? type : ((type & UGROUP_TAG_TYPE_MASK) | index);
    fIndexed = index != ~0u;
    fEmbedded = 0;
    fAllocated = 1;
    fDataSorted = 1;
    fGroupSorted = 1;
    fGroupCount = 0;
    fDataCount = 0;
    fPointer = 0;
}

UGroup* UGroup::ConstCast() const { return IsConst() ? 0 : const_cast<UGroup*>(this); }

void UGroup::GroupReindex(const UGroup* group, unsigned int newIndex)
{
    UGroup* item = group->ConstCast();
    unsigned int type = (item->fTag & UGROUP_TAG_CASE_MASK) | UGROUP_TAG_LOWERCASE_BITS;
    item->fTag = newIndex == ~0u ? type : ((type & UGROUP_TAG_TYPE_MASK) | newIndex);
    fGroupSorted = 0;
}

void UGroup::DataReindex(const UData* data, unsigned int newIndex)
{
    UData* item = data->ConstCast();
    unsigned int type = (item->fTag & UGROUP_TAG_CASE_MASK) | UGROUP_TAG_LOWERCASE_BITS;
    item->fTag = newIndex == ~0u ? type : ((type & UGROUP_TAG_TYPE_MASK) | newIndex);
    fDataSorted = 0;
}

unsigned int UGroup::GroupCountType(unsigned int type) const
{
    unsigned int count = 0;
    for (const UGroup* group = GroupBegin(); group != GroupEnd(); ++group)
        if (group->Type() == type) ++count;
    return count;
}

const UGroup* UGroup::GroupLocateFirst(unsigned int type, unsigned int baseIndex, unsigned int maxIndex) const
{
    const UGroup* group = GroupBegin();
    if (group)
    {
        if (baseIndex == ~0u)
        {
            if (SearchTagArray(group, fGroupCount, type) != type) return GroupEnd();
        }
        else
        {
            unsigned int tag = SearchTagArray(group, fGroupCount, (type & UGROUP_TAG_TYPE_MASK) | baseIndex);
            if (((tag & UGROUP_TAG_CASE_MASK) | UGROUP_TAG_LOWERCASE_BITS) != type || (tag & UGROUP_TAG_INDEX_MASK) > maxIndex) return GroupEnd();
        }
    }
    return group;
}

const UGroup* UGroup::GroupLocateTag(unsigned int typeIndexTag) const
{
    const UGroup* group = GroupBegin();
    if (group)
    {
        if (fGroupSorted)
        {
            const unsigned int count = fGroupCount;
            if (SearchTagArray(group, count, typeIndexTag) != typeIndexTag)
                group = GroupEnd();
        }
        else
        {
            const UGroup* end = GroupEnd();
            while (group < end && group->fTag != typeIndexTag) ++group;
        }
    }
    return group;
}

UGroup* UGroup::GroupLocateFirstMutable(unsigned int type, unsigned int baseIndex, unsigned int maxIndex)
{
    const UGroup* group = GroupLocateFirst(type, baseIndex, maxIndex);
    if (group != GroupEnd()) return group->ConstCast();
    return const_cast<UGroup*>(GroupEnd());
}

void UGroup::GroupSort()
{
    if (!fGroupSorted)
    {
        if (fGroupCount > 1) qsort(const_cast<UGroup*>(GroupBegin()), fGroupCount, sizeof(UGroup), GroupCompare);
        fGroupSorted = 1;
    }
}

unsigned int UGroup::DataCountType(unsigned int type) const
{
    unsigned int count = 0;
    for (const UData* data = DataBegin(); data != DataEnd(); ++data)
        if (data->Type() == type) ++count;
    return count;
}

const UData* UGroup::DataLocateFirst(unsigned int type, unsigned int baseIndex, unsigned int maxIndex) const
{
    const UData* data = DataBegin();
    if (data)
    {
        if (baseIndex == ~0u)
        {
            if (SearchTagArray(data, fDataCount, type) != type) return DataEnd();
        }
        else
        {
            unsigned int tag = SearchTagArray(data, fDataCount, (type & UGROUP_TAG_TYPE_MASK) | baseIndex);
            if (((tag & UGROUP_TAG_CASE_MASK) | UGROUP_TAG_LOWERCASE_BITS) != type || (tag & UGROUP_TAG_INDEX_MASK) > maxIndex) return DataEnd();
        }
    }
    return data;
}

const UData* UGroup::DataLocateTag(unsigned int typeIndexTag) const
{
    const UData* data = DataBegin();
    if (data)
    {
        if (fDataSorted)
        {
            if (SearchTagArray(data, fDataCount, typeIndexTag) != typeIndexTag)
                return DataEnd();
        }
        else
        {
            const UData* end = DataEnd();
            while (data < end && data->fTag != typeIndexTag) ++data;
        }
    }
    return data;
}

UData* UGroup::DataLocateFirstMutable(unsigned int type, unsigned int baseIndex, unsigned int maxIndex)
{
    const UData* data = DataLocateFirst(type, baseIndex, maxIndex);
    if (data != DataEnd()) return data->ConstCast();
    return const_cast<UData*>(DataEnd());
}

void UGroup::DataSort()
{
    if (!fDataSorted)
    {
        if (fDataCount > 1) qsort(const_cast<UData*>(DataBegin()), fDataCount, sizeof(UData), DataCompare);
        fDataSorted = 1;
    }
}

const void* UGroup::FetchContentBuffer(unsigned int& bytes) const
{
    bytes = (fGroupCount + fDataCount) * sizeof(UGroup);
    return fPointer;
}

void UGroup::ReplaceContentBuffer(const void* buffer) const
{
    const_cast<UGroup*>(this)->fPointer = const_cast<void*>(buffer);
}

UGroup::UGroup(const UGroup& group, unsigned int offset)
{
    fTag = group.fTag;
    fIndexed = group.fIndexed;
    fEmbedded = 1;
    fAllocated = 0;
    fDataSorted = group.fDataSorted;
    fGroupSorted = group.fGroupSorted;
    fGroupCount = group.fGroupCount;
    fDataCount = group.fDataCount;
    fOffset = offset;
}

UGroup* UGroup::AllocGroup()
{
    if (!fPointer)
    {
        int params = 0;
        if (gGroupDataMemoryType) params = B_MEMORY_FROM_TOP;
        fPointer = bMalloc(64, params);
    }
    unsigned int capacity = bGetMallocSize(fPointer);
    unsigned int used = (fGroupCount + fDataCount) * sizeof(UGroup);
    if (capacity - used < sizeof(UGroup))
    {
        capacity += 64;
        int params = 0;
        if (gGroupDataMemoryType) params = B_MEMORY_FROM_TOP;
        void* memory = bMalloc(capacity, params);
        memcpy(memory, fPointer, used);
        bFree(fPointer);
        fPointer = memory;
    }
    UGroup* group = static_cast<UGroup*>(fPointer) + fGroupCount;
    if (fDataCount > 0) bMemCpy(group + 1, group, fDataCount * sizeof(UData));
    fGroupSorted = 0;
    ++fGroupCount;
    return group;
}

UData* UGroup::AllocData()
{
    if (!fPointer)
    {
        int params = 0;
        if (gGroupDataMemoryType) params = B_MEMORY_FROM_TOP;
        fPointer = bMalloc(64, params);
    }
    unsigned int capacity = bGetMallocSize(fPointer);
    unsigned int used = (fGroupCount + fDataCount) * sizeof(UGroup);
    if (capacity - used < sizeof(UData))
    {
        capacity += 64;
        int params = 0;
        if (gGroupDataMemoryType) params = B_MEMORY_FROM_TOP;
        void* memory = bMalloc(capacity, params);
        memcpy(memory, fPointer, used);
        bFree(fPointer);
        fPointer = memory;
    }
    fDataSorted = 0;
    ++fDataCount;
    return reinterpret_cast<UData*>(static_cast<char*>(fPointer) + used);
}

void UGroup::CleanArray()
{
    if (fPointer)
    {
        unsigned int capacity = bGetMallocSize(fPointer);
        unsigned int used = (fGroupCount + fDataCount) * sizeof(UGroup);
        if (capacity > 2 * used + 8)
        {
            void* previous = fPointer;
            unsigned int size = used + 64;
            void* memory = bMalloc(size, 0);
            memcpy(memory, previous, size);
            bFree(previous);
            fPointer = memory;
        }
    }
}

const void* UGroup::GetArray() const
{
    return fEmbedded ? this + fOffset : fPointer;
}

UGroup::UGroup(const UGroup& group)
{
    fTag = group.fTag;
    fIndexed = group.fIndexed;
    fEmbedded = 0;
    fAllocated = group.fAllocated;
    fDataSorted = group.fDataSorted;
    fGroupSorted = group.fGroupSorted;
    fGroupCount = group.fGroupCount;
    fDataCount = group.fDataCount;
    fPointer = 0;
    fPointer = const_cast<void*>(group.GetArray());
}

UGroup* UGroup::GroupAdd(unsigned int newGroupType, unsigned int newGroupIndex)
{
    return new (AllocGroup()) UGroup(newGroupType, newGroupIndex);
}

const UGroup* UGroup::GroupAdd(const UGroup* addGroup)
{
    return new (AllocGroup()) UGroup(*addGroup);
}

void UGroup::GroupErase(const UGroup* first, const UGroup* last)
{
    if (first)
    {
        for (const UGroup* group = first; group < last; ++group) group->~UGroup();
        unsigned int size = reinterpret_cast<const char*>(DataEnd()) - reinterpret_cast<const char*>(last);
        if (size) bMemCpy(const_cast<UGroup*>(first), last, size);
        fGroupCount -= last - first;
    }
    CleanArray();
}

UData* UGroup::DataAdd(const void* data, unsigned int size, unsigned int count,
                       unsigned int type, unsigned int index, unsigned int section)
{
    return new (AllocData()) UData(data, size, count, type, index, section);
}

const UData* UGroup::DataAdd(const UData* addData)
{
    return new (AllocData()) UData(*addData);
}

const UData* UGroup::DataAddClone(const UData* addData)
{
    const void* pointer = addData->GetDataConst();
    unsigned int count = addData->DataCount();
    unsigned int size = addData->DataSize();
    unsigned int type = addData->Type();
    unsigned int index = addData->Index();
    unsigned int section = addData->GetDataSection();
    return new (AllocData()) UData(pointer, size, count, type, index, section);
}

void UGroup::DataErase(const UData* first, const UData* last)
{
    if (first)
    {
        for (const UData* data = first; data < last; ++data) data->~UData();
        unsigned int size = reinterpret_cast<const char*>(DataEnd()) - reinterpret_cast<const char*>(last);

        if (size) memmove(static_cast<void*>(const_cast<UData*>(first)), last, size);
        fDataCount -= last - first;
    }
    CleanArray();
}

UGroup::~UGroup()
{
    if (fAllocated && fPointer)
    {
        DataErase(DataBegin(), DataEnd());
        GroupErase(GroupBegin(), GroupEnd());
        bFree(fPointer);
    }
}

const UGroup* UGroup::GroupAddClone(const UGroup* addGroup)
{
    unsigned int tag = addGroup->Tag();
    unsigned int index = addGroup->Index();
    int position = -1;
    if (reinterpret_cast<std::uintptr_t>(GroupBegin()) <= reinterpret_cast<std::uintptr_t>(addGroup) &&
        reinterpret_cast<std::uintptr_t>(addGroup) < reinterpret_cast<std::uintptr_t>(GroupEnd()))
        position = addGroup - GroupBegin();
    UGroup* result = new (AllocGroup()) UGroup(tag, index);
    if (position >= 0) addGroup = GroupBegin() + position;
    for (const UGroup* child = addGroup->GroupBegin(); child != addGroup->GroupEnd(); ++child)
        result->GroupAddClone(child);
    for (const UData* data = addGroup->DataBegin(); data != addGroup->DataEnd(); ++data)
        result->DataAddClone(data);
    return result;
}

void UGroup::ProcessDepthFirst(Processor& processor) const
{
    bool proceed = processor.StartGroup(this);
    if (proceed)
        for (unsigned int i = 0; i < fGroupCount && !processor.CheckSkipGroups(); ++i)
            GroupBegin()[i].ProcessDepthFirst(processor);
    for (unsigned int i = 0; proceed && !processor.CheckSkipData() && i < fDataCount; ++i)
        proceed = processor.ProcessData(this, DataBegin() + i);
    processor.EndGroup(this);
}

void UGroup::ProcessBreadthFirst(Processor& processor) const
{
    bool proceed = processor.StartGroup(this);
    for (unsigned int i = 0; proceed && !processor.CheckSkipData() && i < fDataCount; ++i)
        proceed = processor.ProcessData(this, DataBegin() + i);
    if (proceed)
        for (unsigned int i = 0; !processor.CheckSkipGroups() && i < fGroupCount; ++i)
            GroupBegin()[i].ProcessBreadthFirst(processor);
    processor.EndGroup(this);
}

void UGroup::ResolveOffsets(const UGroupResolverData& resolverData) const
{
    UGroup* group = const_cast<UGroup*>(this);
    group->fPointer = resolverData.ConvertOffsetToPointer(this, fOffset * sizeof(UGroup), fPointer);
    group->fEmbedded = 0;
    for (const UGroup* child = GroupBegin(); child != GroupEnd(); ++child)
        child->ResolveOffsets(resolverData);
    for (const UData* item = DataBegin(); item != DataEnd(); ++item)
        item->ResolveOffsets(resolverData);
}

unsigned int UGroup::MeasureSerialized(unsigned int& dataBytes) const
{
    unsigned int headers = fDataCount + 1;
    for (const UGroup* group = GroupBegin(); group != GroupEnd(); ++group)
        headers += group->MeasureSerialized(dataBytes) + 14;
    for (const UData* data = DataBegin(); data != DataEnd(); ++data)
        dataBytes += (data->DataSize() + 255) & ~255u;
    return headers;
}

unsigned int UGroup::SerializedMaximumSize() const
{
    unsigned int dataSize = 480;
    unsigned int headers = MeasureSerialized(dataSize);
    return ((headers + 15) & ~15u) * sizeof(UGroup) + dataSize;
}

unsigned int UGroup::InternalSerializeHeaders(UGroup* destination, unsigned int offset,
                                              const SerializationControls& controls) const
{
    new (destination) UGroup(*this, offset);
    UData* target = reinterpret_cast<UData*>(destination + offset + fGroupCount);
    for (const UData* data = DataBegin(); data < DataEnd(); ++data, ++target)
        new (target) UData(*data, data->ConstCast()->GetDataMutable());
    unsigned int next = offset + fGroupCount + fDataCount;
    unsigned int slot = offset;
    for (const UGroup* group = GroupBegin(); group < GroupEnd(); ++group, ++slot)
        next = slot + group->InternalSerializeHeaders(destination + slot, next - slot, controls);
    return next;
}

unsigned int UGroup::InternalSerializeData(char* destination, char* section,
                                           unsigned int sectionIndex, unsigned int alignment,
                                           bool suppressDuplicates) const
{
    char* current = section;
    const UGroup* firstGroup = GroupBegin();
    const UGroup* lastGroup = firstGroup + fGroupCount;
    const UData* firstData = DataBegin();
    const UData* lastData = firstData + fDataCount;
    for (const UData* data = firstData; data < lastData; ++data)
    {
        if (data->GetDataSection() == sectionIndex && data->DataSize() > 0u)
        {
            current = reinterpret_cast<char*>((reinterpret_cast<unsigned int>(current) + alignment - 1) & ~(alignment - 1));
            memcpy(current, data->GetDataConst(), data->DataSize());

            UData* item = const_cast<UData*>(data);
            item->fEmbedded = 1;
            item->fOffset = static_cast<unsigned int>(current - reinterpret_cast<const char*>(item));
            current += data->DataSize();
        }
    }
    for (const UGroup* group = firstGroup; group < lastGroup; ++group)
        current += group->InternalSerializeData(destination, current, sectionIndex, alignment, suppressDuplicates);
    return current - section;
}

unsigned int UGroup::Serialize(void* buffer, unsigned int& headerSize, unsigned int* sectionSizes,
                               const SerializationControls& controls) const
{
    static const unsigned int alignments[2][2] = {{4, 16}, {32, 64}};
    unsigned int headerEntries = InternalSerializeHeaders(static_cast<UGroup*>(buffer), 1, controls);
    headerSize = ((headerEntries + 15) & ~15u) * sizeof(UGroup);
    char* datastart = static_cast<char*>(buffer) + headerSize;
    for (unsigned int i = 0; i < 32; ++i)
    {
        unsigned int alignment = alignments[(controls.fAlign[0] >> i) & 1][(controls.fAlign[1] >> i) & 1];
        unsigned int size = static_cast<UGroup*>(buffer)->InternalSerializeData(
            datastart, datastart, i, alignment, (controls.fSuppressDuplicates & (1u << i)) != 0);
        size = (size + 255) & ~255u;
        datastart += size;
        sectionSizes[i] = size;
    }
    return datastart - static_cast<char*>(buffer);
}

const UGroup* UGroup::Deserialize(unsigned int numParts, const unsigned int* dataLengths, const void** serializedData, unsigned int deltaAddress)
{
    const UGroup* group = static_cast<const UGroup*>(serializedData[0]);
    UGroupResolverData data(numParts, dataLengths, serializedData, deltaAddress);
    group->ResolveOffsets(data);
    return group;
}

const UGroup* UGroup::Deserialize(const void* serializedData, bool resolveOffsets, unsigned int deltaAddress)
{
    if (resolveOffsets)
    {
        unsigned int size = UGROUP_RESOLVE_SIZE_LIMIT;
        return Deserialize(1, &size, &serializedData, deltaAddress);
    }
    return static_cast<const UGroup*>(serializedData);
}

unsigned int UGroup::GroupFindFirstUnusedIndex(unsigned int type) const
{
    unsigned int index = 1;
    while (GroupLocateTag(index == ~0u ? type : ((type & UGROUP_TAG_TYPE_MASK) | index)) != GroupEnd()) ++index;
    return index;
}

unsigned int UGroup::GroupFindLastUnusedIndex(unsigned int type) const
{
    unsigned int index = UGROUP_NO_INDEX;
    while (GroupLocateTag(index == ~0u ? type : ((type & UGROUP_TAG_TYPE_MASK) | index)) != GroupEnd()) --index;
    return index;
}

UGroup* UGroup::GroupLocateMutable(unsigned int type, unsigned int index)
{
    const UGroup* group = GroupLocateTag(index == ~0u ? type : ((type & UGROUP_TAG_TYPE_MASK) | index));
    if (group != GroupEnd()) return group->ConstCast();
    return const_cast<UGroup*>(GroupEnd());
}

unsigned int UGroup::DataFindFirstUnusedIndex(unsigned int type) const
{
    unsigned int index = 1;
    while (DataLocateTag(index == ~0u ? type : ((type & UGROUP_TAG_TYPE_MASK) | index)) != DataEnd()) ++index;
    return index;
}

unsigned int UGroup::DataFindLastUnusedIndex(unsigned int type) const
{
    unsigned int index = UGROUP_NO_INDEX;
    while (DataLocateTag(index == ~0u ? type : ((type & UGROUP_TAG_TYPE_MASK) | index)) != DataEnd()) --index;
    return index;
}

UData* UGroup::DataLocateMutable(unsigned int type, unsigned int index)
{
    const UData* data = DataLocateTag(index == ~0u ? type : ((type & UGROUP_TAG_TYPE_MASK) | index));
    if (data != DataEnd()) return data->ConstCast();
    return const_cast<UData*>(DataEnd());
}

class UGroupRecursiveSort : public UGroup::Processor
{
public:
    virtual bool StartGroup(const UGroup* group);
};

bool UGroupRecursiveSort::StartGroup(const UGroup* group)
{
    if (!group->IsConst())
    {
        UGroup* mutableGroup = group->ConstCast();
        mutableGroup->GroupSort();
        mutableGroup->DataSort();
    }
    return true;
}

UGroup* RecursiveCloneUGroup(const UGroup* group)
{
    UGroup* result = new UGroup(group->Type(), group->Index());
    for (const UGroup* child = group->GroupBegin(); child != group->GroupEnd(); ++child)
        result->GroupAddClone(child);
    for (const UData* data = group->DataBegin(); data != group->DataEnd(); ++data)
        result->DataAddClone(data);
    return result;
}

void UData::EndianPrepareMembers()
{
    unsigned char* first = reinterpret_cast<unsigned char*>(&fTag);
    unsigned char* last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
    PrepareBitField(reinterpret_cast<char*>(this) + 4, 5, 1, 0, 1, 1, 1, 2, 5, 3, 24, 8);
    first = reinterpret_cast<unsigned char*>(&fCount); last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
    first = reinterpret_cast<unsigned char*>(&fOffset); last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
}

void UData::EndianUnprepareMembers()
{
    unsigned char* first = reinterpret_cast<unsigned char*>(&fTag);
    unsigned char* last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
    UnprepareBitField(reinterpret_cast<char*>(this) + 4, 5, 1, 0, 1, 1, 1, 2, 5, 3, 24, 8);
    first = reinterpret_cast<unsigned char*>(&fCount); last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
    first = reinterpret_cast<unsigned char*>(&fOffset); last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
}

void UGroup::EndianPrepareMembers()
{
    unsigned char* first = reinterpret_cast<unsigned char*>(&fTag);
    unsigned char* last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
    PrepareBitField(reinterpret_cast<char*>(this) + 4, 6, 1, 0, 1, 1, 1, 2, 1, 3, 1, 4, 27, 5);
    first = reinterpret_cast<unsigned char*>(&fDataCount); last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
    first = reinterpret_cast<unsigned char*>(&fOffset); last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
}

void UGroup::EndianUnprepareMembers()
{
    unsigned char* first = reinterpret_cast<unsigned char*>(&fTag);
    unsigned char* last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
    UnprepareBitField(reinterpret_cast<char*>(this) + 4, 6, 1, 0, 1, 1, 1, 2, 1, 3, 1, 4, 27, 5);
    first = reinterpret_cast<unsigned char*>(&fDataCount); last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
    first = reinterpret_cast<unsigned char*>(&fOffset); last = first + 3;
    while (first < last) { unsigned char value = *last; unsigned char old = *first; *first++ = value; *last-- = old; }
}

void* UGroup::operator new(size_t size)
{
    return ::operator new(size);
}

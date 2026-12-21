#include "UGroup.h"
#include "UByteReverse.h"
#include "../../../bware/inc/bware.hpp"
#include <cstdint>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

// Original namespace-scope object, PS2 record 010679FC; PC 0091DD7C.
static int gGroupDataMemoryType;

// Original local class declaration: PS2 record 010679F0.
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

// PC 005C77B0..005C77D0.
UGroupResolverData::UGroupResolverData(unsigned int parts, const unsigned int* sizes, const void** pointers, unsigned int delta)
    : fNumParts(parts), fSizes(sizes), fPointers(pointers), fDeltaAddress(delta) {}

// PC 005C77D0..005C7830.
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

// PC 005C7830..005C783A.
void SetGroupDataMemoryType(int type) { gGroupDataMemoryType = type; }

// PC 005C7840..005C785E; original static procedure 01067AA4.
int GroupCompare(const void* a, const void* b)
{
    const UGroup& left = *static_cast<const UGroup*>(a);
    const UGroup& right = *static_cast<const UGroup*>(b);
    return left < right ? -1 : (left == right ? 0 : 1);
}

// PC 005C7860..005C787E; original static procedure 01067BDC.
int DataCompare(const void* a, const void* b)
{
    const UData& left = *static_cast<const UData*>(a);
    const UData& right = *static_cast<const UData*>(b);
    return left < right ? -1 : (left == right ? 0 : 1);
}

// PC 005C7880..005C78E8.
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
        sprintf(buffer, "%04x", tag & 0xFFFFu);
        buffer += 4;
    }
    *buffer++ = '}';
    *buffer = 0;
}

// PC 005C78F0..005C7999. Signed byte extension and permissive digit handling
// are present in the original; no validation or case normalization is added.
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
        else tag |= 0x2020u;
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
            tag = (tag & 0xFFFF0000u) | index;
    }
    return tag;
}

// Original local type, PS2 record 010682C0; PC stride 16.
struct TagStruct { unsigned int tag; unsigned int data[3]; };

// PC 005C79A0..005C7A45. The original MSVC internal call convention places
// count in EBX; public/source signature is the original PS2 named signature.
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

// PC 005C7A50..005C7A5B; original static overload 010684E8.
static unsigned int SearchTagArray(const UData*& array, unsigned int count, unsigned int tag)
{
    const TagStruct*& tags = reinterpret_cast<const TagStruct*&>(array);
    return SearchTagArray(tags, count, tag);
}

// PC 005C7A60..005C7A6B; original static overload 01068578.
static unsigned int SearchTagArray(const UGroup*& array, unsigned int count, unsigned int tag)
{
    const TagStruct*& tags = reinterpret_cast<const TagStruct*&>(array);
    return SearchTagArray(tags, count, tag);
}

// PC 005C7A70..005C7B22.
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
        if (gGroupDataMemoryType) params = 0x40;
        fPointer = bMalloc(bytes, params);
        memcpy(fPointer, data.fPointer, fSize);
    }
    else fPointer = const_cast<void*>(data.GetDataConst());
}

// PC 005C7B30..005C7BC6.
UData::UData(const void* data, unsigned int size, unsigned int count, unsigned int type, unsigned int index, unsigned int section)
{
    fTag = index == ~0u ? type : ((type & 0xFFFF0000u) | index);
    fIndexed = index != ~0u;
    fEmbedded = 0;
    fAllocated = 1;
    fSection = section;
    fSize = size;
    fCount = count;
    fPointer = 0;
    unsigned int bytes = fSize;
    int params = 0;
    if (gGroupDataMemoryType) params = 0x40;
    fPointer = bMalloc(bytes, params);
    if (data) memcpy(fPointer, data, fSize);
}

// PC 005C7BD0..005C7BE5.
UData::~UData()
{
    if (fAllocated && fPointer) bFree(fPointer);
}

// PC 005C7BF0..005C7C03.
UData* UData::ConstCast() const { return IsConst() ? 0 : const_cast<UData*>(this); }

// PC 005C7C10..005C7CA1.
void UData::ReplaceData(const void* data, unsigned int size, unsigned int count)
{
    if (fSize < size || fSize - size > 0x100u)
    {
        if (fAllocated && fPointer) bFree(fPointer);
        fAllocated = 1;
        int params = 0;
        if (gGroupDataMemoryType) params = 0x40;
        fPointer = bMalloc(size, params);
    }
    memcpy(fPointer, data, size);
    fSize = size;
    fCount = count;
}

// PC 005C7CB0..005C7CFD.
void UData::AdoptData(void* data, unsigned int size, unsigned int count, bool allocated)
{
    if (fAllocated && fPointer) bFree(fPointer);
    fPointer = data;
    fEmbedded = 0;
    fAllocated = allocated;
    fSize = size;
    fCount = count;
}

// PC 005C7D00..005C7D0A.
void UData::SetDataCount(unsigned int count) { fCount = count; }

// PC 005C7D10..005C7D6E. Field write order is retained for self-aliasing.
UData::UData(const UData& data, void* pointer)
{
    fTag = data.fTag;
    fIndexed = data.fIndexed;
    fEmbedded = 0;
    fAllocated = 0;
    fSection = data.fSection;
    fSize = data.fSize;
    fCount = data.fCount;
    fPointer = 0u < fSize ? pointer : 0;
}

// PC 005C7D70..005C7D8D.
void UData::ResolveOffsets(const UGroupResolverData& data) const
{
    UData* item = const_cast<UData*>(this);
    item->fPointer = data.ConvertOffsetToPointer(this, fOffset, fPointer);
    item->fEmbedded = 0;
}

// PC 005C7D90..005C7DC5.
UGroup::UGroup(unsigned int type, unsigned int index)
{
    fTag = index == ~0u ? type : ((type & 0xFFFF0000u) | index);
    fIndexed = index != ~0u;
    fEmbedded = 0;
    fAllocated = 1;
    fDataSorted = 1;
    fGroupSorted = 1;
    fGroupCount = 0;
    fDataCount = 0;
    fPointer = 0;
}

// PC 005C7DD0..005C7DE3.
UGroup* UGroup::ConstCast() const { return IsConst() ? 0 : const_cast<UGroup*>(this); }

// PC 005C7DF0..005C7E2E.
void UGroup::GroupReindex(const UGroup* group, unsigned int index)
{
    UGroup* item = group->ConstCast();
    unsigned int type = (item->fTag & 0xFFFF2020u) | 0x2020u;
    item->fTag = index == ~0u ? type : ((type & 0xFFFF0000u) | index);
    fGroupSorted = 0;
}

// PC 005C7E30..005C7E6E.
void UGroup::DataReindex(const UData* data, unsigned int index)
{
    UData* item = data->ConstCast();
    unsigned int type = (item->fTag & 0xFFFF2020u) | 0x2020u;
    item->fTag = index == ~0u ? type : ((type & 0xFFFF0000u) | index);
    fDataSorted = 0;
}

// PC 005CEC10..005CEC6C.
unsigned int UGroup::GroupCountType(unsigned int type) const
{
    unsigned int count = 0;
    for (const UGroup* group = GroupBegin(); group != GroupEnd(); ++group)
        if (group->Type() == type) ++count;
    return count;
}

// PC 005CEC70..005CED2F.
const UGroup* UGroup::GroupLocateFirst(unsigned int type, unsigned int first, unsigned int last) const
{
    const UGroup* group = GroupBegin();
    if (group)
    {
        if (first == ~0u)
        {
            if (SearchTagArray(group, fGroupCount, type) != type) return GroupEnd();
        }
        else
        {
            unsigned int tag = SearchTagArray(group, fGroupCount, (type & 0xFFFF0000u) | first);
            if (((tag & 0xFFFF2020u) | 0x2020u) != type || (tag & 0xFFFFu) > last) return GroupEnd();
        }
    }
    return group;
}

// PC 005CED30..005CEDCE.
const UGroup* UGroup::GroupLocateTag(unsigned int tag) const
{
    const UGroup* group = GroupBegin();
    if (group)
    {
        if (fGroupSorted)
        {
            const unsigned int count = fGroupCount;
            if (SearchTagArray(group, count, tag) != tag)
                group = GroupEnd();
        }
        else
        {
            const UGroup* end = GroupEnd();
            while (group < end && group->fTag != tag) ++group;
        }
    }
    return group;
}

// PC 005CEDD0..005CEE38.
UGroup* UGroup::GroupLocateFirstMutable(unsigned int type, unsigned int first, unsigned int last)
{
    const UGroup* group = GroupLocateFirst(type, first, last);
    if (group != GroupEnd()) return group->ConstCast();
    return const_cast<UGroup*>(GroupEnd());
}

// PC 005CEEB0..005CEEE7.
void UGroup::GroupSort()
{
    if (!fGroupSorted)
    {
        if (fGroupCount > 1) qsort(const_cast<UGroup*>(GroupBegin()), fGroupCount, sizeof(UGroup), GroupCompare);
        fGroupSorted = 1;
    }
}

// PC 005CEF70..005CEFD8.
unsigned int UGroup::DataCountType(unsigned int type) const
{
    unsigned int count = 0;
    for (const UData* data = DataBegin(); data != DataEnd(); ++data)
        if (data->Type() == type) ++count;
    return count;
}

// PC 005CEFE0..005CF0CB.
const UData* UGroup::DataLocateFirst(unsigned int type, unsigned int first, unsigned int last) const
{
    const UData* data = DataBegin();
    if (data)
    {
        if (first == ~0u)
        {
            if (SearchTagArray(data, fDataCount, type) != type) return DataEnd();
        }
        else
        {
            unsigned int tag = SearchTagArray(data, fDataCount, (type & 0xFFFF0000u) | first);
            if (((tag & 0xFFFF2020u) | 0x2020u) != type || (tag & 0xFFFFu) > last) return DataEnd();
        }
    }
    return data;
}

// PC 005CF0D0..005CF184.
const UData* UGroup::DataLocateTag(unsigned int tag) const
{
    const UData* data = DataBegin();
    if (data)
    {
        if (fDataSorted)
        {
            if (SearchTagArray(data, fDataCount, tag) != tag)
                return DataEnd();
        }
        else
        {
            const UData* end = DataEnd();
            while (data < end && data->fTag != tag) ++data;
        }
    }
    return data;
}

// PC 005CF190..005CF1FF.
UData* UGroup::DataLocateFirstMutable(unsigned int type, unsigned int first, unsigned int last)
{
    const UData* data = DataLocateFirst(type, first, last);
    if (data != DataEnd()) return data->ConstCast();
    return const_cast<UData*>(DataEnd());
}

// PC 005CF3B0..005CF3ED.
void UGroup::DataSort()
{
    if (!fDataSorted)
    {
        if (fDataCount > 1) qsort(const_cast<UData*>(DataBegin()), fDataCount, sizeof(UData), DataCompare);
        fDataSorted = 1;
    }
}

// PC 005C7EA0..005C7EBA; original FetchContentBuffer__C6UGroupRUi.
const void* UGroup::FetchContentBuffer(unsigned int& size) const
{
    size = (fGroupCount + fDataCount) * sizeof(UGroup);
    return fPointer;
}

// PC 005C7EC0..005C7ECA; original ReplaceContentBuffer__C6UGroupPCv.
void UGroup::ReplaceContentBuffer(const void* buffer) const
{
    const_cast<UGroup*>(this)->fPointer = const_cast<void*>(buffer);
}

// PC 005C7ED0..005C7F2A; original private serialized-header constructor.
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

// PC 005C7F30..005C8003.
UGroup* UGroup::AllocGroup()
{
    if (!fPointer)
    {
        int params = 0;
        if (gGroupDataMemoryType) params = 0x40;
        fPointer = bMalloc(64, params);
    }
    unsigned int capacity = bGetMallocSize(fPointer);
    unsigned int used = (fGroupCount + fDataCount) * sizeof(UGroup);
    if (capacity - used < sizeof(UGroup))
    {
        capacity += 64;
        int params = 0;
        if (gGroupDataMemoryType) params = 0x40;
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

// PC 005C8010..005C80C2.
UData* UGroup::AllocData()
{
    if (!fPointer)
    {
        int params = 0;
        if (gGroupDataMemoryType) params = 0x40;
        fPointer = bMalloc(64, params);
    }
    unsigned int capacity = bGetMallocSize(fPointer);
    unsigned int used = (fGroupCount + fDataCount) * sizeof(UGroup);
    if (capacity - used < sizeof(UData))
    {
        capacity += 64;
        int params = 0;
        if (gGroupDataMemoryType) params = 0x40;
        void* memory = bMalloc(capacity, params);
        memcpy(memory, fPointer, used);
        bFree(fPointer);
        fPointer = memory;
    }
    fDataSorted = 0;
    ++fDataCount;
    return reinterpret_cast<UData*>(static_cast<char*>(fPointer) + used);
}

// PC 005C80D0..005C8139. Original copies used+64 bytes, and allocates from
// memory type zero here even when gGroupDataMemoryType is nonzero.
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

// PC 005C8140..005C814F.
const void* UGroup::GetArray() const
{
    return fEmbedded ? this + fOffset : fPointer;
}

// PC 005CEA90..005CEB0E. This constructor shares the source content array;
// the separate GroupAddClone operation below performs the recursive clone.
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

// PC 005CEE40..005CEE87.
UGroup* UGroup::GroupAdd(unsigned int type, unsigned int index)
{
    return new (AllocGroup()) UGroup(type, index);
}

// PC 005CEE90..005CEEA5.
const UGroup* UGroup::GroupAdd(const UGroup* group)
{
    return new (AllocGroup()) UGroup(*group);
}

// PC 005CEEF0..005CEF6A.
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

// PC 005CF200..005CF279.
UData* UGroup::DataAdd(const void* data, unsigned int size, unsigned int count,
                       unsigned int type, unsigned int index, unsigned int section)
{
    return new (AllocData()) UData(data, size, count, type, index, section);
}

// PC 005CF280..005CF2E0.
const UData* UGroup::DataAdd(const UData* data)
{
    return new (AllocData()) UData(*data);
}

// PC 005CF2E0..005CF3A6. Extract arguments before AllocData may move the array.
const UData* UGroup::DataAddClone(const UData* data)
{
    const void* pointer = data->GetDataConst();
    unsigned int count = data->DataCount();
    unsigned int size = data->DataSize();
    unsigned int type = data->Type();
    unsigned int index = data->Index();
    unsigned int section = data->GetDataSection();
    return new (AllocData()) UData(pointer, size, count, type, index, section);
}

// PC 005CF3F0..005CF47E.
void UGroup::DataErase(const UData* first, const UData* last)
{
    if (first)
    {
        for (const UData* data = first; data < last; ++data) data->~UData();
        unsigned int size = reinterpret_cast<const char*>(DataEnd()) - reinterpret_cast<const char*>(last);
        // A short removal can leave the source and destination ranges overlapping.
        if (size) memmove(static_cast<void*>(const_cast<UData*>(first)), last, size);
        fDataCount -= last - first;
    }
    CleanArray();
}

// PC 005D1F90..005D201B.
UGroup::~UGroup()
{
    if (fAllocated && fPointer)
    {
        DataErase(DataBegin(), DataEnd());
        GroupErase(GroupBegin(), GroupEnd());
        bFree(fPointer);
    }
}

// PC 005D2240..005D239D. When the source is inside this group's array,
// preserve its index across AllocGroup and reload its relocated address.
const UGroup* UGroup::GroupAddClone(const UGroup* group)
{
    unsigned int tag = group->Tag();
    unsigned int index = group->Index();
    int position = -1;
    if (reinterpret_cast<std::uintptr_t>(GroupBegin()) <= reinterpret_cast<std::uintptr_t>(group) &&
        reinterpret_cast<std::uintptr_t>(group) < reinterpret_cast<std::uintptr_t>(GroupEnd()))
        position = group - GroupBegin();
    UGroup* result = new (AllocGroup()) UGroup(tag, index);
    if (position >= 0) group = GroupBegin() + position;
    for (const UGroup* child = group->GroupBegin(); child != group->GroupEnd(); ++child)
        result->GroupAddClone(child);
    for (const UData* data = group->DataBegin(); data != group->DataEnd(); ++data)
        result->DataAddClone(data);
    return result;
}

// PC 005CF480..005CF527.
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

// PC 005CF530..005CF5E7.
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

// PC 005CF5F0..005CF6A8.
void UGroup::ResolveOffsets(const UGroupResolverData& data) const
{
    UGroup* group = const_cast<UGroup*>(this);
    group->fPointer = data.ConvertOffsetToPointer(this, fOffset * sizeof(UGroup), fPointer);
    group->fEmbedded = 0;
    for (const UGroup* child = GroupBegin(); child != GroupEnd(); ++child)
        child->ResolveOffsets(data);
    for (const UData* item = DataBegin(); item != DataEnd(); ++item)
        item->ResolveOffsets(data);
}

// PC 005CF6B0..005CF758.
unsigned int UGroup::MeasureSerialized(unsigned int& dataSize) const
{
    unsigned int headers = fDataCount + 1;
    for (const UGroup* group = GroupBegin(); group != GroupEnd(); ++group)
        headers += group->MeasureSerialized(dataSize) + 14;
    for (const UData* data = DataBegin(); data != DataEnd(); ++data)
        dataSize += (data->DataSize() + 255) & ~255u;
    return headers;
}

// PC 005D2020..005D2042.
unsigned int UGroup::SerializedMaximumSize() const
{
    unsigned int dataSize = 480;
    unsigned int headers = MeasureSerialized(dataSize);
    return ((headers + 15) & ~15u) * sizeof(UGroup) + dataSize;
}

// PC 005CF760..005CF8AB. Original UData copy-header constructor receives
// ConstCast()->GetDataMutable(), including its original constness precondition.
unsigned int UGroup::InternalSerializeHeaders(UGroup* destination, unsigned int position,
                                              const SerializationControls& controls) const
{
    new (destination) UGroup(*this, position);
    UData* target = reinterpret_cast<UData*>(destination + position + fGroupCount);
    for (const UData* data = DataBegin(); data < DataEnd(); ++data, ++target)
        new (target) UData(*data, data->ConstCast()->GetDataMutable());
    unsigned int next = position + fGroupCount + fDataCount;
    unsigned int slot = position;
    for (const UGroup* group = GroupBegin(); group < GroupEnd(); ++group, ++slot)
        next = slot + group->InternalSerializeHeaders(destination + slot, next - slot, controls);
    return next;
}

// PC 005CF8B0..005CF9C3. suppressDuplicates is passed through recursively;
// this PC implementation performs the observed copy for each nonempty item.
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
            // Keep the live header, including its section, size and element count.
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

// PC 005D2050..005D20E2. Local static name "alignments": PS2 0106A624;
// values read from the PC table at 008A3524.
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

// PC 005D20F0..005D2128.
const UGroup* UGroup::Deserialize(unsigned int parts, const unsigned int* sizes, const void** pointers, unsigned int delta)
{
    const UGroup* group = static_cast<const UGroup*>(pointers[0]);
    UGroupResolverData data(parts, sizes, pointers, delta);
    group->ResolveOffsets(data);
    return group;
}

// PC 005D3C50..005D3CA3.
const UGroup* UGroup::Deserialize(const void* buffer, bool resolve, unsigned int delta)
{
    if (resolve)
    {
        unsigned int size = 0x40000000u;
        return Deserialize(1, &size, &buffer, delta);
    }
    return static_cast<const UGroup*>(buffer);
}

// PC 005D2130..005D2180.
unsigned int UGroup::GroupFindFirstUnusedIndex(unsigned int type) const
{
    unsigned int index = 1;
    while (GroupLocateTag(index == ~0u ? type : ((type & 0xFFFF0000u) | index)) != GroupEnd()) ++index;
    return index;
}

// PC 005D2180..005D21D0.
unsigned int UGroup::GroupFindLastUnusedIndex(unsigned int type) const
{
    unsigned int index = 0xFFFFu;
    while (GroupLocateTag(index == ~0u ? type : ((type & 0xFFFF0000u) | index)) != GroupEnd()) --index;
    return index;
}

// PC 005D21D0..005D223D.
UGroup* UGroup::GroupLocateMutable(unsigned int type, unsigned int index)
{
    const UGroup* group = GroupLocateTag(index == ~0u ? type : ((type & 0xFFFF0000u) | index));
    if (group != GroupEnd()) return group->ConstCast();
    return const_cast<UGroup*>(GroupEnd());
}

// PC 005D23C0..005D2415.
unsigned int UGroup::DataFindFirstUnusedIndex(unsigned int type) const
{
    unsigned int index = 1;
    while (DataLocateTag(index == ~0u ? type : ((type & 0xFFFF0000u) | index)) != DataEnd()) ++index;
    return index;
}

// PC 005D2420..005D2475.
unsigned int UGroup::DataFindLastUnusedIndex(unsigned int type) const
{
    unsigned int index = 0xFFFFu;
    while (DataLocateTag(index == ~0u ? type : ((type & 0xFFFF0000u) | index)) != DataEnd()) --index;
    return index;
}

// PC 005D2480..005D24F5.
UData* UGroup::DataLocateMutable(unsigned int type, unsigned int index)
{
    const UData* data = DataLocateTag(index == ~0u ? type : ((type & 0xFFFF0000u) | index));
    if (data != DataEnd()) return data->ConstCast();
    return const_cast<UData*>(DataEnd());
}

// Original local class declaration 010679E4; PC StartGroup 005CF9D0..005CFA51.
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

// PC 005D2500..005D25F3; original RecursiveCloneUGroup__FPC6UGroup.
UGroup* RecursiveCloneUGroup(const UGroup* group)
{
    UGroup* result = new UGroup(group->Type(), group->Index());
    for (const UGroup* child = group->GroupBegin(); child != group->GroupEnd(); ++child)
        result->GroupAddClone(child);
    for (const UData* data = group->DataBegin(); data != group->DataEnd(); ++data)
        result->DataAddClone(data);
    return result;
}

// PC 005CE990..005CEA09.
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

// PC 005CEA10..005CEA89.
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

// PC 005CEB10..005CEB89.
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

// PC 005CEB90..005CEC09.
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

// PC 005C7600..005C7605: tail call to the existing global allocation boundary.
// The project's global operator new (00652AC0) already preserves CRT malloc semantics.
void* UGroup::operator new(size_t size)
{
    return ::operator new(size);
}

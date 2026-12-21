#pragma once
#include <stddef.h>

namespace CARP { struct TagReference; }

class UGroup;
class UGroupResolverData;

// Original declarations: PS2 records 010679A8 / 011E65BC.
// Member storage and all implementation expressions below are checked against PC.
class UData
{
    friend struct CARP::TagReference;
    friend class UGroup;
    unsigned int fTag;
    unsigned int fIndexed : 1;
    unsigned int fEmbedded : 1;
    unsigned int fAllocated : 1;
    unsigned int fSection : 5;
    unsigned int fSize : 24;
    unsigned int fCount;
    union { void* fPointer; unsigned int fOffset; };

    // PC 005C7580..005C7590; original private in-class constructor.
    UData(unsigned int offset) { fEmbedded = 1; fOffset = offset; }
    UData(const UData& data, void* pointer);
    void ResolveOffsets(const UGroupResolverData& data) const;
    static void* operator new(size_t, void* memory) noexcept { return memory; } // PC 005C7570
public:
    UData(const UData& data);
    UData(const void* data, unsigned int size, unsigned int count, unsigned int type, unsigned int index, unsigned int section);
    ~UData();
    UData* ConstCast() const;
    bool IsIndexed() const;
    bool IsConst() const;
    unsigned int Tag() const;
    unsigned int Type() const;
    unsigned int Index() const;
    void EndianPrepareMembers();
    void EndianUnprepareMembers();
    unsigned int DataSize() const;
    unsigned int DataCount() const;
    const void* GetDataConst() const;
    void* GetDataMutable() { return fPointer; }
    unsigned int GetDataSection() const { return fSection; } // PC 005C7540
    void ReplaceData(const void* data, unsigned int size, unsigned int count);
    void AdoptData(void* data, unsigned int size, unsigned int count, bool allocated);
    void SetDataCount(unsigned int count);
    bool operator==(const UData& data) const { return fTag == data.fTag; } // PC 005C7550
    bool operator<(const UData& data) const { return fTag < data.fTag; } // PC 005C7560
};

// Original declaration 010679CC, with PC 16-byte group headers.
class UGroup
{
    friend class WCollisionPack;
    friend struct CARP::TagReference;
    unsigned int fTag;
    unsigned int fIndexed : 1;
    unsigned int fEmbedded : 1;
    unsigned int fAllocated : 1;
    unsigned int fDataSorted : 1;
    unsigned int fGroupSorted : 1;
    unsigned int fGroupCount : 27;
    unsigned int fDataCount;
    union { void* fPointer; unsigned int fOffset; };

    const void* GetArray() const;
    UGroup* AllocGroup();
    UData* AllocData();
    void CleanArray();
    UGroup(const UGroup& group, unsigned int offset);
    void ResolveOffsets(const UGroupResolverData& data) const;
    unsigned int MeasureSerialized(unsigned int& dataSize) const;
public:
    struct SerializationControls
    {
        unsigned int fSuppressDuplicates;
        unsigned int fAlign[2];
        SerializationControls();
    };
private:
    unsigned int InternalSerializeHeaders(UGroup* destination, unsigned int position, const SerializationControls& controls) const;
    unsigned int InternalSerializeData(char* destination, char* section, unsigned int sectionIndex, unsigned int alignment, bool suppressDuplicates) const;
public:
    // PS2 declares these same members; PC vtable is first and bool fields are bytes.
    class Processor
    {
        bool mSkipData;
        bool mSkipGroups;
    public:
        Processor() : mSkipData(false), mSkipGroups(false) {} // PC 005C7590
        virtual bool StartGroup(const UGroup*) { return true; }
        virtual bool ProcessData(const UGroup*, const UData*) { return true; } // PC 005C75C0
        virtual void EndGroup(const UGroup*) {} // PC 005C75D0
        void SkipData() { mSkipData = true; } // A06 PC inline carrier005D5B1D..005D5B22
        bool CheckSkipData() { bool skip = mSkipData; mSkipData = false; return skip; } // PC 005C75E0
        bool CheckSkipGroups() { bool skip = mSkipGroups; mSkipGroups = false; return skip; } // PC 005C75F0
    };

    UGroup(unsigned int type, unsigned int index);
    UGroup(const UGroup& group);
    ~UGroup();
    UGroup* ConstCast() const;
    unsigned int SerializedMaximumSize() const;
    unsigned int Serialize(void* buffer, unsigned int& headerSize, unsigned int* sectionSizes, const SerializationControls& controls) const;
    static const UGroup* Deserialize(const void* buffer, bool resolve, unsigned int delta);
    static const UGroup* Deserialize(unsigned int parts, const unsigned int* sizes, const void** pointers, unsigned int delta);
    bool IsConst() const;
    unsigned int Tag() const;
    unsigned int Type() const;
    unsigned int Index() const;
    void EndianPrepareMembers();
    void EndianUnprepareMembers();
    unsigned int GroupCount() const;
    unsigned int DataCount() const;
    const UGroup* GroupBegin() const;
    const UGroup* GroupEnd() const;
    const UData* DataBegin() const;
    const UData* DataEnd() const;
    unsigned int GroupCountType(unsigned int type) const;
    unsigned int DataCountType(unsigned int type) const;
    unsigned int GroupFindFirstUnusedIndex(unsigned int type) const;
    unsigned int GroupFindLastUnusedIndex(unsigned int type) const;
    unsigned int DataFindFirstUnusedIndex(unsigned int type) const;
    unsigned int DataFindLastUnusedIndex(unsigned int type) const;
    const UGroup* GroupLocateFirst(unsigned int type, unsigned int first, unsigned int last) const;
    const UGroup* GroupLocateTag(unsigned int tag) const;
    const UData* DataLocateFirst(unsigned int type, unsigned int first, unsigned int last) const;
    const UData* DataLocateTag(unsigned int tag) const;
    UGroup* GroupLocateFirstMutable(unsigned int type, unsigned int first, unsigned int last);
    UData* DataLocateFirstMutable(unsigned int type, unsigned int first, unsigned int last);
    UGroup* GroupLocateMutable(unsigned int type, unsigned int index);
    UData* DataLocateMutable(unsigned int type, unsigned int index);
    UGroup* GroupAdd(unsigned int type, unsigned int index);
    const UGroup* GroupAdd(const UGroup* group);
    const UGroup* GroupAddClone(const UGroup* group);
    UData* DataAdd(const void* data, unsigned int size, unsigned int count, unsigned int type, unsigned int index, unsigned int section);
    const UData* DataAdd(const UData* data);
    const UData* DataAddClone(const UData* data);
    void GroupReindex(const UGroup* group, unsigned int index);
    void DataReindex(const UData* data, unsigned int index);
    void GroupSort();
    void DataSort();
    void GroupErase(const UGroup* first, const UGroup* last);
    void DataErase(const UData* first, const UData* last);
    void ProcessDepthFirst(Processor& processor) const;
    void ProcessBreadthFirst(Processor& processor) const;
    const void* FetchContentBuffer(unsigned int& size) const;
    void ReplaceContentBuffer(const void* buffer) const;
    static void* operator new(size_t size);
    static void* operator new(size_t, void* memory) noexcept { return memory; }
    bool operator==(const UGroup& group) const { return fTag == group.fTag; } // PC 005C7620
    bool operator<(const UGroup& group) const { return fTag < group.fTag; } // PC 005C7630
};

void SetGroupDataMemoryType(int type);
void UDataGroupEncodeTag(unsigned int tag, bool indexed, char* buffer);
unsigned int UDataGroupDecodeTag(const char* buffer);
UGroup* RecursiveCloneUGroup(const UGroup* group);

static_assert(sizeof(UData) == 16, "Original PC UData stride");
static_assert(sizeof(UGroup) == 16, "Original PC UGroup stride");
static_assert(sizeof(UGroup::Processor) == 8, "Original PC Processor layout");

#include "UGroup.hpp"

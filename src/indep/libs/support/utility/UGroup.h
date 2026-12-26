#pragma once
#include <stddef.h>

namespace CARP { struct TagReference; }

class UGroup;
class UGroupResolverData;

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

    UData(unsigned int offset) { fEmbedded = 1; fOffset = offset; }
    UData(const UData& data, void* srcData);
    void ResolveOffsets(const UGroupResolverData& resolverData) const;
    static void* operator new(size_t size, void* memory) noexcept { return memory; }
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
    unsigned int GetDataSection() const { return fSection; }
    void ReplaceData(const void* data, unsigned int size, unsigned int count);
    void AdoptData(void* data, unsigned int size, unsigned int count, bool allocated);
    void SetDataCount(unsigned int newCount);
    bool operator==(const UData& data) const { return fTag == data.fTag; }
    bool operator<(const UData& data) const { return fTag < data.fTag; }
};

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
    void ResolveOffsets(const UGroupResolverData& resolverData) const;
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

    class Processor
    {
        bool mSkipData;
        bool mSkipGroups;
    public:
        Processor() : mSkipData(false), mSkipGroups(false) {}
        virtual bool StartGroup(const UGroup* g) { return true; }
        virtual bool ProcessData(const UGroup* group, const UData* uData) { return true; }
        virtual void EndGroup(const UGroup* group) {}
        void SkipData() { mSkipData = true; }
        bool CheckSkipData() { bool skip = mSkipData; mSkipData = false; return skip; }
        bool CheckSkipGroups() { bool skip = mSkipGroups; mSkipGroups = false; return skip; }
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
    const UGroup* GroupLocateTag(unsigned int typeIndexTag) const;
    const UData* DataLocateFirst(unsigned int type, unsigned int first, unsigned int last) const;
    const UData* DataLocateTag(unsigned int typeIndexTag) const;
    UGroup* GroupLocateFirstMutable(unsigned int type, unsigned int first, unsigned int last);
    UData* DataLocateFirstMutable(unsigned int type, unsigned int first, unsigned int last);
    UGroup* GroupLocateMutable(unsigned int type, unsigned int index);
    UData* DataLocateMutable(unsigned int type, unsigned int index);
    UGroup* GroupAdd(unsigned int type, unsigned int index);
    const UGroup* GroupAdd(const UGroup* addGroup);
    const UGroup* GroupAddClone(const UGroup* addGroup);
    UData* DataAdd(const void* data, unsigned int size, unsigned int count, unsigned int type, unsigned int index, unsigned int section);
    const UData* DataAdd(const UData* addData);
    const UData* DataAddClone(const UData* addData);
    void GroupReindex(const UGroup* group, unsigned int newIndex);
    void DataReindex(const UData* data, unsigned int newIndex);
    void GroupSort();
    void DataSort();
    void GroupErase(const UGroup* first, const UGroup* last);
    void DataErase(const UData* first, const UData* last);
    void ProcessDepthFirst(Processor& processor) const;
    void ProcessBreadthFirst(Processor& processor) const;
    const void* FetchContentBuffer(unsigned int& size) const;
    void ReplaceContentBuffer(const void* buffer) const;
    static void* operator new(size_t size);
    static void* operator new(size_t size, void* memory) noexcept { return memory; }
    bool operator==(const UGroup& group) const { return fTag == group.fTag; }
    bool operator<(const UGroup& group) const { return fTag < group.fTag; }
};

void SetGroupDataMemoryType(int type);
void UDataGroupEncodeTag(unsigned int tag, bool indexed, char* buffer);
unsigned int UDataGroupDecodeTag(const char* buffer);
UGroup* RecursiveCloneUGroup(const UGroup* group);

#include "UGroup.hpp"

#pragma once
#include "../../../src/Identifiers/EngineFlags.hpp"

inline unsigned int ComposeDataGroupTag(unsigned int tag, unsigned int index)
{
    if (index == ~0u)
        return tag;
    return (tag & UGROUP_TAG_TYPE_MASK) | index;
}

inline unsigned int ExtractDataGroupIndex(unsigned int tag)
{
    return tag & UGROUP_TAG_INDEX_MASK;
}

inline unsigned int ExtractDataGroupType(unsigned int tag)
{
    return (tag & UGROUP_TAG_CASE_MASK) | UGROUP_TAG_LOWERCASE_BITS;
}

inline bool UData::IsIndexed() const { return fIndexed != 0; }
inline bool UData::IsConst() const { return fAllocated == 0; }
inline unsigned int UData::Tag() const { return fTag; }
inline unsigned int UData::Type() const
{
    return fIndexed ? ((fTag & UGROUP_TAG_CASE_MASK) | UGROUP_TAG_LOWERCASE_BITS) : fTag;
}
inline unsigned int UData::Index() const { return fIndexed ? (fTag & UGROUP_TAG_INDEX_MASK) : ~0u; }
inline unsigned int UData::DataSize() const { return fSize; }
inline unsigned int UData::DataCount() const { return fCount; }
inline const void* UData::GetDataConst() const
{
    return fEmbedded ? reinterpret_cast<const char*>(this) + fOffset : fPointer;
}

inline bool UGroup::IsConst() const { return fAllocated == 0; }
inline unsigned int UGroup::Tag() const { return fTag; }
inline unsigned int UGroup::Type() const
{
    return fIndexed ? ((fTag & UGROUP_TAG_CASE_MASK) | UGROUP_TAG_LOWERCASE_BITS) : fTag;
}
inline unsigned int UGroup::Index() const { return fIndexed ? (fTag & UGROUP_TAG_INDEX_MASK) : ~0u; }
inline unsigned int UGroup::GroupCount() const { return fGroupCount; }
inline unsigned int UGroup::DataCount() const { return fDataCount; }

inline const UGroup* UGroup::GroupBegin() const
{
    return fEmbedded ? this + fOffset : static_cast<const UGroup*>(fPointer);
}
inline const UGroup* UGroup::GroupEnd() const
{
    return (fEmbedded ? this + fOffset : static_cast<const UGroup*>(fPointer)) + fGroupCount;
}
inline const UData* UGroup::DataBegin() const
{
    return reinterpret_cast<const UData*>((fEmbedded ? this + fOffset : static_cast<const UGroup*>(fPointer)) + fGroupCount);
}
inline const UData* UGroup::DataEnd() const
{
    return reinterpret_cast<const UData*>(fEmbedded ? this + fOffset : static_cast<const UGroup*>(fPointer)) + (fGroupCount + fDataCount);
}

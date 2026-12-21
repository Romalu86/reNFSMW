#pragma once

// Reconstructed PC tag utilities. Original free-function names are unconfirmed;

inline unsigned int ComposeDataGroupTag(unsigned int tag, unsigned int index)
{
    if (index == ~0u)
        return tag;
    return (tag & 0xFFFF0000u) | index;
}

inline unsigned int ExtractDataGroupIndex(unsigned int tag)
{
    return tag & 0xFFFFu;
}

inline unsigned int ExtractDataGroupType(unsigned int tag)
{
    return (tag & 0xFFFF2020u) | 0x2020u;
}

// Original inline source path is independently present in PS2 N_SOL records.
inline bool UData::IsIndexed() const { return fIndexed != 0; } // PC 005C7680
inline bool UData::IsConst() const { return fAllocated == 0; } // PC 005C7690
inline unsigned int UData::Tag() const { return fTag; } // PC 005C76A0
inline unsigned int UData::Type() const // PC 005C76B0
{
    return fIndexed ? ((fTag & 0xFFFF2020u) | 0x2020u) : fTag;
}
inline unsigned int UData::Index() const { return fIndexed ? (fTag & 0xFFFFu) : ~0u; } // PC 005C76D0
inline unsigned int UData::DataSize() const { return fSize; } // PC 005C76F0
inline unsigned int UData::DataCount() const { return fCount; } // PC 005C7700
inline const void* UData::GetDataConst() const // PC 005C7710
{
    return fEmbedded ? reinterpret_cast<const char*>(this) + fOffset : fPointer;
}

inline bool UGroup::IsConst() const { return fAllocated == 0; } // PC 005C7730
inline unsigned int UGroup::Tag() const { return fTag; } // PC 005C7740
inline unsigned int UGroup::Type() const // PC 005C7750
{
    return fIndexed ? ((fTag & 0xFFFF2020u) | 0x2020u) : fTag;
}
inline unsigned int UGroup::Index() const { return fIndexed ? (fTag & 0xFFFFu) : ~0u; } // PC 005C7770
inline unsigned int UGroup::GroupCount() const { return fGroupCount; } // PC 005C7790
inline unsigned int UGroup::DataCount() const { return fDataCount; } // PC 005C77A0

inline const UGroup* UGroup::GroupBegin() const // PC 005CE920
{
    return fEmbedded ? this + fOffset : static_cast<const UGroup*>(fPointer);
}
inline const UGroup* UGroup::GroupEnd() const // PC 005CE930
{
    return (fEmbedded ? this + fOffset : static_cast<const UGroup*>(fPointer)) + fGroupCount;
}
inline const UData* UGroup::DataBegin() const // PC 005CE950
{
    return reinterpret_cast<const UData*>((fEmbedded ? this + fOffset : static_cast<const UGroup*>(fPointer)) + fGroupCount);
}
inline const UData* UGroup::DataEnd() const // PC 005CE970
{
    return reinterpret_cast<const UData*>(fEmbedded ? this + fOffset : static_cast<const UGroup*>(fPointer)) + (fGroupCount + fDataCount);
}

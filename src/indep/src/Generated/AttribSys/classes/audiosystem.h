#pragma once
#include "attribsys.h"
#include <cstddef>

namespace Attrib { namespace Gen {

class audiosystem : public Instance {
public:
    // Original four StringKey fields; PC path consumers corroborate all offsets.
    struct _LayoutStruct
    {
        StringKey CSIPath;
        StringKey BIGPath;
        StringKey IDXPath;
        StringKey EVTPath;
    };
    StringKey& BIGPath() const;
    // Original public declaration: FDR28 raw 0x01663280/0x0166328C.
    // Its source definition is still pending; no recovery credit is assigned.
    StringKey& CSIPath() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->CSIPath;
    }
    StringKey& EVTPath() const;
    StringKey& IDXPath() const;
    audiosystem(const audiosystem& nativeCopySource);
    audiosystem(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    // Original allocation declarations, FDR9/00A9D2B8. New has an own
    // header scope at AA4428 line18; delete has no independent own scope.
    // AA33E4 line19 belongs to the Collection constructor. Full native allocator
    // boundaries recovered in R26; exact source-body text remains unproved.
    static void* operator new(std::size_t);
    static void operator delete(void*, std::size_t);
    // PC 004ABD70.
    static unsigned int ClassKey() { return 0xD3C18F03u; }
    // PC 004ABD80; original own-header definition scope retained.
    StringKey& AEMS_EnvBanks() const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0x7E6BA5C8u, 0));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004ABDA0; original own-header definition scope retained.
    StringKey& AEMS_FEBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0x9849F8DFu, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004ABDC0; original own-header definition scope retained.
    StringKey& AEMS_MiscBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0xE48DF448u, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D28C0; original own-header definition scope retained.
    StringKey& AEMS_NOSBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0x8ACA07F9u, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004ABDE0; original own-header definition scope retained.
    StringKey& AEMS_RNBanks() const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0x0663AAF3u, 0));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D28E0; original own-header definition scope retained.
    StringKey& AEMS_SkidBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0xBD6F7135u, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004ABE00; original own-header definition scope retained.
    StringKey& AEMS_StitchBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0xEB1FD1BFu, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004ABE20; original own-header definition scope retained.
    StringKey& AEMS_WNBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0x916AA05Du, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004ABE40; original own-header definition scope retained.
    StringKey& EvtSys(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0x4166FA80u, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00564ED0; original own-header definition scope retained.
    RefSpec& LicensedMusic() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x5611DB83u, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004ABEC0; original own-header definition scope retained.
    RefSpec& Locales(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xC243117Cu, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006FE550; original own-header definition scope retained.
    RefSpec& nissfxstreams() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xE6E5C2A3u, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00564EF0; original own-header definition scope retained.
    RefSpec& PFMapping(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x737714DEu, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004ABCF0; original explicit collection constructor.
    audiosystem(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(64);
    }

    // PC 004B8A10; original explicit key constructor.
    audiosystem(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(64);
    }

    // PC 004ABD60; explicit original destructor calls the Instance base destructor.
    ~audiosystem() {}

    // PC 004ABE60.
    unsigned int Num_EvtSys() const { return Get(0x4166FA80u).GetLength(); }

    // PC 00564F10.
    unsigned int Num_PFMapping() const { return Get(0x737714DEu).GetLength(); }

};

static_assert(sizeof(audiosystem)==20,"native audiosystem allocation size");

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::audiosystem::audiosystem(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(64);
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::audiosystem::audiosystem(const audiosystem& nativeCopySource)
    : Instance(nativeCopySource)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(64);
}

// R24 native effect and original own header definition scope.
inline Attrib::StringKey& Attrib::Gen::audiosystem::BIGPath() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->BIGPath;
}

// R24 native effect and original own header definition scope.
inline Attrib::StringKey& Attrib::Gen::audiosystem::EVTPath() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->EVTPath;
}

// R24 native effect and original own header definition scope.
inline Attrib::StringKey& Attrib::Gen::audiosystem::IDXPath() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->IDXPath;
}


inline void* Attrib::Gen::audiosystem::operator new(std::size_t size)
{
    AllocationAccounting(static_cast<unsigned int>(size), true);
    return size > 0u ? AttribAlloc::Allocate(static_cast<unsigned int>(size), 0) : 0;
}


inline void Attrib::Gen::audiosystem::operator delete(void* memory, std::size_t size)
{
    AllocationAccounting(static_cast<unsigned int>(size), false);
    if (memory && size > 0u)
        AttribAlloc::Free(memory, static_cast<unsigned int>(size), 0);
}

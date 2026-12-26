#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"
#include <cstddef>

namespace Attrib { namespace Gen {

class audiosystem : public Instance {
public:

    struct _LayoutStruct
    {
        StringKey CSIPath;
        StringKey BIGPath;
        StringKey IDXPath;
        StringKey EVTPath;
    };
    StringKey& BIGPath() const;

    StringKey& CSIPath() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->CSIPath;
    }
    StringKey& EVTPath() const;
    StringKey& IDXPath() const;
    audiosystem(const audiosystem& nativeCopySource);
    audiosystem(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);

    static void* operator new(std::size_t size);
    static void operator delete(void* memory, std::size_t size);

    static unsigned int ClassKey() { return ATTR_CLASS_AUDIO_SYSTEM; }

    StringKey& AEMS_EnvBanks() const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_AEMS_ENV_BANKS, 0));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& AEMS_FEBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_AEMSFE_BANKS, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& AEMS_MiscBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_AEMS_MISC_BANKS, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& AEMS_NOSBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_AEMSNOS_BANKS, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& AEMS_RNBanks() const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_AEMSRN_BANKS, 0));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& AEMS_SkidBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_AEMS_SKID_BANKS, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& AEMS_StitchBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_AEMS_STITCH_BANKS, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& AEMS_WNBanks(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_AEMSWN_BANKS, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& EvtSys(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_EVT_SYS, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& LicensedMusic() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_LICENSED_MUSIC, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& Locales(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_LOCALES, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& nissfxstreams() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_NISSFX_STREAMS, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& PFMapping(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_PF_MAPPING, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    audiosystem(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(64);
    }

    audiosystem(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(64);
    }

    ~audiosystem() {}

    unsigned int Num_EvtSys() const { return Get(ATTR_KEY_EVT_SYS).GetLength(); }

    unsigned int Num_PFMapping() const { return Get(ATTR_KEY_PF_MAPPING).GetLength(); }

};

} }

inline Attrib::Gen::audiosystem::audiosystem(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(64);
}

inline Attrib::Gen::audiosystem::audiosystem(const audiosystem& nativeCopySource)
    : Instance(nativeCopySource)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(64);
}

inline Attrib::StringKey& Attrib::Gen::audiosystem::BIGPath() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->BIGPath;
}

inline Attrib::StringKey& Attrib::Gen::audiosystem::EVTPath() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->EVTPath;
}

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

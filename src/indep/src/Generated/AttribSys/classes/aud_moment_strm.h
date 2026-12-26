#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../eaxsound/EAXSoundTypes.h"
#include "../../../EAXSound/SND_GEN/NISAudio.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class aud_moment_strm : public Instance {
public:
    aud_moment_strm(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    struct _LayoutStruct { Csis::Type_SoundFX_Type stream; Csis::Type_SoundFX_Param param; eVOL_MOMENT VolSlot; signed char strmpriority; };
    aud_moment_strm(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner);
    ~aud_moment_strm();
    signed char& strmpriority() const;
    Csis::Type_SoundFX_Type& stream() const;

    static unsigned int ClassKey() { return ATTR_CLASS_AUDIO_MOMENT_STREAM; }

    bool& CanInterupt() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_CAN_INTERUPT, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& IsPositioned() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_IS_POSITIONED, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

};

} }

inline Attrib::Gen::aud_moment_strm::aud_moment_strm(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner)
    : Instance(FindCollection(ClassKey(),collectionKey),msgPort,owner)
{
    if (!mLayoutPtr) mLayoutPtr=DefaultDataArea(16);
}

inline Attrib::Gen::aud_moment_strm::~aud_moment_strm()
{

}

inline signed char& Attrib::Gen::aud_moment_strm::strmpriority() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->strmpriority;
}

inline Csis::Type_SoundFX_Type& Attrib::Gen::aud_moment_strm::stream() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->stream;
}

inline Attrib::Gen::aud_moment_strm::aud_moment_strm(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(16);
}

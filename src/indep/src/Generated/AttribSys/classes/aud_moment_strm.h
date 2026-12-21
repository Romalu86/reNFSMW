#pragma once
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
    // PC 004DD230.
    static unsigned int ClassKey() { return 0xD2410816u; }
    // PC 004DD240; original own-header definition scope retained.
    bool& CanInterupt() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xB34FC11Du, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004DD260; original own-header definition scope retained.
    bool& IsPositioned() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xC4E7F7C2u, 0));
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

// R24 native effect and original own header definition scope.
inline Attrib::Gen::aud_moment_strm::aud_moment_strm(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(16);
}

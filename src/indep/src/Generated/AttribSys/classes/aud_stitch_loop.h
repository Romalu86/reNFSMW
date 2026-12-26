#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../generated/attribsys/classes/audioimpact.h"

namespace Attrib { namespace Gen {

class aud_stitch_loop : public Instance {
public:
    aud_stitch_loop(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner);
    ~aud_stitch_loop();
    const int& overlap() const;
    const STICH_COLLISION_TYPE& stitch() const;

    static unsigned int ClassKey() { return ATTR_CLASS_AUDIO_STITCH_LOOP; }
};

} }

inline Attrib::Gen::aud_stitch_loop::aud_stitch_loop(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner)
    : Instance(FindCollection(ClassKey(), key), msgPort, owner)
{

}

inline Attrib::Gen::aud_stitch_loop::~aud_stitch_loop()
{

}

inline const STICH_COLLISION_TYPE& Attrib::Gen::aud_stitch_loop::stitch() const
{
    const void* data = GetAttributePointer(ATTR_KEY_STITCH, 0);
    if (!data) data = Attrib::DefaultDataArea(4);
    return *static_cast<const STICH_COLLISION_TYPE*>(data);
}

inline const int& Attrib::Gen::aud_stitch_loop::overlap() const
{
    const void* data = GetAttributePointer(ATTR_KEY_OVERLAP, 0);
    if (!data) data = Attrib::DefaultDataArea(4);
    return *static_cast<const int*>(data);
}

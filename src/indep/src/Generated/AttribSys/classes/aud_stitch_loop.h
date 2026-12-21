#pragma once
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../generated/attribsys/classes/audioimpact.h"

namespace Attrib { namespace Gen {

class aud_stitch_loop : public Instance {
public:
    aud_stitch_loop(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner);
    ~aud_stitch_loop();
    const int& overlap() const;
    const STICH_COLLISION_TYPE& stitch() const;
    // PC 004B0BC0.
    static unsigned int ClassKey() { return 0x3473EDCDu; }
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
    const void* data = GetAttributePointer(0x1553CD23u, 0);
    if (!data) data = Attrib::DefaultDataArea(4);
    return *static_cast<const STICH_COLLISION_TYPE*>(data);
}


inline const int& Attrib::Gen::aud_stitch_loop::overlap() const
{
    const void* data = GetAttributePointer(0xAD8C27F5u, 0);
    if (!data) data = Attrib::DefaultDataArea(4);
    return *static_cast<const int*>(data);
}

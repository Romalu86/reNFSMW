#pragma once
#include "../../../../tools/attribsys/runtime/attribsys.h"

namespace Attrib { namespace Gen {

class world : public Instance {
public:
    ~world();
    // Original world.h line23; PC in WWorld construction, no layout allocation.
    world(unsigned int key,unsigned int msg_port,UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(),key),msg_port,owner) {}
    // PC 00762F10.
    static unsigned int ClassKey() { return 0x6D90DA55u; }
};

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::world::~world()
{

}

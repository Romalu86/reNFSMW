#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../../tools/attribsys/runtime/attribsys.h"

namespace Attrib { namespace Gen {

class world : public Instance {
public:
    ~world();

    world(unsigned int key,unsigned int msg_port,UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(),key),msg_port,owner) {}

    static unsigned int ClassKey() { return ATTR_CLASS_WORLD; }
};

} }

inline Attrib::Gen::world::~world()
{

}

#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {

class presetride : public Instance {
public:
    // PC 0056EA00.
    static unsigned int ClassKey() { return 0x27E73952u; }
    presetride(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner);
    ~presetride();
};

} }

inline Attrib::Gen::presetride::presetride(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner)
    : Instance(FindCollection(ClassKey(), key), msgPort, owner) {}

inline Attrib::Gen::presetride::~presetride() {}

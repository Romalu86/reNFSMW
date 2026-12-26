#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class presetride : public Instance {
public:

    static unsigned int ClassKey() { return ATTR_CLASS_PRESET_RIDE; }
    presetride(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner);
    ~presetride();
};

} }

inline Attrib::Gen::presetride::presetride(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner)
    : Instance(FindCollection(ClassKey(), key), msgPort, owner) {}

inline Attrib::Gen::presetride::~presetride() {}

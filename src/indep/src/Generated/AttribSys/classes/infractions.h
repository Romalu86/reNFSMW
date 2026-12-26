#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class infractions : public Instance {
public:

    static unsigned int ClassKey() { return ATTR_CLASS_INFRACTIONS; }
    infractions(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner);
    ~infractions();
    struct _LayoutStruct { unsigned int amount; };
    unsigned int& amount() const;
};

} }

inline Attrib::Gen::infractions::infractions(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner)
    : Instance(FindCollection(ClassKey(), key), msgPort, owner)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(sizeof(_LayoutStruct));
}

inline Attrib::Gen::infractions::~infractions() {}

inline unsigned int& Attrib::Gen::infractions::amount() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->amount;
}

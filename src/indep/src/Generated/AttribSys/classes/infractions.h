#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {

class infractions : public Instance {
public:
    // PC 0056EBA0.
    static unsigned int ClassKey() { return 0x2870DE90u; }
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

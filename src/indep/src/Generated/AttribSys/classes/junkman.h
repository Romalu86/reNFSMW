#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {
class junkman : public Instance
{
public:
    // PC 0066B820; original explicit ref constructor.
    junkman(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {}

    // PC 0066B840; explicit original destructor calls the Instance base destructor.
    ~junkman() {}

};
} }

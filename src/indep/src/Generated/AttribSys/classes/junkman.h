#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {
class junkman : public Instance
{
public:

    junkman(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {}

    ~junkman() {}

};
} }

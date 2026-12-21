#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {
class audioscrape : public Instance
{
public:
    ~audioscrape();
    audioscrape(const Instance& nativeInstance);
    // PC 004AAE50; original own-header definition scope retained.
    StringKey& CSIS_EFFECT() const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0xBEC30F42u, 0));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

};
} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::audioscrape::audioscrape(const Instance& nativeInstance)
    : Instance(nativeInstance)
{

}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::audioscrape::~audioscrape()
{

}

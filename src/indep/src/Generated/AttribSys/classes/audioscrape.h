#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {
class audioscrape : public Instance
{
public:
    ~audioscrape();
    audioscrape(const Instance& nativeInstance);

    StringKey& CSIS_EFFECT() const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_CSIS_EFFECT, 0));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

};
} }

inline Attrib::Gen::audioscrape::audioscrape(const Instance& nativeInstance)
    : Instance(nativeInstance)
{

}

inline Attrib::Gen::audioscrape::~audioscrape()
{

}

#pragma once
#include "attribsys.h"

namespace Attrib { namespace Gen {

class fecooling : public Instance {
public:
    // PC 0056EA20.
    static unsigned int ClassKey() { return 0x5D417978u; }
    fecooling(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner);
    ~fecooling();
    float& NewBodyKit() const;
    float& NewDecal() const;
    float& NewHood() const;
    float& NewNumbers() const;
    float& NewPaint() const;
    float& NewRim() const;
    float& NewRimPaint() const;
    float& NewRoofScoop() const;
    float& NewSpoiler() const;
    float& NewVinyl() const;
    float& NewWindowTint() const;
};

} }

inline Attrib::Gen::fecooling::fecooling(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner)
    : Instance(FindCollection(ClassKey(), key), msgPort, owner) {}

inline Attrib::Gen::fecooling::~fecooling() {}

inline float& Attrib::Gen::fecooling::NewBodyKit() const
{
    float* value = static_cast<float*>(GetAttributePointer(0xE52D0FB6u, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewDecal() const
{
    float* value = static_cast<float*>(GetAttributePointer(0x1F71A77Cu, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewHood() const
{
    float* value = static_cast<float*>(GetAttributePointer(0x678A0C91u, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewNumbers() const
{
    float* value = static_cast<float*>(GetAttributePointer(0xA9EF0056u, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewPaint() const
{
    float* value = static_cast<float*>(GetAttributePointer(0x072CA287u, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewRim() const
{
    float* value = static_cast<float*>(GetAttributePointer(0x4192719Au, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewRimPaint() const
{
    float* value = static_cast<float*>(GetAttributePointer(0xA27DE5FFu, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewRoofScoop() const
{
    float* value = static_cast<float*>(GetAttributePointer(0xF8BE97EFu, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewSpoiler() const
{
    float* value = static_cast<float*>(GetAttributePointer(0xE5D29656u, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewVinyl() const
{
    float* value = static_cast<float*>(GetAttributePointer(0x55B9418Bu, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewWindowTint() const
{
    float* value = static_cast<float*>(GetAttributePointer(0x550807A7u, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

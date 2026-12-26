#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class fecooling : public Instance {
public:

    static unsigned int ClassKey() { return ATTR_CLASS_FE_COOLING; }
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
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_BODY_KIT, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewDecal() const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_DECAL, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewHood() const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_HOOD, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewNumbers() const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_NUMBERS, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewPaint() const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_PAINT, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewRim() const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_RIM, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewRimPaint() const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_RIM_PAINT, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewRoofScoop() const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_ROOF_SCOOP, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewSpoiler() const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_SPOILER, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewVinyl() const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_VINYL, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::fecooling::NewWindowTint() const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_NEW_WINDOW_TINT, 0));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

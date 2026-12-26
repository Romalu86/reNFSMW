#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {

class milestonetypes : public Instance {
public:
    ~milestonetypes();
    struct _LayoutStruct
    {
        const char* CollectionName;
        int MilestoneType;
    };
    const int& MilestoneType() const;
    const bool& ResetWhenPursuitStarts() const;
    milestonetypes(unsigned int key, unsigned int flags, UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(), key), flags, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(8);
    }
    const char* const& CollectionName() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->CollectionName;
    }
    const int& LocalizationTag() const
    {
        const int* value = static_cast<const int*>(GetAttributePointer(ATTR_KEY_LOCALIZATION_TAG, 0));
        if (!value)
            value = static_cast<const int*>(DefaultDataArea(4));
        return *value;
    }

    static unsigned int ClassKey() { return GAMEPLAY_ATTRIBUTE_KEY_MILESTONE_TYPES; }
};

} }

inline const int& Attrib::Gen::milestonetypes::MilestoneType() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->MilestoneType;
}

inline const bool& Attrib::Gen::milestonetypes::ResetWhenPursuitStarts() const
{
    const bool* value = static_cast<const bool*>(GetAttributePointer(ATTR_KEY_RESET_WHEN_PURSUIT_STARTS, 0));
    if (!value) value = static_cast<const bool*>(DefaultDataArea(1));
    return *value;
}

inline Attrib::Gen::milestonetypes::~milestonetypes()
{

}

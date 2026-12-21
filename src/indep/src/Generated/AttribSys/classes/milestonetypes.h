#pragma once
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
        const int* value = static_cast<const int*>(GetAttributePointer(0xDB89AB5Cu, 0));
        if (!value)
            value = static_cast<const int*>(DefaultDataArea(4));
        return *value;
    }
    // PC 005DA810.
    static unsigned int ClassKey() { return 0xE4C3D904u; }
};

} }


inline const int& Attrib::Gen::milestonetypes::MilestoneType() const
{
    return static_cast<const _LayoutStruct*>(mLayoutPtr)->MilestoneType;
}


inline const bool& Attrib::Gen::milestonetypes::ResetWhenPursuitStarts() const
{
    const bool* value = static_cast<const bool*>(GetAttributePointer(0xAB4A196Fu, 0));
    if (!value) value = static_cast<const bool*>(DefaultDataArea(1));
    return *value;
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::milestonetypes::~milestonetypes()
{

}

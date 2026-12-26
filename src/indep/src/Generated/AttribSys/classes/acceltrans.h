#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"

namespace Attrib { namespace Gen {
class acceltrans : public Instance
{
public:
    void ChangeWithDefault(const RefSpec& refspec);
    struct _LayoutStruct
    {
        unsigned int AccelFromIdle_PEAK_T;
        unsigned int AccelFromIdle_RESUME_T;
        unsigned int AccelFromIdle_PEAK_RPM;
        float AccelFromIdle_PEAK_VOL;
    };

    unsigned int& AccelFromIdle_INTERUPT_T() const
    {
        unsigned int* value = static_cast<unsigned int*>(GetAttributePointer(ATTR_KEY_ACCEL_FROM_IDLE_INTERUPT_T, 0));
        if (!value)
            value = static_cast<unsigned int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int& AccelFromIdle_PEAK_RPM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelFromIdle_PEAK_RPM; }

    float& AccelFromIdle_PEAK_VOL() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelFromIdle_PEAK_VOL; }

    unsigned int& AccelFromIdle_RESUME_T() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelFromIdle_RESUME_T; }

    acceltrans(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(16);
    }

    ~acceltrans() {}

    unsigned int& AccelFromIdle_PEAK_T() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelFromIdle_PEAK_T; }

};
} }

inline void Attrib::Gen::acceltrans::ChangeWithDefault(const RefSpec& refspec)
{
    Instance::ChangeWithDefault(refspec);
}

#pragma once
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
    // PC 004AD370; original own-header definition scope retained.
    unsigned int& AccelFromIdle_INTERUPT_T() const
    {
        unsigned int* value = static_cast<unsigned int*>(GetAttributePointer(0x49FB8CE5u, 0));
        if (!value)
            value = static_cast<unsigned int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AD390: named layout field +0x8.
    unsigned int& AccelFromIdle_PEAK_RPM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelFromIdle_PEAK_RPM; }

    // PC 004AD3B0: named layout field +0xC.
    float& AccelFromIdle_PEAK_VOL() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelFromIdle_PEAK_VOL; }

    // PC 004AD3C0: named layout field +0x4.
    unsigned int& AccelFromIdle_RESUME_T() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelFromIdle_RESUME_T; }

    // PC 004D5910; original explicit collection constructor.
    acceltrans(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(16);
    }

    // PC 004D5980; explicit original destructor calls the Instance base destructor.
    ~acceltrans() {}

    // PC 004AD3A0: named layout field +0x0.
    unsigned int& AccelFromIdle_PEAK_T() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->AccelFromIdle_PEAK_T; }

};
} }

// PC 004E5065; R24 independent native audit in evidence.
inline void Attrib::Gen::acceltrans::ChangeWithDefault(const RefSpec& refspec)
{
    Instance::ChangeWithDefault(refspec);
}

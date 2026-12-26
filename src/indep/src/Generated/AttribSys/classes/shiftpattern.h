#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

struct stShiftPair;

namespace Attrib { namespace Gen {
class shiftpattern : public Instance
{
public:

    unsigned int& Down_Engaging_Rise_RPM() const;
    unsigned int& Up_Engaging_Attack_T() const;

    void ChangeWithDefault(const RefSpec& refspec);
    struct _LayoutStruct
    {
        StringKey BankName;
        float Down_Shift_Sound_Delay;
        float Up_Engaging_Attack_Vol;
        unsigned int LFO_RPM_Amp;
        unsigned int LFO_Vol_Amp;
        unsigned int Down_Engaging_Rise_T;
        unsigned int Up_Engaging_Attack_T;
        unsigned int LFO_RPM_Decay_Time;
        float Down_Reattach_Scale;
        unsigned int Down_Engaging_Fall_T;
        float Up_Shift_Sound_Delay;
        unsigned int Up_Vol_Shift;
        unsigned int Down_Disengage_Fall_T;
        unsigned int LFO_Vol_Freq;
        unsigned int Down_Disengage_Fall_RPM;
        unsigned int Down_Vol_Shift;
        unsigned int Down_Engaging_Rise_RPM;
        unsigned int LFO_RPM_Freq;
        unsigned int LFO_Vol_Decay_Time;
    };
    unsigned int& LFO_Vol_Freq() const;

    unsigned int& Down_Disengage_Fall_T() const;

    unsigned int& Down_Engaging_Fall_RPM() const
    {
        unsigned int* value = static_cast<unsigned int*>(GetAttributePointer(ATTR_KEY_DOWN_ENGAGING_FALL_RPM, 0));
        if (!value)
            value = static_cast<unsigned int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    stShiftPair& Up_DisengageFall(unsigned int index) const
    {
        stShiftPair* value = static_cast<stShiftPair*>(GetAttributePointer(ATTR_KEY_UP_DISENGAGE_FALL, index));
        if (!value)
            value = static_cast<stShiftPair*>(DefaultDataArea(4));
        return *value;
    }

    UMath::Matrix4& Up_DisengageFall_Curve(unsigned int index) const
    {
        UMath::Matrix4* value = static_cast<UMath::Matrix4*>(GetAttributePointer(ATTR_KEY_UP_DISENGAGE_FALL_CURVE, index));
        if (!value)
            value = static_cast<UMath::Matrix4*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    stShiftPair& Up_Engage() const
    {
        stShiftPair* value = static_cast<stShiftPair*>(GetAttributePointer(ATTR_KEY_UP_ENGAGE, 0));
        if (!value)
            value = static_cast<stShiftPair*>(DefaultDataArea(4));
        return *value;
    }

    UMath::Matrix4& Up_Engage_Curve() const
    {
        UMath::Matrix4* value = static_cast<UMath::Matrix4*>(GetAttributePointer(ATTR_KEY_UP_ENGAGE_CURVE, 0));
        if (!value)
            value = static_cast<UMath::Matrix4*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int& Down_Disengage_Fall_RPM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Disengage_Fall_RPM; }

    unsigned int& Down_Engaging_Fall_T() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Engaging_Fall_T; }

    unsigned int& Down_Engaging_Rise_T() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Engaging_Rise_T; }

    float& Down_Reattach_Scale() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Reattach_Scale; }

    float& Down_Shift_Sound_Delay() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Shift_Sound_Delay; }

    unsigned int& LFO_RPM_Amp() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_RPM_Amp; }

    unsigned int& LFO_RPM_Decay_Time() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_RPM_Decay_Time; }

    unsigned int& LFO_RPM_Freq() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_RPM_Freq; }

    unsigned int& LFO_Vol_Amp() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_Vol_Amp; }

    unsigned int& LFO_Vol_Decay_Time() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_Vol_Decay_Time; }

    float& Up_Engaging_Attack_Vol() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Up_Engaging_Attack_Vol; }

    float& Up_Shift_Sound_Delay() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Up_Shift_Sound_Delay; }

    shiftpattern(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(88);
    }

    ~shiftpattern() {}

    unsigned int Num_Up_DisengageFall() const { return Get(ATTR_KEY_UP_DISENGAGE_FALL).GetLength(); }

    StringKey& BankName() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BankName; }

    unsigned int& Down_Vol_Shift() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Vol_Shift; }

    unsigned int& Up_Vol_Shift() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Up_Vol_Shift; }

};
} }

inline void Attrib::Gen::shiftpattern::ChangeWithDefault(const RefSpec& refspec)
{
    Instance::ChangeWithDefault(refspec);
}

inline unsigned int& Attrib::Gen::shiftpattern::Down_Disengage_Fall_T() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Disengage_Fall_T;
}

inline unsigned int& Attrib::Gen::shiftpattern::Down_Engaging_Rise_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Engaging_Rise_RPM;
}

inline unsigned int& Attrib::Gen::shiftpattern::LFO_Vol_Freq() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_Vol_Freq;
}

inline unsigned int& Attrib::Gen::shiftpattern::Up_Engaging_Attack_T() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Up_Engaging_Attack_T;
}

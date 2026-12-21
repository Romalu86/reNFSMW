#pragma once
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

// Original global record, used only by reference; declaration-owner placement pending.
struct stShiftPair;

namespace Attrib { namespace Gen {
class shiftpattern : public Instance
{
public:
    // Provisional native address-return boundaries; original names and return types unconfirmed.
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
    unsigned int& LFO_Vol_Freq() const; // Original declaration only.
    // Original declaration, FDR9/0x00A9EA04. The independent own definition
    // scope is not yet established; native consumer reads layout field +0x3C.
    unsigned int& Down_Disengage_Fall_T() const;
    // PC 004AD190; original own-header definition scope retained.
    unsigned int& Down_Engaging_Fall_RPM() const
    {
        unsigned int* value = static_cast<unsigned int*>(GetAttributePointer(0x3E1A0DB6u, 0));
        if (!value)
            value = static_cast<unsigned int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AD260; original own-header definition scope retained.
    stShiftPair& Up_DisengageFall(unsigned int index) const
    {
        stShiftPair* value = static_cast<stShiftPair*>(GetAttributePointer(0xF2D90101u, index));
        if (!value)
            value = static_cast<stShiftPair*>(DefaultDataArea(4));
        return *value;
    }

    // PC 004AD2E0; original own-header definition scope retained.
    UMath::Matrix4& Up_DisengageFall_Curve(unsigned int index) const
    {
        UMath::Matrix4* value = static_cast<UMath::Matrix4*>(GetAttributePointer(0xF040E6B0u, index));
        if (!value)
            value = static_cast<UMath::Matrix4*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AD300; original own-header definition scope retained.
    stShiftPair& Up_Engage() const
    {
        stShiftPair* value = static_cast<stShiftPair*>(GetAttributePointer(0xCB89B8C8u, 0));
        if (!value)
            value = static_cast<stShiftPair*>(DefaultDataArea(4));
        return *value;
    }

    // PC 004AD320; original own-header definition scope retained.
    UMath::Matrix4& Up_Engage_Curve() const
    {
        UMath::Matrix4* value = static_cast<UMath::Matrix4*>(GetAttributePointer(0x68DA6275u, 0));
        if (!value)
            value = static_cast<UMath::Matrix4*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AD170: named layout field +0x44.
    unsigned int& Down_Disengage_Fall_RPM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Disengage_Fall_RPM; }

    // PC 004AD1B0: named layout field +0x30.
    unsigned int& Down_Engaging_Fall_T() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Engaging_Fall_T; }

    // PC 004AD1D0: named layout field +0x20.
    unsigned int& Down_Engaging_Rise_T() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Engaging_Rise_T; }

    // PC 004AD1E0: named layout field +0x2C.
    float& Down_Reattach_Scale() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Reattach_Scale; }

    // PC 004AD1F0: named layout field +0x10.
    float& Down_Shift_Sound_Delay() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Shift_Sound_Delay; }

    // PC 004AD200: named layout field +0x18.
    unsigned int& LFO_RPM_Amp() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_RPM_Amp; }

    // PC 004AD210: named layout field +0x28.
    unsigned int& LFO_RPM_Decay_Time() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_RPM_Decay_Time; }

    // PC 004AD220: named layout field +0x50.
    unsigned int& LFO_RPM_Freq() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_RPM_Freq; }

    // PC 004AD230: named layout field +0x1C.
    unsigned int& LFO_Vol_Amp() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_Vol_Amp; }

    // PC 004AD240: named layout field +0x54.
    unsigned int& LFO_Vol_Decay_Time() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_Vol_Decay_Time; }

    // PC 004AD350: named layout field +0x14.
    float& Up_Engaging_Attack_Vol() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Up_Engaging_Attack_Vol; }

    // PC 004AD360: named layout field +0x34.
    float& Up_Shift_Sound_Delay() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Up_Shift_Sound_Delay; }

    // PC 004D5730; original explicit collection constructor.
    shiftpattern(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(88);
    }

    // PC 004D57A0; explicit original destructor calls the Instance base destructor.
    ~shiftpattern() {}

    // PC 004AD280.
    unsigned int Num_Up_DisengageFall() const { return Get(0xF2D90101u).GetLength(); }

    // PC 004D57C0: named layout field +0x0.
    StringKey& BankName() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->BankName; }

    // PC 004D57D0: named layout field +0x48.
    unsigned int& Down_Vol_Shift() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Vol_Shift; }

    // PC 004D57E0: named layout field +0x38.
    unsigned int& Up_Vol_Shift() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Up_Vol_Shift; }

};
} }

// PC 004E5127; R24 independent native audit in evidence.
inline void Attrib::Gen::shiftpattern::ChangeWithDefault(const RefSpec& refspec)
{
    Instance::ChangeWithDefault(refspec);
}

// R25 complete PC reconstruction; see lane/evidence audit.
inline unsigned int& Attrib::Gen::shiftpattern::Down_Disengage_Fall_T() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Disengage_Fall_T;
}

// R25 complete PC reconstruction; see lane/evidence audit.
inline unsigned int& Attrib::Gen::shiftpattern::Down_Engaging_Rise_RPM() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Down_Engaging_Rise_RPM;
}

// R25 complete PC reconstruction; see lane/evidence audit.
inline unsigned int& Attrib::Gen::shiftpattern::LFO_Vol_Freq() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->LFO_Vol_Freq;
}

// R25 complete PC reconstruction; see lane/evidence audit.
inline unsigned int& Attrib::Gen::shiftpattern::Up_Engaging_Attack_T() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->Up_Engaging_Attack_T;
}

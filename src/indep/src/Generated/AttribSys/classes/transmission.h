#pragma once
#include "attribsys.h"
#include "../../../misc/mwattribusertypes.h"

namespace Attrib { namespace Gen {

class transmission : public Instance {
public:
    struct _LayoutStruct
    {
        Private _Array_GEAR_RATIO;
        float GEAR_RATIO[9];
        Private _Array_DIFFERENTIAL;
        float DIFFERENTIAL[3];
        Private _Array_GEAR_EFFICIENCY;
        float GEAR_EFFICIENCY[9];
        float TORQUE_CONVERTER;
        float TORQUE_SPLIT;
        float CLUTCH_SLIP;
        float OPTIMAL_SHIFT;
        float SHIFT_SPEED;
        float FINAL_GEAR;
    };
    // PC 0068B070.
    static unsigned int ClassKey() { return 0x07A7A3E5u; }
    // PC 006967C0.
    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }
    // PC 0068B060.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 00668D10: named layout field +0x80.
    float& FINAL_GEAR() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->FINAL_GEAR; }

    // PC 0068B0D0: named layout field +0x7C.
    float& SHIFT_SPEED() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SHIFT_SPEED; }

    // PC 00668D80: named layout field +0x6C.
    float& TORQUE_CONVERTER() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->TORQUE_CONVERTER; }

    // PC 0068B0E0: named layout field +0x70.
    float& TORQUE_SPLIT() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->TORQUE_SPLIT; }
    // Native inline006AFE32..006AFE3B; original generated accessor declaration.
    float& CLUTCH_SLIP() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->CLUTCH_SLIP; }
    float& OPTIMAL_SHIFT() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->OPTIMAL_SHIFT;
    }

    // PC 0068B090; original checked layout-array access.
    float& DIFFERENTIAL(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_DIFFERENTIAL.GetLength())
            return layout->DIFFERENTIAL[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->DIFFERENTIAL[0])));
    }

    // PC 00668D20; original checked layout-array access.
    float& GEAR_EFFICIENCY(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_GEAR_EFFICIENCY.GetLength())
            return layout->GEAR_EFFICIENCY[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->GEAR_EFFICIENCY[0])));
    }

    // PC 00668D50; original checked layout-array access.
    float& GEAR_RATIO(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_GEAR_RATIO.GetLength())
            return layout->GEAR_RATIO[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->GEAR_RATIO[0])));
    }

    // PC 004AB5D0; original explicit ref constructor.
    transmission(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(132);
    }

    // PC 00696740; original explicit key constructor.
    transmission(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(132);
    }

    // PC 004AB640; explicit original destructor calls the Instance base destructor.
    ~transmission() {}

    // PC004AB650.
    unsigned int Num_GEAR_RATIO() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->_Array_GEAR_RATIO.GetLength(); }

};

} }

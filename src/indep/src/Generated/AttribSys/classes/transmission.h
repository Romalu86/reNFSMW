#pragma once
#include "../../../Identifiers/Vehicles.hpp"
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

    static unsigned int ClassKey() { return PART_UPGRADE_KEY_TRANSMISSION; }

    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }

    void Change(const Collection *collection) { Instance::Change(collection); }

    float& FINAL_GEAR() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->FINAL_GEAR; }

    float& SHIFT_SPEED() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->SHIFT_SPEED; }

    float& TORQUE_CONVERTER() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->TORQUE_CONVERTER; }

    float& TORQUE_SPLIT() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->TORQUE_SPLIT; }

    float& CLUTCH_SLIP() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->CLUTCH_SLIP; }
    float& OPTIMAL_SHIFT() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->OPTIMAL_SHIFT;
    }

    float& DIFFERENTIAL(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_DIFFERENTIAL.GetLength())
            return layout->DIFFERENTIAL[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->DIFFERENTIAL[0])));
    }

    float& GEAR_EFFICIENCY(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_GEAR_EFFICIENCY.GetLength())
            return layout->GEAR_EFFICIENCY[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->GEAR_EFFICIENCY[0])));
    }

    float& GEAR_RATIO(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_GEAR_RATIO.GetLength())
            return layout->GEAR_RATIO[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->GEAR_RATIO[0])));
    }

    transmission(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(132);
    }

    transmission(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(132);
    }

    ~transmission() {}

    unsigned int Num_GEAR_RATIO() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->_Array_GEAR_RATIO.GetLength(); }

};

} }

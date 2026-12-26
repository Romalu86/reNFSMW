#pragma once
#include "../../../Identifiers/Vehicles.hpp"
#include "attribsys.h"
#include "../../../misc/mwattribusertypes.h"

namespace Attrib { namespace Gen {

class engine : public Instance {
public:
    struct _LayoutStruct
    {
        Private _Array_TORQUE;
        float TORQUE[9];
        Private _Array_SPEED_LIMITER;
        float SPEED_LIMITER[2];
        Private _Array_ENGINE_BRAKING;
        float ENGINE_BRAKING[3];
        float FLYWHEEL_MASS;
        float MAX_RPM;
        float RED_LINE;
        float IDLE;
    };

    static unsigned int ClassKey() { return PART_UPGRADE_KEY_ENGINE; }

    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }

    void Change(const Collection *collection) { Instance::Change(collection); }

    float& FLYWHEEL_MASS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->FLYWHEEL_MASS; }

    float& IDLE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->IDLE; }

    float& MAX_RPM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->MAX_RPM; }

    float& RED_LINE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RED_LINE; }

    float& ENGINE_BRAKING(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_ENGINE_BRAKING.GetLength())
            return layout->ENGINE_BRAKING[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->ENGINE_BRAKING[0])));
    }

    float& SPEED_LIMITER(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_SPEED_LIMITER.GetLength())
            return layout->SPEED_LIMITER[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->SPEED_LIMITER[0])));
    }

    float& TORQUE(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_TORQUE.GetLength())
            return layout->TORQUE[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->TORQUE[0])));
    }

    unsigned int Num_ENGINE_BRAKING() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->_Array_ENGINE_BRAKING.GetLength(); }

    unsigned int Num_TORQUE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->_Array_TORQUE.GetLength(); }

    engine(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(96);
    }

    engine(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(96);
    }

    ~engine() {}

};

} }

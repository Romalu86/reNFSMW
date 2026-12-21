#pragma once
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
    // PC 0068B010.
    static unsigned int ClassKey() { return 0xF1F5FBC7u; }
    // PC 00696710.
    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }
    // PC 0068B000.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 00668C90: named layout field +0x50.
    float& FLYWHEEL_MASS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->FLYWHEEL_MASS; }

    // PC 004AB340: named layout field +0x5C.
    float& IDLE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->IDLE; }

    // PC 004AB350: named layout field +0x54.
    float& MAX_RPM() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->MAX_RPM; }

    // PC 004AB360: named layout field +0x58.
    float& RED_LINE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RED_LINE; }

    // PC 0068B020; original checked layout-array access.
    float& ENGINE_BRAKING(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_ENGINE_BRAKING.GetLength())
            return layout->ENGINE_BRAKING[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->ENGINE_BRAKING[0])));
    }

    // PC 00668CA0; original checked layout-array access.
    float& SPEED_LIMITER(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_SPEED_LIMITER.GetLength())
            return layout->SPEED_LIMITER[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->SPEED_LIMITER[0])));
    }

    // PC 00668CD0; original checked layout-array access.
    float& TORQUE(unsigned int index) const
    {
        _LayoutStruct* layout = static_cast<_LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_TORQUE.GetLength())
            return layout->TORQUE[index];
        return *static_cast<float*>(DefaultDataArea(sizeof(layout->TORQUE[0])));
    }

    // PC 0068B050.
    unsigned int Num_ENGINE_BRAKING() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->_Array_ENGINE_BRAKING.GetLength(); }

    // PC 00668D00.
    unsigned int Num_TORQUE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->_Array_TORQUE.GetLength(); }

    // PC 004AB2C0; original explicit ref constructor.
    engine(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(96);
    }

    // PC 00696690; original explicit key constructor.
    engine(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(96);
    }

    // PC 004AB330; explicit original destructor calls the Instance base destructor.
    ~engine() {}

};

} }

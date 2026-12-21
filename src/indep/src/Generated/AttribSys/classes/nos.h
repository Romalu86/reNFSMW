#pragma once
#include "attribsys.h"
#include "../../../misc/mwattribusertypes.h"

namespace Attrib { namespace Gen {

class nos : public Instance {
public:
    struct _LayoutStruct
    {
        float NOS_DISENGAGE;
        float TORQUE_BOOST;
        float FLOW_RATE;
        float RECHARGE_MIN;
        float NOS_CAPACITY;
        float RECHARGE_MAX;
        float RECHARGE_MAX_SPEED;
        float RECHARGE_MIN_SPEED;
    };
    // R26: complete inlined original generated field accessor.
    float& RECHARGE_MAX() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RECHARGE_MAX; }

    // R26: complete inlined original generated field accessor.
    float& RECHARGE_MAX_SPEED() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RECHARGE_MAX_SPEED; }

    // PC 0068B1B0.
    static unsigned int ClassKey() { return 0xB1669F64u; }
    // PC 00696920.
    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }
    // PC 0068B1A0.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC 0066BA30: named layout field +0x8.
    float& FLOW_RATE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->FLOW_RATE; }

    // PC 0066BA40: named layout field +0x10.
    float& NOS_CAPACITY() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->NOS_CAPACITY; }

    // PC 0068B1C0: named layout field +0x0.
    float& NOS_DISENGAGE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->NOS_DISENGAGE; }

    // PC 0068B1F0: named layout field +0xC.
    float& RECHARGE_MIN() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RECHARGE_MIN; }

    // PC 0068B200: named layout field +0x1C.
    float& RECHARGE_MIN_SPEED() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RECHARGE_MIN_SPEED; }

    // PC 0066BA50: named layout field +0x4.
    float& TORQUE_BOOST() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->TORQUE_BOOST; }

    // PC 00407630; original explicit ref constructor.
    nos(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(32);
    }

    // PC 006968A0; original explicit key constructor.
    nos(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(32);
    }

    // PC 004076A0; explicit original destructor calls the Instance base destructor.
    ~nos() {}

};

} }

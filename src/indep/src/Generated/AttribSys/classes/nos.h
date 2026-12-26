#pragma once
#include "../../../Identifiers/Vehicles.hpp"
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

    float& RECHARGE_MAX() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RECHARGE_MAX; }

    float& RECHARGE_MAX_SPEED() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RECHARGE_MAX_SPEED; }

    static unsigned int ClassKey() { return PART_UPGRADE_KEY_NOS; }

    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }

    void Change(const Collection *collection) { Instance::Change(collection); }

    float& FLOW_RATE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->FLOW_RATE; }

    float& NOS_CAPACITY() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->NOS_CAPACITY; }

    float& NOS_DISENGAGE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->NOS_DISENGAGE; }

    float& RECHARGE_MIN() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RECHARGE_MIN; }

    float& RECHARGE_MIN_SPEED() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->RECHARGE_MIN_SPEED; }

    float& TORQUE_BOOST() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->TORQUE_BOOST; }

    nos(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(32);
    }

    nos(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(32);
    }

    ~nos() {}

};

} }

#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"
#include "../../../EAXSound/CARSFX/SFXObj_EnumAttributes.hpp"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class smackable : public Instance {
public:
    bool& IsWooshable() const;
    eDRIVE_BY_TYPE& WooshType() const;
    smackable(const Instance& nativeInstance);
    const Instance& GetBase() const;

    smackable(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner);
    struct _LayoutStruct
    {
        StringKey EventSequencer;
        const char* CollectionName;
        float MASS;
        float DETACH_FORCE;
        bool NO_CAR_EFFECT;

        bool mNativeIsWooshable;
    };

    static unsigned int ClassKey() { return WORLD_ATTRIBUTE_KEY_SMACKABLE; }

    bool& AI_AVOIDABLE() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_AI_AVOIDABLE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& ALLOW_OFF_WORLD() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_ALLOW_OFF_WORLD, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& AUTO_SIMPLIFY() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_AUTO_SIMPLIFY, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& BEHAVIORS(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_BEHAVIORS, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& CAMERA_AVOIDABLE() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_CAMERA_AVOIDABLE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& CAN_SIMPLIFY() const
    {
        int* value = static_cast<int*>(GetAttributePointer(ATTR_KEY_CAN_SIMPLIFY, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int& COST_TO_STATE() const
    {
        unsigned int* value = static_cast<unsigned int*>(GetAttributePointer(ATTR_KEY_COST_TO_STATE, 0));
        if (!value)
            value = static_cast<unsigned int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& DROPOUT(unsigned int index) const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_DROPOUT, index));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& ExplosionEffect() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_EXPLOSION_EFFECT, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& KILL_OFF_SCREEN() const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_KILL_OFF_SCREEN, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& no_trigger() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_NO_TRIGGER, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& SimplePhysics() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_SIMPLE_PHYSICS, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& start_sequencer() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_START_SEQUENCER, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_BEHAVIORS() const { return Get(ATTR_KEY_BEHAVIORS).GetLength(); }

    const char*& CollectionName() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->CollectionName; }

    float& DETACH_FORCE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DETACH_FORCE; }

    StringKey& EventSequencer() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->EventSequencer; }

    float& MASS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->MASS; }

    bool& NO_CAR_EFFECT() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->NO_CAR_EFFECT; }

    bool MOMENT(UMath::Vector3& result) const
    {
        const UMath::Vector3* value = static_cast<const UMath::Vector3*>(GetAttributePointer(ATTR_KEY_MOMENT, 0));
        if (value)
        {
            result = *value;
            return true;
        }
        return false;
    }

    smackable(const smackable& from) : Instance(from)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(32);
    }

    smackable(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(32);
    }

    ~smackable() {}

};

} }

inline Attrib::Gen::smackable::smackable(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeCollection, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(32);
}

inline const Attrib::Instance& Attrib::Gen::smackable::GetBase() const
{
    return *this;
}

inline Attrib::Gen::smackable::smackable(const Instance& nativeInstance)
    : Instance(nativeInstance)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(32);
}

inline bool& Attrib::Gen::smackable::IsWooshable() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->mNativeIsWooshable;
}

inline eDRIVE_BY_TYPE& Attrib::Gen::smackable::WooshType() const
{
    eDRIVE_BY_TYPE* nativeValue = static_cast<eDRIVE_BY_TYPE*>(GetAttributePointer(ATTR_KEY_WOOSH_TYPE, 0));
    if (!nativeValue) nativeValue = static_cast<eDRIVE_BY_TYPE*>(DefaultDataArea(4));
    return *nativeValue;
}

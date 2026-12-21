#pragma once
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
    // Original collection-pointer overload: FDR24 type record 0x0148A018.
    smackable(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner);
    struct _LayoutStruct
    {
        StringKey EventSequencer;
        const char* CollectionName;
        float MASS;
        float DETACH_FORCE;
        bool NO_CAR_EFFECT;
        // Actual native byte+0x1D; temporary field spelling, not padding.
        bool mNativeIsWooshable;
    };
    // PC 00669980.
    static unsigned int ClassKey() { return 0xCE70D7DBu; }
    // PC 00669990; original own-header definition scope retained.
    bool& AI_AVOIDABLE() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x6E4DE905u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006699B0; original own-header definition scope retained.
    bool& ALLOW_OFF_WORLD() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xBEE139F1u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006699D0; original own-header definition scope retained.
    float& AUTO_SIMPLIFY() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xB5C0DAC8u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006699F0; original own-header definition scope retained.
    StringKey& BEHAVIORS(unsigned int index) const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0xDA5F19F9u, index));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00669A70; original own-header definition scope retained.
    bool& CAMERA_AVOIDABLE() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xE9D83D0Cu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00669A90; original own-header definition scope retained.
    int& CAN_SIMPLIFY() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xD1D3909Au, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00407D30; original own-header definition scope retained.
    unsigned int& COST_TO_STATE() const
    {
        unsigned int* value = static_cast<unsigned int*>(GetAttributePointer(0x6DB7D192u, 0));
        if (!value)
            value = static_cast<unsigned int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00669AD0; original own-header definition scope retained.
    float& DROPOUT(unsigned int index) const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x44F1273Bu, index));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00669B00; original own-header definition scope retained.
    float& ExplosionEffect() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0x360552DAu, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00669B20; original own-header definition scope retained.
    float& KILL_OFF_SCREEN() const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xC141F7F8u, 0));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00669B80; original own-header definition scope retained.
    bool& no_trigger() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x73C58CBFu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00669BA0; original own-header definition scope retained.
    bool& SimplePhysics() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xEE0011E3u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00669BC0; original own-header definition scope retained.
    bool& start_sequencer() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x5739788Bu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00669A10.
    unsigned int Num_BEHAVIORS() const { return Get(0xDA5F19F9u).GetLength(); }

    // PC 00669AB0: named layout field +0x10.
    const char*& CollectionName() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->CollectionName; }

    // PC 00669AC0: named layout field +0x18.
    float& DETACH_FORCE() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->DETACH_FORCE; }

    // PC 00669AF0: named layout field +0x0.
    StringKey& EventSequencer() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->EventSequencer; }

    // PC 00669B40: named layout field +0x14.
    float& MASS() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->MASS; }

    // PC 0068CA20: named layout field +0x1C.
    bool& NO_CAR_EFFECT() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->NO_CAR_EFFECT; }

    // PC00669B50; exact original output-reference overload.
    bool MOMENT(UMath::Vector3& result) const
    {
        const UMath::Vector3* value = static_cast<const UMath::Vector3*>(GetAttributePointer(0xFB19212Fu, 0));
        if (value)
        {
            result = *value;
            return true;
        }
        return false;
    }

    // PC 00407CC0; original explicit copy constructor.
    smackable(const smackable& from) : Instance(from)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(32);
    }

    // PC 006708B0; original explicit key constructor.
    smackable(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(32);
    }

    // PC 00407D20; explicit original destructor calls the Instance base destructor.
    ~smackable() {}

};

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::smackable::smackable(const Collection* nativeCollection, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeCollection, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(32);
}

// R24 native effect and original own header definition scope.
inline const Attrib::Instance& Attrib::Gen::smackable::GetBase() const
{
    return *this;
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::smackable::smackable(const Instance& nativeInstance)
    : Instance(nativeInstance)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(32);
}

// R24 native effect and original own header definition scope.
inline bool& Attrib::Gen::smackable::IsWooshable() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->mNativeIsWooshable;
}

// R24 native effect and original own header definition scope.
inline eDRIVE_BY_TYPE& Attrib::Gen::smackable::WooshType() const
{
    eDRIVE_BY_TYPE* nativeValue = static_cast<eDRIVE_BY_TYPE*>(GetAttributePointer(0x7E744600u, 0));
    if (!nativeValue) nativeValue = static_cast<eDRIVE_BY_TYPE*>(DefaultDataArea(4));
    return *nativeValue;
}

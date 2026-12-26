#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../Identifiers/Vehicles.hpp"
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"
#include "../../../EAXSound/CARSFX/SFXObj_EnumAttributes.hpp"
struct UpgradeSpecs;
namespace Csis { enum Type_car_type; }

namespace Attrib { namespace Gen {

class pvehicle : public Instance {
public:
    int& induction_upgrades() const;
    int& transmission_upgrades() const;

    pvehicle& operator=(const pvehicle& rhs);
    const Instance& GetBase() const
    {
        return *this;
    }
    const char*& DefaultPresetRide() const;
    int& engine_upgrades() const;
    float& MASS() const;
    UMath::Vector4& TENSOR_SCALE() const;

    struct _LayoutStruct
    {
        UMath::Vector4 TENSOR_SCALE;
        StringKey MODEL;
        const char* DefaultPresetRide;
        const char* CollectionName;
        int engine_upgrades;
        int transmission_upgrades;
        int nos_upgrades;
        int brakes_upgrades;
        float MASS;
        int tires_upgrades;
        Csis::Type_car_type VerbalType;
        int induction_upgrades;
        int chassis_upgrades;
        unsigned char HornType;
        unsigned char TrafficEngType;
    };
    Attrib::RefSpec& OnTireBlow() const;
    unsigned int GenerateUniqueKey(const char* nativeText, bool nativeRegisterName) const;
    Csis::Type_car_type& VerbalType() const;

    unsigned char& TrafficEngType() const;
    unsigned char& HornType() const;
    const eDRIVE_BY_TYPE& WooshType() const;
    void Change(const Collection* c);

    StringKey& MODEL() const;
    const char*& CollectionName() const;
    pvehicle& operator=(const Instance& rhs);

    static unsigned int ClassKey() { return WORLD_ATTRIBUTE_KEY_PHYSICS_VEHICLE; }

    void ChangeWithDefault(unsigned int collectionkey) { Instance::Change(FindCollectionWithDefault(ClassKey(), collectionkey)); }

    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }

    bool Modify(unsigned int dynamicCollectionKey, unsigned int spaceForAdditionalAttributes) { return ModifyInternal(ClassKey(), dynamicCollectionKey, LocalAttribCount() + spaceForAdditionalAttributes); }

    RefSpec& aivehicle() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_AI_VEHICLE, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& brakes(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(PART_UPGRADE_KEY_BRAKES, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& chassis(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(PART_UPGRADE_KEY_CHASSIS, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& CLASS() const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_CLASS_NAME, 0));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& engine(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(PART_UPGRADE_KEY_ENGINE, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& engine_current() const
    {
        int* value = static_cast<int*>(GetAttributePointer(PART_UPGRADE_KEY_ENGINE_CURRENT, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& engineaudio(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_CLASS_ENGINE_AUDIO, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    StringKey& EventSequencer() const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(ATTR_KEY_EVENT_SEQUENCER, 0));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& frontend() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_CLASS_FRONTEND, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    float& HandlingRating(unsigned int index) const
    {
        float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_HANDLING_RATING, index));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& induction(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(PART_UPGRADE_KEY_INDUCTION, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& induction_current() const
    {
        int* value = static_cast<int*>(GetAttributePointer(PART_UPGRADE_KEY_INDUCTION_CURRENT, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& junkman() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_JUNKMAN, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& junkman_current() const
    {
        int* value = static_cast<int*>(GetAttributePointer(PART_UPGRADE_KEY_JUNKMAN_CURRENT, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& nos(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(PART_UPGRADE_KEY_NOS, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& PlayerUsable() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_PLAYER_USABLE, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& RandomOpponent() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_RANDOM_OPPONENT, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& rigidbodyspecs() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_RIGID_BODY_SPECS, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    UpgradeSpecs& ShiftSND(unsigned int index) const
    {
        UpgradeSpecs* value = static_cast<UpgradeSpecs*>(GetAttributePointer(ATTR_KEY_SHIFT_SND, index));
        if (!value)
            value = static_cast<UpgradeSpecs*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& tires(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(PART_UPGRADE_KEY_TIRES, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& Trailer() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(ATTR_KEY_TRAILER, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    RefSpec& transmission(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(PART_UPGRADE_KEY_TRANSMISSION, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    int& transmission_current() const
    {
        int* value = static_cast<int*>(GetAttributePointer(PART_UPGRADE_KEY_TRANSMISSION_CURRENT, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    bool& TruckSndFX() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(ATTR_KEY_TRUCK_SND_FX, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    UpgradeSpecs& TurboSND(unsigned int index) const
    {
        UpgradeSpecs* value = static_cast<UpgradeSpecs*>(GetAttributePointer(ATTR_KEY_TURBO_SND, index));
        if (!value)
            value = static_cast<UpgradeSpecs*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    unsigned int Num_engineaudio() const { return Get(ATTR_CLASS_ENGINE_AUDIO).GetLength(); }

    unsigned int Num_ShiftSND() const { return Get(ATTR_KEY_SHIFT_SND).GetLength(); }

    unsigned int Num_TurboSND() const { return Get(ATTR_KEY_TURBO_SND).GetLength(); }

    pvehicle(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    pvehicle(const pvehicle& from) : Instance(from)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    pvehicle(const Instance& from) : Instance(from)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    pvehicle(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    pvehicle(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    ~pvehicle() {}

};

} }

inline Attrib::Gen::pvehicle& Attrib::Gen::pvehicle::operator=(const Instance& rhs)
{
    Instance::operator=(rhs);
    return *this;
}

inline unsigned int Attrib::Gen::pvehicle::GenerateUniqueKey(const char* nativeText, bool nativeRegisterName) const
{
    return GUKeyInternal(ClassKey(), nativeText, nativeRegisterName);
}

inline void Attrib::Gen::pvehicle::Change(const Collection* c)
{
    Instance::Change(c);
}

inline const eDRIVE_BY_TYPE& Attrib::Gen::pvehicle::WooshType() const
{
    const eDRIVE_BY_TYPE* nativeValue = static_cast<const eDRIVE_BY_TYPE*>(GetAttributePointer(ATTR_KEY_WOOSH_TYPE, 0));
    if (!nativeValue) nativeValue = static_cast<const eDRIVE_BY_TYPE*>(DefaultDataArea(4));
    return *nativeValue;
}

inline Attrib::RefSpec& Attrib::Gen::pvehicle::OnTireBlow() const
{
    Attrib::RefSpec* nativeValue = static_cast<Attrib::RefSpec*>(GetAttributePointer(ATTR_KEY_ON_TIRE_BLOW, 0));
    if (!nativeValue) nativeValue = static_cast<Attrib::RefSpec*>(DefaultDataArea(sizeof(Attrib::RefSpec)));
    return *nativeValue;
}

inline const char*& Attrib::Gen::pvehicle::CollectionName() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->CollectionName;
}

inline Csis::Type_car_type& Attrib::Gen::pvehicle::VerbalType() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->VerbalType;
}

inline Attrib::StringKey& Attrib::Gen::pvehicle::MODEL() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->MODEL;
}

inline float& Attrib::Gen::pvehicle::MASS() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->MASS;
}

inline UMath::Vector4& Attrib::Gen::pvehicle::TENSOR_SCALE() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->TENSOR_SCALE;
}

inline int& Attrib::Gen::pvehicle::engine_upgrades() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->engine_upgrades;
}

inline const char*& Attrib::Gen::pvehicle::DefaultPresetRide() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DefaultPresetRide;
}

inline Attrib::Gen::pvehicle& Attrib::Gen::pvehicle::operator=(const pvehicle& rhs)
{
    return operator=(rhs.GetBase());
}

inline unsigned char& Attrib::Gen::pvehicle::HornType() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->HornType;
}

inline int& Attrib::Gen::pvehicle::induction_upgrades() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->induction_upgrades;
}

inline unsigned char& Attrib::Gen::pvehicle::TrafficEngType() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->TrafficEngType;
}

inline int& Attrib::Gen::pvehicle::transmission_upgrades() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->transmission_upgrades;
}

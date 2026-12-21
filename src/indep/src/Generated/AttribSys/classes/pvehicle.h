#pragma once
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
    // Original named storage; PC getters confirm the fields and offsets used
    // below, including the byte-sized HornType and TrafficEngType tail.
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
    // Original mutable attribute references used by TrafficFX.
    unsigned char& TrafficEngType() const;
    unsigned char& HornType() const;
    const eDRIVE_BY_TYPE& WooshType() const;
    void Change(const Collection* c);
    // Original declarations consumed by FECarRecord; full layout remains pending.
    StringKey& MODEL() const;
    const char*& CollectionName() const;
    pvehicle& operator=(const Instance& rhs);
    // PC 004D21B0.
    static unsigned int ClassKey() { return 0x4A97EC8Fu; }
    // PC 00703FD0.
    void ChangeWithDefault(unsigned int key) { Instance::Change(FindCollectionWithDefault(ClassKey(), key)); }
    // PC 006962F0.
    void Change(unsigned int collectionkey) { Instance::Change(FindCollection(ClassKey(), collectionkey)); }
    // PC 0066FBB0.
    bool Modify(unsigned int dynamicCollectionKey, unsigned int spaceForAdditionalAttributes) { return ModifyInternal(ClassKey(), dynamicCollectionKey, LocalAttribCount() + spaceForAdditionalAttributes); }
    // PC 00403CA0; original own-header definition scope retained.
    RefSpec& aivehicle() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x22515733u, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00668240; original own-header definition scope retained.
    RefSpec& brakes(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x36350867u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403CC0; original own-header definition scope retained.
    RefSpec& chassis(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xAFA210F0u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00668260; original own-header definition scope retained.
    StringKey& CLASS() const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0x0EF6DDF2u, 0));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AB230; original own-header definition scope retained.
    RefSpec& engine(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xF1F5FBC7u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AB250; original own-header definition scope retained.
    int& engine_current() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xB12CCB69u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D21D0; original own-header definition scope retained.
    RefSpec& engineaudio(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x50EAB0E6u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00668290; original own-header definition scope retained.
    StringKey& EventSequencer() const
    {
        StringKey* value = static_cast<StringKey*>(GetAttributePointer(0x5AAB860Fu, 0));
        if (!value)
            value = static_cast<StringKey*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00564DF0; original own-header definition scope retained.
    RefSpec& frontend() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x85885722u, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006682B0; original own-header definition scope retained.
    float& HandlingRating(unsigned int index) const
    {
        float* value = static_cast<float*>(GetAttributePointer(0xAACBE2E7u, index));
        if (!value)
            value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006682D0; original own-header definition scope retained.
    RefSpec& induction(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xC92A0142u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D2260; original own-header definition scope retained.
    int& induction_current() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x7F440672u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 006682F0; original own-header definition scope retained.
    RefSpec& junkman() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x171737E9u, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00668310; original own-header definition scope retained.
    int& junkman_current() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0xCDC136E8u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403CF0; original own-header definition scope retained.
    RefSpec& nos(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xB1669F64u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00564E40; original own-header definition scope retained.
    bool& PlayerUsable() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xF099B6ACu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00604160; original own-header definition scope retained.
    bool& RandomOpponent() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0x6DF0ABFEu, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403D10; original own-header definition scope retained.
    RefSpec& rigidbodyspecs() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x7C90BB38u, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D2290; original own-header definition scope retained.
    UpgradeSpecs& ShiftSND(unsigned int index) const
    {
        UpgradeSpecs* value = static_cast<UpgradeSpecs*>(GetAttributePointer(0x8AE8BEE0u, index));
        if (!value)
            value = static_cast<UpgradeSpecs*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00403D30; original own-header definition scope retained.
    RefSpec& tires(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0xBD38D1CAu, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 00668340; original own-header definition scope retained.
    RefSpec& Trailer() const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x9A5537FEu, 0));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AB280; original own-header definition scope retained.
    RefSpec& transmission(unsigned int index) const
    {
        RefSpec* value = static_cast<RefSpec*>(GetAttributePointer(0x07A7A3E5u, index));
        if (!value)
            value = static_cast<RefSpec*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D2320; original own-header definition scope retained.
    int& transmission_current() const
    {
        int* value = static_cast<int*>(GetAttributePointer(0x170D5554u, 0));
        if (!value)
            value = static_cast<int*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004AB2A0; original own-header definition scope retained.
    bool& TruckSndFX() const
    {
        bool* value = static_cast<bool*>(GetAttributePointer(0xEACB7696u, 0));
        if (!value)
            value = static_cast<bool*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D2350; original own-header definition scope retained.
    UpgradeSpecs& TurboSND(unsigned int index) const
    {
        UpgradeSpecs* value = static_cast<UpgradeSpecs*>(GetAttributePointer(0x0E9BFB66u, index));
        if (!value)
            value = static_cast<UpgradeSpecs*>(DefaultDataArea(sizeof(*value)));
        return *value;
    }

    // PC 004D21F0.
    unsigned int Num_engineaudio() const { return Get(0x50EAB0E6u).GetLength(); }

    // PC 004D22B0.
    unsigned int Num_ShiftSND() const { return Get(0x8AE8BEE0u).GetLength(); }

    // PC 004D2370.
    unsigned int Num_TurboSND() const { return Get(0x0E9BFB66u).GetLength(); }

    // PC 004AB1C0; original explicit collection constructor.
    pvehicle(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(collection, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    // PC 00403C30; original explicit copy constructor.
    pvehicle(const pvehicle& from) : Instance(from)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    // PC 0068A6D0; original explicit instance constructor.
    pvehicle(const Instance& from) : Instance(from)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    // PC 00564D80; original explicit ref constructor.
    pvehicle(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(reference, msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    // PC 004E4EA0; original explicit key constructor.
    pvehicle(unsigned int collectionKey, unsigned int msgPort, UTL::COM::IUnknown* owner) : Instance(FindCollection(ClassKey(), collectionKey), msgPort, owner)
    {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(80);
    }

    // PC 00403C90; explicit original destructor calls the Instance base destructor.
    ~pvehicle() {}

};

} }

// PC 0067F918; R24 independent native audit in evidence.
inline Attrib::Gen::pvehicle& Attrib::Gen::pvehicle::operator=(const Instance& rhs)
{
    Instance::operator=(rhs);
    return *this;
}

// R24 native effect and original own header definition scope.
inline unsigned int Attrib::Gen::pvehicle::GenerateUniqueKey(const char* nativeText, bool nativeRegisterName) const
{
    return GUKeyInternal(ClassKey(), nativeText, nativeRegisterName);
}

// PC 00705181; R24 independent native audit in evidence.
inline void Attrib::Gen::pvehicle::Change(const Collection* c)
{
    Instance::Change(c);
}

// R24 native effect and original own header definition scope.
inline const eDRIVE_BY_TYPE& Attrib::Gen::pvehicle::WooshType() const
{
    const eDRIVE_BY_TYPE* nativeValue = static_cast<const eDRIVE_BY_TYPE*>(GetAttributePointer(0x7E744600u, 0));
    if (!nativeValue) nativeValue = static_cast<const eDRIVE_BY_TYPE*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline Attrib::RefSpec& Attrib::Gen::pvehicle::OnTireBlow() const
{
    Attrib::RefSpec* nativeValue = static_cast<Attrib::RefSpec*>(GetAttributePointer(0xD42E792Fu, 0));
    if (!nativeValue) nativeValue = static_cast<Attrib::RefSpec*>(DefaultDataArea(sizeof(Attrib::RefSpec)));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline const char*& Attrib::Gen::pvehicle::CollectionName() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->CollectionName;
}

// R24 native effect and original own header definition scope.
inline Csis::Type_car_type& Attrib::Gen::pvehicle::VerbalType() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->VerbalType;
}

// R24 native effect and original own header definition scope.
inline Attrib::StringKey& Attrib::Gen::pvehicle::MODEL() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->MODEL;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::pvehicle::MASS() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->MASS;
}

// Native00685308..00685315; original generated member declaration0136A9D8.
inline UMath::Vector4& Attrib::Gen::pvehicle::TENSOR_SCALE() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->TENSOR_SCALE;
}

// R24 native effect and original own header definition scope.
inline int& Attrib::Gen::pvehicle::engine_upgrades() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->engine_upgrades;
}

// R24 native effect and original own header definition scope.
inline const char*& Attrib::Gen::pvehicle::DefaultPresetRide() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->DefaultPresetRide;
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::pvehicle& Attrib::Gen::pvehicle::operator=(const pvehicle& rhs)
{
    return operator=(rhs.GetBase());
}

// PC layout address 0x4c; original typed getter.
inline unsigned char& Attrib::Gen::pvehicle::HornType() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->HornType;
}

// PC layout address 0x44; original typed getter.
inline int& Attrib::Gen::pvehicle::induction_upgrades() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->induction_upgrades;
}

// PC layout address 0x4d; original typed getter.
inline unsigned char& Attrib::Gen::pvehicle::TrafficEngType() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->TrafficEngType;
}

// PC layout address 0x2c; original typed getter.
inline int& Attrib::Gen::pvehicle::transmission_upgrades() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->transmission_upgrades;
}

#if defined(_M_IX86) || defined(__i386__)
static_assert(offsetof(Attrib::Gen::pvehicle::_LayoutStruct, transmission_upgrades) == 0x2C, "pvehicle transmission upgrades offset");
static_assert(offsetof(Attrib::Gen::pvehicle::_LayoutStruct, induction_upgrades) == 0x44, "pvehicle induction upgrades offset");
static_assert(offsetof(Attrib::Gen::pvehicle::_LayoutStruct, HornType) == 0x4C, "pvehicle horn type offset");
static_assert(offsetof(Attrib::Gen::pvehicle::_LayoutStruct, TrafficEngType) == 0x4D, "pvehicle traffic engine type offset");
static_assert(sizeof(Attrib::Gen::pvehicle::_LayoutStruct) == 80, "pvehicle native layout size");
#endif

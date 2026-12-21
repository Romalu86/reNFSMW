#pragma once
#include "attribsys.h"
#include "../../../misc/mwattribusertypes.h"

struct type_bStringHash;

namespace Attrib { namespace Gen {

class frontend : public Instance {
public:
    RefSpec& cam_angle() const;
    eUnlockableEntity& feCarPartName() const;
    FECarPartInfo& feCarPartInfo(unsigned int nativeIndex) const;
    unsigned int Num_feCarPartInfo() const;
    // PC 005112E0.
    static unsigned int ClassKey() { return 0x85885722u; }
    struct _LayoutStruct
    {
        RefSpec cam_angle, default_car;
        const char* CollectionName;
        float cam_damping, cam_anim_speed, cam_fov, cam_blur;
        float cam_lookat_x, cam_lookat_y, cam_lookat_z;
        unsigned int region;
        float cam_orbit_vertical;
        unsigned int manufacturer;
        float cam_roll_angle;
        int cam_periods, Cost;
        float cam_orbit_radius, cam_orbit_horizontal;
        bool IsCustomizable;
        unsigned char UnlockedAt;
        bool cam_user_rotate;
    };
    frontend(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner);
    frontend(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    ~frontend();
    float& cam_anim_speed() const;
    float& cam_damping() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_damping;
    }
    float& cam_fov() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_fov;
    }
    float& cam_blur() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_blur;
    }
    bool& cam_user_rotate() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_user_rotate;
    }
    float& cam_lookat_x() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_lookat_x;
    }
    float& cam_lookat_y() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_lookat_y;
    }
    float& cam_lookat_z() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_lookat_z;
    }
    float& cam_orbit_horizontal() const;
    float& cam_orbit_radius() const;
    float& cam_orbit_vertical() const;
    float& cam_roll_angle() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_roll_angle;
    }
    int& cam_periods() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_periods;
    }
    int& Cost() const;
    unsigned int& region() const;
    unsigned int& manufacturer() const;
    bool& IsCustomizable() const;
    const char*& CollectionName() const
    {
        return static_cast<_LayoutStruct*>(mLayoutPtr)->CollectionName;
    }
    RefSpec& default_car() const;
    unsigned char& UnlockedAt() const;
    signed char& NameId(unsigned int index) const;
    float& RapSheetRanks(unsigned int index) const;
    unsigned int Num_RapSheetRanks() const;
    unsigned int& WarningLevel(unsigned int index) const;
    unsigned int Num_WarningLevel() const;
    type_bStringHash& p_transmission_4(unsigned int index) const;
    type_bStringHash& p_transmission_3(unsigned int index) const;
    type_bStringHash& p_transmission_2(unsigned int index) const;
    type_bStringHash& p_transmission_1(unsigned int index) const;
    type_bStringHash& p_tires_4(unsigned int index) const;
    type_bStringHash& p_tires_3(unsigned int index) const;
    type_bStringHash& p_tires_2(unsigned int index) const;
    type_bStringHash& p_tires_1(unsigned int index) const;
    type_bStringHash& p_suspension_4(unsigned int index) const;
    type_bStringHash& p_suspension_3(unsigned int index) const;
    type_bStringHash& p_suspension_2(unsigned int index) const;
    type_bStringHash& p_suspension_1(unsigned int index) const;
    type_bStringHash& p_nitrous_4(unsigned int index) const;
    type_bStringHash& p_nitrous_3(unsigned int index) const;
    type_bStringHash& p_nitrous_2(unsigned int index) const;
    type_bStringHash& p_nitrous_1(unsigned int index) const;
    type_bStringHash& p_induction_4(unsigned int index) const;
    type_bStringHash& p_induction_3(unsigned int index) const;
    type_bStringHash& p_induction_2(unsigned int index) const;
    type_bStringHash& p_induction_1(unsigned int index) const;
    type_bStringHash& p_engine_4(unsigned int index) const;
    type_bStringHash& p_engine_3(unsigned int index) const;
    type_bStringHash& p_engine_2(unsigned int index) const;
    type_bStringHash& p_engine_1(unsigned int index) const;
    type_bStringHash& p_brakes_4(unsigned int index) const;
    type_bStringHash& p_brakes_3(unsigned int index) const;
    type_bStringHash& p_brakes_2(unsigned int index) const;
    type_bStringHash& p_brakes_1(unsigned int index) const;
};

} }

inline Attrib::Gen::frontend::frontend(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner)
    : Instance(FindCollection(ClassKey(), key), msgPort, owner)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(sizeof(_LayoutStruct));
}

inline Attrib::Gen::frontend::~frontend() {}

inline int& Attrib::Gen::frontend::Cost() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->Cost; }

inline unsigned int& Attrib::Gen::frontend::region() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->region; }

inline unsigned int& Attrib::Gen::frontend::manufacturer() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->manufacturer; }

inline bool& Attrib::Gen::frontend::IsCustomizable() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->IsCustomizable; }

inline signed char& Attrib::Gen::frontend::NameId(unsigned int index) const
{
    signed char* value = static_cast<signed char*>(GetAttributePointer(0x2C3C7FEBu, index));
    if (!value) value = static_cast<signed char*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::frontend::RapSheetRanks(unsigned int index) const
{
    float* value = static_cast<float*>(GetAttributePointer(0xF9A7D5F7u, index));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline unsigned int& Attrib::Gen::frontend::WarningLevel(unsigned int index) const
{
    unsigned int* value = static_cast<unsigned int*>(GetAttributePointer(0xB54D4A41u, index));
    if (!value) value = static_cast<unsigned int*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline unsigned int Attrib::Gen::frontend::Num_RapSheetRanks() const { return Get(0xF9A7D5F7u).GetLength(); }

inline unsigned int Attrib::Gen::frontend::Num_WarningLevel() const { return Get(0xB54D4A41u).GetLength(); }

inline type_bStringHash& Attrib::Gen::frontend::p_brakes_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xE4AF1260u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_brakes_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x70B14851u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_brakes_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x8E8B78E1u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_brakes_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xB4DF5439u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_engine_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x512303AFu, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_engine_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xDB8A8A1Du, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_engine_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x4F56A655u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_engine_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x85AB21DAu, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_induction_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x0E141CDEu, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_induction_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x4D3B62F3u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_induction_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xEA7F3FE4u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_induction_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xB6BE1D52u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_nitrous_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x7F6E85A3u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_nitrous_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xD810D2DCu, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_nitrous_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xA459ECEFu, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_nitrous_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x8DA087A4u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_suspension_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x37EA2169u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_suspension_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xE5650914u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_suspension_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xE321687Du, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_suspension_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xFB1EF23Fu, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_tires_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xF0C7C400u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_tires_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x01E6DDF1u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_tires_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x92378A0Au, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_tires_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x16B700D6u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_transmission_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x1E823F0Bu, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_transmission_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0x79C8D7E9u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_transmission_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xA1B53A33u, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_transmission_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(0xF424C06Du, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline Attrib::RefSpec& Attrib::Gen::frontend::default_car() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->default_car; }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::frontend::frontend(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(92);
}

// R24 native effect and original own header definition scope.
inline Attrib::RefSpec& Attrib::Gen::frontend::cam_angle() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_angle;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::frontend::cam_anim_speed() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_anim_speed;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::frontend::cam_orbit_vertical() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_orbit_vertical;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::frontend::cam_orbit_horizontal() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_orbit_horizontal;
}

// R24 native effect and original own header definition scope.
inline float& Attrib::Gen::frontend::cam_orbit_radius() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_orbit_radius;
}

// R24 native effect and original own header definition scope.
inline unsigned char& Attrib::Gen::frontend::UnlockedAt() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->UnlockedAt;
}

// R24 native effect and original own header definition scope.
inline eUnlockableEntity& Attrib::Gen::frontend::feCarPartName() const
{
    eUnlockableEntity* nativeValue = static_cast<eUnlockableEntity*>(GetAttributePointer(0x3B874697u, 0));
    if (!nativeValue) nativeValue = static_cast<eUnlockableEntity*>(DefaultDataArea(4));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline FECarPartInfo& Attrib::Gen::frontend::feCarPartInfo(unsigned int nativeIndex) const
{
    FECarPartInfo* nativeValue = static_cast<FECarPartInfo*>(GetAttributePointer(0x1002EA65u, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<FECarPartInfo*>(DefaultDataArea(12));
    return *nativeValue;
}

// R24 native effect and original own header definition scope.
inline unsigned int Attrib::Gen::frontend::Num_feCarPartInfo() const
{
    return Get(0x1002EA65u).GetLength();
}

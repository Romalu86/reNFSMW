#pragma once
#include "../../../Identifiers/Attributes.hpp"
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

    static unsigned int ClassKey() { return ATTR_CLASS_FRONTEND; }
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
    signed char* value = static_cast<signed char*>(GetAttributePointer(ATTR_KEY_NAME_ID, index));
    if (!value) value = static_cast<signed char*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline float& Attrib::Gen::frontend::RapSheetRanks(unsigned int index) const
{
    float* value = static_cast<float*>(GetAttributePointer(ATTR_KEY_RAP_SHEET_RANKS, index));
    if (!value) value = static_cast<float*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline unsigned int& Attrib::Gen::frontend::WarningLevel(unsigned int index) const
{
    unsigned int* value = static_cast<unsigned int*>(GetAttributePointer(ATTR_KEY_WARNING_LEVEL, index));
    if (!value) value = static_cast<unsigned int*>(DefaultDataArea(sizeof(*value)));
    return *value;
}

inline unsigned int Attrib::Gen::frontend::Num_RapSheetRanks() const { return Get(ATTR_KEY_RAP_SHEET_RANKS).GetLength(); }

inline unsigned int Attrib::Gen::frontend::Num_WarningLevel() const { return Get(ATTR_KEY_WARNING_LEVEL).GetLength(); }

inline type_bStringHash& Attrib::Gen::frontend::p_brakes_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_BRAKES1, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_brakes_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_BRAKES2, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_brakes_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_BRAKES3, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_brakes_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_BRAKES4, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_engine_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_ENGINE1, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_engine_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_ENGINE2, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_engine_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_ENGINE3, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_engine_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_ENGINE4, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_induction_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_INDUCTION1, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_induction_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_INDUCTION2, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_induction_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_INDUCTION3, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_induction_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_INDUCTION4, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_nitrous_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_NITROUS1, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_nitrous_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_NITROUS2, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_nitrous_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_NITROUS3, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_nitrous_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_NITROUS4, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_suspension_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_SUSPENSION1, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_suspension_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_SUSPENSION2, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_suspension_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_SUSPENSION3, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_suspension_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_SUSPENSION4, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_tires_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_TIRES1, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_tires_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_TIRES2, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_tires_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_TIRES3, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_tires_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_TIRES4, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_transmission_1(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_TRANSMISSION1, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_transmission_2(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_TRANSMISSION2, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_transmission_3(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_TRANSMISSION3, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline type_bStringHash& Attrib::Gen::frontend::p_transmission_4(unsigned int index) const
{
    type_bStringHash* value = static_cast<type_bStringHash*>(GetAttributePointer(ATTR_KEY_P_TRANSMISSION4, index));
    if (!value) value = static_cast<type_bStringHash*>(DefaultDataArea(4));
    return *value;
}

inline Attrib::RefSpec& Attrib::Gen::frontend::default_car() const { return static_cast<_LayoutStruct*>(mLayoutPtr)->default_car; }

inline Attrib::Gen::frontend::frontend(const RefSpec& nativeReference, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(nativeReference, nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(92);
}

inline Attrib::RefSpec& Attrib::Gen::frontend::cam_angle() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_angle;
}

inline float& Attrib::Gen::frontend::cam_anim_speed() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_anim_speed;
}

inline float& Attrib::Gen::frontend::cam_orbit_vertical() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_orbit_vertical;
}

inline float& Attrib::Gen::frontend::cam_orbit_horizontal() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_orbit_horizontal;
}

inline float& Attrib::Gen::frontend::cam_orbit_radius() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->cam_orbit_radius;
}

inline unsigned char& Attrib::Gen::frontend::UnlockedAt() const
{
    return static_cast<_LayoutStruct*>(mLayoutPtr)->UnlockedAt;
}

inline eUnlockableEntity& Attrib::Gen::frontend::feCarPartName() const
{
    eUnlockableEntity* nativeValue = static_cast<eUnlockableEntity*>(GetAttributePointer(ATTR_KEY_FE_CAR_PART_NAME, 0));
    if (!nativeValue) nativeValue = static_cast<eUnlockableEntity*>(DefaultDataArea(4));
    return *nativeValue;
}

inline FECarPartInfo& Attrib::Gen::frontend::feCarPartInfo(unsigned int nativeIndex) const
{
    FECarPartInfo* nativeValue = static_cast<FECarPartInfo*>(GetAttributePointer(ATTR_KEY_FE_CAR_PART_INFO, nativeIndex));
    if (!nativeValue) nativeValue = static_cast<FECarPartInfo*>(DefaultDataArea(12));
    return *nativeValue;
}

inline unsigned int Attrib::Gen::frontend::Num_feCarPartInfo() const
{
    return Get(ATTR_KEY_FE_CAR_PART_INFO).GetLength();
}

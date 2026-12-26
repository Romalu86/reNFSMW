#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

struct CarBodyMotion { float DegPerG,MaxGs,DegPerSec; };

namespace Attrib { namespace Gen {

class ecar : public Instance {
public:
    ~ecar();

    struct _LayoutStruct
    {
        Private _Array_TireOffsets;
        char _Pad_TireOffsets[8];
        UMath::Vector4 TireOffsets[4];
        Private _Array_TireSkidWidthKitScale;
        UMath::Vector2 TireSkidWidthKitScale[7];
        Private _Array_SkidFX;
        float SkidFX[2];
        CarBodyMotion BodyRoll,BodySquat,BodyDive;
        Private _Array_SlipFX;
        float SlipFX[2];
        Private _Array_TireSkidWidth;
        float TireSkidWidth[4];
        const char* CollectionName;
        float CamberFront;
        float ReflectionOffset;
        float CamberRear,RideHeight;
        Private _Array_KitWheelOffsetRear;
        unsigned char KitWheelOffsetRear[6];
        Private _Array_KitWheelOffsetFront;
        unsigned char KitWheelOffsetFront[6];
        signed char WheelSpokeCount;
    };

    ecar(unsigned int key,unsigned int msg_port,UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(),key),msg_port,owner)
    {
        if (!mLayoutPtr) mLayoutPtr=Attrib::DefaultDataArea(288);
    }
    ecar(const Collection* collection,unsigned int msg_port,UTL::COM::IUnknown* owner)
        : Instance(collection,msg_port,owner)
    {
        if (!mLayoutPtr) mLayoutPtr=Attrib::DefaultDataArea(288);
    }

    const CarBodyMotion& BodyDive() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->BodyDive; }

    const CarBodyMotion& BodyRoll() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->BodyRoll; }

    const CarBodyMotion& BodySquat() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->BodySquat; }

    const float& CamberFront() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->CamberFront; }

    const RefSpec& DamageEffect() const
    {
        const RefSpec* value=static_cast<const RefSpec*>(GetAttributePointer(ATTR_KEY_DAMAGE_EFFECT,0));
        if (!value) value=static_cast<const RefSpec*>(Attrib::DefaultDataArea(12));
        return *value;
    }

    const RefSpec& DeathEffect() const
    {
        const RefSpec* value=static_cast<const RefSpec*>(GetAttributePointer(ATTR_KEY_DEATH_EFFECT,0));
        if (!value) value=static_cast<const RefSpec*>(Attrib::DefaultDataArea(12));
        return *value;
    }

    const RefSpec& EngineBlownEffect() const
    {
        const RefSpec* value=static_cast<const RefSpec*>(GetAttributePointer(ATTR_KEY_ENGINE_BLOWN_EFFECT,0));
        if (!value) value=static_cast<const RefSpec*>(Attrib::DefaultDataArea(12));
        return *value;
    }

    const float& EngineRev() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_ENGINE_REV,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& EngineRevAngle() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_ENGINE_REV_ANGLE,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& EngineRevSpeed() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_ENGINE_REV_SPEED,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& EngineVibrationFreq() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_ENGINE_VIBRATION_FREQ,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& EngineVibrationMax() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_ENGINE_VIBRATION_MAX,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& EngineVibrationMin() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_ENGINE_VIBRATION_MIN,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& ExtraPitch() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_EXTRA_PITCH,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& ExtraRearTireOffset() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_EXTRA_REAR_TIRE_OFFSET,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& FECompressions(unsigned int index) const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_FE_COMPRESSIONS,index));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const bool& IsSkinned() const
    {
        const bool* value=static_cast<const bool*>(GetAttributePointer(ATTR_KEY_IS_SKINNED,0));
        if (!value) value=static_cast<const bool*>(Attrib::DefaultDataArea(1));
        return *value;
    }

    const float& MaxTireSteer() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_MAX_TIRE_STEER,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const RefSpec& MissShiftEffect() const
    {
        const RefSpec* value=static_cast<const RefSpec*>(GetAttributePointer(ATTR_KEY_MISS_SHIFT_EFFECT,0));
        if (!value) value=static_cast<const RefSpec*>(Attrib::DefaultDataArea(12));
        return *value;
    }

    const RefSpec& NOSEffect() const
    {
        const RefSpec* value=static_cast<const RefSpec*>(GetAttributePointer(ATTR_KEY_NOS_EFFECT,0));
        if (!value) value=static_cast<const RefSpec*>(Attrib::DefaultDataArea(12));
        return *value;
    }

    const float& RoadNoise() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_ROAD_NOISE,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& ShiftAngle() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_SHIFT_ANGLE,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& ShiftSpeed() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_SHIFT_SPEED,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& SteerSpeed() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_STEER_SPEED,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& WheelHopScale() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_WHEEL_HOP_SCALE,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& WheelWell() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(ATTR_KEY_WHEEL_WELL,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }

    const float& SkidFX(unsigned int index) const
    {
        const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index<layout->_Array_SkidFX.GetLength()) return layout->SkidFX[index];
        return *static_cast<const float*>(Attrib::DefaultDataArea(sizeof(float)));
    }

    const float& SlipFX(unsigned int index) const
    {
        const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index<layout->_Array_SlipFX.GetLength()) return layout->SlipFX[index];
        return *static_cast<const float*>(Attrib::DefaultDataArea(sizeof(float)));
    }

    const UMath::Vector4& TireOffsets(unsigned int index) const
    {
        const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index<layout->_Array_TireOffsets.GetLength()) return layout->TireOffsets[index];
        return *static_cast<const UMath::Vector4*>(Attrib::DefaultDataArea(sizeof(UMath::Vector4)));
    }

    const float& TireSkidWidth(unsigned int index) const
    {
        const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index<layout->_Array_TireSkidWidth.GetLength()) return layout->TireSkidWidth[index];
        return *static_cast<const float*>(Attrib::DefaultDataArea(sizeof(float)));
    }

    const UMath::Vector2& TireSkidWidthKitScale(unsigned int index) const
    {
        const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index<layout->_Array_TireSkidWidthKitScale.GetLength()) return layout->TireSkidWidthKitScale[index];
        return *static_cast<const UMath::Vector2*>(Attrib::DefaultDataArea(sizeof(UMath::Vector2)));
    }

    bool TireOffsets(UMath::Vector4& value,unsigned int index) const
    {
        value=static_cast<const _LayoutStruct*>(GetLayoutPointer())->TireOffsets[index];
        return true;
    }

    static unsigned int ClassKey() { return ATTR_CLASS_E_CAR; }

    void ChangeWithDefault(unsigned int collectionkey) { Instance::Change(FindCollectionWithDefault(ClassKey(), collectionkey)); }

    void Change(const Collection *collection) { Instance::Change(collection); }

    const RefSpec& CameraInfo_Bumper() const {
        const void* value=GetAttributePointer(ATTR_KEY_CAMERA_INFO_BUMPER,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }

    const RefSpec& CameraInfo_Close() const {
        const void* value=GetAttributePointer(ATTR_KEY_CAMERA_INFO_CLOSE,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }

    const RefSpec& CameraInfo_Drift() const {
        const void* value=GetAttributePointer(ATTR_KEY_CAMERA_INFO_DRIFT,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }

    const RefSpec& CameraInfo_Far() const {
        const void* value=GetAttributePointer(ATTR_KEY_CAMERA_INFO_FAR,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }

    const RefSpec& CameraInfo_Hood() const {
        const void* value=GetAttributePointer(ATTR_KEY_CAMERA_INFO_HOOD,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }

    const RefSpec& CameraInfo_Pursuit() const {
        const void* value=GetAttributePointer(ATTR_KEY_CAMERA_INFO_PURSUIT,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }

    const RefSpec& CameraInfo_SuperFar() const {
        const void* value=GetAttributePointer(ATTR_KEY_CAMERA_INFO_SUPER_FAR,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }

    const unsigned char& KitWheelOffsetFront(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_KitWheelOffsetFront.GetLength())
            return layout->KitWheelOffsetFront[index];
        return *static_cast<const unsigned char*>(DefaultDataArea(1));
    }

    const unsigned char& KitWheelOffsetRear(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_KitWheelOffsetRear.GetLength())
            return layout->KitWheelOffsetRear[index];
        return *static_cast<const unsigned char*>(DefaultDataArea(1));
    }

    const signed char& WheelSpokeCount() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->WheelSpokeCount; }
};

} }

inline Attrib::Gen::ecar::~ecar()
{

}

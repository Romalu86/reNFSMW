#pragma once
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

// Original global type FDR30 017B5B90, PC size12. Its original declaration
// placement remains pending; this existing consumer needs the named type.
struct CarBodyMotion { float DegPerG,MaxGs,DegPerSec; };

namespace Attrib { namespace Gen {

class ecar : public Instance {
public:
    ~ecar();
    // PC layout288. Provisional PC-only field spellings are recorded in the
    // R20 temporary-name database; raw PS2 still proves the other named fields.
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
    // PC00470730 /007327E0: full constructors, PC default data allocation288.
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
    // PC00732850; original ecar.h line518.
    const CarBodyMotion& BodyDive() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->BodyDive; }
    // PC00732860; original ecar.h line523.
    const CarBodyMotion& BodyRoll() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->BodyRoll; }
    // PC00732870; original ecar.h line528.
    const CarBodyMotion& BodySquat() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->BodySquat; }
    // PC00732880; original ecar.h line533.
    const float& CamberFront() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->CamberFront; }
    // PC007328B0; original ecar.h line583.
    const RefSpec& DamageEffect() const
    {
        const RefSpec* value=static_cast<const RefSpec*>(GetAttributePointer(0x30B2997Bu,0));
        if (!value) value=static_cast<const RefSpec*>(Attrib::DefaultDataArea(12));
        return *value;
    }
    // PC007328D0; original ecar.h line588.
    const RefSpec& DeathEffect() const
    {
        const RefSpec* value=static_cast<const RefSpec*>(GetAttributePointer(0xF7B59FC7u,0));
        if (!value) value=static_cast<const RefSpec*>(Attrib::DefaultDataArea(12));
        return *value;
    }
    // PC007328F0; original ecar.h line593.
    const RefSpec& EngineBlownEffect() const
    {
        const RefSpec* value=static_cast<const RefSpec*>(GetAttributePointer(0xD9CCA9A3u,0));
        if (!value) value=static_cast<const RefSpec*>(Attrib::DefaultDataArea(12));
        return *value;
    }
    // PC00732910; original ecar.h line598.
    const float& EngineRev() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0x564773BEu,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732930; original ecar.h line603.
    const float& EngineRevAngle() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0xE2C63383u,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732950; original ecar.h line608.
    const float& EngineRevSpeed() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0xFAAD3E61u,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732970; original ecar.h line613.
    const float& EngineVibrationFreq() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0x80E657FFu,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732990; original ecar.h line618.
    const float& EngineVibrationMax() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0xF947FE58u,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC007329B0; original ecar.h line623.
    const float& EngineVibrationMin() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0xE91F59BDu,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC007329D0; original ecar.h line628.
    const float& ExtraPitch() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0xE95257C2u,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC007329F0; original ecar.h line633.
    const float& ExtraRearTireOffset() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0xB1304FDEu,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732A10; original ecar.h line638.
    const float& FECompressions(unsigned int index) const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0x8D5BEB72u,index));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732A30; original ecar.h line649.
    const bool& IsSkinned() const
    {
        const bool* value=static_cast<const bool*>(GetAttributePointer(0xD9102C65u,0));
        if (!value) value=static_cast<const bool*>(Attrib::DefaultDataArea(1));
        return *value;
    }
    // PC00732AB0; original ecar.h line681.
    const float& MaxTireSteer() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0xA9633FDEu,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732AD0; original ecar.h line686.
    const RefSpec& MissShiftEffect() const
    {
        const RefSpec* value=static_cast<const RefSpec*>(GetAttributePointer(0xB699B7BEu,0));
        if (!value) value=static_cast<const RefSpec*>(Attrib::DefaultDataArea(12));
        return *value;
    }
    // PC00732AF0; original ecar.h line691.
    const RefSpec& NOSEffect() const
    {
        const RefSpec* value=static_cast<const RefSpec*>(GetAttributePointer(0x60CEC115u,0));
        if (!value) value=static_cast<const RefSpec*>(Attrib::DefaultDataArea(12));
        return *value;
    }
    // PC00732B30; original ecar.h line701.
    const float& RoadNoise() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0x13EB7DA2u,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732B50; original ecar.h line706.
    const float& ShiftAngle() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0x24E25513u,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732B70; original ecar.h line711.
    const float& ShiftSpeed() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0xDA27CD35u,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732BF0; original ecar.h line728.
    const float& SteerSpeed() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0x79356463u,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732CD0; original ecar.h line751.
    const float& WheelHopScale() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0x44E52948u,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732D00; original ecar.h line761.
    const float& WheelWell() const
    {
        const float* value=static_cast<const float*>(GetAttributePointer(0x24CB15EAu,0));
        if (!value) value=static_cast<const float*>(Attrib::DefaultDataArea(4));
        return *value;
    }
    // PC00732B90; original ecar.h line716.
    const float& SkidFX(unsigned int index) const
    {
        const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index<layout->_Array_SkidFX.GetLength()) return layout->SkidFX[index];
        return *static_cast<const float*>(Attrib::DefaultDataArea(sizeof(float)));
    }
    // PC00732BC0; original ecar.h line722.
    const float& SlipFX(unsigned int index) const
    {
        const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index<layout->_Array_SlipFX.GetLength()) return layout->SlipFX[index];
        return *static_cast<const float*>(Attrib::DefaultDataArea(sizeof(float)));
    }
    // PC00732C10; original ecar.h line733.
    const UMath::Vector4& TireOffsets(unsigned int index) const
    {
        const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index<layout->_Array_TireOffsets.GetLength()) return layout->TireOffsets[index];
        return *static_cast<const UMath::Vector4*>(Attrib::DefaultDataArea(sizeof(UMath::Vector4)));
    }
    // PC00732C70; original ecar.h line739.
    const float& TireSkidWidth(unsigned int index) const
    {
        const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index<layout->_Array_TireSkidWidth.GetLength()) return layout->TireSkidWidth[index];
        return *static_cast<const float*>(Attrib::DefaultDataArea(sizeof(float)));
    }
    // PC00732CA0; original ecar.h line745.
    const UMath::Vector2& TireSkidWidthKitScale(unsigned int index) const
    {
        const _LayoutStruct* layout=static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index<layout->_Array_TireSkidWidthKitScale.GetLength()) return layout->TireSkidWidthKitScale[index];
        return *static_cast<const UMath::Vector2*>(Attrib::DefaultDataArea(sizeof(UMath::Vector2)));
    }
    // PC00732C40..00732C6C; original ecar.h line734. PC has no bound check.
    bool TireOffsets(UMath::Vector4& value,unsigned int index) const
    {
        value=static_cast<const _LayoutStruct*>(GetLayoutPointer())->TireOffsets[index];
        return true;
    }
    // PC 00467D60.
    static unsigned int ClassKey() { return 0xA5B543B7u; }
    // PC 004707B0.
    void ChangeWithDefault(unsigned int key) { Instance::Change(FindCollectionWithDefault(ClassKey(), key)); }
    // PC 00467D50.
    void Change(const Collection *collection) { Instance::Change(collection); }
    // PC00467D70; generated own-header line543 in CameraAnchor::GetPov.
    const RefSpec& CameraInfo_Bumper() const {
        const void* value=GetAttributePointer(0x585517F3u,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }
    // PC00467D90; generated own-header line548 in CameraAnchor::GetPov.
    const RefSpec& CameraInfo_Close() const {
        const void* value=GetAttributePointer(0x0C2DA793u,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }
    // PC00467DB0; generated own-header line553 in CameraAnchor::GetPov.
    const RefSpec& CameraInfo_Drift() const {
        const void* value=GetAttributePointer(0x4B675DC8u,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }
    // PC00467DD0; generated own-header line558 in CameraAnchor::GetPov.
    const RefSpec& CameraInfo_Far() const {
        const void* value=GetAttributePointer(0xCCF03CB3u,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }
    // PC00467DF0; generated own-header line563 in CameraAnchor::GetPov.
    const RefSpec& CameraInfo_Hood() const {
        const void* value=GetAttributePointer(0xD74C1435u,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }
    // PC00467E10; generated own-header line568 in CameraAnchor::GetPov.
    const RefSpec& CameraInfo_Pursuit() const {
        const void* value=GetAttributePointer(0xD76A6FADu,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }
    // PC00467E30; generated own-header line573 in CameraAnchor::GetPov.
    const RefSpec& CameraInfo_SuperFar() const {
        const void* value=GetAttributePointer(0x10204A90u,0);
        if (!value) value=DefaultDataArea(12);
        return *static_cast<const RefSpec*>(value);
    }
    // PC00732A50; full unsigned bound/default1 path.
    const unsigned char& KitWheelOffsetFront(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_KitWheelOffsetFront.GetLength())
            return layout->KitWheelOffsetFront[index];
        return *static_cast<const unsigned char*>(DefaultDataArea(1));
    }
    // PC00732A80; full unsigned bound/default1 path.
    const unsigned char& KitWheelOffsetRear(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_KitWheelOffsetRear.GetLength())
            return layout->KitWheelOffsetRear[index];
        return *static_cast<const unsigned char*>(DefaultDataArea(1));
    }
    // PC00732CF0; original generated own-header line756.
    const signed char& WheelSpokeCount() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->WheelSpokeCount; }
};

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::ecar::~ecar()
{

}

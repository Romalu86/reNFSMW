#pragma once
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../misc/mwattribusertypes.h"

class PcSteeringWheel;

namespace Attrib { namespace Gen {

class simsurface : public Instance {
    // Native wheel forces read this generated layout through the derived type.
    // Keep Instance layout access protected; historical friend syntax is unproved.
    friend class ::PcSteeringWheel;
public:
    simsurface& operator=(const simsurface& rhs);
    const Instance& GetBase() const
    {
        return *this;
    }
    ~simsurface();
    struct _LayoutStruct {
        Private _Array_TireDriveEffects;
        TireEffectRecord TireDriveEffects[3];
        Private _Array_TireSlideEffects;
        TireEffectRecord TireSlideEffects[3];
        Private _Array_TireSlipEffects;
        TireEffectRecord TireSlipEffects[3];
        RoadNoiseRecord RenderNoise;
        const char* CollectionName;
        float GROUND_FRICTION, ROLLING_RESISTANCE, WORLD_FRICTION;
        float DRIVE_GRIP, LATERAL_GRIP, STICK;
        unsigned short WheelEffectFrequency;
        unsigned char WheelEffectIntensity;
    };
    simsurface(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner)
        : Instance(collection, msgPort, owner) {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(sizeof(_LayoutStruct));
    }
    simsurface(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(), key), msgPort, owner) {
        if (!mLayoutPtr)
            mLayoutPtr = DefaultDataArea(sizeof(_LayoutStruct));
    }
    simsurface(const RefSpec& reference, unsigned int msgPort, UTL::COM::IUnknown* owner);
    simsurface(const simsurface& nativeCopySource);
    void Change(const Collection* collection) { Instance::Change(collection); }
    // PC 004AAA50.
    static unsigned int ClassKey() { return 0xFB111FEFu; }
    // PC 004AAA30.
    simsurface &operator=(const Instance &from) { Instance::operator=(from); return *this; }
    // PC 004D1DC0; original own-header line 324.
    const FXROADNOISE_LOOP& Aud_Roadnoise_LOOP() const {
        const void* data = GetAttributePointer(0x2907C135u, 0);
        if (!data) data = DefaultDataArea(sizeof(FXROADNOISE_LOOP));
        return *static_cast<const FXROADNOISE_LOOP*>(data);
    }
    // PC 004D1DE0; original own-header line 329.
    const FXROADNOISE_TRANSITION& Aud_RoadNoise_TransOFF() const {
        const void* data = GetAttributePointer(0xCDF83544u, 0);
        if (!data) data = DefaultDataArea(sizeof(FXROADNOISE_TRANSITION));
        return *static_cast<const FXROADNOISE_TRANSITION*>(data);
    }
    // PC 004D1E00; original own-header line 334.
    const FXROADNOISE_TRANSITION& Aud_RoadNoise_TransON() const {
        const void* data = GetAttributePointer(0xB4C1B2CFu, 0);
        if (!data) data = DefaultDataArea(sizeof(FXROADNOISE_TRANSITION));
        return *static_cast<const FXROADNOISE_TRANSITION*>(data);
    }
    // PC 004D1E20; original own-header line 339.
    const unsigned int& Aud_Skid_Type() const {
        const void* data = GetAttributePointer(0xD377B339u, 0);
        if (!data) data = DefaultDataArea(sizeof(unsigned int));
        return *static_cast<const unsigned int*>(data);
    }
    // PC 00467CC0; original own-header line 344.
    const float& CAMERA_NOISE(unsigned int index) const {
        const void* data = GetAttributePointer(0xF0C9E498u, index);
        if (!data) data = DefaultDataArea(sizeof(float));
        return *static_cast<const float*>(data);
    }
    // PC 0062A500; original own-header line 441.
    const SurfaceEffectType& WheelSurfaceEffect() const {
        const void* data = GetAttributePointer(0x46226745u, 0);
        if (!data) data = gDefaultDataArea;
        return *static_cast<const SurfaceEffectType*>(data);
    }
    // PC 0068A260; original layout member +0xEC.
    const float& DRIVE_GRIP() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->DRIVE_GRIP; }
    // Native inline00697E3D..00697E46; original layout member +0xE0.
    const float& GROUND_FRICTION() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->GROUND_FRICTION; }
    // Native inline0069E098: original layout member +0xF0.
    const float& LATERAL_GRIP() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->LATERAL_GRIP; }
    // Native inline0069E19A..0069E1A6: original layout member +0xE4.
    const float& ROLLING_RESISTANCE() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->ROLLING_RESISTANCE; }
    // PC 00667A20; original layout member +0xF4.
    const float& STICK() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->STICK; }
    // Native inline0069953B..00699549.
    const float& WORLD_FRICTION() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->WORLD_FRICTION; }
    // PC 00732600; original layout member +0xCC.
    const RoadNoiseRecord& RenderNoise() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->RenderNoise; }
    // PC 00732610; unsigned bound check and 20-byte element stride.
    const TireEffectRecord& TireDriveEffects(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_TireDriveEffects.GetLength()) return layout->TireDriveEffects[index];
        return *static_cast<const TireEffectRecord*>(DefaultDataArea(sizeof(layout->TireDriveEffects[0])));
    }
    // PC 00732640.
    unsigned int Num_TireDriveEffects() const {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_TireDriveEffects.GetLength();
    }
    // PC 00732650; unsigned bound check and 20-byte element stride.
    const TireEffectRecord& TireSlideEffects(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_TireSlideEffects.GetLength()) return layout->TireSlideEffects[index];
        return *static_cast<const TireEffectRecord*>(DefaultDataArea(sizeof(layout->TireSlideEffects[0])));
    }
    // PC 00732680.
    unsigned int Num_TireSlideEffects() const {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_TireSlideEffects.GetLength();
    }
    // PC 00732690; unsigned bound check and 20-byte element stride.
    const TireEffectRecord& TireSlipEffects(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_TireSlipEffects.GetLength()) return layout->TireSlipEffects[index];
        return *static_cast<const TireEffectRecord*>(DefaultDataArea(sizeof(layout->TireSlipEffects[0])));
    }
    // PC 007326D0.
    unsigned int Num_TireSlipEffects() const {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_TireSlipEffects.GetLength();
    }
};

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::simsurface::simsurface(const simsurface& nativeCopySource)
    : Instance(nativeCopySource)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(sizeof(_LayoutStruct));
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::simsurface::~simsurface()
{

}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::simsurface& Attrib::Gen::simsurface::operator=(const simsurface& rhs)
{
    return operator=(rhs.GetBase());
}

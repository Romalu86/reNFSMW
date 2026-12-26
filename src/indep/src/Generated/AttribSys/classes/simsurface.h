#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../misc/mwattribusertypes.h"

class PcSteeringWheel;

namespace Attrib { namespace Gen {

class simsurface : public Instance {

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

    static unsigned int ClassKey() { return WORLD_ATTRIBUTE_KEY_SIMULATION_SURFACE; }

    simsurface &operator=(const Instance &from) { Instance::operator=(from); return *this; }

    const FXROADNOISE_LOOP& Aud_Roadnoise_LOOP() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUD_ROADNOISE_LOOP, 0);
        if (!data) data = DefaultDataArea(sizeof(FXROADNOISE_LOOP));
        return *static_cast<const FXROADNOISE_LOOP*>(data);
    }

    const FXROADNOISE_TRANSITION& Aud_RoadNoise_TransOFF() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUD_ROAD_NOISE_TRANS_OFF, 0);
        if (!data) data = DefaultDataArea(sizeof(FXROADNOISE_TRANSITION));
        return *static_cast<const FXROADNOISE_TRANSITION*>(data);
    }

    const FXROADNOISE_TRANSITION& Aud_RoadNoise_TransON() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUD_ROAD_NOISE_TRANS_ON, 0);
        if (!data) data = DefaultDataArea(sizeof(FXROADNOISE_TRANSITION));
        return *static_cast<const FXROADNOISE_TRANSITION*>(data);
    }

    const unsigned int& Aud_Skid_Type() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUD_SKID_TYPE, 0);
        if (!data) data = DefaultDataArea(sizeof(unsigned int));
        return *static_cast<const unsigned int*>(data);
    }

    const float& CAMERA_NOISE(unsigned int index) const {
        const void* data = GetAttributePointer(ATTR_KEY_CAMERA_NOISE, index);
        if (!data) data = DefaultDataArea(sizeof(float));
        return *static_cast<const float*>(data);
    }

    const SurfaceEffectType& WheelSurfaceEffect() const {
        const void* data = GetAttributePointer(ATTR_KEY_WHEEL_SURFACE_EFFECT, 0);
        if (!data) data = gDefaultDataArea;
        return *static_cast<const SurfaceEffectType*>(data);
    }

    const float& DRIVE_GRIP() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->DRIVE_GRIP; }

    const float& GROUND_FRICTION() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->GROUND_FRICTION; }

    const float& LATERAL_GRIP() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->LATERAL_GRIP; }

    const float& ROLLING_RESISTANCE() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->ROLLING_RESISTANCE; }

    const float& STICK() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->STICK; }

    const float& WORLD_FRICTION() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->WORLD_FRICTION; }

    const RoadNoiseRecord& RenderNoise() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->RenderNoise; }

    const TireEffectRecord& TireDriveEffects(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_TireDriveEffects.GetLength()) return layout->TireDriveEffects[index];
        return *static_cast<const TireEffectRecord*>(DefaultDataArea(sizeof(layout->TireDriveEffects[0])));
    }

    unsigned int Num_TireDriveEffects() const {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_TireDriveEffects.GetLength();
    }

    const TireEffectRecord& TireSlideEffects(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_TireSlideEffects.GetLength()) return layout->TireSlideEffects[index];
        return *static_cast<const TireEffectRecord*>(DefaultDataArea(sizeof(layout->TireSlideEffects[0])));
    }

    unsigned int Num_TireSlideEffects() const {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_TireSlideEffects.GetLength();
    }

    const TireEffectRecord& TireSlipEffects(unsigned int index) const {
        const _LayoutStruct* layout = static_cast<const _LayoutStruct*>(mLayoutPtr);
        if (index < layout->_Array_TireSlipEffects.GetLength()) return layout->TireSlipEffects[index];
        return *static_cast<const TireEffectRecord*>(DefaultDataArea(sizeof(layout->TireSlipEffects[0])));
    }

    unsigned int Num_TireSlipEffects() const {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->_Array_TireSlipEffects.GetLength();
    }
};

} }

inline Attrib::Gen::simsurface::simsurface(const simsurface& nativeCopySource)
    : Instance(nativeCopySource)
{
    if (!mLayoutPtr)
        mLayoutPtr = DefaultDataArea(sizeof(_LayoutStruct));
}

inline Attrib::Gen::simsurface::~simsurface()
{

}

inline Attrib::Gen::simsurface& Attrib::Gen::simsurface::operator=(const simsurface& rhs)
{
    return operator=(rhs.GetBase());
}

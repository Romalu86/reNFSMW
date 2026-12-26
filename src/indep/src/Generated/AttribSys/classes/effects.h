#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class effects : public Instance {
public:
    struct _LayoutStruct { RefSpec AudioFX_DEFAULT; const char* CollectionName; };

    effects(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner)
        : Instance(collection, msgPort, owner) {
        if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(16);
    }

    effects(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(), key), msgPort, owner) {
        if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(16);
    }

    ~effects() {}

    static unsigned int ClassKey() { return ATTR_CLASS_EFFECTS; }

    const float& AudioCullDist() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUDIO_CULL_DIST, 0);
        if (!data) data = DefaultDataArea(sizeof(float));
        return *static_cast<const float*>(data);
    }

    const RefSpec& AudioFX_BOTTOM() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUDIO_FX_BOTTOM, 0);
        if (!data) data = DefaultDataArea(sizeof(RefSpec));
        return *static_cast<const RefSpec*>(data);
    }

    const RefSpec& AudioFX_FRONT() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUDIO_FX_FRONT, 0);
        if (!data) data = DefaultDataArea(12);
        return *static_cast<const RefSpec*>(data);
    }

    const RefSpec& AudioFX_REAR() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUDIO_FX_REAR, 0);
        if (!data) data = DefaultDataArea(sizeof(RefSpec));
        return *static_cast<const RefSpec*>(data);
    }

    const RefSpec& AudioFX_SIDE() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUDIO_FX_SIDE, 0);
        if (!data) data = DefaultDataArea(sizeof(RefSpec));
        return *static_cast<const RefSpec*>(data);
    }

    const RefSpec& AudioFX_TOP() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUDIO_FX_TOP, 0);
        if (!data) data = DefaultDataArea(sizeof(RefSpec));
        return *static_cast<const RefSpec*>(data);
    }

    const UMath::Vector4& AudioQuadratic() const {
        const void* data = GetAttributePointer(ATTR_KEY_AUDIO_QUADRATIC, 0);
        if (!data) data = DefaultDataArea(sizeof(UMath::Vector4));
        return *static_cast<const UMath::Vector4*>(data);
    }

    const RefSpec& emittergroup() const {
        const void* data = GetAttributePointer(ATTR_KEY_EMITTER_GROUP, 0);
        if (!data) data = DefaultDataArea(sizeof(RefSpec));
        return *static_cast<const RefSpec*>(data);
    }

    const UMath::Vector4& EmitterQuadratic() const {
        const void* data = GetAttributePointer(ATTR_KEY_EMITTER_QUADRATIC, 0);
        if (!data) data = DefaultDataArea(sizeof(UMath::Vector4));
        return *static_cast<const UMath::Vector4*>(data);
    }

    const float& InheritVelocity() const {
        const void* data = GetAttributePointer(ATTR_KEY_INHERIT_VELOCITY, 0);
        if (!data) data = DefaultDataArea(sizeof(float));
        return *static_cast<const float*>(data);
    }

    const float& VisualCullDist() const {
        const void* data = GetAttributePointer(ATTR_KEY_VISUAL_CULL_DIST, 0);
        if (!data) data = DefaultDataArea(sizeof(float));
        return *static_cast<const float*>(data);
    }

    const RefSpec& AudioFX_DEFAULT() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->AudioFX_DEFAULT; }

    const char* const& CollectionName() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->CollectionName; }

    bool AudioQuadratic(TAttrib<UMath::Vector4>& result) const {
        result = TAttrib<UMath::Vector4>(Get(ATTR_KEY_AUDIO_QUADRATIC));
        return result.IsValid();
    }

    bool EmitterQuadratic(TAttrib<UMath::Vector4>& result) const {
        result = TAttrib<UMath::Vector4>(Get(ATTR_KEY_EMITTER_QUADRATIC));
        return result.IsValid();
    }
};

} }

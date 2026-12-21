#pragma once
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class effects : public Instance {
public:
    struct _LayoutStruct { RefSpec AudioFX_DEFAULT; const char* CollectionName; };
    // PC 00768570.
    effects(const Collection* collection, unsigned int msgPort, UTL::COM::IUnknown* owner)
        : Instance(collection, msgPort, owner) {
        if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(16);
    }
    // PC 0069B6C0.
    effects(unsigned int key, unsigned int msgPort, UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(), key), msgPort, owner) {
        if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(16);
    }
    // PC 006B9131..006B9141; the explicit destructor invokes Instance cleanup.
    ~effects() {}
    // PC 0068C190.
    static unsigned int ClassKey() { return 0xEBCEE74Cu; }
    // PC 007685E0; original own-header line 268.
    const float& AudioCullDist() const {
        const void* data = GetAttributePointer(0x98DBA438u, 0);
        if (!data) data = DefaultDataArea(sizeof(float));
        return *static_cast<const float*>(data);
    }
    // PC 00768600; original own-header line 273.
    const RefSpec& AudioFX_BOTTOM() const {
        const void* data = GetAttributePointer(0xE82F96CFu, 0);
        if (!data) data = DefaultDataArea(sizeof(RefSpec));
        return *static_cast<const RefSpec*>(data);
    }
    // PC 00768A67; original own-header line 283.
    const RefSpec& AudioFX_FRONT() const {
        const void* data = GetAttributePointer(0x53DE9F00u, 0);
        if (!data) data = DefaultDataArea(12);
        return *static_cast<const RefSpec*>(data);
    }
    // PC 00768650; original own-header line 288.
    const RefSpec& AudioFX_REAR() const {
        const void* data = GetAttributePointer(0x7BC5F444u, 0);
        if (!data) data = DefaultDataArea(sizeof(RefSpec));
        return *static_cast<const RefSpec*>(data);
    }
    // PC 00768670; original own-header line 293.
    const RefSpec& AudioFX_SIDE() const {
        const void* data = GetAttributePointer(0x4C64ED7Bu, 0);
        if (!data) data = DefaultDataArea(sizeof(RefSpec));
        return *static_cast<const RefSpec*>(data);
    }
    // PC 00768690; original own-header line 298.
    const RefSpec& AudioFX_TOP() const {
        const void* data = GetAttributePointer(0x74EF4FC8u, 0);
        if (!data) data = DefaultDataArea(sizeof(RefSpec));
        return *static_cast<const RefSpec*>(data);
    }
    // PC 007686B0; original own-header line 303.
    const UMath::Vector4& AudioQuadratic() const {
        const void* data = GetAttributePointer(0x15E6552Fu, 0);
        if (!data) data = DefaultDataArea(sizeof(UMath::Vector4));
        return *static_cast<const UMath::Vector4*>(data);
    }
    // PC 007686E0; original own-header line 333.
    const RefSpec& emittergroup() const {
        const void* data = GetAttributePointer(0xABA86E60u, 0);
        if (!data) data = DefaultDataArea(sizeof(RefSpec));
        return *static_cast<const RefSpec*>(data);
    }
    // PC 00768700; original own-header line 338.
    const UMath::Vector4& EmitterQuadratic() const {
        const void* data = GetAttributePointer(0xA9402C33u, 0);
        if (!data) data = DefaultDataArea(sizeof(UMath::Vector4));
        return *static_cast<const UMath::Vector4*>(data);
    }
    // PC 00768720; original own-header line 353.
    const float& InheritVelocity() const {
        const void* data = GetAttributePointer(0x0099CB26u, 0);
        if (!data) data = DefaultDataArea(sizeof(float));
        return *static_cast<const float*>(data);
    }
    // PC 00768740; original own-header line 363.
    const float& VisualCullDist() const {
        const void* data = GetAttributePointer(0x1A2F2B1Bu, 0);
        if (!data) data = DefaultDataArea(sizeof(float));
        return *static_cast<const float*>(data);
    }
    // PC 00768620.
    const RefSpec& AudioFX_DEFAULT() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->AudioFX_DEFAULT; }
    // PC 007686D0.
    const char* const& CollectionName() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->CollectionName; }
    // PC 00770B90; preserve both observed Attribute temporary lifetimes.
    bool AudioQuadratic(TAttrib<UMath::Vector4>& result) const {
        result = TAttrib<UMath::Vector4>(Get(0x15E6552Fu));
        return result.IsValid();
    }
    // PC 00770C20; preserve both observed Attribute temporary lifetimes.
    bool EmitterQuadratic(TAttrib<UMath::Vector4>& result) const {
        result = TAttrib<UMath::Vector4>(Get(0xA9402C33u));
        return result.IsValid();
    }
};

} }

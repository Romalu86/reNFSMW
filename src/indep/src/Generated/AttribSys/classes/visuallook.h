#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class visuallook : public Instance {
public:
    ~visuallook();
    visuallook(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    struct _LayoutStruct
    {
        UMath::Matrix4 DetailMapCurve, BlackBloomCurve, ColourBloomCurve;
        UMath::Vector4 ColourBloomTint;
        float ColourBloomIntensity, Desaturation, DetailMapIntensity, BlackBloomIntensity;
    };

    static unsigned int ClassKey() { return ATTR_CLASS_VISUAL_LOOK; }

    const UMath::Matrix4& BlackBloomCurve() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->BlackBloomCurve;
    }
    const float& BlackBloomIntensity() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->BlackBloomIntensity;
    }
    const UMath::Matrix4& ColourBloomCurve() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->ColourBloomCurve;
    }
    const float& ColourBloomIntensity() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->ColourBloomIntensity;
    }
    const UMath::Vector4& ColourBloomTint() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->ColourBloomTint;
    }
    const float& Desaturation() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->Desaturation;
    }
    const UMath::Matrix4& DetailMapCurve() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->DetailMapCurve;
    }
    const float& DetailMapIntensity() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->DetailMapIntensity;
    }
};

} }

inline Attrib::Gen::visuallook::visuallook(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(FindCollection(ClassKey(), nativeCollectionKey), nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(224);
}

inline Attrib::Gen::visuallook::~visuallook()
{

}

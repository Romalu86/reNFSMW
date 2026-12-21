#pragma once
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
    // PC 0073D960.
    static unsigned int ClassKey() { return 0x339F7D3Du; }
    // Original generated getters: PC instance layout pointer+08.
    // Original named _LayoutStruct is proved by raw PS2 declarations.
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

// R24 native effect and original own header definition scope.
inline Attrib::Gen::visuallook::visuallook(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(FindCollection(ClassKey(), nativeCollectionKey), nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(224);
}

// R24 native effect and original own header definition scope.
inline Attrib::Gen::visuallook::~visuallook()
{

}

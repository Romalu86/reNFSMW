#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../../tools/attribsys/runtime/attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class visuallookeffect : public Instance {
public:
    static void* operator new(size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size),true);
        return size > 0u ? AttribAlloc::Allocate(static_cast<unsigned int>(size),0) : 0;
    }
    static void operator delete(void* memory,size_t size)
    {
        AllocationAccounting(static_cast<unsigned int>(size),false);
        if (memory && size > 0u) AttribAlloc::Free(memory,static_cast<unsigned int>(size),0);
    }
    visuallookeffect(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner);
    struct _LayoutStruct
    {
        UMath::Matrix4 graph;
        float _testvalue, length, magnitude, heattrigger;
    };

    static unsigned int ClassKey() { return ATTR_CLASS_VISUAL_LOOK_EFFECT; }

    const UMath::Matrix4& graph() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->graph;
    }
    const float& heattrigger() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->heattrigger;
    }
    const float& length() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->length;
    }
    const float& magnitude() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->magnitude;
    }
    const float& radialblur_uvoffset() const
    {
        const void* value=GetAttributePointer(ATTR_KEY_RADIAL_BLUR_UV_OFFSET,0);
        if (!value) value=Attrib::DefaultDataArea(4);
        return *static_cast<const float*>(value);
    }
    const float& radialblur_scale() const
    {
        const void* value = GetAttributePointer(ATTR_KEY_RADIAL_BLUR_SCALE, 0);
        if (!value) value = Attrib::DefaultDataArea(4);
        return *static_cast<const float*>(value);
    }
};

} }

inline Attrib::Gen::visuallookeffect::visuallookeffect(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(FindCollection(ClassKey(), nativeCollectionKey), nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(80);
}

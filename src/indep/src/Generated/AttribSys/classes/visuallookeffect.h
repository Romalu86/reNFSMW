#pragma once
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
    // PC 006C29D0.
    static unsigned int ClassKey() { return 0x6AB2D241u; }
    // Original generated getters: PC instance layout pointer+08.
    // Original named _LayoutStruct is proved by raw PS2 declarations.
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
        const void* value=GetAttributePointer(0x8BC39288u,0);
        if (!value) value=Attrib::DefaultDataArea(4);
        return *static_cast<const float*>(value);
    }
    const float& radialblur_scale() const
    {
        const void* value = GetAttributePointer(0xD0B003F4u, 0);
        if (!value) value = Attrib::DefaultDataArea(4);
        return *static_cast<const float*>(value);
    }
};

} }

// R24 native effect and original own header definition scope.
inline Attrib::Gen::visuallookeffect::visuallookeffect(unsigned int nativeCollectionKey, unsigned int nativeMsgPort, UTL::COM::IUnknown* nativeOwner)
    : Instance(FindCollection(ClassKey(), nativeCollectionKey), nativeMsgPort, nativeOwner)
{
    if (!mLayoutPtr) mLayoutPtr = DefaultDataArea(80);
}

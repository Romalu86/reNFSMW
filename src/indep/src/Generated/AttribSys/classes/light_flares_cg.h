#pragma once
#include "attribsys.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {

class light_flares_cg : public Instance {
public:
    struct _LayoutStruct {
        UMath::Vector4 colour;
        float MinSize,MinScale,Power;
        unsigned int flare_texture;
        float Maxscale,MaxSize,ZBias;
    };
    // PC005025C0.
    light_flares_cg(unsigned int key,unsigned int msgPort,UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(),key),msgPort,owner) {
        if (!mLayoutPtr) mLayoutPtr=DefaultDataArea(44);
    }
    // PC005027B0..005027BC; original explicit destructor.
    ~light_flares_cg() {}
    // PC004FC6F0; original own generated line178.
    const UMath::Vector4& colour() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->colour; }
    // R26: complete standalone getters on the already established original layout.
    const unsigned int& flare_texture() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->flare_texture; }
    const float& Maxscale() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->Maxscale; }
    const float& MaxSize() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->MaxSize; }
    const float& MinScale() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->MinScale; }
    const float& MinSize() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->MinSize; }
    const float& Power() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->Power; }
    const float& ZBias() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->ZBias; }
    // PC 004FC6E0.
    static unsigned int ClassKey() { return 0xC7C5806Du; }
};

} }

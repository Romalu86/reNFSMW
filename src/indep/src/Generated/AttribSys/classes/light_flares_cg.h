#pragma once
#include "../../../Identifiers/Attributes.hpp"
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

    light_flares_cg(unsigned int key,unsigned int msgPort,UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(),key),msgPort,owner) {
        if (!mLayoutPtr) mLayoutPtr=DefaultDataArea(44);
    }

    ~light_flares_cg() {}

    const UMath::Vector4& colour() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->colour; }

    const unsigned int& flare_texture() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->flare_texture; }
    const float& Maxscale() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->Maxscale; }
    const float& MaxSize() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->MaxSize; }
    const float& MinScale() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->MinScale; }
    const float& MinSize() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->MinSize; }
    const float& Power() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->Power; }
    const float& ZBias() const { return static_cast<const _LayoutStruct*>(mLayoutPtr)->ZBias; }

    static unsigned int ClassKey() { return ATTR_CLASS_LIGHT_FLARES_CG; }
};

} }

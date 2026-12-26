#pragma once
#include "../../../Identifiers/Attributes.hpp"
#include "../../../../tools/attribsys/runtime/attribhash.h"
#include "../../../../libs/support/utility/UMath.h"

namespace Attrib { namespace Gen {
class lightmaterials : public Instance
{
public:
    struct _LayoutStruct
    {
        UMath::Vector4 GrassColour,diffuseColour,specularColour;
        Attrib::StringKey shader;
        float GrassGamma,specularFacing,LODRamp,Scruff,LowNoiseSpace,NoiseMipMapBias;
        float LODStart,diffuseFacing,LowNoiseIntensity,MaxShells,specularPower,DiffuseMipMapBias;
        float GrassHeight,diffusePower,DiffuseSpace,specularGrazing,diffuseGrazing,parallaxHeight;
        unsigned char PunchThroughAlphaRef;
    };

    static unsigned int ClassKey() { return ATTR_CLASS_LIGHT_MATERIALS; }

    lightmaterials(unsigned int key,unsigned int msgPort,UTL::COM::IUnknown* owner)
        : Instance(FindCollection(ClassKey(),key),msgPort,owner)
    {
        if (!mLayoutPtr) mLayoutPtr=DefaultDataArea(144);
    }

    lightmaterials(const lightmaterials& source) : Instance(source)
    {
        if (!mLayoutPtr) mLayoutPtr=DefaultDataArea(144);
    }

    const Attrib::StringKey& shader() const
    {
        return static_cast<const _LayoutStruct*>(mLayoutPtr)->shader;
    }
};
} }

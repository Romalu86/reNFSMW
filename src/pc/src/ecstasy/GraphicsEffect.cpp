#include "GraphicsEffect.hpp"
#include "../../../indep/bware/inc/bware.hpp"
#include "../../../indep/src/ecstasy/Texture.hpp"
#include "../../../indep/src/world/Rain.hpp"
#include "../../../indep/src/misc/Timer.hpp"
#include "../../../indep/src/misc/GameFlow.hpp"
#include <cstring>
#include <new>
#include <cmath>
#include "GraphicsSubmission.hpp"
#include "../../../indep/src/ecstasy/eMath.hpp"

#pragma bss_seg(push, ".bss$802")
GraphicsEffect* graphicsEffects[31];               //0093DE78
#pragma bss_seg(pop)
ID3DXEffectPool* effectPool;                        //00982C84
#pragma bss_seg(push, ".bss$799")
D3DADAPTER_IDENTIFIER9 graphicsAdapterIdentifier; //0093D470
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$V06")
D3DCAPS9 graphicsCapabilities;                     //0093D918
#pragma bss_seg(pop)
int effectBlendState[5];                           //0093DE20
int shaderLevelLimit = -1;                         //008FAD24
#pragma data_seg(push, ".data$567")
bool limitLegacyNvidiaShaders = true;              //008FAD9C
#pragma data_seg(pop)
int selectedShadowLevel;                          //00982C3C
#pragma bss_seg(push, ".bss$805")
TextureInfo* skyLayerTextures[3];                  //009829F0..009829F8
#pragma bss_seg(pop)
TextureInfoPlatInfo* windowReflectionPlatform;     //00988568
unsigned int windowReflectionTextureHash;         //00982C88
bool graphicsEffectsInitialized;                  //00982C7C
int skyCloudFrame;                                //0098854C
float skyCloudScroll;                             //00988548
#pragma data_seg(push, ".data$568")
float skyCloudIntensityOverride = -1.0f;           //008FAE40
#pragma data_seg(pop)
#pragma data_seg(push, ".data$D13")
float diffuseColourScale = 1.0f;                  //009018C4
float shadowTargetOpacity = 2.0f;                 //009018C8
float shadowMainTargetOpacity = 1.0f;             //009018CC
float shadowColourBlue = 0.5f;                    //009018D0
float shadowColourGreen = 0.5f;                   //009018D4
float shadowColourRed = 0.5f;                     //009018D8
float materialEnvironmentPowerScale = 1.0f;       //009018DC
float materialSpecularPowerScale = 1.0f;          //009018E0
#pragma data_seg(pop)
float worldSpecularPower = 11.0f;                 //008FADC0
#pragma data_seg(push, ".data$D06")
float shadowColourScale = 1.0f;                   //008FAE68
#pragma data_seg(pop)

// Existing PC runtime-state identity shared with Sun/TimeOfDay. Its full
// class is unresolved; only individually proved typed values are read.
extern unsigned char* pcTimeOfDayState;            //009B392C

#pragma bss_seg(push, ".bss$827")
TextureInfo* boundGraphicsTextures[5];           //00982CB4..00982CC4
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$828")
GraphicsEffect* boundTexturesEffect;              //00982CC8
#pragma bss_seg(pop)
unsigned int boundTextureFlags;                  //00982CD0
bool enableTextureCulling = true;                //008FAE44
int textureScrollOverrideType = 1;               //008FAE48
float textureScrollOverrideStep = 1.0f;           //008FAE4C
int textureCullMode = 1;                         //008FAE6C
float textureScrollOverrideS, textureScrollOverrideT; //00982C98/9C
int textureTransformWasSet;                      //00982CCC
GraphicsEffect* worldTransformEffect;            //00988550
const bMatrix4* worldTransformMatrix;             //00988554
int worldTransformViewID = -1;                   //008FAE9C
float fixedLightDiffuseScale = 0.5f;              //008FAE78
float fixedLightSpecularScale = 0.40000000596046448f; //008FAE7C
float fixedMaterialSpecularPowerScale = 4.0f;     //008FAE84
extern unsigned int graphicsFrameStatistics[23];

// PC006C67C0..006C6808. Exact immediate/deferred alpha-test boundary.
void SetGraphicsAlphaTest(unsigned int enabled,unsigned int reference)
{
    if (!currentGraphicsEffect)
    {
        graphicsDevice->SetRenderState(D3DRS_ALPHATESTENABLE, enabled);
        graphicsDevice->SetRenderState(D3DRS_ALPHAREF, reference);
    }
    else
    {
        effectBlendState[0] = enabled;
        effectBlendState[1] = reference;
    }
}

IDirect3DTexture9* GetGraphicsTexture(TextureInfo* texture)
{
    IDirect3DTexture9* resource;
    std::memcpy(&resource, reinterpret_cast<unsigned char*>(texture->PlatInfo) + 0x18, 4);
    return resource;
}

// PC006C68B0..006C6C9E. Includes the complete blend-type jump table and
// native scroll override paths. A missing effect is not guarded after the
// initial device texture binding, matching the original call contract.
void BindGraphicsBaseTexture(TextureInfo* texture,unsigned int flags)
{
    IDirect3DTexture9* resource = GetGraphicsTexture(texture);
    if (!resource)
        return;
    if (currentGraphicsEffect)
        currentGraphicsEffect->Effect->SetTexture(currentGraphicsEffect->Parameters[13].Handle, resource);
    else
        graphicsDevice->SetTexture(0, resource);
    if (texture->AlphaUsageType == 1)
        SetGraphicsAlphaTest(1, 0x5F);
    else
        SetGraphicsAlphaTest(0, 0);
    graphicsDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, ((~texture->TilableUV & 1u) << 1) | 1u);
    graphicsDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, ((texture->TilableUV & 2u) ? 0u : 2u) + 1u);
    bool cullWanted = texture->AlphaUsageType == 1;
    if (!texture->AlphaBlendType)
    {
        graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE, 1);
        SetGraphicsBlendState(0, 5, 6);
        cullWanted = !cullWanted && !(texture->Flags & 2u) && enableTextureCulling;
    }
    else
    {
        cullWanted = currentGraphicsEffect && currentGraphicsEffect->ShaderIndex == 4;
        unsigned int sourceBlend = 5, destinationBlend = 6;
        switch (static_cast<signed char>(texture->AlphaBlendType))
        {
        case 1: sourceBlend = 5; destinationBlend = 6; break;
        case 2: sourceBlend = 5; destinationBlend = 2; break;
        case 3: sourceBlend = 1; destinationBlend = 4; break;
        case 5: sourceBlend = 7; destinationBlend = 8; break;
        case 6: sourceBlend = 7; destinationBlend = 2; break;
        }
        SetGraphicsBlendState(1, sourceBlend, destinationBlend);
    }
    if (texture->AlphaBlendType)
    {
        if (currentGraphicsEffect->ShaderIndex == 4)
        {
            cullWanted = enableTextureCulling;
            graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        }
        else
        {
            cullWanted = false;
            graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        }
    }
    D3DXHANDLE handle = currentGraphicsEffect->Parameters[11].Handle;
    if (handle)
    {
        int cull = 1;
        if (cullWanted && textureCullMode != 1)
        {
            const bool direction = (((flags >> 18) & 1u) != 0) != (textureCullMode == 2);
            cull = direction ? 2 : 3;
        }
        currentGraphicsEffect->Effect->SetInt(handle, cull);
    }
    currentGraphicsEffect->Effect->SetIntArray(currentGraphicsEffect->Parameters[3].Handle,
        effectBlendState, 5);
    GraphicsEffect* effect = currentGraphicsEffect;
    __declspec(align(16)) bVector4 offset = { 0, 0, 0, 0 };
    if (effect->Parameters[94].Handle)
    {
        if (pcVideoSettingsWords[14])
        {
            const float time = WorldTimer.GetSeconds();
            if (texture->ScrollType == 3)
            {
                offset.x = static_cast<float>(static_cast<float>(texture->OffsetS) * (-1.0f / 1024.0f));
                offset.y = static_cast<float>(static_cast<float>(texture->OffsetT) * (-1.0f / 1024.0f));
            }
            else if (textureScrollOverrideS == 0.0f && textureScrollOverrideT == 0.0f)
            {
                offset.x = texture->GetScrollS(time);
                offset.y = texture->GetScrollT(time);
                effect = currentGraphicsEffect;
            }
            else
            {
                const float speedS = static_cast<float>(static_cast<float>(textureScrollOverrideS) / texture->Width);
                const float speedT = static_cast<float>(static_cast<float>(textureScrollOverrideT) / texture->Height);
                offset.x = texture->GetScroll(time, speedS, textureScrollOverrideType, textureScrollOverrideStep);
                offset.y = texture->GetScroll(time, speedT, textureScrollOverrideType, textureScrollOverrideStep);
                effect = currentGraphicsEffect;
            }
        }
        textureTransformWasSet = 1;
    }
    if (effect && textureTransformWasSet && effect->Parameters[94].Handle)
    {
        __declspec(align(16)) bMatrix4 transform;
        PcIdentityMatrix4(&transform);
        transform.v2.x = offset.x;
        transform.v2.y = offset.y;
        effect->Effect->SetMatrix(effect->Parameters[95].Handle, reinterpret_cast<const D3DXMATRIX*>(&transform));
        currentGraphicsEffect->Effect->SetVector(currentGraphicsEffect->Parameters[94].Handle,
            reinterpret_cast<const D3DXVECTOR4*>(&offset));
    }
    if (!texture->ScrollType)
        textureTransformWasSet = 0;
}

// PC006C6D10..006C6E8E. Only the first four texture identities participate
// in the early cache check. Missing secondary resources are left bound.
void BindGraphicsTextures(TextureInfo* const* textures,unsigned int flags)
{
    if (boundGraphicsTextures[0] == textures[0] &&
        boundGraphicsTextures[1] == textures[1] &&
        boundGraphicsTextures[2] == textures[2] &&
        boundGraphicsTextures[3] == textures[3] &&
        boundTexturesEffect == currentGraphicsEffect && boundTextureFlags == flags)
        return;
    ++graphicsFrameStatistics[14];
    IDirect3DTexture9* resources[4];
    for (int i = 0; i < 4; ++i)
    {
        boundGraphicsTextures[i] = textures[i];
        resources[i] = 0;
        if (textures[i] && textures[i]->PlatInfo)
            resources[i] = GetGraphicsTexture(textures[i]);
    }
    boundGraphicsTextures[4] = textures[4];
    if (textures[4])
    {
        TextureInfoPlatInfo* volatile unusedPlatform = textures[4]->PlatInfo;
        (void)unusedPlatform;
    }
    if (!resources[0])
        return;
    boundTexturesEffect = currentGraphicsEffect;
    boundTextureFlags = flags;
    BindGraphicsBaseTexture(textures[0], flags);
    if (resources[1] && currentGraphicsEffect->Parameters[61].Handle)
        currentGraphicsEffect->Effect->SetTexture(currentGraphicsEffect->Parameters[61].Handle, resources[1]);
    if (resources[2] && currentGraphicsEffect->Parameters[52].Handle)
        currentGraphicsEffect->Effect->SetTexture(currentGraphicsEffect->Parameters[52].Handle, resources[2]);
    if (resources[3] && currentGraphicsEffect->Parameters[80].Handle)
        currentGraphicsEffect->Effect->SetTexture(currentGraphicsEffect->Parameters[80].Handle, resources[3]);
}

// PC006C8000..006C8339 and its complete shader map. Existing real matrix
// and camera operations are reused; their original bodies receive no new credit.
#pragma inline_depth(0)
void SetGraphicsWorldTransform(const bMatrix4* localWorld,int viewID)
{
    const bool alternate = boundGraphicsTextures[0] && boundGraphicsTextures[0]->BiasLevel != 0;
    ++graphicsFrameStatistics[7];
    if (localWorld == &eMathIdentityMatrix)
        ++graphicsFrameStatistics[10];
    if (localWorld == worldTransformMatrix && currentGraphicsEffect == worldTransformEffect &&
        worldTransformViewID == viewID)
        return;
    eView* view = &eViews[viewID];
    eViewPlatInfo* platform = view->PlatInfo;
    const bMatrix4* projection = alternate ? &platform->AlternateViewScreenMatrix : &platform->ViewScreenMatrix;
    const bMatrix4* screenMatrix = alternate ? &platform->AlternateWorldScreenMatrix : &platform->WorldScreenMatrix;
    if (viewID != worldTransformViewID)
    {
        if (!currentGraphicsEffect->UsesPixelShader)
        {
            graphicsDevice->SetTransform(D3DTS_VIEW, reinterpret_cast<const D3DMATRIX*>(&platform->WorldViewMatrix));
            graphicsDevice->SetTransform(D3DTS_PROJECTION, reinterpret_cast<const D3DMATRIX*>(projection));
        }
        worldTransformViewID = viewID;
        ++graphicsFrameStatistics[9];
    }
    else if (currentGraphicsEffect != worldTransformEffect && !currentGraphicsEffect->UsesPixelShader)
    {
        graphicsDevice->SetTransform(D3DTS_VIEW, reinterpret_cast<const D3DMATRIX*>(&platform->WorldViewMatrix));
        graphicsDevice->SetTransform(D3DTS_PROJECTION, reinterpret_cast<const D3DMATRIX*>(projection));
    }
    ++graphicsFrameStatistics[8];
    D3DXHANDLE handle = currentGraphicsEffect->Parameters[100].Handle;
    worldTransformEffect = currentGraphicsEffect;
    worldTransformMatrix = localWorld;
    if (handle)
    {
        __declspec(align(16)) bMatrix4 matrix;
        D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&matrix),
            reinterpret_cast<const D3DXMATRIX*>(localWorld),
            reinterpret_cast<const D3DXMATRIX*>(&platform->WorldViewMatrix));
        currentGraphicsEffect->Effect->SetMatrix(currentGraphicsEffect->Parameters[100].Handle,
            reinterpret_cast<const D3DXMATRIX*>(&matrix));
    }
    handle = currentGraphicsEffect->Parameters[97].Handle;
    if (handle)
        currentGraphicsEffect->Effect->SetMatrix(handle, reinterpret_cast<const D3DXMATRIX*>(localWorld));
    if (!currentGraphicsEffect->UsesPixelShader)
        graphicsDevice->SetTransform(D3DTS_WORLD, reinterpret_cast<const D3DMATRIX*>(localWorld));
    if (currentGraphicsEffect->UsesPixelShader)
    {
        __declspec(align(16)) bMatrix4 matrix;
        D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&matrix),
            reinterpret_cast<const D3DXMATRIX*>(localWorld),
            reinterpret_cast<const D3DXMATRIX*>(screenMatrix));
        currentGraphicsEffect->Effect->SetMatrix(currentGraphicsEffect->Parameters[101].Handle,
            reinterpret_cast<const D3DXMATRIX*>(&matrix));
    }
    const bool needsEye = currentGraphicsEffect->Parameters[56].Handle != 0;
    const bool needsSun = currentGraphicsEffect->Parameters[57].Handle != 0;
    if (needsEye || needsSun)
    {
        __declspec(align(16)) bVector4 eye;
        const bVector3* position = view->pCamera->GetPosition();
        eye.x = position->x;
        eye.y = position->y;
        eye.z = position->z;
        eye.w = 1.0f;
        __declspec(align(16)) bMatrix4 transform;
        eInvertTransformationMatrix(&transform, localWorld);
        __declspec(align(16)) bVector4 localEye;
        D3DXVec4Transform(reinterpret_cast<D3DXVECTOR4*>(&localEye),
            reinterpret_cast<const D3DXVECTOR4*>(&eye), reinterpret_cast<const D3DXMATRIX*>(&transform));
        if (needsEye)
            currentGraphicsEffect->Effect->SetVector(currentGraphicsEffect->Parameters[56].Handle,
                reinterpret_cast<const D3DXVECTOR4*>(&localEye));
        if (needsSun)
        {
            __declspec(align(16)) bVector4 localSun;
            D3DXVec4Transform(reinterpret_cast<D3DXVECTOR4*>(&localSun),
                reinterpret_cast<const D3DXVECTOR4*>(pcTimeOfDayState + 0x180),
                reinterpret_cast<const D3DXMATRIX*>(&transform));
            PcNormalizeVector3(reinterpret_cast<bVector3*>(&localSun), reinterpret_cast<const bVector3*>(&localSun));
            currentGraphicsEffect->Effect->SetVector(currentGraphicsEffect->Parameters[57].Handle,
                reinterpret_cast<const D3DXVECTOR4*>(&localSun));
        }
    }
    switch (currentGraphicsEffect->ShaderIndex)
    {
    case 0: case 1: case 3: case 4: case 5: case 18:
        {
            __declspec(align(16)) bMatrix4 matrix;
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&matrix),
                reinterpret_cast<const D3DXMATRIX*>(localWorld),
                reinterpret_cast<const D3DXMATRIX*>(&eViews[15].PlatInfo->ViewScreenMatrix));
            currentGraphicsEffect->Effect->SetMatrix(currentGraphicsEffect->Parameters[78].Handle,
                reinterpret_cast<const D3DXMATRIX*>(&matrix));
        }
        break;
    }
}
#pragma inline_depth()

// PC006C7420..006C76DE. The fixed-function branch configures two directional
// lights and then enables slot2. Native initializes only XYZ of the black
// ambient local; its alpha is deliberately not replaced with a guessed value.
void SetGraphicsLightContext(eLightContext* context,const bMatrix4* localWorld)
{
    if (!context || context->Type != 0)
        return;
    eDynamicLightContext* dynamic = static_cast<eDynamicLightContext*>(context);
    if (currentGraphicsEffect->ShaderIndex == 4 && !currentGraphicsEffect->UsesPixelShader)
    {
        __declspec(align(16)) bVector4 directions[3];
        { const bVector4 newValue={ dynamic->LocalDirectionMatrix.v0.x, dynamic->LocalDirectionMatrix.v1.x,
                          dynamic->LocalDirectionMatrix.v2.x, 0 }; directions[0]=newValue; }
        { const bVector4 newValue={ dynamic->LocalDirectionMatrix.v0.y, dynamic->LocalDirectionMatrix.v1.y,
                          dynamic->LocalDirectionMatrix.v2.y, 0 }; directions[1]=newValue; }
        { const bVector4 newValue={ dynamic->LocalDirectionMatrix.v0.z, dynamic->LocalDirectionMatrix.v1.z,
                          dynamic->LocalDirectionMatrix.v2.z, 0 }; directions[2]=newValue; }
        __declspec(align(16)) bVector4 colours[3];
        colours[0].x = dynamic->LocalColourMatrix.v0.x;
        colours[0].y = dynamic->LocalColourMatrix.v0.y;
        colours[0].z = dynamic->LocalColourMatrix.v0.z;
        colours[1].x = dynamic->LocalColourMatrix.v1.x;
        colours[1].y = dynamic->LocalColourMatrix.v1.y;
        colours[1].z = dynamic->LocalColourMatrix.v1.z;
        colours[2].x = dynamic->LocalColourMatrix.v2.x;
        colours[2].y = dynamic->LocalColourMatrix.v2.y;
        colours[2].z = dynamic->LocalColourMatrix.v2.z;
        bVector4 black={};
        black.x = black.y = black.z = black.w = 0.0f;
        for (int i = 0; i < 2; ++i)
        {
            D3DLIGHT9 light = {};
            light.Diffuse.r = fixedLightDiffuseScale * colours[i].x;
            light.Diffuse.g = fixedLightDiffuseScale * colours[i].y;
            light.Diffuse.b = fixedLightDiffuseScale * colours[i].z;
            light.Ambient.r = black.x;
            light.Ambient.g = black.y;
            light.Ambient.b = black.z;
            light.Ambient.a = black.w;
            light.Specular.r = fixedLightSpecularScale * colours[i].x;
            light.Specular.g = fixedLightSpecularScale * colours[i].y;
            light.Specular.b = fixedLightSpecularScale * colours[i].z;
            light.Type = D3DLIGHT_DIRECTIONAL;
            __declspec(align(16)) bVector4 worldDirection;
            bMulMatrix(&worldDirection, localWorld, &directions[i]);
            light.Direction.x = -worldDirection.x;
            light.Direction.y = -worldDirection.y;
            light.Direction.z = -worldDirection.z;
            graphicsDevice->SetLight(i, &light);
            if (!(std::fabs(light.Direction.x) < 9.999999747378752e-05f) ||
                !(std::fabs(light.Direction.y) < 9.999999747378752e-05f) ||
                !(std::fabs(light.Direction.z) < 9.999999747378752e-05f))
                graphicsDevice->LightEnable(i, 1);
        }
        graphicsDevice->LightEnable(2, 1);
        return;
    }
    D3DXHANDLE handle = currentGraphicsEffect->Parameters[58].Handle;
    if (handle)
        currentGraphicsEffect->Effect->SetMatrix(handle,
            reinterpret_cast<const D3DXMATRIX*>(&dynamic->LocalColourMatrix));
    handle = currentGraphicsEffect->Parameters[59].Handle;
    if (handle)
        currentGraphicsEffect->Effect->SetMatrix(handle,
            reinterpret_cast<const D3DXMATRIX*>(&dynamic->LocalDirectionMatrix));
}

// PC006C76E0..006C7CEF. All original material components, fixed-function
// intermediate stores, alpha/reflection suppression and effect parameters.
void SetGraphicsLightMaterial(eLightMaterial* material,unsigned int flags)
{
    const eLightMaterialData& data = material->feData;
    __declspec(align(16)) bVector4 diffuseMinimum, diffuseDelta;
    diffuseMinimum.x = static_cast<float>(static_cast<long double>(data.DiffuseMinR) * data.DiffuseMinScale);
    diffuseMinimum.y = static_cast<float>(static_cast<long double>(data.DiffuseMinG) * data.DiffuseMinScale);
    diffuseMinimum.z = static_cast<float>(static_cast<long double>(data.DiffuseMinB) * data.DiffuseMinScale);
    diffuseMinimum.w = data.DiffuseMinA;
    diffuseDelta.x = static_cast<float>(static_cast<long double>(data.DiffuseMaxR) * data.DiffuseMaxScale - diffuseMinimum.x);
    diffuseDelta.y = static_cast<float>(static_cast<long double>(data.DiffuseMaxG) * data.DiffuseMaxScale - diffuseMinimum.y);
    diffuseDelta.z = static_cast<float>(static_cast<long double>(data.DiffuseMaxB) * data.DiffuseMaxScale - diffuseMinimum.z);
    diffuseDelta.w = static_cast<float>((static_cast<float>(data.DiffuseMaxA) - diffuseMinimum.w) * 0.25f);
    float intensity;
    std::memcpy(&intensity, pcTimeOfDayState + 0x60, 4);
    const long double specularMinimumScale = static_cast<long double>(intensity) * data.SpecularMinScale;
    const float specularMaximumScale = static_cast<float>(static_cast<long double>(intensity) * data.SpecularMaxScale);
    __declspec(align(16)) bVector4 specularMinimum, specularDelta;
    specularMinimum.x = static_cast<float>(specularMinimumScale * data.SpecularMinR);
    specularMinimum.y = static_cast<float>(specularMinimumScale * data.SpecularMinG);
    specularMinimum.z = static_cast<float>(specularMinimumScale * data.SpecularMinB);
    specularMinimum.w = 0;
    specularDelta.x = static_cast<float>(static_cast<long double>(specularMaximumScale) * data.SpecularMaxR - specularMinimum.x);
    specularDelta.y = static_cast<float>(static_cast<long double>(specularMaximumScale) * data.SpecularMaxG - specularMinimum.y);
    specularDelta.z = static_cast<float>(static_cast<long double>(specularMaximumScale) * data.SpecularMaxB - specularMinimum.z);
    specularDelta.w = 0;
    const float environmentScale = currentGraphicsEffect->UsesPixelShader ? 1.0f : 0.5f;
    __declspec(align(16)) bVector4 environmentMinimum, environmentDelta;
    environmentMinimum.x = static_cast<float>((static_cast<long double>(data.EnvmapMinR) * data.EnvmapMinScale) * environmentScale);
    environmentMinimum.y = static_cast<float>((static_cast<long double>(data.EnvmapMinG) * data.EnvmapMinScale) * environmentScale);
    environmentMinimum.z = static_cast<float>((static_cast<long double>(data.EnvmapMinB) * data.EnvmapMinScale) * environmentScale);
    environmentMinimum.w = 0;
    environmentDelta.x = static_cast<float>((static_cast<long double>(data.EnvmapMaxR) * data.EnvmapMaxScale) * environmentScale - environmentMinimum.x);
    environmentDelta.y = static_cast<float>((static_cast<long double>(data.EnvmapMaxG) * data.EnvmapMaxScale) * environmentScale - environmentMinimum.y);
    environmentDelta.z = static_cast<float>((static_cast<long double>(data.EnvmapMaxB) * data.EnvmapMaxScale) * environmentScale - environmentMinimum.z);
    environmentDelta.w = 0;
    if ((flags & 0x100u) && pcVideoSettingsWords[2] && !(flags & 0x80u))
    {
        { const bVector4 newValue={ 0, 0, 0, 0 }; diffuseMinimum=newValue; }
        { const bVector4 newValue={ 0, 0, 0, 0 }; diffuseDelta=newValue; }
        { const bVector4 newValue={ 0, 0, 0, 0 }; specularMinimum=newValue; }
        { const bVector4 newValue={ 0, 0, 0, 0 }; specularDelta=newValue; }
    }
    if (currentGraphicsEffect->ShaderIndex == 4 && !currentGraphicsEffect->UsesPixelShader)
    {
        D3DMATERIAL9 fixedMaterial;
        fixedMaterial.Diffuse.r = static_cast<float>(static_cast<float>(diffuseDelta.x) * 0.5f + diffuseMinimum.x);
        fixedMaterial.Diffuse.g = static_cast<float>(static_cast<float>(diffuseDelta.y) * 0.5f + diffuseMinimum.y);
        fixedMaterial.Diffuse.b = static_cast<float>(static_cast<float>(diffuseDelta.z) * 0.5f + diffuseMinimum.z);
        fixedMaterial.Diffuse.a = 1.0f;
        { const D3DCOLORVALUE newValue={ 1, 1, 1, 1 }; fixedMaterial.Ambient=newValue; }
        fixedMaterial.Specular.r = static_cast<float>(static_cast<float>(specularDelta.x) * 0.5f + specularMinimum.x);
        fixedMaterial.Specular.g = static_cast<float>(static_cast<float>(specularDelta.y) * 0.5f + specularMinimum.y);
        fixedMaterial.Specular.b = static_cast<float>(static_cast<float>(specularDelta.z) * 0.5f + specularMinimum.z);
        fixedMaterial.Specular.a = 1.0f;
        { const D3DCOLORVALUE newValue={ 0, 0, 0, 1 }; fixedMaterial.Emissive=newValue; }
        __declspec(align(16)) bVector4 environment;
        environment.x = static_cast<float>(static_cast<float>(environmentDelta.x) * 0.25f + environmentMinimum.x);
        environment.y = static_cast<float>(static_cast<float>(environmentDelta.y) * 0.25f + environmentMinimum.y);
        environment.z = static_cast<float>(static_cast<float>(environmentDelta.z) * 0.25f + environmentMinimum.z);
        const long double widePower = static_cast<long double>(fixedMaterialSpecularPowerScale) * data.SpecularPower;
        fixedMaterial.Power = static_cast<float>(widePower);
        if (widePower < 0.10000000149011612f)
            fixedMaterial.Power = 0.10000000149011612f;
        else if (fixedMaterial.Power > 20.0f)
            fixedMaterial.Power = 20.0f;
        graphicsDevice->SetMaterial(&fixedMaterial);
        const unsigned int alpha = static_cast<unsigned int>(static_cast<long long>(
            (static_cast<float>(diffuseDelta.w) + diffuseMinimum.w) * 128.0f));
        const unsigned int blue = static_cast<unsigned int>(static_cast<long long>(static_cast<long double>(environment.z) * 255.0f));
        const unsigned int green = static_cast<unsigned int>(static_cast<long long>(static_cast<long double>(environment.y) * 255.0f));
        const unsigned int red = static_cast<unsigned int>(static_cast<long long>(static_cast<long double>(environment.x) * 255.0f));
        const unsigned int packed = (((((alpha << 8) | blue) << 8) | green) << 8) | red;
        graphicsDevice->SetRenderState(D3DRS_TEXTUREFACTOR, packed);
        return;
    }
    if (currentGraphicsEffect->ShaderIndex != 4 && currentGraphicsEffect->ShaderIndex != 2)
        return;
    currentGraphicsEffect->Effect->SetVector(currentGraphicsEffect->Parameters[14].Handle,
        reinterpret_cast<const D3DXVECTOR4*>(&diffuseMinimum));
    currentGraphicsEffect->Effect->SetVector(currentGraphicsEffect->Parameters[15].Handle,
        reinterpret_cast<const D3DXVECTOR4*>(&diffuseDelta));
    if (currentGraphicsEffect->ShaderIndex != 4)
        return;
    currentGraphicsEffect->Effect->SetVector(currentGraphicsEffect->Parameters[81].Handle,
        reinterpret_cast<const D3DXVECTOR4*>(&specularMinimum));
    currentGraphicsEffect->Effect->SetVector(currentGraphicsEffect->Parameters[83].Handle,
        reinterpret_cast<const D3DXVECTOR4*>(&specularDelta));
    currentGraphicsEffect->Effect->SetVector(currentGraphicsEffect->Parameters[22].Handle,
        reinterpret_cast<const D3DXVECTOR4*>(&environmentMinimum));
    currentGraphicsEffect->Effect->SetVector(currentGraphicsEffect->Parameters[21].Handle,
        reinterpret_cast<const D3DXVECTOR4*>(&environmentDelta));
    currentGraphicsEffect->Effect->SetFloat(currentGraphicsEffect->Parameters[82].Handle,
        materialSpecularPowerScale * data.SpecularPower);
    currentGraphicsEffect->Effect->SetFloat(currentGraphicsEffect->Parameters[23].Handle,
        materialEnvironmentPowerScale * data.EnvmapPower);
}

// Literal31-entry PC table008F9B60, including the stored names, original
// resource strings and all sixteen element records per entry.
#pragma data_seg(push, ".data$D14")
GraphicsEffectDefinition graphicsEffectDefinitions[31] =
{
    { "WorldShader", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\world.efx", "IDI_WORLD_FX", 0 },
    { "WorldReflectShader", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 1, 4 }, { 3, 9 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\worldreflect.efx", "IDI_WORLDREFLECT_FX", 1 },
    { "WorldBoneShader", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 2, 7 }, { 2, 8 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\worldbone.efx", "IDI_WORLDBONE_FX", 1 },
    { "WorldNormalMap", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 1, 4 }, { 3, 9 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\worldnormalmap.efx", "IDI_WORLDNORMALMAP_FX", 0 },
    { "CarShader", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\car.efx", "IDI_CAR_FX", 1 },
    { "GlossyWindow", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\GlossyWindow.efx", "IDI_GLOSSYWINDOW_FX", 0 },
    { "billboardshader", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\tree.efx", "IDI_TREE_FX", 0 },
    { "WorldMinShader", { { 2, 0 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\worldmin.efx", "IDI_WORLDMIN_FX", 0 },
    { "WorldNoFogShader", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\worldnofog.efx", "IDI_WORLDNOFOG_FX", 0 },
    { "FEShader", { { 2, 0 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\fe.efx", "IDI_FE_FX", 0 },
    { "FEMaskShader", { { 2, 0 }, { 4, 2 }, { 1, 3 }, { 1, 4 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\fe_mask.efx", "IDI_FE_MASK_FX", 0 },
    { "FilterShader", { { 2, 0 }, { 4, 2 }, { 1, 3 }, { 1, 4 }, { 1, 5 }, { 1, 6 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\filter.efx", "IDI_FILTER_FX", 1 },
    { "OverbrightShader", { { 2, 0 }, { 4, 2 }, { 1, 3 }, { 1, 4 }, { 1, 5 }, { 1, 6 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\overbright.efx", "IDI_OVERBRIGHT_FX", 0 },
    { "ScreenFilterShader", { { 2, 0 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\screenfilter.efx", "IDI_SCREENFILTER_FX", 0 },
    { "RainDropShader", { { 2, 0 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\rain_drop.efx", "IDI_RAIN_DROP_FX", 0 },
    { "RunwayLightShader", { { 2, 0 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\runwaylight.efx", "IDI_RUNWAYLIGHT_FX", 0 },
    { "VisualTreatmentShader", { { 3, 0 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\visualtreatment.efx", "IDI_VISUALTREATMENT_FX", 0 },
    { "WorldPrelitShader", { { 2, 0 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\worldprelit.efx", "IDI_WORLDPRELIT_FX", 0 },
    { "ParticlesShader", { { 2, 0 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\Particles.efx", "IDI_PARTICLES_FX", 0 },
    { "skyshader", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 1, 4 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\skybox.efx", "IDI_SKYBOX_FX", 0 },
    { "shadow_map_mesh", { { 2, 0 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\shadow_map_mesh.efx", "IDI_SHADOW_MAP_MESH_FX", 0 },
    { "SkyboxCurrentGen", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\skybox_cg.efx", "IDI_SKYBOX_CG_FX", 0 },
    { "ShadowPolyCurrentGen", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\shadow_cg.efx", "IDI_SHADOW_CG_FX", 0 },
    { "CarShadowMapShader", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\car_shadow_map.efx", "IDI_CAR_SHADOW_MAP_FX", 0 },
    { "WorldDepthShader", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\worlddepth.efx", "IDI_WORLDDEPTH_FX", 0 },
    { "WorldNormalMapDepth", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 1, 4 }, { 3, 9 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\worldnormalmapdepth.efx", "IDI_WORLDNORMALMAPDEPTH_FX", 0 },
    { "CarShaderDepth", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\cardepth.efx", "IDI_CARDEPTH_FX", 1 },
    { "GlossyWindowDepth", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\GlossyWindowDepth.efx", "IDI_GLOSSYWINDOWDEPTH_FX", 0 },
    { "TreeDepthShader", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\treedepth.efx", "IDI_TREEDEPTH_FX", 0 },
    { "shadow_map_mesh_depth", { { 2, 0 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\shadow_map_mesh_depth.efx", "IDI_SHADOW_MAP_MESH_DEPTH_FX", 0 },
    { "NormalMapNoFog", { { 2, 0 }, { 2, 1 }, { 4, 2 }, { 1, 3 }, { 1, 4 }, { 3, 9 }, { 8, 10 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, "fx\\worldnormalmapnofog.efx", "IDI_WORLDNORMALMAPNOFOG_FX", 0 },
#pragma data_seg(pop)
};

// The exact102 semantic strings passed to bStrCpy and bStringHash by
// the native base constructor. Their case and spelling are significant.
static inline void InitializeEffectParameter(GraphicsEffectParameter*& parameters, int index, const char* semantic)
{
    ::new (static_cast<void*>(parameters + index)) GraphicsEffectParameter;
    bStrCpy(parameters[index].Semantic, semantic);
    parameters[index].SemanticHash = bStringHash(semantic);
    parameters[index].Handle = 0;
}

static const unsigned int graphicsVertexTypes[8] = { 0, 1, 2, 3, 4, 0, 0, 0 };
static const unsigned int graphicsVertexUsages[10] = { 0, 3, 10, 5, 5, 5, 5, 1, 2, 6 };
static const unsigned char graphicsVertexUsageIndices[10] = { 0, 0, 0, 0, 1, 2, 3, 0, 0, 0 };
static const unsigned int graphicsVertexTypeSizes[8] = { 4, 8, 12, 16, 4, 0, 0, 0 };

// PC006C3D20..006C5038. Fields not assigned by native remain uninitialized.
GraphicsEffect::GraphicsEffect()
{
    UsesPixelShader = false;
    Parameters = static_cast<GraphicsEffectParameter*>(
        ::operator new(sizeof(GraphicsEffectParameter) * 102));
    for (int i = 0; i < 4; ++i)
    {
        ShadowTechniqueIndices[i] = -1;
        ShadowTechniqueShaderLevels[i] = -1;
    }
    GraphicsEffectParameter* ambient = ::new (static_cast<void*>(Parameters)) GraphicsEffectParameter;
    MaximumShadowLevel = 0;
    bStrCpy(ambient->Semantic, "AMBIENT");
    Parameters[0].SemanticHash = bStringHash("AMBIENT");
    Parameters[0].Handle = 0;
    InitializeEffectParameter(Parameters, 1, "AMBIENTCOEFF");
    InitializeEffectParameter(Parameters, 2, "AMBIENTCOLOUR");
    InitializeEffectParameter(Parameters, 3, "BLENDSTATE");
    InitializeEffectParameter(Parameters, 4, "BASEMAGTEXTUREFILTER");
    InitializeEffectParameter(Parameters, 5, "BASEMINTEXTUREFILTER");
    InitializeEffectParameter(Parameters, 6, "BASEMIPTEXTUREFILTER");
    InitializeEffectParameter(Parameters, 7, "BASETEXTUREFILTERPARAM");
    InitializeEffectParameter(Parameters, 8, "BLENDMATRICES");
    InitializeEffectParameter(Parameters, 9, "COLORWRITEMODE");
    InitializeEffectParameter(Parameters, 10, "CLOUDSCROLL");
    InitializeEffectParameter(Parameters, 11, "CULL_MODE");
    InitializeEffectParameter(Parameters, 12, "DIFFUSECOLOUR");
    InitializeEffectParameter(Parameters, 13, "DiffuseMap");
    InitializeEffectParameter(Parameters, 14, "DIFFUSEMIN");
    InitializeEffectParameter(Parameters, 15, "DIFFUSERANGE");
    InitializeEffectParameter(Parameters, 16, "DIFFUSETEX");
    InitializeEffectParameter(Parameters, 17, "DISPLACEMAP");
    InitializeEffectParameter(Parameters, 18, "DOFFALLOFF");
    InitializeEffectParameter(Parameters, 19, "DOFOFFSET1");
    InitializeEffectParameter(Parameters, 20, "DOFOFFSET2");
    InitializeEffectParameter(Parameters, 21, "ENVMAPANGE");
    InitializeEffectParameter(Parameters, 22, "ENVMAPMIN");
    InitializeEffectParameter(Parameters, 23, "ENVMAPPOWER");
    InitializeEffectParameter(Parameters, 24, "EnvMapTexture");
    InitializeEffectParameter(Parameters, 25, "FFAMBIENTCOLOR");
    InitializeEffectParameter(Parameters, 26, "FFSKYBLENDFACTOR");
    InitializeEffectParameter(Parameters, 27, "FFSKYCOLOR");
    InitializeEffectParameter(Parameters, 28, "FECOLORWRITEFLAG");
    InitializeEffectParameter(Parameters, 29, "FEMaskMap");
    InitializeEffectParameter(Parameters, 30, "FILTERBLEND");
    InitializeEffectParameter(Parameters, 31, "FILTERTEXTURE0");
    InitializeEffectParameter(Parameters, 32, "FILTERTEXTURE1");
    InitializeEffectParameter(Parameters, 33, "FILTERTEXTURE2");
    InitializeEffectParameter(Parameters, 34, "FILTERTEXTURE3");
    InitializeEffectParameter(Parameters, 35, "FILTERWEIGHTS");
    InitializeEffectParameter(Parameters, 36, "FOCALRANGE");
    InitializeEffectParameter(Parameters, 37, "FOGCOLOR");
    InitializeEffectParameter(Parameters, 38, "FOGON");
    InitializeEffectParameter(Parameters, 39, "FOG_BR_PLUS_BM");
    InitializeEffectParameter(Parameters, 40, "FOG_ONE_OVER_BRBM");
    InitializeEffectParameter(Parameters, 41, "FOG_CONST_1");
    InitializeEffectParameter(Parameters, 42, "FOG_CONST_2");
    InitializeEffectParameter(Parameters, 43, "FOG_CONST_3");
    InitializeEffectParameter(Parameters, 44, "FOGVALUE");
    InitializeEffectParameter(Parameters, 45, "GAINMAP");
    InitializeEffectParameter(Parameters, 46, "HARMONIC");
    InitializeEffectParameter(Parameters, 47, "HEADLIGHTCLIPMAT");
    InitializeEffectParameter(Parameters, 48, "HEADLIGHTCLIPTEX");
    InitializeEffectParameter(Parameters, 49, "HEADLIGHTCOLOR");
    InitializeEffectParameter(Parameters, 50, "HEADLIGHTTEX");
    InitializeEffectParameter(Parameters, 51, "HEADLIGHTWVP");
    InitializeEffectParameter(Parameters, 52, "HeightMapTexture");
    InitializeEffectParameter(Parameters, 53, "INVSHADOWSTRENGTH");
    InitializeEffectParameter(Parameters, 54, "LIGHTCOLOR");
    InitializeEffectParameter(Parameters, 55, "LIGHTDIR");
    InitializeEffectParameter(Parameters, 56, "LOCALEYEPOS");
    InitializeEffectParameter(Parameters, 57, "LOCALLIGHTDIRVEC");
    InitializeEffectParameter(Parameters, 58, "LOCALCOLOURMATRIX");
    InitializeEffectParameter(Parameters, 59, "LOCALDIRECTIONMATRIX");
    InitializeEffectParameter(Parameters, 60, "MOTIONALPHA");
    InitializeEffectParameter(Parameters, 61, "NormalMapTexture");
    InitializeEffectParameter(Parameters, 62, "OPACITYMAPTEXTURE");
    InitializeEffectParameter(Parameters, 63, "OVERBRIGHTGREYSCALE");
    InitializeEffectParameter(Parameters, 64, "OVERBRIGHTOFFSET");
    InitializeEffectParameter(Parameters, 67, "RAMPMAP");
    InitializeEffectParameter(Parameters, 65, "RAINDROPOFFSET");
    InitializeEffectParameter(Parameters, 66, "RAINDROPALPHA");
    InitializeEffectParameter(Parameters, 68, "REFLECTEDPROJ");
    InitializeEffectParameter(Parameters, 69, "REFLECTEDTEX");
    InitializeEffectParameter(Parameters, 70, "REFLECTEDTEXMIN");
    InitializeEffectParameter(Parameters, 71, "SATURATIONSCALE");
    InitializeEffectParameter(Parameters, 72, "SCREENOFFSET");
    InitializeEffectParameter(Parameters, 73, "SHADOWCOLORMAP");
    InitializeEffectParameter(Parameters, 74, "SHADOWCURRENTGEN_COLOR");
    InitializeEffectParameter(Parameters, 75, "SHADOWLEVEL");
    InitializeEffectParameter(Parameters, 76, "SHADOWMAP");
    InitializeEffectParameter(Parameters, 77, "SHADOWMAPSCALE");
    InitializeEffectParameter(Parameters, 78, "SHADOWTRANSFORM");
    InitializeEffectParameter(Parameters, 79, "SPECULARCOLOUR");
    InitializeEffectParameter(Parameters, 80, "SPECULARMAPTEXTURE");
    InitializeEffectParameter(Parameters, 81, "SPECULARMIN");
    InitializeEffectParameter(Parameters, 82, "SPECULARPOWER");
    InitializeEffectParameter(Parameters, 83, "SPECULARRANGE");
    InitializeEffectParameter(Parameters, 84, "SPLINE");
    InitializeEffectParameter(Parameters, 85, "SKYMORPHALPHA");
    InitializeEffectParameter(Parameters, 86, "SKYMORPHALPHA2");
    InitializeEffectParameter(Parameters, 87, "SKYMORPHTEXTURE");
    InitializeEffectParameter(Parameters, 88, "SKYRGBA");
    InitializeEffectParameter(Parameters, 89, "SKY_TEXTURE_MISC_1");
    InitializeEffectParameter(Parameters, 90, "SKY_TEXTURE_MISC_2");
    InitializeEffectParameter(Parameters, 91, "SKY_TEXTURE_MISC_3");
    InitializeEffectParameter(Parameters, 92, "SKY_DIFFUSESCALE");
    InitializeEffectParameter(Parameters, 93, "SUNCOLOR");
    InitializeEffectParameter(Parameters, 94, "TEXTUREOFFSET");
    InitializeEffectParameter(Parameters, 95, "TEXTUREOFFSETMATRIX");
    InitializeEffectParameter(Parameters, 96, "TINTCOLOR");
    InitializeEffectParameter(Parameters, 97, "LOCALWORLD");
    InitializeEffectParameter(Parameters, 98, "WINDOWREFLECTION");
    InitializeEffectParameter(Parameters, 99, "WORLDLIGHTDIRVEC");
    InitializeEffectParameter(Parameters, 100, "WORLDVIEW");
    InitializeEffectParameter(Parameters, 101, "WORLDVIEWPROJECTION");
    Effect = 0;
}

// PC006C5040..006C508B.
GraphicsEffect::~GraphicsEffect()
{
    ::operator delete(Parameters);
    if (Effect)
    {
        Effect->OnLostDevice();
        Effect->Release();
        Effect = 0;
    }
    if (VertexDeclaration)
    {
        VertexDeclaration->Release();
        VertexDeclaration = 0;
    }
}

// PC006C5450..006C5489. The native stack argument is unused; HRESULT
// from the final SDK call remains in EAX.
HRESULT GraphicsEffect::Begin(unsigned int unused )
{
    currentGraphicsEffect = this;
    Setup();
    graphicsDevice->SetVertexDeclaration(VertexDeclaration);
    unsigned int passes;
    return Effect->Begin(&passes, 0);
}

// PC006C5490..006C54B0.
HRESULT GraphicsEffect::End()
{
    Cleanup();
    const HRESULT result = Effect->End();
    currentGraphicsEffect = 0;
    return result;
}

// PC006C54B0..006C54C4.
HRESULT GraphicsEffect::BeginPass(unsigned int pass)
{
    return Effect->BeginPass(pass);
}

// PC006C54D0..006C54DD.
HRESULT GraphicsEffect::CommitChanges()
{
    return Effect->CommitChanges();
}

// PC006C54E0..006C54ED.
HRESULT GraphicsEffect::EndPass()
{
    return Effect->EndPass();
}

// PC006C54F0..006C54FC.
GraphicsEffect* GetGraphicsEffect(int index)
{
    return graphicsEffects[index];
}

// PC006C5500..006C557E. Matching is by semantic hash, with the first
// matching native entry retained. Unmatched old handles are not cleared.
void GraphicsEffect::BindParameters()
{
    D3DXEFFECT_DESC description;
    Effect->GetDesc(&description);
    for (unsigned int i = 0; i < description.Parameters(); ++i)
    {
        const D3DXHANDLE handle = Effect->GetParameter(0, i);
        D3DXPARAMETER_DESC parameter;
        Effect->GetParameterDesc(handle, &parameter);
        if (parameter.Semantic())
        {
            const unsigned int hash = bStringHash(parameter.Semantic());
            for (int j = 0; j < 102; ++j)
                if (Parameters[j].SemanticHash == hash)
                {
                    Parameters[j].Handle = handle;
                    break;
                }
        }
    }
}

// PC006C5E60..006C6010. Native parameter indices correspond to the
// semantic table above; each independent null check and absent check stays.
void GraphicsEffect::ConfigureDefaultEffectParameters()
{
    if (Parameters[11].Handle)
        Effect->SetInt(Parameters[11].Handle, 1);
    if (Parameters[3].Handle)
    {
        effectBlendState[0] = 0;
        effectBlendState[1] = 0;
        effectBlendState[2] = 0;
        effectBlendState[3] = 5;
        effectBlendState[4] = 6;
        Effect->SetIntArray(Parameters[3].Handle, effectBlendState, 5);
    }
    if (Parameters[5].Handle)
    {
        int filter = 2;
        if (pcVideoSettingsWords[26] == 2 &&
                (graphicsCapabilities.TextureFilterCaps & 0x400) &&
                graphicsAdapterIdentifier.VendorId != 0x102B)
            filter = 3;
        Effect->SetInt(Parameters[5].Handle, filter);
    }
    if (Parameters[4].Handle)
    {
        int filter = 2;
        if (pcVideoSettingsWords[26] == 2 &&
                (graphicsCapabilities.TextureFilterCaps & 0x4000000) &&
                graphicsAdapterIdentifier.VendorId != 0x102B)
            filter = 3;
        Effect->SetInt(Parameters[4].Handle, filter);
    }
    if (Parameters[6].Handle)
        Effect->SetInt(Parameters[6].Handle, pcVideoSettingsWords[26] != 0 ? 2 : 1);
    if (Parameters[38].Handle)
        Effect->SetInt(Parameters[38].Handle, 1);
    if (Parameters[7].Handle)
        Effect->SetInt(Parameters[7].Handle, pcVideoSettingsWords[26] == 2 ?
            static_cast<int>(graphicsCapabilities.MaxAnisotropy) : 1);
    if (Parameters[28].Handle)
        Effect->SetInt(Parameters[28].Handle, 15);
    if (ShaderIndex == 11)
        Effect->SetInt(Parameters[9].Handle, 15);
}

// PC006C6080..006C60E9. Original PE imports D3DXCreateEffectFromResourceA
// from d3dx9_26.dll. The returned error buffer has no native cleanup here.
void GraphicsEffect::ReloadCompiledEffect()
{
    if (Effect)
    {
        Effect->OnLostDevice();
        Effect->Release();
        Effect = 0;
    }
    ID3DXBuffer* errors;
    D3DXCreateEffectFromResourceA(graphicsDevice, 0,
        graphicsEffectDefinitions[ShaderIndex].ResourceName, 0, 0,
        0, effectPool, &Effect, &errors);
    BindParameters();
    ConfigureDefaultEffectParameters();
}

// PC006D5C10..006D5FD9, including all native special-technique cases.
// The general path returns immediately after accepting a technique.
void GraphicsEffect::Load(int shaderIndex)
{
    if (Effect)
    {
        Effect->Release();
        Effect = 0;
    }
    const unsigned int device = graphicsAdapterIdentifier.DeviceId;
    const unsigned int vendor = graphicsAdapterIdentifier.VendorId;
    ShaderIndex = shaderIndex;
    const GraphicsEffectDefinition& definition = graphicsEffectDefinitions[shaderIndex];
    D3DVERTEXELEMENT9 declaration[16];
    int count = 0;
    int stride = 0;
    while (definition.Elements[count].Type != 8)
    {
        const int type = definition.Elements[count].Type;
        const int semantic = definition.Elements[count].Semantic;
        declaration[count].Type = static_cast<BYTE>(graphicsVertexTypes[type]);
        declaration[count].Method = 0;
        declaration[count].Usage = static_cast<BYTE>(graphicsVertexUsages[semantic]);
        declaration[count].UsageIndex = graphicsVertexUsageIndices[semantic];
        declaration[count].Offset = static_cast<WORD>(stride);
        stride += graphicsVertexTypeSizes[type];
        declaration[count].Stream = 0;
        ++count;
    }
    declaration[count].Stream = 0xFF;
    declaration[count].Offset = 0;
    declaration[count].Type = D3DDECLTYPE_UNUSED;
    declaration[count].Method = 0;
    declaration[count].Usage = 0;
    declaration[count].UsageIndex = 0;
    graphicsDevice->CreateVertexDeclaration(declaration, &VertexDeclaration);
    VertexStride = stride;
    ReloadCompiledEffect();

    D3DXEFFECT_DESC description;
    Technique = 0;
    Effect->GetDesc(&description);
    for (unsigned int i = 0; i < description.Techniques(); ++i)
    {
        const D3DXHANDLE technique = Effect->GetTechnique(i);
        if (!technique)
            continue;
        D3DXHANDLE annotation = Effect->GetAnnotationByName(technique, "shader");
        int shaderLevel = 0;
        int shadowLevel = 0;
        if (annotation)
            Effect->GetInt(annotation, &shaderLevel);
        annotation = Effect->GetAnnotationByName(technique, "shadowLevel");
        if (annotation)
            Effect->GetInt(annotation, &shadowLevel);
        if (shaderLevelLimit != -1 && shaderLevelLimit < shaderLevel)
            continue;

        if (graphicsAdapterIdentifier.VendorId == 0x10DE)
        {
            if (graphicsCapabilities.PixelShaderVersion < 0xFFFF0300u &&
                    graphicsAdapterIdentifier.DeviceId != 0x330 &&
                    graphicsAdapterIdentifier.DeviceId != 0x331 &&
                    graphicsAdapterIdentifier.DeviceId != 0x332 &&
                    graphicsAdapterIdentifier.DeviceId != 0x333 &&
                    graphicsAdapterIdentifier.DeviceId != 0x334 &&
                    limitLegacyNvidiaShaders && shaderLevel > 1)
                continue;
        }
        else if (graphicsAdapterIdentifier.VendorId == 0x8086 &&
                (graphicsAdapterIdentifier.DeviceId == 0x2772 ||
                 graphicsAdapterIdentifier.DeviceId == 0x2582) && shaderLevel > 0)
            continue;

        if (shaderIndex == 1)
        {
            if (vendor == 0x1039)
            {
                if (static_cast<int>(i) < 3)
                    continue;
            }
            else if (vendor == 0x8086 && device == 0x2572 && static_cast<int>(i) < 3)
                continue;
        }
        else if (((shaderIndex == 4 && vendor == 0x102B) ||
                  (shaderIndex == 11 && vendor == 0x1039)) && i == 0)
            continue;

        if (Effect->ValidateTechnique(technique) != 0)
            continue;
        switch (ShaderIndex)
        {
        case 0: case 1: case 3: case 4: case 5: case 18:
            if (shadowLevel == 0)
            {
                if (ShadowTechniqueShaderLevels[0] >= shaderLevel)
                    continue;
                ShadowTechniqueShaderLevels[0] = shaderLevel;
                ShadowTechniqueIndices[shadowLevel] = i;
            }
            else if (shadowDepthFormatMode == 1)
            {
                if (shadowLevel >= 4)
                    continue;
                if (ShadowTechniqueShaderLevels[shadowLevel] < shaderLevel)
                {
                    ShadowTechniqueShaderLevels[shadowLevel] = shaderLevel;
                    ShadowTechniqueIndices[shadowLevel] = i;
                }
            }
            else if (shadowDepthFormatMode == 2)
            {
                if (shadowLevel >= 4)
                    shadowLevel -= 3;
                else if (shadowLevel > 0)
                    continue;
                if (ShadowTechniqueShaderLevels[shadowLevel] < shaderLevel)
                {
                    ShadowTechniqueShaderLevels[shadowLevel] = shaderLevel;
                    ShadowTechniqueIndices[shadowLevel] = i;
                }
            }
            else if (shadowLevel > 0)
                continue;
            if (shadowLevel > MaximumShadowLevel)
                MaximumShadowLevel = shadowLevel;
            Technique = technique;
            TechniqueIndex = i;
            UsesPixelShader = true;
            break;
        default:
            if (ShadowTechniqueShaderLevels[0] == -1 ||
                    shaderLevel > ShadowTechniqueShaderLevels[0])
            {
                UsesPixelShader = shaderLevel > 0;
                ShadowTechniqueShaderLevels[0] = shaderLevel;
                TechniqueIndex = i;
                Technique = technique;
                D3DXTECHNIQUE_DESC techniqueDescription;
                Effect->GetTechniqueDesc(technique, &techniqueDescription);
                NumPasses = techniqueDescription.Passes();
                return;
            }
            break;
        }
    }
}

// PC006D7500..006D7623. All three native jump tables have exactly the
// same six special shader IDs. Native null/SDK failure behavior is retained.
#pragma optimize("s", on)
#pragma inline_depth(1)
void UpdateGraphicsEffectTechniques()
{
    if (!effectPool)
        D3DXCreateEffectPool(&effectPool);
    D3DXTECHNIQUE_DESC description;
    for (int i = 0; i < 31; ++i)
    {
        GraphicsEffect* effect = graphicsEffects[i];
        if (!effect->Effect)
            effect->ReloadCompiledEffect();
        switch (effect->ShaderIndex)
        {
        case 0: case 1: case 3: case 4: case 5: case 18:
        {
            int level = selectedShadowLevel;
            while (level >= 0 && effect->ShadowTechniqueIndices[level] == -1)
                --level;
            if (level < 0)
                effect->Technique = 0;
            else
            {
                effect->TechniqueIndex = effect->ShadowTechniqueIndices[level];
                effect->Technique = effect->Effect->GetTechnique(effect->TechniqueIndex);
                effect->UsesPixelShader = effect->ShadowTechniqueShaderLevels[level] > 0;
                effect->ActiveShadowLevel = level;
                effect->Effect->SetTechnique(effect->Technique);
            }
            break;
        }
        default:
            if (effect->Technique)
            {
                effect->Technique = effect->Effect->GetTechnique(effect->TechniqueIndex);
                effect->Effect->SetTechnique(effect->Technique);
            }
            break;
        }
        switch (effect->ShaderIndex)
        {
        case 0: case 1: case 3: case 4: case 5: case 18:
            effect->Effect->GetTechniqueDesc(effect->Technique, &description);
            effect->NumPasses = description.Passes();
            break;
        }
        if (effect->ShaderIndex == 4 && bStrCmp(description.Name(), "car_no_env_fixed") == 0)
        {
            pcMaximumVideoSettingsWords[2] = 0;
            pcVideoSettingsWords[2] = 0;
            pcMaximumVideoSettingsWords[3] = 0;
        }
    }
}
#pragma inline_depth()
#pragma optimize("", on)

// PC006C5D20..006C5D65. The native code dereferences each table entry
// before testing Effect, and leaves entries with no Effect allocated.
void ReleaseGraphicsEffects()
{
    for (int i = 0; i < 31; ++i)
    {
        GraphicsEffect* effect = graphicsEffects[i];
        if (effect->Effect)
        {
            delete graphicsEffects[i];
            graphicsEffects[i] = 0;
        }
    }
    if (effectPool)
    {
        effectPool->Release();
        effectPool = 0;
    }
}

// PC006C6300..006C644B. The native upper clamps choose1 for unordered
// values. Its standalone vector-normalization call is preserved.
#pragma inline_depth(0)
void SetEffectDiffuseLighting(GraphicsEffect* effect)
{
    unsigned char* state = pcTimeOfDayState;
    __declspec(align(16)) D3DXVECTOR4 colour;
    std::memcpy(&colour, state + 0x20, sizeof(colour));
    float product = static_cast<float>(diffuseColourScale) * colour.x;
    colour.x = product < 1.0f ? static_cast<float>(product) : 1.0f;
    product = static_cast<float>(diffuseColourScale) * colour.y;
    colour.y = product < 1.0f ? static_cast<float>(product) : 1.0f;
    product = static_cast<float>(diffuseColourScale) * colour.z;
    colour.z = product < 1.0f ? static_cast<float>(product) : 1.0f;
    if (effect->Parameters[12].Handle)
    {
        effect->Effect->SetVector(effect->Parameters[12].Handle, &colour);
        state = pcTimeOfDayState;
    }
    if (!effect->UsesPixelShader && effect->Parameters[99].Handle)
    {
        __declspec(align(16)) bVector3 direction;
        std::memcpy(&direction, state + 0x180, sizeof(direction));
        PcNormalizeVector3(&direction, &direction);
        __declspec(align(16)) D3DXVECTOR4 lightDirection;
        lightDirection.x = -direction.x;
        lightDirection.y = -direction.y;
        lightDirection.z = -direction.z;
        lightDirection.w = 0.0f;
        effect->Effect->SetVector(effect->Parameters[99].Handle, &lightDirection);
    }
}
#pragma inline_depth()

// PC006C6450..006C661A. Fixed-function colour conversion compares the
// low32-bit conversion result unsigned, so negative values also clamp255.
void SetEffectAmbientLighting(GraphicsEffect* effect)
{
    unsigned char* state = pcTimeOfDayState;
    __declspec(align(16)) D3DXVECTOR4 colour;
    std::memcpy(&colour, state + 0x30, sizeof(colour));
    colour.x = colour.x < 1.0f ? colour.x : 1.0f;
    colour.y = colour.y < 1.0f ? colour.y : 1.0f;
    colour.z = colour.z < 1.0f ? colour.z : 1.0f;
    const float* intensity = reinterpret_cast<const float*>(state + 0x3C);
    if (effect->Parameters[2].Handle && effect->UsesPixelShader)
    {
        effect->Effect->SetVector(effect->Parameters[2].Handle, &colour);
        return;
    }
    if (effect->Parameters[25].Handle)
    {
        __declspec(align(16)) bVector3 direction;
        std::memcpy(&direction, state + 0x180, sizeof(direction));
        PcNormalizeVector3(&direction, &direction);
        __declspec(align(16)) D3DXVECTOR4 lightDirection;
        lightDirection.x = -direction.x;
        lightDirection.y = -direction.y;
        lightDirection.z = -direction.z;
        lightDirection.w = 0.0f;
        effect->Effect->SetVector(effect->Parameters[99].Handle, &lightDirection);
        unsigned int red = static_cast<unsigned int>(static_cast<long long>(
            static_cast<float>(colour.x) * *intensity * 255.0f));
        if (red >= 255) red = 255;
        unsigned int green = static_cast<unsigned int>(static_cast<long long>(
            static_cast<float>(colour.y) * *intensity * 255.0f));
        if (green >= 255) green = 255;
        unsigned int blue = static_cast<unsigned int>(static_cast<long long>(
            static_cast<float>(colour.z) * *intensity * 255.0f));
        if (blue >= 255) blue = 255;
        const unsigned int packed = 0xFF000000u | (red << 16) | (green << 8) | blue;
        effect->Effect->SetInt(effect->Parameters[25].Handle, static_cast<int>(packed));
    }
}

// PC006D6AA0..006D6CD4 and the complete jump map at006D6CDC.
#pragma inline_depth(0)
void WorldGraphicsEffect::Setup()
{
    SetEffectDiffuseLighting(this);
    if (Parameters[79].Handle)
    {
        D3DXVECTOR4 specular;
        std::memcpy(&specular, pcTimeOfDayState + 0x40, 12);
        specular.w = eViews[currentRenderTarget->ViewID].Precipitation->GetRoadDampness();
        Effect->SetVector(Parameters[79].Handle, &specular);
    }
    if (Parameters[82].Handle)
        Effect->SetFloat(Parameters[82].Handle, worldSpecularPower);
    SetEffectAmbientLighting(this);
    if (static_cast<int>(pcVideoSettingsWords[32]) <= 0)
        return;
    switch (ShaderIndex)
    {
    case 0: case 1: case 3: case 4: case 5: case 18:
        if (currentRenderTarget->ViewID != 1)
            return;
        Effect->SetTexture(Parameters[76].Handle,
            shadowDepthFormatMode ? shadowDepthTexture : shadowColourTexture);
        Effect->SetFloat(Parameters[77].Handle,
            1.0f / static_cast<int>(GetShadowMapWidth()));
        if (ShaderIndex == 18 && MaximumShadowLevel > 0)
        {
            const float xOffset = static_cast<float>(0.5f /
                static_cast<int>(GetShadowMapWidth()) + 0.5f);
            const float yOffset = 0.5f / static_cast<int>(GetShadowMapHeight());
            __declspec(align(16)) D3DXMATRIX bias = {{
                {0.5f, 0, 0, 0},
                {0, -0.5f, 0, 0},
                {0, 0, 1, 0},
                {xOffset, static_cast<float>(yOffset + 0.5f), 0, 1}}};
            __declspec(align(16)) D3DXMATRIX transform;
            D3DXMatrixMultiply(&transform,
                reinterpret_cast<const D3DXMATRIX*>(&eViews[15].PlatInfo->ViewScreenMatrix), &bias);
            currentGraphicsEffect->Effect->SetMatrix(
                currentGraphicsEffect->Parameters[78].Handle, &transform);
        }
        break;
    }
}
#pragma inline_depth()

// PC006D71F0..006D73F9.
void WorldReflectionGraphicsEffect::Setup()
{
    if (currentRenderTarget)
    {
        unsigned char* state = pcTimeOfDayState;
        Rain* precipitation = eViews[currentRenderTarget->ViewID].Precipitation;
        const float amount = 1.0f - (precipitation ? precipitation->GetCloudIntensity() : 0.0f);
        D3DXVECTOR4 specular;
        std::memcpy(&specular, state + 0x40, 12);
        specular.x = static_cast<float>(amount * specular.x);
        specular.y = static_cast<float>(amount * specular.y);
        specular.z = static_cast<float>(amount * specular.z);
        specular.w = precipitation ? precipitation->GetRoadDampness() : 0.0f;
        if (Parameters[79].Handle)
            Effect->SetVector(Parameters[79].Handle, &specular);
    }
    currentGraphicsEffect->Effect->SetTexture(
        currentGraphicsEffect->Parameters[69].Handle, roadReflectionTexture);
    SetEffectDiffuseLighting(this);
    if (Parameters[82].Handle)
        Effect->SetFloat(Parameters[82].Handle, worldSpecularPower);
    SetEffectAmbientLighting(this);
    if (!UsesPixelShader)
    {
        __declspec(align(16)) D3DXMATRIX projection = {{
            {0.5f, 0, 0, 0},
            {0, -0.5f, 0, 0},
            {0, 0, 1, 0},
            {0.5f, 0.5f, 0, 1}}};
        eView* view = &eViews[currentRenderTarget->ViewID];
        if (view)
            D3DXMatrixMultiply(&projection,
                reinterpret_cast<const D3DXMATRIX*>(&view->PlatInfo->ViewScreenMatrix), &projection);
    }
    if (static_cast<int>(pcVideoSettingsWords[32]) > 0 && currentRenderTarget->ViewID == 1)
    {
        Effect->SetTexture(Parameters[76].Handle,
            shadowDepthFormatMode ? shadowDepthTexture : shadowColourTexture);
        Effect->SetFloat(Parameters[77].Handle,
            1.0f / static_cast<int>(GetShadowMapWidth()));
    }
}

// PC006C5B80..006C5C66.
void CarGraphicsEffect::Setup()
{
    if (cubeMapsSupported)
        currentGraphicsEffect->Effect->SetTexture(currentGraphicsEffect->Parameters[24].Handle,
            TheGameFlowManager.GetState() == GAMEFLOW_STATE_RACING ?
                environmentCubeTexture : environmentCubeStagingTexture);
    if (static_cast<int>(pcVideoSettingsWords[32]) > 0 && currentRenderTarget->ViewID == 1)
    {
        if (shadowDepthFormatMode)
        {
            Effect->SetTexture(Parameters[76].Handle, shadowDepthTexture);
            Effect->SetTexture(Parameters[73].Handle, shadowColourTexture);
        }
        else
            Effect->SetTexture(Parameters[76].Handle, shadowColourTexture);
        Effect->SetFloat(Parameters[77].Handle,
            1.0f / static_cast<int>(GetShadowMapWidth()));
    }
}

// PC006D7400..006D74E1 and the complete jump map at006D74EC.
void GlossyWindowGraphicsEffect::Setup()
{
    TextureInfo* texture = GetTextureInfo(windowReflectionTextureHash, 1, 0);
    if (texture)
        windowReflectionPlatform = texture->PlatInfo;
    IDirect3DTexture9* resource;
    std::memcpy(&resource,
        reinterpret_cast<unsigned char*>(windowReflectionPlatform) + 0x18, sizeof(resource));
    currentGraphicsEffect->Effect->SetTexture(currentGraphicsEffect->Parameters[98].Handle, resource);
    SetEffectDiffuseLighting(this);
    SetEffectAmbientLighting(this);
    if (static_cast<int>(pcVideoSettingsWords[32]) <= 0)
        return;
    switch (ShaderIndex)
    {
    case 0: case 1: case 3: case 4: case 5: case 18:
        if (currentRenderTarget->ViewID != 1)
            return;
        Effect->SetTexture(Parameters[76].Handle,
            shadowDepthFormatMode ? shadowDepthTexture : shadowColourTexture);
        Effect->SetFloat(Parameters[77].Handle,
            1.0f / static_cast<int>(GetShadowMapWidth()));
        break;
    }
}

// PC006C5C90..006C5CE1.
void FilterGraphicsEffect::Setup()
{
    graphicsDevice->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    graphicsDevice->SetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    graphicsDevice->SetTextureStageState(2, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    graphicsDevice->SetTextureStageState(3, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
}

// PC006C60F0..006C62F2. Cloud vector.w is not written in native. Exact
// zero and ordered comparison branches retain its unusual NaN behavior.
void SkyGraphicsEffect::Setup()
{
    for (int i = 0; i < 3; ++i)
        if (skyLayerTextures[i])
        {
            IDirect3DTexture9* resource = GetGraphicsTexture(skyLayerTextures[i]);
            Effect->SetTexture(Parameters[89 + i].Handle, resource);
        }
    const int frame = WorldTimeFrames;
    if (skyCloudFrame != frame)
    {
        float speed;
        std::memcpy(&speed, pcTimeOfDayState, sizeof(speed));
        skyCloudFrame = frame;
        skyCloudScroll = static_cast<float>(
            ((static_cast<float>(speed) * 0.5f) * WorldTimeElapsed) *
            static_cast<float>(0.03999999910593033f) + skyCloudScroll);
    }
    Effect->SetFloat(Parameters[10].Handle, skyCloudScroll);
    if (currentRenderTarget)
    {
        float intensity = eViews[currentRenderTarget->ViewID].Precipitation->GetCloudIntensity();
        if (intensity == 0.0f)
            intensity = static_cast<float>(0.10000000149011612f);
        if (skyCloudIntensityOverride >= 0.0f)
            intensity = skyCloudIntensityOverride;
        const float scaled = static_cast<float>(3.3333332538604736f) * intensity;
        D3DXVECTOR4 colour;
        if (scaled > 0.0f)
        {
            colour.x = static_cast<float>(scaled);
            if (1.0f < colour.x) colour.x = 1.0f;
        }
        else
            colour.x = 0.0f;
        const float square = intensity * intensity;
        const float twiceSquare = square + square;
        if (twiceSquare > 0.0f)
        {
            colour.y = static_cast<float>(twiceSquare);
            if (0.800000011920929f < colour.y) colour.y = 0.800000011920929f;
        }
        else
            colour.y = 0.0f;
        if (square > 0.0f)
        {
            colour.z = static_cast<float>(square);
            if (0.800000011920929f < colour.z) colour.z = 0.800000011920929f;
        }
        else
            colour.z = 0.0f;
        Effect->SetVector(Parameters[92].Handle, &colour);
    }
}

// PC006C6630..006C670C.
void ShadowPolygonGraphicsEffect::Setup()
{
    D3DXVECTOR4 colour;
    if (UsesPixelShader)
    {
        colour.x = shadowColourRed;
        colour.y = shadowColourGreen;
        colour.z = shadowColourBlue;
        if (currentRenderTarget->ID == 0)
            colour.w = static_cast<float>(static_cast<float>(shadowMainTargetOpacity) * shadowColourScale);
        else
        {
            colour.x = colour.y = colour.z = 0.5f;
            colour.w = static_cast<float>(static_cast<float>(shadowTargetOpacity) * shadowColourScale);
        }
        Effect->SetVector(Parameters[74].Handle, &colour);
    }
    else
    {
        colour.x = colour.y = colour.z = 0.0f;
        colour.w = currentRenderTarget->ID == 0 ? shadowColourScale :
            static_cast<float>(static_cast<float>(shadowColourScale) + shadowColourScale);
        Effect->SetVector(Parameters[27].Handle, &colour);
    }
}

// Exact one-byte native methods, each retained as lifecycle support with
// zero authored credit. The full factory vtables prove every binding.
void WorldGraphicsEffect::Cleanup() {}              //006C57D0
void WorldReflectionGraphicsEffect::Cleanup() {}    //006C58B0
void WorldBoneGraphicsEffect::Setup() {}             //006C5B60
void WorldBoneGraphicsEffect::Cleanup() {}           //006C5B70
void CarGraphicsEffect::Cleanup() {}                 //006C5C80
void GlossyWindowGraphicsEffect::Cleanup() {}        //006C5C70
void FrontendGraphicsEffect::Setup() {}              //006C5150
void FrontendGraphicsEffect::Cleanup() {}            //006C5160
void FilterGraphicsEffect::Cleanup() {}              //006C5CF0
void ScreenFilterGraphicsEffect::Setup() {}          //006C5D00
void ScreenFilterGraphicsEffect::Cleanup() {}        //006C5D10
void SkyGraphicsEffect::Cleanup() {}                 //006C5190
void ShadowMeshGraphicsEffect::Setup() {}            //006C52B0
void ShadowMeshGraphicsEffect::Cleanup() {}          //006C52C0
void SkyboxGraphicsEffect::Setup() {}                //006C6620
void SkyboxGraphicsEffect::Cleanup() {}              //006C52F0
void ShadowPolygonGraphicsEffect::Cleanup() {}       //006C5320
void CarShadowMapGraphicsEffect::Setup() {}          //006C6710
void CarShadowMapGraphicsEffect::Cleanup() {}        //006C5240
void DepthGraphicsEffect::Setup() {}                 //006C5350
void DepthGraphicsEffect::Cleanup() {}               //006C5360

// PC006D6000..006D6421. All31 native cases map to fourteen actual
// eighty-byte types. Default initialization preserves the partial base ctor.
void InitializeGraphicsEffects()
{
    windowReflectionTextureHash = bStringHash("WINDOWREFLECTION");
    graphicsDevice->GetDeviceCaps(&graphicsCapabilities);
    int maximumFiltering = 0;
    pcMaximumVideoSettingsWords[26] = 0;
    if (graphicsCapabilities.TextureFilterCaps & 0x20000)
    {
        maximumFiltering = 1;
        pcMaximumVideoSettingsWords[26] = 1;
    }
    if (graphicsCapabilities.TextureFilterCaps & 0x400)
    {
        ++maximumFiltering;
        pcMaximumVideoSettingsWords[26] = maximumFiltering;
    }
    if (static_cast<int>(pcVideoSettingsWords[26]) > maximumFiltering)
        pcVideoSettingsWords[26] = maximumFiltering;
    for (int i = 0; i <= 30; ++i)
    {
        GraphicsEffect* effect = 0;
        switch (i)
        {
        case 0: case 3: case 6: case 7: case 8: case 14: case 15: case 18: case 30:
            effect = new WorldGraphicsEffect;
            break;
        case 1: effect = new WorldReflectionGraphicsEffect; break;
        case 2: effect = new WorldBoneGraphicsEffect; break;
        case 4: effect = new CarGraphicsEffect; break;
        case 5: effect = new GlossyWindowGraphicsEffect; break;
        case 9: case 10: case 17: effect = new FrontendGraphicsEffect; break;
        case 11: case 12: effect = new FilterGraphicsEffect; break;
        case 13: case 16: effect = new ScreenFilterGraphicsEffect; break;
        case 19: effect = new SkyGraphicsEffect; break;
        case 20: effect = new ShadowMeshGraphicsEffect; break;
        case 21: effect = new SkyboxGraphicsEffect; break;
        case 22: effect = new ShadowPolygonGraphicsEffect; break;
        case 23: effect = new CarShadowMapGraphicsEffect; break;
        case 24: case 25: case 26: case 27: case 28: case 29:
            effect = new DepthGraphicsEffect;
            break;
        }
        graphicsEffects[i] = effect;
    }
    graphicsDevice->GetDeviceCaps(&graphicsCapabilities);
    direct3D->GetAdapterIdentifier(selectedGraphicsAdapter, D3DENUM_WHQL_LEVEL,
        &graphicsAdapterIdentifier);
    D3DXCreateEffectPool(&effectPool);
    for (int i = 0; i <= 30; ++i)
        graphicsEffects[i]->Load(i);
    graphicsEffectsInitialized = true;
    for (int i = 0; i < 31; ++i)
    {
        graphicsEffects[i]->Effect->OnLostDevice();
        graphicsEffects[i]->Effect->Release();
        graphicsEffects[i]->Effect = 0;
    }
    if (effectPool)
    {
        effectPool->Release();
        effectPool = 0;
    }
}

// PC006C5DA0..006C5DF0. Retain the effect wrappers and their parameter arrays;
// this boundary releases only the currently compiled COM instances and pool.
void ReleaseEffectInstancesForReload()
{
    for (int i = 0; i <= 30; ++i)
    {
        GraphicsEffect* effect = graphicsEffects[i];
        if (effect->Effect)
        {
            effect->Effect->OnLostDevice();
            effect->Effect->Release();
            effect->Effect = 0;
        }
    }
    if (effectPool)
    {
        effectPool->Release();
        effectPool = 0;
    }
}

// PC006C6CC0..006C6D0F. This single-texture cache deliberately does not
// compare or update boundTextureFlags; it clears the other four identities.
void BindGraphicsSingleTexture(TextureInfo* texture,unsigned int flags)
{
    if (boundGraphicsTextures[0]==texture && boundTexturesEffect==currentGraphicsEffect)
        return;
    ++graphicsFrameStatistics[14];
    boundGraphicsTextures[0]=texture;
    boundGraphicsTextures[1]=0;
    boundGraphicsTextures[2]=0;
    boundGraphicsTextures[3]=0;
    boundGraphicsTextures[4]=0;
    boundTexturesEffect=currentGraphicsEffect;
    BindGraphicsBaseTexture(texture,flags);
}

// PC006C83A0..006C83C1. Exact shared five-integer effect state upload.
void ApplyGraphicsBlendParameters()
{
    currentGraphicsEffect->Effect->SetIntArray(
        currentGraphicsEffect->Parameters[3].Handle,effectBlendState,5);
}

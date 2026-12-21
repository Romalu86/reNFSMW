
#include "../../../indep/src/world/VisualTreatment.h"
#include "../../../indep/src/ecstasy/Texture.hpp"
#include "../../../indep/bware/inc/bware.hpp"
#include <new>

// PC006C39C0 is exactly RET. Original own OpenVisualTreatment scope00CF0D4C;
// the PC allocation is performed by the separate lazy Get boundary below.
void OpenVisualTreatment()
{
}

// PC 006C39D0..006C39D1; PS2 CloseVisualTreatment__Fv.
void CloseVisualTreatment()
{

}

#include "../../../pc/src/ecstasy/GraphicsEffect.hpp"
#include "../../../pc/src/ecstasy/GraphicsScene.hpp"
#include "../../../pc/src/ecstasy/GraphicsSubmission.hpp"
#include "../../../indep/src/generated/attribsys/classes/visuallookeffect.h"
#include "../../../indep/src/misc/GameFlow.hpp"
#include "../../../indep/src/world/ScreenEffects.hpp"

IVisualTreatmentPlat* pVisualTreatmentPlat; //00982AF0; original FDR11 C72284.
void __fastcall BindVisualTreatmentParameters(IVisualTreatmentPlat* treatment);

// PC006DC350..006DC3B3. Base failure/derived failure cleanup is the ordinary
// C++ construction unwind. No unknown PC fields are initialized.
IVisualTreatmentPlat::IVisualTreatmentPlat()
    : IVisualTreatment()
{
    vignette=GetTextureInfo(bStringHash("UVESVIGNETTE"),1,0);
    BindVisualTreatmentParameters(this);
}

// PC006DFAF0..006DFB5C; original Get scope00CF0CE0. The PC is a lazy
// singleton and retains the actual576-byte allocation and null path.
IVisualTreatment* IVisualTreatment::Get()
{
    if (!pVisualTreatmentPlat)
    {
        void* memory=::operator new(576);
        if (memory)
        {
            try { pVisualTreatmentPlat=::new(memory) IVisualTreatmentPlat; }
            catch (...) { ::operator delete(memory); throw; }
        }
        else pVisualTreatmentPlat=0;
    }
    return pVisualTreatmentPlat;
}

void __fastcall BindVisualTreatmentParameters(IVisualTreatmentPlat* treatment)
{
    GraphicsEffect* shader=graphicsEffects[16];
    treatment->parameterHandles[IVisualTreatmentPlat::blackBloomHandle]=shader->Effect->GetParameterByName(0,"BlackBloomIntensity");
    treatment->parameterHandles[IVisualTreatmentPlat::colourBloomHandle]=shader->Effect->GetParameterByName(0,"ColourBloomIntensity");
    treatment->parameterHandles[IVisualTreatmentPlat::tintHandle]=shader->Effect->GetParameterByName(0,"ColourBloomTint");
    treatment->parameterHandles[IVisualTreatmentPlat::desaturationHandle]=shader->Effect->GetParameterByName(0,"Desaturation");
    treatment->parameterHandles[IVisualTreatmentPlat::detailHandle]=shader->Effect->GetParameterByName(0,"DetailMapIntensity");
    treatment->parameterHandles[IVisualTreatmentPlat::brightnessHandle]=shader->Effect->GetParameterByName(0,"VisualEffectBrightness");
    treatment->parameterHandles[IVisualTreatmentPlat::radialBlurHandle]=shader->Effect->GetParameterByName(0,"VisualEffectRadialBlur");
    treatment->parameterHandles[IVisualTreatmentPlat::vignetteHandle]=shader->Effect->GetParameterByName(0,"VisualEffectVignette");
    treatment->parameterHandles[IVisualTreatmentPlat::offsetHandle]=shader->Effect->GetParameterByName(0,"RadialBlurOffset");
    treatment->parameterHandles[IVisualTreatmentPlat::blackBloomFirst]=shader->Effect->GetParameterByName(0,"BlackBloomIntensity_0");
    treatment->parameterHandles[IVisualTreatmentPlat::blackBloomSecond]=shader->Effect->GetParameterByName(0,"BlackBloomIntensity_1");
    treatment->parameterHandles[IVisualTreatmentPlat::desaturationFirst]=shader->Effect->GetParameterByName(0,"Desaturation_0");
    treatment->parameterHandles[IVisualTreatmentPlat::desaturationSecond]=shader->Effect->GetParameterByName(0,"Desaturation_1");
}

extern unsigned int visualTreatmentMode;
extern float motionBlurVisualAmount;
float visualLookDesaturationSun=0.5f;
float visualLookDesaturationShade=0.9f;
float visualLookSplitDesaturationSun=0.8f;
float visualLookSplitDesaturationShade=0.9f;
float visualLookTintScale=1.0f;
float visualLookGreyShade=0.3f;
float visualLookGreySun=0.6f;
float visualLookSplitGreySun=0.9f;
float visualLookColourBloomScale=1.0f;
float visualLookBlackBloomSun=0.55f;
float visualLookBlackBloomShade=0.6f;
float visualLookSplitBlackBloomSun=0.5f;
float visualLookSplitBlackBloomShade=0.8f;
float visualLookSplitBlackBloomScale=0.5f;
#pragma data_seg(push, ".data$D17")
bool useVisualLookAttributes=true;
#pragma data_seg(pop)
int visualLookTextureUpdated;

void IVisualTreatmentPlat::UpdateVisualLookTexture()
{
    D3DLOCKED_RECT locked;
    horizontalLookupTexture->LockRect(0,&locked,0,0);
    unsigned int* pixels=static_cast<unsigned int*>(locked.pBits);
    float position=0.0f;
    for (unsigned int i=0; i<horizontalLookupWidth; ++i)
    {
        // PC 006C3B85: upper bound first, including the unordered case.
        float value=GetValueFromSpline(position,&BlackBloomCurve);
        value=value<1.0f ? value : 1.0f;
        value=value>0.0f ? value : 0.0f;
        const unsigned int black=static_cast<unsigned int>(value*255.0f);
        value=GetValueFromSpline(position,&ColourBloomCurve);
        value=value<1.0f ? value : 1.0f;
        value=value>0.0f ? value : 0.0f;
        const unsigned int colour=static_cast<unsigned int>(value*255.0f);
        value=GetValueFromSpline(position,&DetailMapCurve);
        value=value<1.0f ? value : 1.0f;
        value=value>0.0f ? value : 0.0f;
        const unsigned int detail=static_cast<unsigned int>(value*255.0f);
        pixels[i]=0xff000000u | (black<<16) | ((colour&255u)<<8) | (detail&255u);
        position+=1.0f/255.0f;
    }
    horizontalLookupTexture->UnlockRect(0);
}

void IVisualTreatmentPlat::ApplyVisualTreatmentParameters(GraphicsEffect* shader)
{
    const bool split=graphicsEffects[16]->ShadowTechniqueShaderLevels[0]==1;
    volatile float black;
    if (useVisualLookAttributes)
        black=split ? visualLookSplitBlackBloomScale*BlackBloomIntensity : BlackBloomIntensity;
    else if (split)
        black=(visualLookSplitBlackBloomShade-
            (visualLookSplitBlackBloomShade-visualLookSplitBlackBloomSun)*shadowSunlightFactor)*BlackBloomIntensity;
    else
        black=(visualLookBlackBloomShade-
            (visualLookBlackBloomShade-visualLookBlackBloomSun)*shadowSunlightFactor)*BlackBloomIntensity;
    const float inverseBlack=1.0f-black;
    const D3DXVECTOR4 blackPair={black,inverseBlack,0,0};
    shader->Effect->SetVector(parameterHandles[blackBloomHandle],&blackPair);
    const volatile float colour=visualLookColourBloomScale*ColourBloomIntensity;
    shader->Effect->SetFloat(parameterHandles[colourBloomHandle],split ? 0.5f*colour : colour);
    float luminance=ColourBloomTint.x*0.2125f+ColourBloomTint.y*0.7154f;
    luminance+=ColourBloomTint.z*0.0721f;
    float grey=(split ? visualLookSplitGreySun : visualLookGreySun)-visualLookGreyShade;
    (void)TheGameFlowManager.GetState();
    grey*=shadowSunlightFactor;
    visualLookTintScale=1.0f;
    grey+=visualLookGreyShade;
    if (useVisualLookAttributes)
    {
        grey=static_cast<float>(visualTreatmentMode)*0.001f;
        if (grey>1.0f) grey=0.0f;
    }
    const volatile float saturation=1.0f-grey;
    const float base=grey*luminance;
    const D3DXVECTOR4 tint={
        saturation*ColourBloomTint.x+base,
        saturation*ColourBloomTint.y+base,
        saturation*ColourBloomTint.z+base,
        saturation*ColourBloomTint.w+base
    };
    shader->Effect->SetVector(parameterHandles[tintHandle],&tint);
    if (!useVisualLookAttributes)
        Desaturation=split ? visualLookSplitDesaturationShade-
            (visualLookSplitDesaturationShade-visualLookSplitDesaturationSun)*shadowSunlightFactor :
            visualLookDesaturationShade-(visualLookDesaturationShade-visualLookDesaturationSun)*shadowSunlightFactor;
    const float inverseDesaturation=1.0f-Desaturation;
    const D3DXVECTOR4 desaturationPair={Desaturation,inverseDesaturation,0,0};
    shader->Effect->SetVector(parameterHandles[desaturationHandle],&desaturationPair);
    shader->Effect->SetFloat(parameterHandles[detailHandle],DetailMapIntensity);
    shader->Effect->SetFloat(parameterHandles[brightnessHandle],PulseBrightness+1.0f);
    shader->Effect->SetFloat(parameterHandles[vignetteHandle],PursuitBreakerBlend);
    const bool flush=QueryFlushAccumulationBuffer()!=0;
    Attrib::Gen::visuallookeffect blur(0xBFA7B6ACu,0,0);
    if (flush)
    {
        shader->Effect->SetFloat(parameterHandles[offsetHandle],0.0f);
        shader->Effect->SetFloat(parameterHandles[radialBlurHandle],0.0f);
    }
    else
    {
        shader->Effect->SetFloat(parameterHandles[offsetHandle],blur.radialblur_uvoffset());
        shader->Effect->SetFloat(parameterHandles[radialBlurHandle],RadialBlur);
    }
    motionBlurVisualAmount=RadialBlur;
    shader->Effect->SetTexture(shader->Parameters[45].Handle,GetGraphicsTexture(vignette));
    shader->Effect->SetTexture(shader->Parameters[84].Handle,horizontalLookupTexture);
    D3DXVECTOR4 value={Desaturation,Desaturation,Desaturation,1};
    shader->Effect->SetVector(parameterHandles[desaturationFirst],&value);
    value.x=value.y=value.z=1.0f-Desaturation;
    shader->Effect->SetVector(parameterHandles[desaturationSecond],&value);
    value.x=value.y=value.z=black;
    shader->Effect->SetVector(parameterHandles[blackBloomFirst],&value);
    value.x=value.y=value.z=inverseBlack;
    shader->Effect->SetVector(parameterHandles[blackBloomSecond],&value);
    UpdateVisualLookTexture();
    visualLookTextureUpdated=1;
}

void IVisualTreatmentPlat::RenderVisualLook(bool finish)
{
    GraphicsEffect* shader=graphicsEffects[16];
    const bool split=shader->ShadowTechniqueShaderLevels[0]==1;
    // PC 006D53EF and 006D540C select the first surface in separate branches.
    IDirect3DSurface9* target;
    if (!finish)
        target=postProcessSurfaces[(postProcessTextureIndex+1)%2];
    else if (split)
        target=postProcessSurfaces[(postProcessTextureIndex+1)%2];
    else
        target=backBufferSurface;
    D3DSURFACE_DESC desc;
    target->GetDesc(&desc);
    graphicsDevice->SetRenderTarget(0,target);
    graphicsDevice->SetDepthStencilSurface(0);
    currentGraphicsEffect=shader;
    shader->Setup();
    graphicsDevice->SetVertexDeclaration(shader->VertexDeclaration);
    {
        unsigned int passes;
        shader->Effect->Begin(&passes,0);
    }
    shader->Effect->SetTexture(shader->Parameters[13].Handle,postProcessTextures[postProcessTextureIndex]);
    shader->Effect->SetTexture(shader->Parameters[16].Handle,downsampleTextures[0]);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,0);
    ApplyVisualTreatmentParameters(shader);
    struct LookVertex { float x,y,z,w,u,v; };
    LookVertex vertices[4];
    vertices[0].x=-1; vertices[0].y=1; vertices[0].z=0; vertices[0].w=1;
    vertices[1].x=1; vertices[1].y=1; vertices[1].z=0; vertices[1].w=1;
    vertices[2].x=1; vertices[2].y=-1; vertices[2].z=0; vertices[2].w=1;
    vertices[3].x=-1; vertices[3].y=-1; vertices[3].z=0; vertices[3].w=1;
    const float u=-0.5f/desc.Width;
    const float v=-0.5f/desc.Height;
    vertices[0].u=-u; vertices[0].v=-v;
    vertices[1].u=1.0f-u; vertices[1].v=-v;
    vertices[2].u=1.0f-u; vertices[2].v=1.0f-v;
    vertices[3].u=-u; vertices[3].v=1.0f-v;
    currentGeometryVertexBuffer=0;
    shader->Effect->CommitChanges();
    shader->Effect->BeginPass(0);
    graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,vertices,sizeof(LookVertex));
    shader->Effect->EndPass();
    postProcessTextureIndex=(postProcessTextureIndex+1)%2;
    if (split)
    {
        if (finish)
            graphicsDevice->SetRenderTarget(0,backBufferSurface);
        else
            graphicsDevice->SetRenderTarget(0,postProcessSurfaces[(postProcessTextureIndex+1)%2]);
        shader->Effect->SetTexture(shader->Parameters[13].Handle,postProcessTextures[postProcessTextureIndex]);
        shader->Effect->CommitChanges();
        shader->Effect->BeginPass(1);
        graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,vertices,sizeof(LookVertex));
        shader->Effect->EndPass();
        postProcessTextureIndex=(postProcessTextureIndex+1)%2;
    }
    shader->Cleanup();
    shader->Effect->End();
    eRenderTarget* restore=currentRenderTarget;
    currentGraphicsEffect=0;
    FlushGraphicsSubmission();
    graphicsDevice->SetRenderTarget(0,restore->ColourSurface);
    graphicsDevice->SetDepthStencilSurface(restore->DepthSurface);
    D3DVIEWPORT9 viewport;
    const DWORD width=restore->FrameWidth, height=restore->FrameHeight;
    viewport.Width=width;
    viewport.Height=height;
    viewport.X=0;
    viewport.Y=0;
    viewport.MinZ=0.0f;
    viewport.MaxZ=1.0f;
    graphicsDevice->SetViewport(&viewport);
    currentGraphicsEffect=0;
    currentRenderTarget=restore;
}

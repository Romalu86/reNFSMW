#pragma once
#include "GraphicsResources.hpp"

struct GrandSceneryCullInfo;
struct SceneryCullInfo;
void RenderSceneViews();
void BuildSceneCulling(GrandSceneryCullInfo* culling);
void SetupSceneryCullInfo(eView* view,SceneryCullInfo& info,int flags);
void SetupSceneryCullInfoPlat(eView* view,SceneryCullInfo& info);
void UpdateSunShadowOpacity();
void ClearGraphicsTextureStages();

extern int drawWorldScenery,alternateSceneryCullMode;
extern float shadowSunHeightMinimum,shadowSunHeightMaximum;
extern float shadowOpacityMinimum,shadowOpacityMaximum,shadowSunlightFactor;

enum SKY_LAYER
{
    SKY_LAYER_BLUE=0,SKY_LAYER_CLOUDS=1,SKY_LAYER_OVERCAST=2,
    SKY_LAYER_LOWREZ=3,SKY_LAYER_REFLECTION=4,SKY_NUM_LAYERS=5
};
enum SKY_TEX_TYPE { TEX_MAIN=0,TEX_CAP=1 };
void GetLayerMod(eView* view,SKY_LAYER layer,float* red,float* green,float* blue,float* alpha);
void StuffSkyLayer(eView* view,SKY_LAYER layer,float brightness);
void RenderSkyLayers(eView* view,float brightness,SKY_LAYER layer);
extern bool skyModelLoaded;
extern float skyModulation[4],skyBrightness;
void UpdateAtmosphericScatteringParameters();

void DrawFullscreenTexture(IDirect3DTexture9* texture,unsigned int colour,unsigned int sourceBlend,unsigned int destinationBlend);
void DrawTransformedPolygon(ePoly* polygon,TextureInfo* texture,bMatrix4* localWorld,int mode);
void RenderMotionBlur();
void RenderFilteredLightFlares();
void RenderTextureToSurface(IDirect3DSurface9* surface,IDirect3DTexture9* texture,unsigned int colour,
    bool blend,unsigned int sourceBlend,unsigned int destinationBlend,bool useWorldEffect);
void PreparePostProcessing();
void BlurVisualTreatmentTexture();
void RenderRainScreen(bool finish);
void RenderFacePixelation(eView* view,bool finish);
void RenderSceneTone(float strength,bool finish);
void RenderSceneBloom(bool finish);
void FilterRoadReflectionTexture();
extern int sceneEffectsDisabled,mainViewInTunnel;

extern int RenderCharacterShadows;
extern float tunnelFadeInRate,tunnelFadeOutRate,reflectionSkyBrightness,mainSkyBrightness;
extern unsigned int sceneFrameCount;
extern bool scenePostProcessComplete,backBufferCopyEnabled;
extern bool bloomPassEnabled,racePostProcessEnabled,tintPassEnabled,rainScreenPassEnabled;
extern bool toneStrengthOverrideEnabled;
extern float toneStrengthOverride,toneColour[3],toneSecondaryStrength;
extern float toneStrengthMinimum,toneStrengthMaximum;
extern int motionBlurPassEnabled;
extern bool visualLookPassEnabled;
extern int postProcessTextureIndex;
struct TextureFilterSample;
void FilterTexture(IDirect3DSurface9* surface,IDirect3DTexture9* texture,int sampleCount,const TextureFilterSample* samples,int mode);
void FilterTextureWithOffsets(IDirect3DSurface9* surface,IDirect3DTexture9* texture,int sampleCount,const float* weights,const float* offsets);
void CompositeTextures(IDirect3DSurface9* surface,int sampleCount,IDirect3DTexture9* const* textures,const unsigned int* colours,
    unsigned int blend,unsigned int sourceBlend,unsigned int destinationBlend,unsigned int colour);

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

// Original SkyRender.cpp enums; PC StuffSkyLayer adds the observed float.
enum SKY_LAYER
{
    SKY_LAYER_BLUE=0,SKY_LAYER_CLOUDS=1,SKY_LAYER_OVERCAST=2,
    SKY_LAYER_LOWREZ=3,SKY_LAYER_REFLECTION=4,SKY_NUM_LAYERS=5
};
enum SKY_TEX_TYPE { TEX_MAIN=0,TEX_CAP=1 };
void GetLayerMod(eView*,SKY_LAYER,float*,float*,float*,float*);
void StuffSkyLayer(eView*,SKY_LAYER,float);
void RenderSkyLayers(eView*,float,SKY_LAYER);
extern bool skyModelLoaded;
extern float skyModulation[4],skyBrightness;
void UpdateAtmosphericScatteringParameters();

void DrawFullscreenTexture(IDirect3DTexture9*,unsigned int,unsigned int,unsigned int);
void DrawTransformedPolygon(ePoly*,TextureInfo*,bMatrix4*,int);
void RenderMotionBlur();
void RenderFilteredLightFlares();
void RenderTextureToSurface(IDirect3DSurface9*,IDirect3DTexture9*,unsigned int,
    bool,unsigned int,unsigned int,bool);
void PreparePostProcessing();
void BlurVisualTreatmentTexture();
void RenderRainScreen(bool finish);
void RenderFacePixelation(eView*,bool finish);
void RenderSceneTone(float strength,bool finish);
void RenderSceneBloom(bool finish);
void FilterRoadReflectionTexture();
extern int sceneEffectsDisabled,mainViewInTunnel;
// Shared with AnimEntity_BasicCharacter; the native mode flag is PC008EC2B8.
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
void FilterTexture(IDirect3DSurface9*,IDirect3DTexture9*,int,const TextureFilterSample*,int);
void FilterTextureWithOffsets(IDirect3DSurface9*,IDirect3DTexture9*,int,const float*,const float*);
void CompositeTextures(IDirect3DSurface9*,int,IDirect3DTexture9* const*,const unsigned int*,
    unsigned int,unsigned int,unsigned int,unsigned int);

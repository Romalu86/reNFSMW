#pragma once
#include "GraphicsResources.hpp"
#include "../../../dependencies/DirectX9/D3DX26Effect.hpp"

// PC-only identities are descriptive. Every member below is an observed
// native field; the three bytes after UsesPixelShader are natural alignment.
struct GraphicsEffectParameter
{
    char Semantic[32];
    unsigned int SemanticHash;
    D3DXHANDLE Handle;
};

struct GraphicsVertexElement
{
    int Type;
    int Semantic;
};

struct GraphicsEffectDefinition
{
    const char* Name;
    GraphicsVertexElement Elements[16];
    const char* FilePath;
    const char* ResourceName;
    unsigned int ConfigurationFlags;
};

class GraphicsEffect
{
public:
    GraphicsEffect();
    virtual ~GraphicsEffect();
    virtual void Setup() = 0;
    virtual void Cleanup() = 0;

    HRESULT Begin(unsigned int unused);
    HRESULT End();
    HRESULT BeginPass(unsigned int pass);
    HRESULT CommitChanges();
    HRESULT EndPass();
    void BindParameters();
    void ConfigureDefaultEffectParameters();
    void ReloadCompiledEffect();
    void Load(int shaderIndex);

    int ShaderIndex;                              //04
    int VertexStride;                            //08
    int TechniqueIndex;                          //0C
    D3DXHANDLE Technique;                        //10
    unsigned int NumPasses;                      //14
    int ShadowTechniqueIndices[4];               //18
    int ShadowTechniqueShaderLevels[4];          //28
    int MaximumShadowLevel;                      //38
    int ActiveShadowLevel;                       //3C
    bool UsesPixelShader;                        //40
    GraphicsEffectParameter* Parameters;         //44
    ID3DXEffect* Effect;                         //48
    IDirect3DVertexDeclaration9* VertexDeclaration;//4C
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(GraphicsEffectParameter) == 40, "Native effect parameter geometry");
static_assert(sizeof(GraphicsEffectDefinition) == 144, "Native effect definition geometry");
static_assert(sizeof(GraphicsEffect) == 80, "Native effect object geometry");
#endif

extern GraphicsEffectDefinition graphicsEffectDefinitions[31];
extern GraphicsEffect* graphicsEffects[31];
extern ID3DXEffectPool* effectPool;
extern D3DADAPTER_IDENTIFIER9 graphicsAdapterIdentifier;
extern D3DCAPS9 graphicsCapabilities;
extern int effectBlendState[5];
extern int shaderLevelLimit;
extern bool limitLegacyNvidiaShaders;
extern int selectedShadowLevel;

GraphicsEffect* GetGraphicsEffect(int index);
void UpdateGraphicsEffectTechniques();
void InitializeGraphicsEffects();
void ReleaseEffectInstancesForReload();
IDirect3DTexture9* GetGraphicsTexture(TextureInfo* texture);
void BindGraphicsSingleTexture(TextureInfo* texture,unsigned int flags);
void ApplyGraphicsBlendParameters();
void SetEffectDiffuseLighting(GraphicsEffect* effect);
void SetEffectAmbientLighting(GraphicsEffect* effect);

// The native factory installs fourteen distinct three-entry vtables into
// eighty-byte allocations. These derivatives have no added data members.
class WorldGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class WorldReflectionGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class WorldBoneGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class CarGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class GlossyWindowGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class FrontendGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class FilterGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class ScreenFilterGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class SkyGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class ShadowMeshGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class SkyboxGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class ShadowPolygonGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class CarShadowMapGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};
class DepthGraphicsEffect : public GraphicsEffect
{
public:
    void Setup() ;
    void Cleanup() ;
};

struct TextureInfo;
struct TextureInfoPlatInfo;
extern TextureInfo* skyLayerTextures[3];
extern TextureInfoPlatInfo* windowReflectionPlatform;
extern unsigned int windowReflectionTextureHash;
extern bool graphicsEffectsInitialized;
extern int skyCloudFrame;
extern float skyCloudScroll, skyCloudIntensityOverride;
extern float diffuseColourScale, worldSpecularPower;
extern float shadowMainTargetOpacity, shadowTargetOpacity;
extern float shadowColourRed, shadowColourGreen, shadowColourBlue, shadowColourScale;
extern TextureInfo* boundGraphicsTextures[5];
extern GraphicsEffect* boundTexturesEffect;
extern unsigned int boundTextureFlags;
extern bool enableTextureCulling;
extern int textureCullMode, textureScrollOverrideType;
extern float textureScrollOverrideStep, textureScrollOverrideS, textureScrollOverrideT;
extern int textureTransformWasSet;
void SetGraphicsAlphaTest(unsigned int enabled,unsigned int reference);
void BindGraphicsBaseTexture(TextureInfo* texture,unsigned int flags);

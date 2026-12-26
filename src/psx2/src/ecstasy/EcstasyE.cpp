#include "../../../indep/src/Identifiers/GraphicsValues.hpp"
#include "../../../indep/src/Identifiers/RenderingFlags.hpp"
#include "../../../indep/src/Identifiers/Gameplay.hpp"
#include "../../../indep/src/Identifiers/Graphics.hpp"
#include "../../../indep/src/ecstasy/Ecstasy.hpp"
#include <cstring>
#include "../../../indep/src/ecstasy/eMath.hpp"
#include "../../../indep/src/ecstasy/Texture.hpp"
#include "../../../indep/src/frontend/FEManager.hpp"
#include "../../../indep/bware/inc/bware.hpp"
#include "../../../pc/src/ecstasy/GraphicsResources.hpp"
#include "../../../pc/src/ecstasy/GraphicsEffect.hpp"

void DrawScreenPolygon(ePoly* polygon,TextureInfo* texture,int mode);
void DrawMaskedScreenPolygon(ePoly* polygon,TextureInfo* texture,TextureInfo* mask,int mode);

void EnvMapTextureLoadedCallback(int param);
extern bool cubeMapsSupported;
unsigned char pc_envmap_loaded_faces=0;
const char* pc_envmap_face_names[6]={"XPOS","XNEG","YPOS","YNEG","ZPOS","ZNEG"};

void EnvMapTextureLoadedCallback(int param)
{
    pc_envmap_loaded_faces=static_cast<unsigned char>(pc_envmap_loaded_faces+1);
    if(pc_envmap_loaded_faces<6)return;
    for(int face=0;face<6;++face) {
        char name[64];
        eGarageType garage=FEManager::Get()->GetGarageType();
        const char* prefix=FEManager::Get()->GetGaragePrefixFromType(garage);
        bSPrintf(name,"%s_%s",prefix,pc_envmap_face_names[face]);
        TextureInfo* texture=GetTextureInfo(bStringHash(name),1,0);
        D3DLOCKED_RECT source,destination;
        GetGraphicsTexture(texture)->LockRect(0,&source,0,0);
        environmentCubeStagingTexture->LockRect(static_cast<D3DCUBEMAP_FACES>(face),0,&destination,0,0);
        std::memcpy(destination.pBits,source.pBits,static_cast<unsigned int>(texture->BaseImageSize));
        GetGraphicsTexture(texture)->UnlockRect(0);
        environmentCubeStagingTexture->UnlockRect(static_cast<D3DCUBEMAP_FACES>(face),0);
    }
}

void eInitFEEnvMapPlat()
{
    if (!cubeMapsSupported) return;
    pc_envmap_loaded_faces=0;
    char envMapTexture[64];
    for (int pc_envmap_face=0;pc_envmap_face<6;++pc_envmap_face)
    {
        eGarageType pc_envmap_garage=FEManager::Get()->GetGarageType();
        bSPrintf(envMapTexture,"%s_%s",
            FEManager::Get()->GetGaragePrefixFromType(pc_envmap_garage),
            pc_envmap_face_names[pc_envmap_face]);
        unsigned int pc_envmap_hash=bStringHash(envMapTexture);
        eLoadStreamingTexture(&pc_envmap_hash,1,
            reinterpret_cast<void (*)(unsigned int)>(EnvMapTextureLoadedCallback),0,0);
    }
}

void eRemoveFEEnvMapPlat()
{
    char envMapTexture[64];
    for (int pc_envmap_face=0;pc_envmap_face<6;++pc_envmap_face)
    {
        if (FEManager::Get()->GetPreviousGarageType()!=GARAGETYPE_NONE)
        {
            eGarageType pc_envmap_garage=FEManager::Get()->GetPreviousGarageType();
            bSPrintf(envMapTexture,"%s_%s",
                FEManager::Get()->GetGaragePrefixFromType(pc_envmap_garage),
                pc_envmap_face_names[pc_envmap_face]);
            unsigned int nameHash=bStringHash(envMapTexture);
            if (GetTextureInfo(nameHash,0,0)) eUnloadStreamingTexture(&nameHash,1);
        }
        if (FEManager::Get()->GetGarageType()!=GARAGETYPE_NONE)
        {
            eGarageType pc_envmap_garage=FEManager::Get()->GetGarageType();
            bSPrintf(envMapTexture,"%s_%s",
                FEManager::Get()->GetGaragePrefixFromType(pc_envmap_garage),
                pc_envmap_face_names[pc_envmap_face]);
            unsigned int nameHash=bStringHash(envMapTexture);
            if (GetTextureInfo(nameHash,0,0)) eUnloadStreamingTexture(&nameHash,1);
        }
    }
}

#pragma bss_seg(".bss$460")
int ScreenWidth;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$461")
int ScreenHeight;
#pragma bss_seg(MW_ZERO_SECTION)

int eGetScreenWidth()
{
    return ScreenWidth;
}

int eGetScreenHeight()
{
    return ScreenHeight;
}

void eWaitUntilRenderingDone() {}

void eSwizzle8bitPalette(unsigned int* palette) {}

void eUnSwizzle8bitPalette(unsigned int* palette) {}

struct ParticleSystemStats
{
    int NumParticles,MaxNumParticles,NumActiveParticleTextures,MaxNumParticleTextures;
    int NumEmitters,MaxNumEmitters,NumEmitterGroups,MaxNumEmitterGroups;
};
#pragma bss_seg(push, ".bss$840")
static ParticleSystemStats g_ParticleStats;
#pragma bss_seg(pop)

void SetParticleSystemStats(int num_particles,int max_num_particles,int num_particle_textures,int max_num_particle_textures,int num_emitters,int max_num_emitters,int num_groups,int max_num_groups)
{
    g_ParticleStats.NumParticles=num_particles;
    g_ParticleStats.MaxNumParticles=max_num_particles;
    g_ParticleStats.NumActiveParticleTextures=num_particle_textures;
    g_ParticleStats.MaxNumParticleTextures=max_num_particle_textures;
    g_ParticleStats.NumEmitters=num_emitters;
    g_ParticleStats.MaxNumEmitters=max_num_emitters;
    g_ParticleStats.NumEmitterGroups=num_groups;
    g_ParticleStats.MaxNumEmitterGroups=max_num_groups;
}

void eViewPlatInterface::FEBeginBatchRender(int numPolys)
{

}

void eViewPlatInterface::FEEndBatchRender()
{

}

extern EVIEWMODE CurrentViewMode;
bool eBeginStrip(TextureInfo* texture_info,int nVert,bMatrix4* local_to_world);

EVIEWMODE eGetCurrentViewMode()
{
    return CurrentViewMode;
}

TextureInfo* eGetRenderTargetTextureInfo(int name_hash)
{
    return 0;
}

void FinishedRenderingFEngLayer()
{

}

void eViewPlatInterface::FERender(ePoly* poly,TextureInfo* texture_info,int use_previous_data)
{

    DrawScreenPolygon(poly,texture_info,use_previous_data);
}

void eViewPlatInterface::FERender(ePoly* poly,TextureInfo* texture_info,TextureInfo* texture_info_mask,int use_previous_data)
{

    DrawMaskedScreenPolygon(poly,texture_info,texture_info_mask,use_previous_data);
}

bool exBeginStrip(TextureInfo* texture_info,int nVert,bMatrix4* local_to_world)
{
    return eBeginStrip(texture_info,nVert,local_to_world);
}

float CalculateH(unsigned short alpha,eView* view)
{
    const unsigned short half=static_cast<unsigned short>(alpha>>1);
    const float sine=bSin(half);
    const float tangent=sine/bCos(half);
    if (tangent!=0.0f) return static_cast<float>(ScreenWidth>>1)/tangent;
    return 10.0f;
}

#include "bSlotPool.hpp"
#include "bware.hpp"

struct exVertexData { float position[3]; unsigned int colour; float uv[2]; };

SlotPool* StripSlotPool;
#pragma bss_seg(push, ".bss$807")
unsigned char* CurrentStripBuffer;
#pragma bss_seg(pop)
TextureInfo* CurrentStripTexture;
#pragma bss_seg(push, ".bss$X60")
int StripVertexCount;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$X61")
int StripUVCount;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$X62")
int StripColourCount;
#pragma bss_seg(pop)
bMatrix4 CurrentStripMatrix;
#pragma bss_seg(push, ".bss$812")
TextureInfo* pTextureInfoRVMInfo;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$813")
TextureInfo* pTextureInfoRVMMask;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$814")
TextureInfo* StripWhiteTexture;
#pragma bss_seg(pop)

ePoly::ePoly()
{
    Vertices[0].x=0.0f;
    Vertices[0].y=0.0f;
    Vertices[0].z=0.0f;
    Vertices[1].y=0.0f;
    Vertices[1].z=0.0f;
    Vertices[2].z=0.0f;
    Vertices[3].x=0.0f;
    Vertices[3].z=0.0f;
    Vertices[1].x=64.0f;
    Vertices[2].x=64.0f;
    Vertices[2].y=64.0f;
    Vertices[3].y=64.0f;
    const unsigned int colour=ECSTASY_DEFAULT_VERTEX_COLOUR;
    std::memcpy(Colours[0],&colour,sizeof(colour));
    std::memcpy(Colours[1],&colour,sizeof(colour));
    std::memcpy(Colours[2],&colour,sizeof(colour));
    std::memcpy(Colours[3],&colour,sizeof(colour));
    UVs[0][0]=0.0f;
    UVs[0][1]=0.0f;
    UVs[1][0]=1.0f;
    UVs[1][1]=0.0f;
    UVs[2][0]=1.0f;
    UVs[2][1]=1.0f;
    UVs[3][0]=0.0f;
    UVs[3][1]=1.0f;
    Flags=0;
}

bool eBeginStrip(TextureInfo* texture_info,int nVert ,bMatrix4* local_to_world)
{
    CurrentStripBuffer=static_cast<unsigned char*>(StripSlotPool->Malloc());
    StripVertexCount=0;StripUVCount=0;StripColourCount=0;
    CurrentStripTexture=texture_info;
    if (local_to_world) CurrentStripMatrix=*local_to_world;
    else {
        CurrentStripMatrix.v0.x=1.0f;CurrentStripMatrix.v0.y=0.0f;CurrentStripMatrix.v0.z=0.0f;CurrentStripMatrix.v0.w=0.0f;
        CurrentStripMatrix.v1.x=0.0f;CurrentStripMatrix.v1.y=1.0f;CurrentStripMatrix.v1.z=0.0f;CurrentStripMatrix.v1.w=0.0f;
        CurrentStripMatrix.v2.x=0.0f;CurrentStripMatrix.v2.y=0.0f;CurrentStripMatrix.v2.z=1.0f;CurrentStripMatrix.v2.w=0.0f;
        CurrentStripMatrix.v3.x=0.0f;CurrentStripMatrix.v3.y=0.0f;CurrentStripMatrix.v3.z=0.0f;CurrentStripMatrix.v3.w=1.0f;
    }
    return true;
}

void eAddColour(unsigned int c)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripColourCount].colour=
        (c&PACKED_ALPHA_MASK)|((c&0xffu)<<16)|(c&PACKED_GREEN_MASK)|((c>>16)&0xffu);
    ++StripColourCount;
}

void eAddUV(float u,float v)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripUVCount].uv[0]=u;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripUVCount].uv[1]=v;
    ++StripUVCount;
}

void eAddVertex(const bVector3& v)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[0]=v.x;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[1]=v.y;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[2]=v.z;
    ++StripVertexCount;
}

void exAddColour(unsigned int c)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripColourCount].colour=
        (c&PACKED_ALPHA_MASK)|((c&0xffu)<<16)|(c&PACKED_GREEN_MASK)|((c>>16)&0xffu);
    ++StripColourCount;
}

void exAddUV(float u,float v)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripUVCount].uv[0]=u;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripUVCount].uv[1]=v;
    ++StripUVCount;
}

void exAddVertex(const bVector3& v)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[0]=v.x;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[1]=v.y;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[2]=v.z;
    ++StripVertexCount;
}

void eFixUpTablesPlat()
{
    pTextureInfoRVMInfo=GetTextureInfo(bStringHash("RVM"),0,0);
    pTextureInfoRVMMask=GetTextureInfo(bStringHash("RVM_MASK"),0,0);
    StripWhiteTexture=GetTextureInfo(bStringHash("WHITE16X16_NOALPHA"),0,0);
}

void eUpdateViewMode()
{
    eView* eview_player1 = eGetView(EVIEW_PLAYER1,false);
    eView* eview_player2 = eGetView(EVIEW_PLAYER2,false);
    eView* eview_player1_rvm = eGetView(EVIEW_PLAYER1_RVM,false);
    if (eview_player1->GetCameraMover() && eview_player2->GetCameraMover())
        CurrentViewMode = EVIEWMODE_TWOH;
    else if (eview_player1->GetCameraMover() && eview_player1_rvm->GetCameraMover()
        && !eview_player1->GetCameraMover()->OutsidePOV())
        CurrentViewMode = EVIEWMODE_ONE_RVM;
    else if (eview_player1->GetCameraMover())
        CurrentViewMode = EVIEWMODE_ONE;
    else
        CurrentViewMode = EVIEWMODE_NONE;
}

#include "../../../pc/src/ecstasy/GraphicsDevice.hpp"
#include "../../../pc/src/ecstasy/GraphicsSubmission.hpp"

bool FinishCurrentStripSubmission(eView* view)
{
    std::memcpy(CurrentStripBuffer,&StripVertexCount,4);
    QueueSingleTextureStripSubmission(CurrentStripBuffer,0,graphicsEffects[17],
        CurrentStripTexture,&CurrentStripMatrix,0,0);
    return true;
}
#include "../../../pc/src/ecstasy/GraphicsScene.hpp"
#include "../../../pc/src/ecstasy/GraphicsCulling.hpp"
#include "../../../dependencies/DirectX9/D3DX26Math.hpp"
#include "../../../pc/src/Input/PCMouseInput.hpp"
#include "../../../indep/src/camera/Camera.hpp"

class IVisualTreatmentPlat;

void eViewPlatInterface::Render(ePoly* polygon,TextureInfo* texture,bMatrix4* matrix,int flags,float boundingRadius)
{
    DrawTransformedPolygon(polygon,texture,matrix,flags);
}
extern IVisualTreatmentPlat* pVisualTreatmentPlat;
void __fastcall BindVisualTreatmentParameters(IVisualTreatmentPlat* treatment);
void InitializeTimeOfDayRuntime();
void UpdateActiveRenderViews();
void UpdateEnvironmentMapCameras();
void UpdateSpecularViewCamera(eView* view,int playerIndex);
void RenderFrontendFrameLayer(int beforeWorld);
void RenderSceneViews();
void elBeginFrame();
void ePostDisplay();
void eSwapFrameMallocBuffers();
void eSwapDynamicFrameMemory();

bool GiveTheMoviePlayerBandwidth();
int PcGetRenderCounterMean();
extern int ExitTheGameFlag;
extern int requestScreenCapture;
extern int textureMipmapDiscardCount;

bool initializeTimeOfDayForRendering = true;
int reloadGraphicsEffects;
bool resetGraphicsPresentation;
float rearViewNearPlane = 0.1f;
int lowDetailRendering;
int lowDetailScenery;
bool depthOfFieldActive;
int pendingFrameRequest;

void CompletePendingFrameRequest() {}
void FinishFrameInstrumentation() {}

void eDisplayFrame()
{

    currentGraphicsEffect = 0;
    if (!ServiceGraphicsWindowToggle(!resetGraphicsPresentation && !reloadGraphicsEffects))
        return;
    if (initializeTimeOfDayForRendering)
    {
        InitializeTimeOfDayRuntime();
        initializeTimeOfDayForRendering = false;
    }
    if (reloadGraphicsEffects)
    {
        ReleaseEffectInstancesForReload();
        UpdateGraphicsEffectTechniques();
        if (pVisualTreatmentPlat)
            BindVisualTreatmentParameters(pVisualTreatmentPlat);
        reloadGraphicsEffects = 0;
    }
    if (resetGraphicsPresentation)
    {
        if (windowedMode && (IsIconic(gameWindow)
            || graphicsDevice->TestCooperativeLevel() == D3DERR_DEVICELOST))
            return;
        ReleaseEffectInstancesForReload();
        UpdateGraphicsEffectTechniques();
        if (pVisualTreatmentPlat)
            BindVisualTreatmentParameters(pVisualTreatmentPlat);
        int width,height;
        GetSelectedDisplayDimensions(&width,&height);
        ConfigureGraphicsPresentation(width,height,
            maximumDisplayRefreshRates[pcVideoSettingsWords[27]]);
        resetGraphicsPresentation = false;
        const HRESULT resetResult = ResetGraphicsDevice();
        if (FAILED(resetResult))
            return;
    }
    captureMode = 0;
    if (captureSequenceRequested)
    {
        captureMode = 2;
        captureSingleRequested = 0;
    }
    else if (captureSingleRequested)
        captureMode = 1;

    UpdateActiveRenderViews();
    switch (pcVideoSettingsWords[17])
    {
    case 0:
        lowDetailRendering = 1;
        lowDetailScenery = 1;
        textureMipmapDiscardCount = 2;
        break;
    case 1:
        lowDetailRendering = 1;
        lowDetailScenery = 1;
        textureMipmapDiscardCount = 1;
        break;
    case 2:
        lowDetailRendering = 1;
        lowDetailScenery = 1;
        textureMipmapDiscardCount = 0;
        break;
    case 3:
        lowDetailRendering = 0;
        lowDetailScenery = 0;
        textureMipmapDiscardCount = 0;
        break;
    }
    if (pcVideoSettingsWords[2])
        UpdateEnvironmentMapCameras();
    elBeginFrame();
    for (int i = 0; i < 24; ++i)
    {
        eView* view = &eViews[i];
        eViewPlatInfo* platform = view->PlatInfo;
        if (i == 8)
            UpdateSpecularViewCamera(view,0);
        if (view->Active || i >= 18)
            platform->CalculateViewMatricies(view,
                view->ID == 3 ? rearViewNearPlane : 0.0f,15000.0f,0.0f,true);
    }
    InitializeGraphicsRenderStates();
    if (pcVideoSettingsWords[16])
    {
        float focalDistance = eViews[1].pCamera->GetFocalDistance();
        float depthOfField = eViews[1].pCamera->GetDepthOfField();
        if (focalDistance != 0.0f || depthOfField != 0.0f)
        {
            if (focalDistance < 0.0f)
                focalDistance = 0.0f;
            if (depthOfField < 0.0f)
                depthOfField = 8.0f;
            depthOfFieldActive = true;
            graphicsEffects[0]->Effect->SetFloat(graphicsEffects[0]->Parameters[36].Handle,
                0.0009765625f);
            const float scaledDepth = static_cast<float>(
                static_cast<float>(depthOfField) * 0.00048828125f);
            const float scaledFocal = static_cast<float>(
                static_cast<float>(focalDistance) * 0.0009765625f);
            const float reciprocal = static_cast<float>(1.0L /
                (static_cast<long double>(depthOfField) * 0.01953125));
            graphicsEffects[0]->Effect->SetFloat(graphicsEffects[0]->Parameters[18].Handle,
                reciprocal);
            graphicsEffects[0]->Effect->SetFloat(graphicsEffects[0]->Parameters[19].Handle,
                static_cast<float>(-(static_cast<float>(scaledFocal) + scaledDepth) * reciprocal));
            graphicsEffects[0]->Effect->SetFloat(graphicsEffects[0]->Parameters[20].Handle,
                static_cast<float>((static_cast<float>(scaledFocal) - scaledDepth) * reciprocal));
        }
        else
            depthOfFieldActive = false;
    }
    else
        depthOfFieldActive = false;
    allowMultipleMainViewPasses = depthOfFieldActive;
    HRESULT result = graphicsDevice->TestCooperativeLevel();

    if (result == D3DERR_DEVICENOTRESET)
    {
        result = ResetGraphicsDevice();
        if (FAILED(result))
            return;
    }
    if (result == 0)
    {
        graphicsDevice->BeginScene();

        textureCullMode = 2;

        RenderFrontendFrameLayer(1);

        if (!GiveTheMoviePlayerBandwidth())
        {
            for (int i = 1; i <= 3; ++i)
                if (eViews[i].Active)
                    eViews[i].SetupWorldLightContext();
            if (!ExitTheGameFlag)
                InitializeGraphicsRenderStates();

            RenderSceneViews();
            SelectPostProcessTone();
        }

        RenderFrontendFrameLayer(0);
        graphicsDevice->EndScene();

    }
    PcGetRenderCounterMean();
    if (requestScreenCapture)
    {
        CaptureBackBuffer(0);
        requestScreenCapture = 0;
    }
    UpdateFrameCapture();

    result = graphicsDevice->Present(0,0,0,0);
    if (result == D3DERR_DEVICELOST
        && graphicsDevice->TestCooperativeLevel() == D3DERR_DEVICENOTRESET
        && FAILED(ResetGraphicsDevice()))
        return;
    if (pendingFrameRequest)
    {
        CompletePendingFrameRequest();
        pendingFrameRequest = 0;
    }
    FinishFrameInstrumentation();
    ePostDisplay();
    graphicsDevice->Clear(0,0,7,0,1.0f,0);
    eSwapFrameMallocBuffers();
    eSwapDynamicFrameMemory();
    ++eFrameCounter;

    currentGeometryVertexBuffer = 0;
    currentGeometryIndexBuffer = 0;
    pcFrontendMouse.Update();
}

namespace SimpleModelAnim { void Animate(eModel* model,eSolid* solid,bMatrix4* local_world); }
void TransformBound(bMatrix4* mat,bVector3* minimum,bVector3* maximum);
eLightMaterial* elGetDefaultLightMaterial();
unsigned int skipModelTextureHash;
unsigned int renderedMeshCount;
unsigned int renderedModelCount;
unsigned int renderedShaderRunCount;
unsigned int meshCountHistogram[8];
unsigned int shaderRunHistogram[8];

void eViewPlatInterface::Render(eModel* model,bMatrix4* local_to_world,
    eLightContext* light_context,unsigned int flags,bMatrix4* blending_matricies)
{
    if (model->NameHash==GRAPHICS_KEY_EXCLUDED_MODEL)
        return;
    if (model->NameHash==GRAPHICS_KEY_PIXEL_SHADER_MODEL && !graphicsEffects[19]->UsesPixelShader)
        return;
    if (model->NameHash==WORLD_VISUAL_KEY_SKY_DOME && graphicsEffects[19]->UsesPixelShader)
        return;
    eSolid* solid=model->Solid;
    if (!solid)
        return;
    eSolidPlatInfo* platform=solid->PlatInfo;
    if (!GetGeometryIndexData(platform).Buffer)
        return;
    SimpleModelAnim::Animate(model,solid,local_to_world);
    if (renderingShadowPass)
    {
        bVector3 minimumBounds,maximumBounds;
        solid->GetBoundingBox(&minimumBounds,&maximumBounds);
        bMatrix4 transformedBounds;
        D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&transformedBounds),
            reinterpret_cast<const D3DXMATRIX*>(local_to_world),
            reinterpret_cast<const D3DXMATRIX*>(shadowCullingTransform));
        TransformBound(&transformedBounds,&minimumBounds,&maximumBounds);
        if (!IsShadowBoundsVisible(&minimumBounds,&maximumBounds))
            return;
    }
    TextureInfo** savedTextures[128];
    if (model->pReplacementTextureTable)
        model->ApplyReplacementTextureTable(savedTextures);
    int geometryCount=0,shaderRuns=0,previousShader=-1;
    GeometryMeshTable& table=GetGeometryMeshTable(platform);
    for (int meshIndex=0;meshIndex<table.Count;++meshIndex)
    {
        GeometryMesh* geometry=&table.Mesh(meshIndex);
        GraphicsEffect* effect=geometry->Effect;
        if (!(flags&4) && !(geometry->Flags&1)
            && !GetVisibleStateSB(reinterpret_cast<const bVector3*>(geometry->BoundsMin),
                reinterpret_cast<const bVector3*>(geometry->BoundsMax),local_to_world))
            continue;
        if (renderingShadowPass)
        {
            bVector3 minimumBounds,maximumBounds;
            std::memcpy(&minimumBounds,geometry->BoundsMin,12);
            std::memcpy(&maximumBounds,geometry->BoundsMax,12);
            bMatrix4 transformedBounds;
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&transformedBounds),
                reinterpret_cast<const D3DXMATRIX*>(local_to_world),
                reinterpret_cast<const D3DXMATRIX*>(shadowCullingTransform));
            TransformBound(&transformedBounds,&minimumBounds,&maximumBounds);
            if (!IsShadowBoundsVisible(&minimumBounds,&maximumBounds))
                continue;
        }
        if (currentRenderTarget->ID==4)
        {
            if (effect->ShaderIndex==4)
                effect=graphicsEffects[23];
            const int shader=effect->ShaderIndex;
            if (shader==0 || shader==5)
                effect=graphicsEffects[8];
            else if (shader==3 || shader==1)
                effect=graphicsEffects[30];
        }
        else if (currentRenderTarget->ID!=0)
        {
            const int shader=effect->ShaderIndex;
            if (shader==0)
                effect=graphicsEffects[8];
            else if (shader==3 || shader==1)
                effect=graphicsEffects[30];
        }
        if ((flags&RENDER_SKY_LAYER) && (effect->ShaderIndex==0 || effect->ShaderIndex==8))
            effect=graphicsEffects[22];
        TextureInfo* textures[5];
        for (int index=0;index<5;++index)
            textures[index]=solid->pTextureTable[geometry->TextureIndices[index]].pTextureInfo;
        if (!textures[0] || !textures[1] || !textures[2] || !textures[3] || !textures[4]
            || !effect->Technique)
        {
            if (effect->ShaderIndex!=5)
                continue;
            effect=graphicsEffects[0];
        }

        if (textures[0]->NameHash==skipModelTextureHash)
            continue;
        ++geometryCount;
        if (effect->ShaderIndex!=previousShader)
        {
            ++shaderRuns;
            previousShader=effect->ShaderIndex;
        }
        eLightMaterial* lightMaterial;
        if (geometry->LightMaterialIndex!=MODEL_MISSING_LIGHT_MATERIAL)
            lightMaterial=solid->LightMaterialTable[geometry->LightMaterialIndex].LightMaterial;
        else
            lightMaterial=elGetDefaultLightMaterial();
        if (effect->ShaderIndex==4 && !light_context)
            light_context=static_cast<eView*>(this)->WorldLightContext;
        QueueModelGeometrySubmission(geometry,solid,flags,effect,textures,
            local_to_world,light_context,lightMaterial,blending_matricies);
    }
    renderedMeshCount+=geometryCount;
    renderedShaderRunCount+=shaderRuns;
    if (geometryCount>0)
        ++renderedModelCount;
    ++meshCountHistogram[geometryCount<7?geometryCount:7];
    ++shaderRunHistogram[shaderRuns<7?shaderRuns:7];
    model->RestoreReplacementTextureTable(savedTextures);
}

#include "../../../indep/src/world/Scenery.hpp"

void SetupSceneryCullInfoPlat(eView* view,SceneryCullInfo& info)
{
    const unsigned short angle=bATan(view->PlatInfo->WorldViewMatrix.v0.z,
        view->PlatInfo->WorldViewMatrix.v0.x);
    bMatrix4 facade={ {1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1} };
    bMatrix4 rotation;
    eCreateRotationZ(&rotation,angle);
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&facade),
        reinterpret_cast<D3DXMATRIX*>(&facade),reinterpret_cast<D3DXMATRIX*>(&rotation));
    info.pView=view;
}

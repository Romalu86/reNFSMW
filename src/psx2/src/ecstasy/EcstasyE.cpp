#include "../../../indep/src/ecstasy/Ecstasy.hpp"
#include <cstring>
#include "../../../indep/src/ecstasy/eMath.hpp"
#include "../../../indep/src/ecstasy/Texture.hpp"
#include "../../../indep/src/frontend/FEManager.hpp"
#include "../../../indep/bware/inc/bware.hpp"
#include "../../../pc/src/ecstasy/GraphicsResources.hpp"
#include "../../../pc/src/ecstasy/GraphicsEffect.hpp"

void DrawScreenPolygon(ePoly*,TextureInfo*,int);
void DrawMaskedScreenPolygon(ePoly*,TextureInfo*,TextureInfo*,int);

// Original callback identity and signed argument are retained. The streaming
// API uses its original unsigned32 callback declaration on the PC target.
void EnvMapTextureLoadedCallback(int param);
extern bool cubeMapsSupported;
unsigned char pc_envmap_loaded_faces=0; // original BSS byte0093E86C
const char* pc_envmap_face_names[6]={"XPOS","XNEG","YPOS","YNEG","ZPOS","ZNEG"};

// Whole native006BF5A0..006BF68C. Keep the byte wrap, repeated manager reads,
// exact BaseImageSize copy (no inferred pitch conversion), and lock order.
void EnvMapTextureLoadedCallback(int)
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

// PC006BF690; the PC loads all six faces independently.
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

// PC006BF720; preserve separate previous/current garage checks and repeated
// manager lookups before formatting each original resource name.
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

// Original globals at PS2 raw records 00C730A0/00C730AC. PC 00982BE4/
// 00982BE8 lie in the zero-filled virtual tail of the .data section.
#pragma bss_seg(".bss$460")
int ScreenWidth;
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$461")
int ScreenHeight;
#pragma bss_seg(MW_ZERO_SECTION)

// PC 006BCDA0; PS2 eGetScreenWidth__Fv.
int eGetScreenWidth()
{
    return ScreenWidth;
}

// PC 006BCDB0; PS2 eGetScreenHeight__Fv.
int eGetScreenHeight()
{
    return ScreenHeight;
}
// Original source owner from PS2 debug. The PC build has an empty body.
// PC 006CB2A0..006CB2A1. PS2 eWaitUntilRenderingDone__Fv.
void eWaitUntilRenderingDone() {}

// PC 006CB640 | PS2 eSwizzle8bitPalette__FPUi
void eSwizzle8bitPalette(unsigned int*) {}
// PC 006CB650 | PS2 eUnSwizzle8bitPalette__FPUi
void eUnSwizzle8bitPalette(unsigned int*) {}
// R08 original particle statistics.
// Original ParticleSystemStats raw type00CB8E14 and static g_ParticleStats00D28540.
struct ParticleSystemStats
{
    int NumParticles,MaxNumParticles,NumActiveParticleTextures,MaxNumParticleTextures;
    int NumEmitters,MaxNumEmitters,NumEmitterGroups,MaxNumEmitterGroups;
};
#pragma bss_seg(push, ".bss$840")
static ParticleSystemStats g_ParticleStats;
#pragma bss_seg(pop)

// PC 006C6770..006C67BE; PS2 SetParticleSystemStats__Fiiiiiiii.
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

// PC 006BE6D0..006BE6D3; PS2 FEBeginBatchRender__18eViewPlatInterfacei.
void eViewPlatInterface::FEBeginBatchRender(int)
{

}

// PC 006BE740..006BE741; PS2 FEEndBatchRender__18eViewPlatInterface.
void eViewPlatInterface::FEEndBatchRender()
{

}

extern EVIEWMODE CurrentViewMode;
bool eBeginStrip(TextureInfo*,int,bMatrix4*);

// PC 006BF530..006BF536; PS2 eGetCurrentViewMode__Fv.
EVIEWMODE eGetCurrentViewMode()
{
    return CurrentViewMode;
}

// PC 006CB320..006CB323; PS2 eGetRenderTargetTextureInfo__Fi.
TextureInfo* eGetRenderTargetTextureInfo(int)
{
    return 0;
}

// PC 006CB5D0..006CB5D1; PS2 FinishedRenderingFEngLayer__Fv.
void FinishedRenderingFEngLayer()
{

}

// PC 006BE700..006BE71A; PS2 FERender__18eViewPlatInterfaceP5ePolyP11TextureInfoi.
void eViewPlatInterface::FERender(ePoly* poly,TextureInfo* texture_info,int use_previous_data)
{
    // The PC delegate is cdecl006D1260, existing DrawScreenPolygon.
    DrawScreenPolygon(poly,texture_info,use_previous_data);
}

// PC 006BE720..006BE73F; PS2 FERender__18eViewPlatInterfaceP5ePolyP11TextureInfoT2i.
void eViewPlatInterface::FERender(ePoly* poly,TextureInfo* texture_info,TextureInfo* texture_info_mask,int use_previous_data)
{
    // The PC delegate is cdecl006D1930, with no view argument or this use.
    DrawMaskedScreenPolygon(poly,texture_info,texture_info_mask,use_previous_data);
}

// PC 006BED50..006BED55; PS2 exBeginStrip__FP11TextureInfoiP8bMatrix4.
bool exBeginStrip(TextureInfo* texture_info,int nVert,bMatrix4* local_to_world)
{
    return eBeginStrip(texture_info,nVert,local_to_world);
}

// PC006BE9F0..006BEA3D; PS2 CalculateH__FUsP5eView.
float CalculateH(unsigned short angle,eView*)
{
    const unsigned short half=static_cast<unsigned short>(angle>>1);
    const float sine=bSin(half);
    const float tangent=sine/bCos(half);
    if (tangent!=0.0f) return static_cast<float>(ScreenWidth>>1)/tangent;
    return 10.0f;
}

#include "bSlotPool.hpp"
#include "bware.hpp"

// Original exVertexData, FDR11 raw00CAA18C; native24-byte vertex after a4-byte buffer header.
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

// PC006C0A30. Mask UVs, vector alignment lanes and Flailer remain untouched.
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
    const unsigned int colour=0x80808080u;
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
// PC006BEA90. Original nVert is unused in this PC build; no null-allocation guard exists.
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

// PC006BEBA0.
void eAddColour(unsigned int c)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripColourCount].colour=
        (c&0xff000000u)|((c&0xffu)<<16)|(c&0xff00u)|((c>>16)&0xffu);
    ++StripColourCount;
}

// PC006BEBE0.
void eAddUV(float u,float v)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripUVCount].uv[0]=u;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripUVCount].uv[1]=v;
    ++StripUVCount;
}

// PC006BEC20.
void eAddVertex(const bVector3& v)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[0]=v.x;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[1]=v.y;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[2]=v.z;
    ++StripVertexCount;
}

// PC006BEC70.
void exAddColour(unsigned int c)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripColourCount].colour=
        (c&0xff000000u)|((c&0xffu)<<16)|(c&0xff00u)|((c>>16)&0xffu);
    ++StripColourCount;
}

// PC006BECC0.
void exAddUV(float u,float v)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripUVCount].uv[0]=u;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripUVCount].uv[1]=v;
    ++StripUVCount;
}

// PC006BED00.
void exAddVertex(const bVector3& v)
{
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[0]=v.x;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[1]=v.y;
    reinterpret_cast<exVertexData*>(CurrentStripBuffer+4)[StripVertexCount].position[2]=v.z;
    ++StripVertexCount;
}

// PC006BF540; literal names and exact three lookups, no platform-independent substitutions.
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

// Whole native006CF930..006CF967. Its original PC name is not established;
// the separately named PS2 eEndStrip/exEndStrip procedures do not by themselves
// disambiguate this PC boundary. The view argument is unused.
bool FinishCurrentStripSubmission(eView*)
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
// PC006BE750..006BE76F; own PS2 poly overload00CB32D0.
void eViewPlatInterface::Render(ePoly* polygon,TextureInfo* texture,bMatrix4* matrix,int flags,float)
{
    DrawTransformedPolygon(polygon,texture,matrix,flags);
}
extern IVisualTreatmentPlat* pVisualTreatmentPlat;
void __fastcall BindVisualTreatmentParameters(IVisualTreatmentPlat* treatment);
void InitializeTimeOfDayRuntime();                         //006BF290
void UpdateActiveRenderViews();                            //006CFAD0
void UpdateEnvironmentMapCameras();                      //00756060
void UpdateSpecularViewCamera(eView* view,int playerIndex); //006D0B00
void RenderFrontendFrameLayer(int beforeWorld);            //006E6E40
void RenderSceneViews();                                   //006DE300
void elBeginFrame();
void ePostDisplay();
void eSwapFrameMallocBuffers();
void eSwapDynamicFrameMemory();
// Original own GiveTheMoviePlayerBandwidth__Fv; PC00517A20, existingF12351.
bool GiveTheMoviePlayerBandwidth();
int PcGetRenderCounterMean();
extern int ExitTheGameFlag;
extern int requestScreenCapture;
extern int textureMipmapDiscardCount;

bool initializeTimeOfDayForRendering = true; //00901AC8
int reloadGraphicsEffects;                   //00982B14
bool resetGraphicsPresentation;              //00982C39
float rearViewNearPlane = 0.1f;              //00901AC4
int lowDetailRendering;                      //00982B34
int lowDetailScenery;                        //009A3A34
bool depthOfFieldActive;                     //00982B24
int pendingFrameRequest;                     //009885C4

// Both native release boundaries are exactly RET, with no hidden work.
// They retain actual caller boundaries and carry zero authored credit.
void CompletePendingFrameRequest() {} //006C6F20
void FinishFrameInstrumentation() {}  //006C6760

// PC006E7220..006E7674. Original own EcstasyE.cpp procedure00CB8F58.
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

namespace SimpleModelAnim { void Animate(eModel*,eSolid*,bMatrix4*); }
void TransformBound(bMatrix4*,bVector3*,bVector3*);
eLightMaterial* elGetDefaultLightMaterial();
unsigned int skipModelTextureHash;              //00982D40
unsigned int renderedMeshCount;                //00982B90
unsigned int renderedModelCount;               //00982B94
unsigned int renderedShaderRunCount;           //00982B98
unsigned int meshCountHistogram[8];            //009828A0
unsigned int shaderRunHistogram[8];            //0093DE38

// PC006DA9B0..006DADD9; original own EcstasyE.cpp scope00CB06D8.
// The serialized PC geometry remains opaque; only actual native fields are
// read. The512-byte replacement table has the native128-pointer extent.
void eViewPlatInterface::Render(eModel* model,bMatrix4* local_to_world,
    eLightContext* light_context,unsigned int flags,bMatrix4* blending_matricies)
{
    if (model->NameHash==0x90F70174u)
        return;
    if (model->NameHash==0xED85BA82u && !graphicsEffects[19]->UsesPixelShader)
        return;
    if (model->NameHash==0xBE43EDBBu && graphicsEffects[19]->UsesPixelShader)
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
        if ((flags&0x20000) && (effect->ShaderIndex==0 || effect->ShaderIndex==8))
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
        // Native shader5 fallback still dereferences a missing base texture.
        if (textures[0]->NameHash==skipModelTextureHash)
            continue;
        ++geometryCount;
        if (effect->ShaderIndex!=previousShader)
        {
            ++shaderRuns;
            previousShader=effect->ShaderIndex;
        }
        eLightMaterial* lightMaterial;
        if (geometry->LightMaterialIndex!=0xFF)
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
// PC006BFD00..006BFDCC; original SetupSceneryCullInfoPlat scope00CA7C90.
// The two local matrix calculations really occur even though the PC stores
// only pView. Do not fabricate stores into the culling record's matrices.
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

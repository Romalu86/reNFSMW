#include "GraphicsScene.hpp"
#include "GraphicsTimeOfDay.hpp"
#include "../../../indep/src/world/Scenery.hpp"
#include "../../../indep/src/world/Rain.hpp"
#include "../../../indep/src/misc/GameFlow.hpp"
#include "../../../indep/src/camera/Camera.hpp"
#include "../../../indep/bware/inc/bware.hpp"
#include <cmath>
#include <cstring>

int drawWorldScenery=1;                     //008F9330
int alternateSceneryCullMode;              //00982AF4
#pragma data_seg(push, ".data$D04")
float shadowOpacityMinimum=0.10000000149011612f;  //009018E4
float shadowOpacityMaximum=0.8999999761581421f;   //009018E8
float shadowSunHeightMaximum=0.6769999861717224f;  //009018EC
float shadowSunHeightMinimum=0.14000000059604645f; //009018F0
#pragma data_seg(pop)
#pragma data_seg(push, ".data$D05")
float shadowSunlightFactor=1.0f;            //008FAE64
#pragma data_seg(pop)
extern float shadowColourScale;            //008FAE68, shared GraphicsEffect storage

// PC006BFDD0..006BFFC3. Every accepted view receives the real original
// SetupSceneryCullInfo operation; even an empty set reaches DoCulling.
#pragma inline_depth(0)
void BuildSceneCulling(GrandSceneryCullInfo* culling)
{
    culling->NumCullInfos=0;
    if (drawWorldScenery && TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING)
    {
        for (int i=1;i<=3;++i)
        {
            eView* view=&eViews[i];
            if (view->Active && view->RenderTargetTable[0]->Enabled)
            {
                int flags;
                if (i==3 || alternateSceneryCullMode) flags=0x1000;
                else flags=0x6000;
                SceneryCullInfo& info=culling->SceneryCullInfos[culling->NumCullInfos++];
                SetupSceneryCullInfo(view,info,flags);
            }
        }
        if (pcVideoSettingsWords[2])
        {
            for (int i=18;i<=23;++i)
            {
                eView* view=&eViews[i];
                if (view->Active && view->RenderTargetTable[0]->Enabled)
                {
                    const int flags=static_cast<int>(pcVideoSettingsWords[32])<2?0x1100:0x1000;
                    SceneryCullInfo& info=culling->SceneryCullInfos[culling->NumCullInfos++];
                    SetupSceneryCullInfo(view,info,flags);
                }
            }
        }
        if (pcVideoSettingsWords[9] && eViews[1].Precipitation->GetRoadDampness()>0.009999999776482582f &&
            eViews[4].Active && eViews[4].RenderTargetTable[0]->Enabled)
        {
            SceneryCullInfo& info=culling->SceneryCullInfos[culling->NumCullInfos++];
            SetupSceneryCullInfo(&eViews[4],info,0x800);
        }
        if (pcVideoSettingsWords[5] && eViews[8].Active)
        {
            SceneryCullInfo& info=culling->SceneryCullInfos[culling->NumCullInfos++];
            SetupSceneryCullInfo(&eViews[8],info,0);
        }
        if (static_cast<int>(pcVideoSettingsWords[32])>0 && eViews[15].Active &&
            eViews[15].RenderTargetTable[0]->Enabled)
        {
            SceneryCullInfo& info=culling->SceneryCullInfos[culling->NumCullInfos++];
            SetupSceneryCullInfo(&eViews[15],info,0x4100);
        }
    }
    culling->DoCulling();
}
#pragma inline_depth()

// PC006C83D0..006C845E. The native range is rounded to float before the
// clamps/division; the sun offset retains extended arithmetic until its store.
void UpdateSunShadowOpacity()
{
    const TimeOfDaySunState* sun=reinterpret_cast<const TimeOfDaySunState*>(pcTimeOfDayState+0x170);
    float heightOffset=sun->direction.z-shadowSunHeightMinimum;
    const float cloudAmount=eViews[1].Precipitation->GetCloudIntensity();
    const float range=static_cast<float>(static_cast<float>(shadowSunHeightMaximum)-shadowSunHeightMinimum);
    if (heightOffset<0.0f) heightOffset=0.0f;
    if (heightOffset>range) heightOffset=range;
    shadowSunlightFactor=static_cast<float>((heightOffset/range)*(1.0f-cloudAmount));
    shadowColourScale=static_cast<float>((static_cast<float>(shadowOpacityMaximum)-shadowOpacityMinimum)*
        shadowSunlightFactor+shadowOpacityMinimum);
}

// PC006C00B0..006C00D3. Reread the shared device for all eight calls.
void ClearGraphicsTextureStages()
{
    for (int i=0;i<8;++i) graphicsDevice->SetTexture(i,0);
}

#include "GraphicsEffect.hpp"
#include "../../../indep/src/generated/attribsys/classes/effects.h"
#include "../../../dependencies/DirectX9/D3DX26Math.hpp"

bool atmosphereUsesTimeOfDay=true;             //00901934
float atmosphereScaleMinimum=9.999999747378752e-05f; //00901938
float atmosphereScaleMaximum=0.009999999776482582f;  //0090193C
D3DXVECTOR4 rayleighCoefficients={6.950000170036219e-06f,1.1799999811046291e-05f,2.4400000256719068e-05f,0}; //008FAE04
D3DXVECTOR4 mieCoefficients={0.0010000000474974513f,0.0010000000474974513f,0.0007999999797903001f,0}; //008FAE14
D3DXVECTOR4 atmosphereIlluminationColour={1,1,1,1}; //008FAE24
unsigned char atmosphericScatteringEnabled=1; //008FAE38

// PC006D6CF0..006D71E2. The disabled path leaves inverse/phase vectors
// unwritten, and the first four vector arguments have no fourth-component
// stores in either branch. Preserve that native limitation instead of zeroing.
void UpdateAtmosphericScatteringParameters()
{
    Attrib::Gen::effects effects(0xCE3B435Bu,0,0);
    const double range=static_cast<double>(static_cast<long double>(atmosphereScaleMaximum)-atmosphereScaleMinimum);
    D3DXVECTOR4 rayleighInput,mieInput;
    float rayleighPercent,miePercent,inScatterScale,phase,worldScale=1.0f;
    if (atmosphereUsesTimeOfDay)
    {
        std::memcpy(&rayleighInput,pcTimeOfDayState+0x70,sizeof(rayleighInput));
        std::memcpy(&mieInput,pcTimeOfDayState+0x80,sizeof(mieInput));
        rayleighPercent=static_cast<float>(static_cast<float>(*reinterpret_cast<float*>(pcTimeOfDayState+0x90))*0.009999999776482582f);
        miePercent=static_cast<float>(static_cast<float>(*reinterpret_cast<float*>(pcTimeOfDayState+0x94))*0.009999999776482582f);
        std::memcpy(&inScatterScale,pcTimeOfDayState+0x98,sizeof(inScatterScale));
        std::memcpy(&phase,pcTimeOfDayState+0x9C,sizeof(phase));
        std::memcpy(&worldScale,pcTimeOfDayState+0xA0,sizeof(worldScale));
    }
    else
    {
        const void* data=effects.GetAttributePointer(0xC8BAF5D6u,0);
        if (!data) data=Attrib::DefaultDataArea(4);
        miePercent=static_cast<float>(static_cast<float>(*static_cast<const float*>(data))*0.009999999776482582f);
        data=effects.GetAttributePointer(0x555FD699u,0);
        if (!data) data=Attrib::DefaultDataArea(4);
        rayleighPercent=static_cast<float>(static_cast<float>(*static_cast<const float*>(data))*0.009999999776482582f);
        data=effects.GetAttributePointer(0x2CF0B378u,0);
        if (!data) data=Attrib::DefaultDataArea(16);
        std::memcpy(&mieInput,data,sizeof(mieInput));
        data=effects.GetAttributePointer(0xA450F56Cu,0);
        if (!data) data=Attrib::DefaultDataArea(16);
        std::memcpy(&rayleighInput,data,sizeof(rayleighInput));
        data=effects.GetAttributePointer(0xDBA22A95u,0);
        if (!data) data=Attrib::DefaultDataArea(4);
        phase=*static_cast<const float*>(data);
        data=effects.GetAttributePointer(0x2F70D78Au,0);
        if (!data) data=Attrib::DefaultDataArea(4);
        inScatterScale=*static_cast<const float*>(data);
    }
    const long double mieFactor=miePercent>0.0f?static_cast<long double>(miePercent)*range+atmosphereScaleMinimum:0.0L;
    const long double rayleighFactor=static_cast<long double>(rayleighPercent)*range+atmosphereScaleMinimum;
    mieCoefficients.x=static_cast<float>(mieFactor*mieInput.x);
    rayleighCoefficients.x=static_cast<float>(rayleighInput.x*rayleighFactor);
    mieCoefficients.y=static_cast<float>(mieFactor*mieInput.y);
    rayleighCoefficients.y=static_cast<float>(rayleighInput.y*rayleighFactor);
    mieCoefficients.z=static_cast<float>(mieFactor*mieInput.z);
    rayleighCoefficients.z=static_cast<float>(rayleighInput.z*rayleighFactor);
    mieCoefficients.w=static_cast<float>(mieFactor*mieInput.w);
    rayleighCoefficients.w=static_cast<float>(rayleighFactor*rayleighInput.w);
    const void* data=effects.GetAttributePointer(0x110882D5u,0);
    if (!data) data=Attrib::DefaultDataArea(1);
    atmosphericScatteringEnabled=*static_cast<const unsigned char*>(data);
    D3DXVECTOR4 sum,inverse,rayleighPhase,miePhase,phaseParameters;
    if (atmosphericScatteringEnabled)
    {
        sum.x=static_cast<float>(static_cast<float>(rayleighCoefficients.x)+mieCoefficients.x);
        inverse.x=static_cast<float>(1.0f/sum.x);
        rayleighPhase.x=static_cast<float>(static_cast<float>(rayleighCoefficients.x)*0.05968310311436653f);
        miePhase.x=static_cast<float>(static_cast<float>(mieCoefficients.x)*0.07957746833562851f);
        sum.y=static_cast<float>(static_cast<float>(rayleighCoefficients.y)+mieCoefficients.y);
        inverse.y=static_cast<float>(1.0f/sum.y);
        rayleighPhase.y=static_cast<float>(static_cast<float>(rayleighCoefficients.y)*0.05968310311436653f);
        miePhase.y=static_cast<float>(static_cast<float>(mieCoefficients.y)*0.07957746833562851f);
        sum.z=static_cast<float>(static_cast<float>(rayleighCoefficients.z)+mieCoefficients.z);
        inverse.z=static_cast<float>(1.0f/sum.z);
        rayleighPhase.z=static_cast<float>(static_cast<float>(rayleighCoefficients.z)*0.05968310311436653f);
        miePhase.z=static_cast<float>(static_cast<float>(mieCoefficients.z)*0.07957746833562851f);
    }
    else
    {
        sum.x=0.0f;sum.y=0.0f;sum.z=0.0f;
    }
    phaseParameters.x=static_cast<float>((1.0f-phase)*(1.0f-phase));
    phaseParameters.y=static_cast<float>(static_cast<float>(phase)*phase+1.0f);
    phaseParameters.z=static_cast<float>(static_cast<float>(phase)*-2.0f);
    phaseParameters.w=atmosphericScatteringEnabled?inScatterScale:0.0f;
    GraphicsEffect* effect=graphicsEffects[0];
    effect->Effect->SetVector(effect->Parameters[39].Handle,&sum);
    effect->Effect->SetVector(effect->Parameters[40].Handle,&inverse);
    effect->Effect->SetVector(effect->Parameters[41].Handle,&rayleighPhase);
    effect->Effect->SetVector(effect->Parameters[42].Handle,&miePhase);
    effect->Effect->SetVector(effect->Parameters[43].Handle,&phaseParameters);
    effect->Effect->SetVector(effect->Parameters[93].Handle,&atmosphereIlluminationColour);
    effect->Effect->SetFloat(effect->Parameters[44].Handle,worldScale);
}

#include "GraphicsSubmission.hpp"
#include "GraphicsDevice.hpp"
#include "GraphicsShadowPass.hpp"
#include "../../../indep/src/ecstasy/Texture.hpp"
#include "../../../indep/src/ecstasy/eLight.hpp"
#include "../../../indep/src/ecstasy/eMath.hpp"
#include "../../../indep/src/ecstasy/EmitterSystem.h"
#include "../../../indep/src/world/WorldModel.hpp"
#include "../../../indep/src/world/Clans.hpp"
#include "../../../indep/src/world/ScreenEffects.hpp"
#include "../../../indep/src/world/FacePixelate.hpp"
#include "../../../indep/src/world/VisualTreatment.h"
#include "../../../indep/src/world/VehicleRenderConn.h"
#include "../../../indep/src/frontend/menuscreens/safehouse/FEPkg_GarageMain.hpp"

extern float WorldTimeElapsed;
extern int lowDetailRendering,pcSceneryRenderVariant,textureCullMode;
extern bool depthOfFieldActive;
extern unsigned int renderedMeshCount,renderedModelCount,renderedShaderRunCount;
extern unsigned int meshCountHistogram[8],shaderRunHistogram[8];
extern float shadowSelectionMinimumOpacity;
extern TextureInfo *pTextureInfoRVMInfo,*pTextureInfoRVMMask;
void ePreDisplay();
void RenderGpsArrows(eView*);
void RenderAnimSceneEffects(eView*,int);
void RenderFrontEndCars(eView*,int);
void RenderVehicleFlares(eView*,int,int);
void eTagHeadlightCallback(SceneryDrawInfo*);

int sceneEffectsDisabled;                          //00982BA0
int mainViewInTunnel;                              //00982BA4
// PC008EC2B8 is the existing RenderCharacterShadows identity, owned by animation.
float tunnelFadeInRate=0.30000001192092896f;         //008F9340
float tunnelFadeOutRate=2.0f;                       //008F9344
float reflectionSkyBrightness=4.0f;                //008F92E0
float mainSkyBrightness=1.0f;                      //008F92E4
unsigned int sceneFrameCount;                     //009885B8
bool scenePostProcessComplete;                    //00982B8C
bool backBufferCopyEnabled;                       //00982C38
#pragma bss_seg(push, ".bss$809")
bool bloomPassEnabled;                            //00982B26
#pragma bss_seg(pop)
bool racePostProcessEnabled;                      //00982B27
bool tintPassEnabled;                             //00982B29
#pragma bss_seg(push, ".bss$810")
bool rainScreenPassEnabled;                       //00982B2A
#pragma bss_seg(pop)
bool toneStrengthOverrideEnabled;                 //00982B30
float toneStrengthOverride;                       //00982B2C
float toneColour[3]={0.10000000149011612f,0.30000001192092896f,0.800000011920929f}; //008F94C0
float toneSecondaryStrength=0.30000001192092896f;   //008F94EC
float toneStrengthMinimum=0.20000000298023224f;     //008F94E4
float toneStrengthMaximum=1.0f;                    //008F94E8
int motionBlurPassEnabled=1;                      //008F9218
#pragma data_seg(push, ".data$D16")
bool visualLookPassEnabled=true;                  //008F9B5C
#pragma data_seg(pop)

// Actual retail hook boundaries contain exactly RET. Names describe their
// call positions; no original name or extra behavior is claimed. Support0.
void CompleteVehicleFlarePass(eView*,int) {}       //00744840
void CompleteWorldFlarePass(eView*,int) {}         //00738860
void RenderAdditionalSceneObjects() {}            //00667660

// PC006DE300..006DF13A;006DF140..006DF8D2. All views, early returns, repeated
// effect lifetimes, explicit render-target restoration and postprocess order
// follow the complete native CFG. The direct callees retain their own bodies.
void RenderSceneViews()
{
    GraphicsEffect* effect;
    unsigned int passes;
    if (!pcVideoSettingsWords[8]) sceneEffectsDisabled=1;
    pcSceneryRenderVariant=lowDetailRendering?0x800:0;
    mainViewInTunnel=AmIinATunnel(&eViews[1],1);
    if (mainViewInTunnel)
    {
        const long double tunnelFactor=static_cast<long double>(tunnelFadeInRate)*WorldTimeElapsed+shadowShaderBias;
        shadowShaderBias=static_cast<float>(tunnelFactor);
        if (tunnelFactor>1.0f) shadowShaderBias=1.0f;
    }
    else
    {
        const long double tunnelFactor=static_cast<long double>(shadowShaderBias)-
            static_cast<long double>(tunnelFadeOutRate)*WorldTimeElapsed;
        shadowShaderBias=static_cast<float>(tunnelFactor);
        if (tunnelFactor<0.0f) shadowShaderBias=0.0f;
    }
    RenderCharacterShadows=pcVideoSettingsWords[32]==0;
    UpdateAtmosphericScatteringParameters();
    currentGraphicsEffect=0;
    ePreDisplay();
    reinterpret_cast<TimeOfDayRuntime*>(pcTimeOfDayState)->UpdateTimeOfDaySunPosition();
    UpdateSunShadowOpacity();
    GrandSceneryCullInfo culling;
    culling.NumCullInfos=0;
    BuildSceneCulling(&culling);
    if (pcVideoSettingsWords[9])
    {
        textureCullMode=3;
        if (!eViews[4].Active) return;
        eRenderTarget* target=eViews[4].RenderTargetTable[0];
        if (!target->Enabled) return;
        SelectRenderTarget(target,1);
        reinterpret_cast<TimeOfDayRuntime*>(pcTimeOfDayState)->UpdateTimeOfDayLighting(eViews[4].Precipitation->GetCloudIntensity());
        const float savedModulation[4]={skyModulation[0],skyModulation[1],skyModulation[2],skyModulation[3]};
        const float savedBrightness=skyBrightness;
        skyBrightness=reflectionSkyBrightness;
        if (graphicsEffects[19]->UsesPixelShader)
            StuffSkyLayer(&eViews[4],SKY_LAYER_REFLECTION,reflectionSkyBrightness);
        else
            StuffSkyLayer(&eViews[4],SKY_LAYER_REFLECTION,reflectionSkyBrightness);
        FlushGraphicsSubmission();
        skyModulation[0]=savedModulation[0];skyModulation[1]=savedModulation[1];
        skyModulation[2]=savedModulation[2];skyModulation[3]=savedModulation[3];
        skyBrightness=savedBrightness;
        FlushGraphicsSubmission();
        if (static_cast<int>(pcVideoSettingsWords[9])>1 &&
            eViews[1].Precipitation->GetRoadDampness()>0.009999999776482582f)
        {
            culling.StuffScenery(&eViews[4],8);
            effect=graphicsEffects[17];
            currentGraphicsEffect=effect;
            effect->Setup();
            graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
            effect->Effect->Begin(&passes,0);
            VehicleRenderConn::RenderAll(&eViews[4],1);
            effect=graphicsEffects[17];
            effect->Cleanup();
            effect->Effect->End();
            currentGraphicsEffect=0;
        }
        FlushGraphicsSubmission();
        if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING && pcVideoSettingsWords[9]==3 &&
            eViews[1].Precipitation->GetRoadDampness()>0.009999999776482582f)
            FilterRoadReflectionTexture();
        effect=graphicsEffects[17];
        currentGraphicsEffect=effect;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        if (pcVideoSettingsWords[13])
        {
            eRenderWorldLightFlares(&eViews[4],FLARE_REFLECT);
            RenderVehicleFlares(&eViews[4],1,0);
            CompleteVehicleFlarePass(&eViews[4],1);
            eRenderLightFlarePool(&eViews[4]);
        }
        effect=graphicsEffects[17];
        effect->Cleanup();
        effect->Effect->End();
        currentGraphicsEffect=0;
    }
    if (pcVideoSettingsWords[2])
    {
        renderTargetsInitialized=true;
        textureCullMode=3;
        if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING)
        {
            for (int i=18;i<=23;++i)
            {
                eView* view=&eViews[i];
                if (!view->Active) continue;
                eRenderTarget* target=view->RenderTargetTable[0];
                if (!target->Enabled) continue;
                SelectRenderTarget(target,1);
                reinterpret_cast<TimeOfDayRuntime*>(pcTimeOfDayState)->UpdateTimeOfDayLighting(view->Precipitation->GetCloudIntensity());
                graphicsDevice->SetRenderState(D3DRS_ZENABLE,0);
                graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,0);
                ClearGraphicsTextureStages();
                if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING)
                {
                    float brightness;
                    std::memcpy(&brightness,pcTimeOfDayState+0x64,sizeof(brightness));
                    const float savedModulation[4]={skyModulation[0],skyModulation[1],skyModulation[2],skyModulation[3]};
                    const float savedBrightness=skyBrightness;
                    skyBrightness=brightness;
                    StuffSkyLayer(view,SKY_LAYER_LOWREZ,graphicsEffects[19]->UsesPixelShader?brightness:0.5f);
                    FlushGraphicsSubmission();
                    skyModulation[1]=savedModulation[1];skyModulation[0]=savedModulation[0];
                    skyModulation[2]=savedModulation[2];skyModulation[3]=savedModulation[3];
                    skyBrightness=savedBrightness;
                }
                graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
                graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
                FlushGraphicsSubmission();
                if (pcVideoSettingsWords[3]) culling.StuffScenery(view,0);
                else if (static_cast<int>(pcVideoSettingsWords[32])<2) culling.StuffScenery(view,0x1000);
                FlushGraphicsSubmission();
                effect=graphicsEffects[17];
                currentGraphicsEffect=effect;
                effect->Setup();
                graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
                effect->Effect->Begin(&passes,0);
                if (pcVideoSettingsWords[13])
                {
                    eRenderWorldLightFlares(view,FLARE_ENV);
                    eRenderLightFlarePool(view);
                    RenderVehicleFlares(view,0,1);
                }
                effect=graphicsEffects[17];
                effect->Cleanup();
                effect->Effect->End();
                currentGraphicsEffect=0;
            }
        }
    }
    else if (renderTargetsInitialized)
    {
        for (int i=18;i<=23;++i) SelectRenderTarget(eViews[i].RenderTargetTable[0],2);
        renderTargetsInitialized=false;
    }
    FlushGraphicsSubmission();
    textureCullMode=2;
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
    if (eViews[3].Active)
    {
        SelectRenderTarget(&RenderTargets[3],1);
        float brightness;
        std::memcpy(&brightness,pcTimeOfDayState+0x64,sizeof(brightness));
        const float savedModulation[4]={skyModulation[0],skyModulation[1],skyModulation[2],skyModulation[3]};
        const float savedBrightness=skyBrightness;
        skyBrightness=brightness;
        StuffSkyLayer(&eViews[3],SKY_LAYER_LOWREZ,graphicsEffects[19]->UsesPixelShader?brightness:0.5f);
        FlushGraphicsSubmission();
        skyModulation[0]=savedModulation[0];skyModulation[1]=savedModulation[1];
        skyModulation[2]=savedModulation[2];skyModulation[3]=savedModulation[3];
        skyBrightness=savedBrightness;
        FlushGraphicsSubmission();
        culling.StuffScenery(&eViews[3],1);
        VehicleRenderConn::RenderAll(&eViews[3],0);
        effect=graphicsEffects[17];
        currentGraphicsEffect=effect;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        if (pcVideoSettingsWords[13])
        {
            RenderVehicleFlares(&eViews[3],0,0);
            if (pcVideoSettingsWords[13]) eRenderWorldLightFlares(&eViews[3],FLARE_NORM);
        }
        effect=graphicsEffects[17];
        effect->Cleanup();
        effect->Effect->End();
        effect=graphicsEffects[9];
        currentGraphicsEffect=effect;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        if (pTextureInfoRVMInfo)
        {
            effect=graphicsEffects[9];
            effect->Effect->SetInt(effect->Parameters[28].Handle,15);
            DrawFullscreenTexture(GetGraphicsTexture(pTextureInfoRVMInfo),0xFFFFFFFFu,5,6);
        }
        effect=graphicsEffects[9];
        effect->Effect->SetInt(effect->Parameters[28].Handle,8);
        if (pTextureInfoRVMMask)
        {
            DrawFullscreenTexture(GetGraphicsTexture(pTextureInfoRVMMask),0xFFFFFFFFu,2,1);
        }
        effect=graphicsEffects[9];
        effect->Cleanup();
        effect->Effect->End();
        currentGraphicsEffect=0;
        effect=graphicsEffects[9];
        effect->Effect->SetInt(effect->Parameters[28].Handle,15);
        InitializeGraphicsRenderStates();
    }
    FlushGraphicsSubmission();
    shaderRunHistogram[0]=0;
    shaderRunHistogram[1]=0;meshCountHistogram[0]=0;
    shaderRunHistogram[2]=0;meshCountHistogram[1]=0;
    shaderRunHistogram[3]=0;meshCountHistogram[2]=0;
    shaderRunHistogram[4]=0;meshCountHistogram[3]=0;
    shaderRunHistogram[5]=0;meshCountHistogram[4]=0;
    shaderRunHistogram[6]=0;meshCountHistogram[5]=0;
    shaderRunHistogram[7]=0;meshCountHistogram[6]=0;
    renderedMeshCount=0;renderedModelCount=0;renderedShaderRunCount=0;
    meshCountHistogram[7]=0;
    if (eViews[1].Active && eViews[1].RenderTargetTable[0]->Enabled)
    {
        reinterpret_cast<TimeOfDayRuntime*>(pcTimeOfDayState)->UpdateTimeOfDayLighting(eViews[1].Precipitation->GetCloudIntensity());
        sceneFogQuery.CalculateFogInfo(&eViews[1],0);
        eRenderTarget* target=eViews[1].RenderTargetTable[0];
        FlushGraphicsSubmission();
        graphicsDevice->SetRenderTarget(0,target->ColourSurface);
        graphicsDevice->SetDepthStencilSurface(target->DepthSurface);
        D3DVIEWPORT9 viewport={0,0,target->FrameWidth,target->FrameHeight,0.0f,1.0f};
        graphicsDevice->SetViewport(&viewport);
        currentRenderTarget=target;
        currentGraphicsEffect=0;
        if (pcVideoSettingsWords[5]) culling.CallbackScenery(&eViews[8],eTagHeadlightCallback);
        if (static_cast<int>(pcVideoSettingsWords[32])>0 && shadowColourScale>=shadowSelectionMinimumOpacity)
            RenderShadowMaps(&eViews[1],&culling);
        target=eViews[1].RenderTargetTable[0];
        FlushGraphicsSubmission();
        graphicsDevice->SetRenderTarget(0,target->ColourSurface);
        graphicsDevice->SetDepthStencilSurface(target->DepthSurface);
        { const D3DVIEWPORT9 newValue={0,0,target->FrameWidth,target->FrameHeight,0.0f,1.0f}; viewport=newValue; }
        graphicsDevice->SetViewport(&viewport);
        currentRenderTarget=target;
        currentGraphicsEffect=0;
        InitializeGraphicsRenderStates();
        effect=graphicsEffects[19];
        effect->Effect->SetInt(effect->Parameters[9].Handle,7);
        RenderSkyLayers(&eViews[1],mainSkyBrightness,SKY_LAYER_BLUE);
        culling.StuffScenery(&eViews[1],0x20);
        FlushGraphicsSubmission();
        effect=graphicsEffects[0];
        currentGraphicsEffect=effect;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        RenderWorldModels(&eViews[1],0);
        effect=graphicsEffects[0];
        effect->Cleanup();
        effect->Effect->End();
        currentGraphicsEffect=0;
        FlushGraphicsSubmission();
        effect=graphicsEffects[17];
        currentGraphicsEffect=effect;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        RenderClans(&eViews[1]);
        effect=graphicsEffects[17];
        effect->Cleanup();
        effect->Effect->End();
        effect=graphicsEffects[17];
        currentGraphicsEffect=effect;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        VehicleRenderConn::RenderAll(&eViews[1],0);
        effect=graphicsEffects[17];
        effect->Cleanup();
        effect->Effect->End();
        currentGraphicsEffect=0;
        FlushGraphicsSubmission();
        effect=graphicsEffects[17];
        currentGraphicsEffect=effect;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        RenderAdditionalSceneObjects();
        effect=graphicsEffects[17];
        effect->Cleanup();
        effect->Effect->End();
        currentGraphicsEffect=0;
        FlushGraphicsSubmission();
        if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND)
        {
            effect=graphicsEffects[17];
            currentGraphicsEffect=effect;
            effect->Setup();
            graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
            effect->Effect->Begin(&passes,0);
            RenderFrontEndCars(&eViews[1],1);
            effect=graphicsEffects[17];
            effect->Cleanup();
            effect->Effect->End();
            currentGraphicsEffect=0;
            FlushGraphicsSubmission();
            GarageMainScreen* garage=GarageMainScreen::GetInstance();
            if (garage) garage->HandleRender(1);
            FlushGraphicsSubmission();
            effect=graphicsEffects[17];
            currentGraphicsEffect=effect;
            effect->Setup();
            graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
            effect->Effect->Begin(&passes,0);
            RenderFrontEndCars(&eViews[1],0);
            effect=graphicsEffects[17];
            effect->Cleanup();
            effect->Effect->End();
            currentGraphicsEffect=0;
            FlushGraphicsSubmission();
        }
        if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING && eViews[1].ScreenEffects->IsActive(SE_GLARE))
        {
            ScreenEffectDef* data=eViews[1].ScreenEffects->GetData(SE_GLARE);
            ePoly quad;
            quad.Vertices[0].x=data->data[2];quad.Vertices[1].x=data->data[5];
            quad.Vertices[3].x=data->data[8];quad.Vertices[2].x=data->data[11];
            quad.Vertices[0].y=data->data[3];quad.Vertices[1].y=data->data[6];
            quad.Vertices[3].y=data->data[9];quad.Vertices[2].y=data->data[12];
            quad.Vertices[0].z=data->data[4];quad.Vertices[1].z=data->data[7];
            quad.Vertices[3].z=data->data[10];quad.Vertices[2].z=data->data[13];
            for (int i=0;i<4;++i)
                for (int j=0;j<4;++j) quad.Colours[i][j]=255;
            effect=graphicsEffects[7];
            currentGraphicsEffect=effect;
            effect->Setup();
            graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
            effect->Effect->Begin(&passes,0);
            DrawTransformedPolygon(&quad,0,&eMathIdentityMatrix,0);
            effect=graphicsEffects[7];
            effect->Cleanup();
            effect->Effect->End();
            currentGraphicsEffect=0;
        }
        if (pcVideoSettingsWords[11] && motionBlurPassEnabled) RenderMotionBlur();
        InitializeGraphicsRenderStates();
        RenderGpsArrows(&eViews[1]);
        effect=graphicsEffects[17];
        currentGraphicsEffect=effect;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        RenderAdditionalSceneObjects();
        effect=graphicsEffects[17];
        effect->Cleanup();
        effect->Effect->End();
        currentGraphicsEffect=0;
        FlushGraphicsSubmission();
        effect=graphicsEffects[8];
        currentGraphicsEffect=effect;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        effect=graphicsEffects[8];
        effect->Cleanup();
        effect->Effect->End();
        currentGraphicsEffect=0;
        if (pcVideoSettingsWords[13])
        {
            if (pcVideoSettingsWords[12])
            {
                graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,0);
                RenderFilteredLightFlares();
                graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
            }
            else
            {
                effect=graphicsEffects[17];
                currentGraphicsEffect=effect;
                effect->Setup();
                graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
                effect->Effect->Begin(&passes,0);
                graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,0);
                eRenderWorldLightFlares(&eViews[1],FLARE_NORM);
                RenderVehicleFlares(&eViews[1],0,0);
                CompleteVehicleFlarePass(&eViews[1],0);
                eRenderLightFlarePool(&eViews[1]);
                CompleteWorldFlarePass(&eViews[1],0);
                graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
                effect=graphicsEffects[17];
                effect->Cleanup();
                effect->Effect->End();
                currentGraphicsEffect=0;
            }
        }
        if (pcVideoSettingsWords[8])
        {
            effect=graphicsEffects[0];
            currentGraphicsEffect=effect;
            effect->Setup();
            graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
            effect->Effect->Begin(&passes,0);
            RenderAnimSceneEffects(&eViews[1],0);
            effect=graphicsEffects[0];
            effect->Cleanup();
            effect->Effect->End();
            currentGraphicsEffect=0;
        }
        effect=graphicsEffects[19];
        effect->Effect->SetInt(effect->Parameters[9].Handle,8);
        limitDepthEffectPasses=true;
        graphicsDevice->SetRenderState(D3DRS_ZFUNC,D3DCMP_LESSEQUAL);
        RenderSkyLayers(&eViews[1],mainSkyBrightness,SKY_LAYER_BLUE);
        limitDepthEffectPasses=false;
        effect=graphicsEffects[19];
        effect->Effect->SetInt(effect->Parameters[9].Handle,7);
        if (pcVideoSettingsWords[15])
        {
            effect=graphicsEffects[18];
            currentGraphicsEffect=effect;
            effect->Setup();
            graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
            effect->Effect->Begin(&passes,0);
            gEmitterSystem.Render(&eViews[1]);
            effect=graphicsEffects[18];
            effect->Cleanup();
            effect->Effect->End();
            currentGraphicsEffect=0;
        }
        if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING && pcVideoSettingsWords[15])
        {
            effect=graphicsEffects[18];
            currentGraphicsEffect=effect;
            effect->Setup();
            graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
            effect->Effect->Begin(&passes,0);
            graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,0);
            eViews[1].Precipitation->UpdateAndRender();
            graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
            effect=graphicsEffects[18];
            effect->Cleanup();
            effect->Effect->End();
            currentGraphicsEffect=0;
        }
        sunOcclusionQueries.Render(&eViews[1]);
        if (pVisualTreatmentPlat) pVisualTreatmentPlat->Update(&eViews[1]);
    }
    ++sceneFrameCount;
    scenePostProcessComplete=false;
    if (backBufferCopyEnabled)
    {
        graphicsDevice->SetRenderState(D3DRS_COLORWRITEENABLE,7);
        RenderTextureToSurface(backBufferSurface,0,0xFFFFFFFFu,true,7,1,false);
    }
    const int raceState=TheGameFlowManager.GetState();
    bloomPassEnabled=pcVideoSettingsWords[19]!=0;
    racePostProcessEnabled=raceState==GAMEFLOW_STATE_RACING && pcVideoSettingsWords[23]!=0;
    ScreenEffectDB* screen=eViews[1].ScreenEffects;
    tintPassEnabled=screen->IsActive(SE_TINT) && pcVideoSettingsWords[21]!=0;
    rainScreenPassEnabled=raceState==GAMEFLOW_STATE_RACING && pcVideoSettingsWords[24]!=0 && pcVideoSettingsWords[15]!=0;
    const bool effectsEnabled=pcVideoSettingsWords[8]!=0;
    const bool faceEnabled=effectsEnabled && eViews[1].facePixelation->IsEnabled();
    if (bloomPassEnabled || rainScreenPassEnabled || pcVideoSettingsWords[30] || effectsEnabled)
    {
        PreparePostProcessing();
        if (pcVideoSettingsWords[30]) BlurVisualTreatmentTexture();
    }
    bool finishBloom=false,finishTone=false,finishOther=false,finishVisual=false,finishFace=false;
    if (bloomPassEnabled) finishBloom=true;
    else if (pcVideoSettingsWords[20]) finishTone=true;
    else if (pcVideoSettingsWords[30]) finishVisual=true;
    else if (!depthOfFieldActive)
    {
        if (faceEnabled) finishFace=true;
        else finishOther=true;
    }
    float strength=0.0f;
    if (toneStrengthOverrideEnabled) strength=toneStrengthOverride;
    else
    {
        effect=graphicsEffects[13];
        if (TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING)
        {
            toneColour[0]=0.5f;toneColour[1]=0.5f;
            toneSecondaryStrength=0.20000000298023224f;toneColour[2]=0.5f;
            strength=0.800000011920929f;
            if (static_cast<unsigned int>(effect->TechniqueIndex)>0)
            {
                strength=0.4000000059604645f;
                toneSecondaryStrength=0.14000000059604645f;
                strength=static_cast<float>(static_cast<long double>(strength)*0.5f);
                toneSecondaryStrength=static_cast<float>(static_cast<long double>(toneSecondaryStrength)*0.699999988079071f);
            }
        }
        else
        {
            if (screen->IsActive(SE_VISUAL_SIG))
            {
                ScreenEffectDef* data=screen->GetData(SE_VISUAL_SIG);
                strength=data->intensity;
                toneSecondaryStrength=0.0f;
                toneColour[0]=data->r;toneColour[1]=data->g;toneColour[2]=data->b;
                for (int i=0;i<3;++i)
                    toneColour[i]=static_cast<float>(static_cast<long double>(toneColour[i])*0.003921568859368563f);
            }
            if (static_cast<unsigned int>(effect->TechniqueIndex)>0)
            {
                strength=static_cast<float>(static_cast<long double>(strength)*0.5f);
                toneSecondaryStrength=static_cast<float>(static_cast<long double>(toneSecondaryStrength)*0.699999988079071f);
            }
        }
    }
    if (rainScreenPassEnabled) RenderRainScreen(finishOther);
    if (faceEnabled)
    {
        eViews[1].facePixelation->Render();
        RenderFacePixelation(&eViews[1],finishFace);
    }
    if (pcVideoSettingsWords[20])
    {
        const float factor=static_cast<float>((static_cast<long double>(toneStrengthMaximum)-toneStrengthMinimum)*
            strength+toneStrengthMinimum);
        RenderSceneTone(factor,finishTone);
    }
    for (int i=0;i<8;++i) graphicsDevice->SetTexture(i,0);
    if (pcVideoSettingsWords[30] && pVisualTreatmentPlat && visualLookPassEnabled)
        pVisualTreatmentPlat->RenderVisualLook(finishVisual);
    if (bloomPassEnabled)
    {
        for (int i=0;i<8;++i) graphicsDevice->SetTexture(i,0);
        RenderSceneBloom(finishBloom);
        for (int i=0;i<8;++i) graphicsDevice->SetTexture(i,0);
    }
}

extern int worldTransformViewID;

// PC006CFF40..006D034B. The temporary identity view matrices are restored
// in their actual order; WorldScreen is recomputed at both boundaries.
void DrawFullscreenTexture(IDirect3DTexture9* texture,unsigned int colour,
    unsigned int sourceBlend,unsigned int destinationBlend)
{
    struct
    {
        float X,Y,Z;
        unsigned int Colour;
        float U,V;
    } vertices[4]={
        {-1.0f,-1.0f,0.0f,colour,0.0f,1.0f},
        {-1.0f, 1.0f,0.0f,colour,0.0f,0.0f},
        { 1.0f, 1.0f,0.0f,colour,1.0f,0.0f},
        { 1.0f,-1.0f,0.0f,colour,1.0f,1.0f}
    };
    static_assert(sizeof(vertices[0])==24,"Native full-screen vertex stride");
    bMatrix4 identity;
    { const bVector4 newValue={1.0f,0.0f,0.0f,0.0f}; identity.v0=newValue; }{ const bVector4 newValue={0.0f,1.0f,0.0f,0.0f}; identity.v1=newValue; }
    { const bVector4 newValue={0.0f,0.0f,1.0f,0.0f}; identity.v2=newValue; }{ const bVector4 newValue={0.0f,0.0f,0.0f,1.0f}; identity.v3=newValue; }
    eView* view=&eViews[currentRenderTarget->ViewID];
    eViewPlatInfo* platform=view->PlatInfo;
    bMatrix4 worldView=platform->WorldViewMatrix;
    bMatrix4 viewScreen=platform->ViewScreenMatrix;
    platform->WorldViewMatrix=identity;
    platform->ViewScreenMatrix=identity;
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&platform->WorldScreenMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&platform->WorldViewMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&platform->ViewScreenMatrix));
    worldTransformViewID=-1;
    SetGraphicsWorldTransform(&identity,view->ID);
    for (int stage=0;stage<4;++stage)
    {
        graphicsDevice->SetSamplerState(stage,D3DSAMP_ADDRESSU,D3DTADDRESS_CLAMP);
        graphicsDevice->SetSamplerState(stage,D3DSAMP_ADDRESSV,D3DTADDRESS_CLAMP);
    }
    GraphicsEffect* effect=currentGraphicsEffect;
    effect->Effect->SetTexture(effect->Parameters[13].Handle,texture);
    SetGraphicsBlendState(1,sourceBlend,destinationBlend);
    SetGraphicsAlphaTest(0,0);
    ApplyGraphicsBlendParameters();
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,0);
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,0);
    currentGraphicsEffect->Effect->CommitChanges();
    currentGraphicsEffect->Effect->BeginPass(0);
    graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,vertices,24);
    currentGraphicsEffect->Effect->EndPass();
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
    SetGraphicsBlendState(0,5,6);
    platform->WorldViewMatrix=worldView;
    platform->ViewScreenMatrix=viewScreen;
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&platform->WorldScreenMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&platform->WorldViewMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&platform->ViewScreenMatrix));
    SetGraphicsWorldTransform(&identity,currentRenderTarget->ViewID);
}

// Complete native filter input records. No unobserved engine-object fields.
struct TextureFilterSample { float Weight,OffsetX,OffsetY; };
struct TextureFilterVertex
{
    float X,Y,Z;
    unsigned int Colour;
    float UV[4][2];
};
static_assert(sizeof(TextureFilterSample)==12,"Native filter sample stride");
static_assert(sizeof(TextureFilterVertex)==48,"Native filter vertex stride");
bool filterAlphaOnly;                               //00982C51
D3DXVECTOR4 glareFilterColour={0.5f,0.5f,0.5f,0.5f}; //008F9B38
float glareFilterBase=0.30000001192092896f;           //008F9B48
float glareFilterCloudScale=0.20000000298023224f;     //008F9B4C
float ordinaryFilterBase=0.3499999940395355f;         //008F9B50
float ordinaryFilterCloudScale=0.5f;                 //008F9B54
unsigned int textureFilterVertexFormat=0x442u;       //008F9AD0
#pragma data_seg(".data$110")
int visualBlurIterations=2;                         //008F9474
#pragma data_seg()
#pragma bss_seg(push, ".bss$825")
int postProcessTextureIndex;                       //00982C60
#pragma bss_seg(pop)
TextureFilterSample singleFilterSample={1.0f,0.0f,0.0f}; //008F94F4
TextureFilterSample verticalBlurSamples[4]={        //008F9500
    {0.3333333432674408f,0.0f,1.5f},{0.1666666716337204f,0.0f,3.0f},
    {0.3333333432674408f,0.0f,-1.5f},{0.1666666716337204f,0.0f,-3.0f}
};
TextureFilterSample horizontalBlurSamples[4]={      //008F9530
    {0.3333333432674408f,1.5f,0.0f},{0.1666666716337204f,3.0f,0.0f},
    {0.3333333432674408f,-1.5f,0.0f},{0.1666666716337204f,-3.0f,0.0f}
};
TextureFilterSample downsampleFilterSamples[4]={    //008F9560
    {0.25f,-0.5f,-0.5f},{0.25f,0.5f,-0.5f},
    {0.25f,-0.5f,0.5f},{0.25f,0.5f,0.5f}
};

// PC006D2CD0..006D33AC. Count is neither clamped nor silently replaced.
// Four texture inputs/weight vectors and all native effect modes are retained.
void FilterTexture(IDirect3DSurface9* surface,IDirect3DTexture9* texture,
    int sampleCount,const TextureFilterSample* samples,int mode)
{
    D3DSURFACE_DESC description;
    surface->GetDesc(&description);
    graphicsDevice->SetRenderTarget(0,surface);
    graphicsDevice->SetDepthStencilSurface(0);
    GraphicsEffect* effect=graphicsEffects[11];
    effect->Effect->SetInt(effect->Parameters[9].Handle,filterAlphaOnly?8:15);
    const float halfWidth=static_cast<float>(-0.5L/description.Width);
    const float halfHeight=static_cast<float>(-0.5L/description.Height);
    TextureFilterVertex vertices[4];
    vertices[0].X=-1.0f;vertices[0].Y=1.0f;vertices[0].Z=0.0f;vertices[0].Colour=0xFFFFFFFFu;
    vertices[1].X=1.0f;vertices[1].Y=1.0f;vertices[1].Z=0.0f;vertices[1].Colour=0xFFFFFFFFu;
    vertices[2].X=1.0f;vertices[2].Y=-1.0f;vertices[2].Z=0.0f;vertices[2].Colour=0xFFFFFFFFu;
    vertices[3].X=-1.0f;vertices[3].Y=-1.0f;vertices[3].Z=0.0f;vertices[3].Colour=0xFFFFFFFFu;
    for (int i=0;i<4;++i)
    {
        vertices[0].UV[i][0]=-halfWidth;vertices[0].UV[i][1]=-halfHeight;
        vertices[1].UV[i][0]=static_cast<float>(1.0L-halfWidth);vertices[1].UV[i][1]=-halfHeight;
        vertices[2].UV[i][0]=static_cast<float>(1.0L-halfWidth);vertices[2].UV[i][1]=static_cast<float>(1.0L-halfHeight);
        vertices[3].UV[i][0]=-halfWidth;vertices[3].UV[i][1]=static_cast<float>(1.0L-halfHeight);
    }
    effect=mode==1?graphicsEffects[12]:graphicsEffects[11];
    currentGraphicsEffect=effect;
    effect->Setup();
    graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
    unsigned int passes;
    effect->Effect->Begin(&passes,0);
    if (mode==1) effect->Effect->BeginPass(0);
    else if (mode==2) effect->Effect->BeginPass(4);
    else if (mode==3) effect->Effect->BeginPass(5);
    else effect->Effect->BeginPass(sampleCount-1);
    texture->GetLevelDesc(0,&description);
    const float inverseWidth=static_cast<float>(1.0L/description.Width);
    const float inverseHeight=static_cast<float>(1.0L/description.Height);
    D3DXVECTOR4 weights[4];
    for (int i=0;i<sampleCount;++i)
    {
        effect->Effect->SetTexture(effect->Parameters[31+i].Handle,texture);
        const long double offsetX=static_cast<long double>(inverseWidth)*samples[i].OffsetX;
        const float weight=samples[i].Weight;
        { const D3DXVECTOR4 newValue={weight,weight,weight,weight}; weights[i]=newValue; }
        vertices[0].UV[i][0]=static_cast<float>(offsetX+vertices[0].UV[i][0]);
        const long double offsetY=static_cast<long double>(inverseHeight)*samples[i].OffsetY;
        vertices[0].UV[i][1]=static_cast<float>(offsetY+vertices[0].UV[i][1]);
        vertices[1].UV[i][0]=static_cast<float>(offsetX+vertices[1].UV[i][0]);
        vertices[1].UV[i][1]=static_cast<float>(offsetY+vertices[1].UV[i][1]);
        vertices[2].UV[i][0]=static_cast<float>(offsetX+vertices[2].UV[i][0]);
        vertices[2].UV[i][1]=static_cast<float>(offsetY+vertices[2].UV[i][1]);
        vertices[3].UV[i][0]=static_cast<float>(offsetX+vertices[3].UV[i][0]);
        vertices[3].UV[i][1]=static_cast<float>(offsetY+vertices[3].UV[i][1]);
    }
    for (int i=sampleCount;i<4;++i)
    {
        effect->Effect->SetTexture(effect->Parameters[31+i].Handle,0);
        { const D3DXVECTOR4 newValue={0.0f,0.0f,0.0f,0.0f}; weights[i]=newValue; }
    }
    effect->Effect->SetVectorArray(effect->Parameters[35].Handle,weights,4);
    if (effect->ShaderIndex==12)
    {
        effect->Effect->SetVector(effect->Parameters[63].Handle,&glareFilterColour);
        float value;
        ScreenEffectDB* screen=eViews[1].ScreenEffects;
        if (screen->IsActive(SE_GLARE))
        {
            const long double glare=1.0L-screen->GetData(SE_GLARE)->intensity;
            const long double cloud=static_cast<long double>(glareFilterCloudScale)*
                eViews[1].Precipitation->GetCloudIntensity()+glareFilterBase;
            const long double weight=glare*cloud;
            value=static_cast<float>(weight);
            if (weight<0.0f) value=0.0f;
        }
        else
            value=static_cast<float>(static_cast<long double>(ordinaryFilterCloudScale)*
                eViews[1].Precipitation->GetCloudIntensity()+ordinaryFilterBase);
        if (value>1.0f) value=1.0f;
        effect->Effect->SetFloat(effect->Parameters[64].Handle,value);
    }
    SetGraphicsBlendState(0,5,6);
    ApplyGraphicsBlendParameters();
    currentGeometryVertexBuffer=0;
    currentGraphicsEffect->Effect->CommitChanges();
    graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,vertices,48);
    effect->Effect->EndPass();
    effect->Cleanup();
    effect->Effect->End();
    eRenderTarget* restore=currentRenderTarget;
    currentGraphicsEffect=0;
    FlushGraphicsSubmission();
    graphicsDevice->SetRenderTarget(0,restore->ColourSurface);
    graphicsDevice->SetDepthStencilSurface(restore->DepthSurface);
    D3DVIEWPORT9 viewport={0,0,restore->FrameWidth,restore->FrameHeight,0.0f,1.0f};
    graphicsDevice->SetViewport(&viewport);
    currentRenderTarget=restore;
    currentGraphicsEffect=0;
}

// PC006D2840..006D2CCB. The four RGBA weights at the supplied address are
// deliberately reused for each active sampler; native does not advance it.
void FilterTextureWithOffsets(IDirect3DSurface9* surface,IDirect3DTexture9* texture,
    int sampleCount,const float* weights,const float* offsets)
{
    D3DSURFACE_DESC description;
    surface->GetDesc(&description);
    graphicsDevice->SetRenderTarget(0,surface);
    graphicsDevice->SetDepthStencilSurface(0);
    TextureFilterVertex vertices[4];
    vertices[0].X=-1.0f;vertices[0].Y=1.0f;vertices[0].Z=0.0f;vertices[0].Colour=0xFFFFFFFFu;
    vertices[1].X=1.0f;vertices[1].Y=1.0f;vertices[1].Z=0.0f;vertices[1].Colour=0xFFFFFFFFu;
    vertices[2].X=1.0f;vertices[2].Y=-1.0f;vertices[2].Z=0.0f;vertices[2].Colour=0xFFFFFFFFu;
    vertices[3].X=-1.0f;vertices[3].Y=-1.0f;vertices[3].Z=0.0f;vertices[3].Colour=0xFFFFFFFFu;
    // Multiplication by zero is real native arithmetic, including its NaN behavior.
    vertices[0].UV[0][0]=static_cast<float>(static_cast<long double>(offsets[0])*0.0f);
    vertices[0].UV[0][1]=static_cast<float>(static_cast<long double>(offsets[1])*0.0f);
    vertices[1].UV[0][0]=static_cast<float>(1.0L-static_cast<long double>(offsets[2])*0.0f);
    vertices[1].UV[0][1]=vertices[0].UV[0][1];
    vertices[2].UV[0][0]=vertices[1].UV[0][0];
    vertices[2].UV[0][1]=static_cast<float>(1.0L-static_cast<long double>(offsets[3])*0.0f);
    vertices[3].UV[0][0]=vertices[0].UV[0][0];vertices[3].UV[0][1]=vertices[2].UV[0][1];
    for (int i=1;i<4;++i)
    {
        vertices[0].UV[i][0]=static_cast<float>(static_cast<long double>(offsets[0])*-i);
        vertices[0].UV[i][1]=static_cast<float>(static_cast<long double>(offsets[1])*-i);
        vertices[1].UV[i][0]=static_cast<float>(1.0L-static_cast<long double>(offsets[2])*i);
        vertices[1].UV[i][1]=vertices[0].UV[i][1];
        vertices[2].UV[i][0]=vertices[1].UV[i][0];
        vertices[2].UV[i][1]=static_cast<float>(1.0L-static_cast<long double>(offsets[3])*i);
        vertices[3].UV[i][0]=vertices[0].UV[i][0];vertices[3].UV[i][1]=vertices[2].UV[i][1];
    }
    GraphicsEffect* effect=graphicsEffects[11];
    currentGraphicsEffect=effect;
    effect->Setup();
    graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
    unsigned int passes;
    effect->Effect->Begin(&passes,0);
    graphicsEffects[11]->Effect->SetInt(graphicsEffects[11]->Parameters[9].Handle,15);
    D3DXVECTOR4 colourWeights[4];
    for (int i=0;i<sampleCount;++i)
    {
        effect->Effect->SetTexture(effect->Parameters[31+i].Handle,texture);
        std::memcpy(&colourWeights[i],weights,16);
    }
    for (int i=sampleCount;i<4;++i)
    {
        effect->Effect->SetTexture(effect->Parameters[31+i].Handle,0);
        { const D3DXVECTOR4 newValue={0.0f,0.0f,0.0f,0.0f}; colourWeights[i]=newValue; }
    }
    effect->Effect->SetVectorArray(effect->Parameters[35].Handle,colourWeights,4);
    SetGraphicsBlendState(0,5,6);
    SetGraphicsAlphaTest(0,0);
    ApplyGraphicsBlendParameters();
    currentGeometryVertexBuffer=0;
    graphicsDevice->SetFVF(textureFilterVertexFormat);
    currentGraphicsEffect->Effect->CommitChanges();
    effect->Effect->BeginPass(sampleCount-1);
    graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,vertices,48);
    effect->Effect->EndPass();
    effect->Cleanup();
    effect->Effect->End();
    eRenderTarget* restore=currentRenderTarget;
    currentGraphicsEffect=0;
    FlushGraphicsSubmission();
    graphicsDevice->SetRenderTarget(0,restore->ColourSurface);
    graphicsDevice->SetDepthStencilSurface(restore->DepthSurface);
    D3DVIEWPORT9 viewport={0,0,restore->FrameWidth,restore->FrameHeight,0.0f,1.0f};
    graphicsDevice->SetViewport(&viewport);
    currentRenderTarget=restore;
    currentGraphicsEffect=0;
}

// PC006D3B80..006D40DD. The count5 branch really assigns a null effect in
// this retail EXE (006D3C9E xor esi,esi;006D3DB7 dereference). It is retained
// as an observed unusable branch, not replaced by an invented effect/fallback.
void CompositeTextures(IDirect3DSurface9* surface,int sampleCount,
    IDirect3DTexture9* const* textures,const unsigned int* colours,
    unsigned int blend,unsigned int sourceBlend,unsigned int destinationBlend,unsigned int colour)
{
    D3DSURFACE_DESC description;
    surface->GetDesc(&description);
    graphicsDevice->SetRenderTarget(0,surface);
    if (static_cast<int>(pcVideoSettingsWords[22])>0)
        graphicsDevice->SetDepthStencilSurface(0);
    const float halfWidth=static_cast<float>(-0.5L/description.Width);
    const float halfHeight=static_cast<float>(-0.5L/description.Height);
    TextureFilterVertex vertices[4];
    vertices[0].X=-1.0f;vertices[0].Y=1.0f;vertices[0].Z=0.0f;vertices[0].Colour=colour;
    vertices[1].X=1.0f;vertices[1].Y=1.0f;vertices[1].Z=0.0f;vertices[1].Colour=colour;
    vertices[2].X=1.0f;vertices[2].Y=-1.0f;vertices[2].Z=0.0f;vertices[2].Colour=colour;
    vertices[3].X=-1.0f;vertices[3].Y=-1.0f;vertices[3].Z=0.0f;vertices[3].Colour=colour;
    for (int i=0;i<4;++i)
    {
        vertices[0].UV[i][0]=-halfWidth;vertices[0].UV[i][1]=-halfHeight;
        vertices[1].UV[i][0]=static_cast<float>(1.0L-halfWidth);vertices[1].UV[i][1]=-halfHeight;
        vertices[2].UV[i][0]=static_cast<float>(1.0L-halfWidth);vertices[2].UV[i][1]=static_cast<float>(1.0L-halfHeight);
        vertices[3].UV[i][0]=-halfWidth;vertices[3].UV[i][1]=static_cast<float>(1.0L-halfHeight);
    }
    GraphicsEffect* effect=0;
    unsigned int passes;
    if (sampleCount==5)
    {
        currentGraphicsEffect=0;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        effect->Effect->BeginPass(0);
        sampleCount=2;
    }
    else
    {
        effect=graphicsEffects[11];
        currentGraphicsEffect=effect;
        effect->Setup();
        graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
        effect->Effect->Begin(&passes,0);
        effect->Effect->BeginPass(sampleCount-1);
    }
    graphicsEffects[11]->Effect->SetInt(graphicsEffects[11]->Parameters[9].Handle,15);
    SetGraphicsBlendState(blend,sourceBlend,destinationBlend);
    D3DXVECTOR4 weights[4];
    for (int i=0;i<sampleCount;++i)
    {
        effect->Effect->SetTexture(effect->Parameters[31+i].Handle,textures[i]);
        const unsigned int weight=colours[i];
        weights[i].x=static_cast<float>(static_cast<float>(weight&255u)*0.003921568859368563f);
        weights[i].y=static_cast<float>(static_cast<float>((weight>>8)&255u)*0.003921568859368563f);
        weights[i].z=static_cast<float>(static_cast<float>((weight>>16)&255u)*0.003921568859368563f);
        weights[i].w=static_cast<float>(static_cast<float>((weight>>24)&255u)*0.003921568859368563f);
    }
    if (effect->ShaderIndex==11)
    {
        for (int i=sampleCount;i<4;++i)
        {
            effect->Effect->SetTexture(effect->Parameters[31+i].Handle,0);
            { const D3DXVECTOR4 newValue={0.0f,0.0f,0.0f,0.0f}; weights[i]=newValue; }
        }
    }
    SetGraphicsAlphaTest(0,0);
    ApplyGraphicsBlendParameters();
    if (effect->ShaderIndex==11)
        effect->Effect->SetVectorArray(effect->Parameters[35].Handle,weights,4);
    currentGeometryVertexBuffer=0;
    currentGraphicsEffect->Effect->CommitChanges();
    graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,vertices,48);
    effect->Effect->EndPass();
    effect->Cleanup();
    effect->Effect->End();
    eRenderTarget* restore=currentRenderTarget;
    currentGraphicsEffect=0;
    FlushGraphicsSubmission();
    graphicsDevice->SetRenderTarget(0,restore->ColourSurface);
    graphicsDevice->SetDepthStencilSurface(restore->DepthSurface);
    D3DVIEWPORT9 viewport={0,0,restore->FrameWidth,restore->FrameHeight,0.0f,1.0f};
    graphicsDevice->SetViewport(&viewport);
    currentRenderTarget=restore;
    currentGraphicsEffect=0;
}

// PC006DBEC0..006DBFDE. Both capture sources and filter modes are distinct.
void PreparePostProcessing()
{
    if (!pcVideoSettingsWords[30] && !rainScreenPassEnabled && !pcVideoSettingsWords[8])
    {
        graphicsDevice->StretchRect(backBufferSurface,0,downsampleSurfaces[0],0,D3DTEXF_NONE);
        FilterTexture(downsampleSurfaces[2],downsampleTextures[0],1,&singleFilterSample,3);
        postProcessTextureIndex=-1;
    }
    else
    {
        graphicsDevice->StretchRect(backBufferSurface,0,postProcessSurfaces[0],0,D3DTEXF_NONE);
        postProcessTextureIndex=0;
        if (pcVideoSettingsWords[30] || bloomPassEnabled)
        {
            graphicsDevice->SetRenderState(D3DRS_COLORWRITEENABLE,15);
            if (pcVideoSettingsWords[30])
                FilterTexture(downsampleSurfaces[0],postProcessTextures[0],4,downsampleFilterSamples,2);
            if (bloomPassEnabled)
                FilterTexture(downsampleSurfaces[2],postProcessTextures[0],4,downsampleFilterSamples,3);
        }
    }
    graphicsDevice->SetRenderState(D3DRS_COLORWRITEENABLE,7);
}

// PC006DBFE0..006DC035. The iteration count is reread after each pair.
void BlurVisualTreatmentTexture()
{
    for (int i=0;i<visualBlurIterations;++i)
    {
        FilterTexture(downsampleSurfaces[1],downsampleTextures[0],4,horizontalBlurSamples,0);
        FilterTexture(downsampleSurfaces[0],downsampleTextures[1],4,verticalBlurSamples,0);
    }
}

// PC006D4960..006D499A. Preserve the two different reflection textures.
void FilterRoadReflectionTexture()
{
    FilterTexture(alternateRoadReflectionSurface,roadReflectionTexture,4,horizontalBlurSamples,0);
    FilterTexture(roadReflectionSurface,alternateRoadReflectionTexture,4,verticalBlurSamples,0);
}

#include "../../../indep/src/world/FacePixelate.hpp"

void RenderFacePixelation(eView* view,bool finish)
{
    FacePixelation* pixelation=view->facePixelation;
    if(!pixelation || !FacePixelation::mPixelationOn) return;
    const int next=(postProcessTextureIndex+1)%2;
    IDirect3DTexture9* scene=downsampleTextures[3];
    IDirect3DSurface9* target=finish?backBufferSurface:postProcessSurfaces[next];
    FilterTexture(downsampleSurfaces[3],postProcessTextures[postProcessTextureIndex],1,&singleFilterSample,0);
    FilterTexture(target,postProcessTextures[postProcessTextureIndex],1,&singleFilterSample,0);
    postProcessTextureIndex=next;
    graphicsDevice->SetRenderTarget(0,target);
    float x,y,width,height;
    pixelation->GetData(&x,&y,&width,&height);
    x=static_cast<float>(static_cast<long double>(x)-width*0.5L);
    y=static_cast<float>(static_cast<long double>(y)-height*0.5L);
    GraphicsEffect* effect=graphicsEffects[9];
    currentGraphicsEffect=effect;
    effect->Setup();
    graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
    unsigned int passes;
    effect->Effect->Begin(&passes,0);
    bMatrix4 identity={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
    eViewPlatInfo* platform=view->PlatInfo;
    platform->WorldViewMatrix=identity;
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&platform->WorldScreenMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&platform->WorldViewMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&platform->ViewScreenMatrix));
    platform->ViewScreenMatrix=identity;
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&platform->WorldScreenMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&platform->WorldViewMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&platform->ViewScreenMatrix));
    SetGraphicsWorldTransform(&identity,0);
    ePoly polygon;
    const float right=static_cast<float>(static_cast<long double>(x)+width);
    const float bottom=static_cast<float>(static_cast<long double>(y)+height);
    polygon.Vertices[0].x=x;polygon.Vertices[0].y=y;
    polygon.Vertices[1].x=right;polygon.Vertices[1].y=y;
    polygon.Vertices[2].x=right;polygon.Vertices[2].y=bottom;
    polygon.Vertices[3].x=x;polygon.Vertices[3].y=bottom;
    const float horizontal=0.0015625000232830644f,vertical=0.0020833334419876337f;
    polygon.UVs[0][0]=x*horizontal;polygon.UVs[0][1]=y*vertical;
    polygon.UVs[1][0]=right*horizontal;polygon.UVs[1][1]=y*vertical;
    polygon.UVs[2][0]=right*horizontal;polygon.UVs[2][1]=bottom*vertical;
    polygon.UVs[3][0]=x*horizontal;polygon.UVs[3][1]=bottom*vertical;
    for(int vertex=0;vertex<4;++vertex)
        for(int channel=0;channel<4;++channel) polygon.Colours[vertex][channel]=255;
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,0);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,0);
    effect->Effect->SetTexture(effect->Parameters[13].Handle,scene);
    SetGraphicsAlphaTest(0,1);
    SetGraphicsBlendState(0,5,6);
    ApplyGraphicsBlendParameters();
    DrawScreenPolygon(&polygon,0,0);
    effect->Cleanup();
    effect->Effect->End();
    currentGraphicsEffect=0;
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
}

float sceneBloomDefaultIntensity=0.80000001192092896f;
float sceneBloomVisualIntensity=0.60000002384185791f;
TextureFilterSample bloomThresholdFilterSample={0.25f,0.0f,0.0f};

void RenderSceneBloom(bool finish)
{
    FilterTexture(downsampleSurfaces[0],downsampleTextures[2],1,&bloomThresholdFilterSample,1);
    for(int iteration=0;iteration<visualBlurIterations;++iteration) {
        FilterTexture(downsampleSurfaces[1],downsampleTextures[0],4,horizontalBlurSamples,0);
        FilterTexture(downsampleSurfaces[0],downsampleTextures[1],4,verticalBlurSamples,0);
    }
    ScreenEffectDB* effects=eViews[1].ScreenEffects;
    long double intensity;
    if(effects->IsActive(SE_GLARE)) intensity=static_cast<long double>(effects->GetIntensity(SE_GLARE))*shadowSunlightFactor*200.0f;
    else {
        intensity=static_cast<long double>(pcVideoSettingsWords[30]?sceneBloomVisualIntensity:sceneBloomDefaultIntensity)*255.0f;
        if(intensity>255.0f) intensity=255.0f;
    }
    unsigned int component=static_cast<unsigned int>(static_cast<int>(intensity));
    const unsigned int colour=(((component<<8)|component)<<8|component)<<8|component;
    graphicsDevice->SetRenderState(D3DRS_BLENDFACTOR,colour);
    const unsigned int white=0xFFFFFFFFu;
    if(pcVideoSettingsWords[12]) CompositeTextures(sceneCaptureSurface,1,downsampleTextures,&white,1,14,2,white);
    if(finish && postProcessTextureIndex==-1)
        CompositeTextures(backBufferSurface,1,downsampleTextures,&white,1,14,2,white);
    else {
        if(pcVideoSettingsWords[12])
            CompositeTextures(postProcessSurfaces[postProcessTextureIndex],1,&sceneCaptureTexture,&white,1,2,2,white);
        else CompositeTextures(postProcessSurfaces[postProcessTextureIndex],1,downsampleTextures,&white,1,14,2,white);
        if(finish) FilterTexture(backBufferSurface,postProcessTextures[postProcessTextureIndex],1,&singleFilterSample,0);
    }
    FlushGraphicsSubmission();
    graphicsDevice->SetRenderTarget(0,RenderTargets[0].ColourSurface);
    graphicsDevice->SetDepthStencilSurface(RenderTargets[0].DepthSurface);
    D3DVIEWPORT9 viewport={0,0,RenderTargets[0].FrameWidth,RenderTargets[0].FrameHeight,0.0f,1.0f};
    graphicsDevice->SetViewport(&viewport);
    currentRenderTarget=&RenderTargets[0];
    currentGraphicsEffect=0;
}

float toneSaturationTarget=0.25f;
float toneChannelMinimumRed=0.5f,toneChannelMinimumGreen=0.5f,toneChannelMinimumBlue=0.5f,toneChannelMinimumAlpha=0.5f;
float toneChannelMaximumRed=0.20000000298023224f,toneChannelMaximumGreen=0.20000000298023224f,
      toneChannelMaximumBlue=0.20000000298023224f,toneChannelMaximumAlpha=0.20000000298023224f;
float toneChannelRed=0.20000000298023224f,toneChannelGreen=0.20000000298023224f,
      toneChannelBlue=0.20000000298023224f,toneChannelAlpha=0.25f;
float toneSaturation=0.10000000149011612f,toneContrast=0.44999998807907104f,toneMiddleGray=0.40000000596046448f;
float toneSaturationBase,tonePreviousContrast,toneSceneStrength;
float tonePreviousRed,tonePreviousGreen,tonePreviousBlue,tonePreviousAlpha;
unsigned int toneLookupsReady;

namespace {
float EvaluateToneChannel(float value,float gain)
{
    if(value<=0.0f) return 0.0f;
    if(value>1.0f) return 1.0f;
    if(toneMiddleGray<0.10000000149011612f) toneMiddleGray=0.10000000149011612f;
    const float factor=static_cast<float>((1.0L-(1.0L/toneMiddleGray)*value)*(1.0L/gain-2.0L));
    return static_cast<float>(value<toneMiddleGray?static_cast<long double>(value)/(factor+1.0L):
        (static_cast<long double>(factor)-value)/(factor-1.0L));
}

unsigned int ToneByte(long double value)
{
    return static_cast<unsigned int>(static_cast<long long>(value*255.0L))&255u;
}

void RebuildToneLookups()
{
    D3DLOCKED_RECT locked;
    postProcessLookupTexture->LockRect(0,&locked,0,0);
    unsigned int* pixels=static_cast<unsigned int*>(locked.pBits);
    for(int x=0;x<static_cast<int>(postProcessLookupSize);++x)
        for(int y=0;y<static_cast<int>(postProcessLookupSize);++y) {
            const float denominator=static_cast<float>(static_cast<long double>(static_cast<int>(postProcessLookupSize))-1.0L);
            const float u=static_cast<float>(static_cast<long double>(static_cast<int>(x))/denominator);
            const float v=static_cast<float>(static_cast<long double>(static_cast<int>(y))/denominator);
            const float red=EvaluateToneChannel(v,toneChannelRed);
            const float green=EvaluateToneChannel(u,toneChannelGreen);
            const float blue=EvaluateToneChannel(v,toneChannelBlue);
            const float alpha=EvaluateToneChannel(u,toneChannelAlpha);
            pixels[y*postProcessLookupSize+x]=(ToneByte(alpha)<<24)|(ToneByte(red)<<16)|(ToneByte(green)<<8)|ToneByte(blue);
        }
    postProcessLookupTexture->UnlockRect(0);
    tonePreviousRed=toneChannelRed;tonePreviousGreen=toneChannelGreen;
    tonePreviousBlue=toneChannelBlue;tonePreviousAlpha=toneChannelAlpha;
    verticalLookupTexture->LockRect(0,&locked,0,0);
    pixels=static_cast<unsigned int*>(locked.pBits);
    for(int index=0;index<static_cast<int>(verticalLookupHeight);++index) {
        const long double value=static_cast<long double>(static_cast<int>(index))/(static_cast<long double>(static_cast<int>(verticalLookupHeight))-1.0L);
        long double adjusted;
        if(value<=0.0L) adjusted=0.0L;
        else if(value>=1.0L) adjusted=1.0L;
        else adjusted=value/((1.0L/toneContrast-2.0L)*(1.0L-value)+1.0L);
        const unsigned int grey=ToneByte(value);
        pixels[index]=(grey<<24)|(grey<<16)|(grey<<8)|ToneByte(adjusted);
    }
    verticalLookupTexture->UnlockRect(0);
    tonePreviousContrast=toneContrast;
}

void CompositeToneLookup(IDirect3DSurface9* surface,IDirect3DTexture9* texture,int shader,
    int blend,int sourceBlend,int destinationBlend,int pass)
{
    if(surface) {
        graphicsDevice->SetRenderTarget(0,surface);
        graphicsDevice->SetDepthStencilSurface(0);
    }
    struct Vertex { float x,y,z;unsigned int colour;float u,v; };
    const float halfWidth=static_cast<float>(-0.5L/ScreenWidth),halfHeight=static_cast<float>(-0.5L/ScreenHeight);
    const float farU=static_cast<float>(1.0L-halfWidth),farV=static_cast<float>(1.0L-halfHeight);
    Vertex vertices[4]={{-1,1,0,0xFF7F7F7F,-halfWidth,-halfHeight},{1,1,0,0xFF7F7F7F,farU,-halfHeight},
        {1,-1,0,0xFF7F7F7F,farU,farV},{-1,-1,0,0xFF7F7F7F,-halfWidth,farV}};
    GraphicsEffect* effect=graphicsEffects[shader];
    currentGraphicsEffect=effect;
    effect->Setup();
    graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
    unsigned int passes;
    effect->Effect->Begin(&passes,0);
    effect->Effect->SetTexture(effect->Parameters[16].Handle,texture);
    if(shader==13) {
        effect->Effect->SetTexture(effect->Parameters[45].Handle,postProcessLookupTexture);
        effect->Effect->SetTexture(effect->Parameters[67].Handle,verticalLookupTexture);
        D3DXVECTOR4 colour={toneSaturation*toneColour[0],toneSaturation*toneColour[1],toneSaturation*toneColour[2],toneSecondaryStrength};
        effect->Effect->SetFloat(effect->Parameters[30].Handle,toneSceneStrength);
        effect->Effect->SetFloat(effect->Parameters[71].Handle,0.40000000596046448f);
        effect->Effect->SetVector(effect->Parameters[96].Handle,&colour);
    } else if(shader==0) {
        bMatrix4 identity={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
        eView* view=&eViews[currentRenderTarget->ViewID];
        view->PlatInfo->WorldViewMatrix=identity;
        view->PlatInfo->ViewScreenMatrix=identity;
        D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&view->PlatInfo->WorldScreenMatrix),
            reinterpret_cast<const D3DXMATRIX*>(&view->PlatInfo->WorldViewMatrix),
            reinterpret_cast<const D3DXMATRIX*>(&view->PlatInfo->ViewScreenMatrix));
        worldTransformViewID=-1;
        SetGraphicsWorldTransform(&identity,view->ID);
    }
    SetGraphicsBlendState(blend,sourceBlend,destinationBlend);
    SetGraphicsAlphaTest(0,0);
    ApplyGraphicsBlendParameters();
    currentGeometryVertexBuffer=0;
    effect->Effect->BeginPass(pass);
    currentGraphicsEffect->Effect->CommitChanges();
    graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,2,vertices,sizeof(Vertex));
    effect->Effect->EndPass();
    effect->Cleanup();
    effect->Effect->End();
    eRenderTarget* restore=currentRenderTarget;
    currentGraphicsEffect=0;
    FlushGraphicsSubmission();
    graphicsDevice->SetRenderTarget(0,restore->ColourSurface);
    graphicsDevice->SetDepthStencilSurface(restore->DepthSurface);
    D3DVIEWPORT9 viewport={0,0,restore->FrameWidth,restore->FrameHeight,0.0f,1.0f};
    graphicsDevice->SetViewport(&viewport);
    currentGraphicsEffect=0;
    currentRenderTarget=restore;
}
}

void RenderSceneTone(float strength,bool finish)
{
    toneSceneStrength=strength;
    toneChannelRed=static_cast<float>((static_cast<long double>(toneChannelMaximumRed)-toneChannelMinimumRed)*strength+toneChannelMinimumRed);
    toneChannelGreen=static_cast<float>((static_cast<long double>(toneChannelMaximumGreen)-toneChannelMinimumGreen)*strength+toneChannelMinimumGreen);
    toneChannelBlue=static_cast<float>((static_cast<long double>(toneChannelMaximumBlue)-toneChannelMinimumBlue)*strength+toneChannelMinimumBlue);
    toneChannelAlpha=static_cast<float>((static_cast<long double>(toneChannelMaximumAlpha)-toneChannelMinimumAlpha)*strength+toneChannelMinimumAlpha);
    toneSaturation=static_cast<float>((static_cast<long double>(toneSaturationTarget)-toneSaturationBase)*strength+toneSaturationBase);
    static float tonePreviousMiddleGray=toneMiddleGray;
    if(tonePreviousRed!=toneChannelRed || tonePreviousGreen!=toneChannelGreen || tonePreviousBlue!=toneChannelBlue ||
       tonePreviousAlpha!=toneChannelAlpha || tonePreviousMiddleGray!=toneMiddleGray || tonePreviousContrast!=toneContrast || !toneLookupsReady) {
        tonePreviousMiddleGray=toneMiddleGray;
        RebuildToneLookups();
        toneLookupsReady=1;
    }
    graphicsDevice->SetRenderState(D3DRS_COLORWRITEENABLE,15);
    const int current=postProcessTextureIndex,next=(current+1)%2;
    CompositeToneLookup(postProcessSurfaces[next],postProcessTextures[current],13,0,2,1,0);
    if(graphicsEffects[13]->TechniqueIndex==0) {
        CompositeToneLookup(postProcessSurfaces[current],postProcessTextures[next],13,0,2,1,1);
        CompositeToneLookup(finish?backBufferSurface:postProcessSurfaces[next],postProcessTextures[current],13,0,2,1,2);
        postProcessTextureIndex=finish?-1:next;
    } else {
        CompositeToneLookup(finish?backBufferSurface:postProcessSurfaces[current],postProcessTextures[next],13,0,2,1,1);
        if(finish) postProcessTextureIndex=-1;
    }
}

// PC006D4100..006D44AC. The native operation leaves the flailer matrices
// replaced and the supplied surface selected. Neither state is restored here.
void RenderTextureToSurface(IDirect3DSurface9* surface,IDirect3DTexture9* texture,
    unsigned int colour,bool blend,unsigned int sourceBlend,
    unsigned int destinationBlend,bool useWorldEffect)
{
    D3DSURFACE_DESC description;
    surface->GetDesc(&description);
    graphicsDevice->SetRenderTarget(0,surface);
    graphicsDevice->SetDepthStencilSurface(0);
    GraphicsEffect* effect=useWorldEffect?graphicsEffects[7]:graphicsEffects[9];
    currentGraphicsEffect=effect;
    effect->Setup();
    graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
    unsigned int passes;
    effect->Effect->Begin(&passes,0);
    bMatrix4 identity;
    { const bVector4 newValue={1.0f,0.0f,0.0f,0.0f}; identity.v0=newValue; }{ const bVector4 newValue={0.0f,1.0f,0.0f,0.0f}; identity.v1=newValue; }
    { const bVector4 newValue={0.0f,0.0f,1.0f,0.0f}; identity.v2=newValue; }{ const bVector4 newValue={0.0f,0.0f,0.0f,1.0f}; identity.v3=newValue; }
    eViews[0].PlatInfo->WorldViewMatrix=identity;
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&eViews[0].PlatInfo->WorldScreenMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&eViews[0].PlatInfo->WorldViewMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&eViews[0].PlatInfo->ViewScreenMatrix));
    eViews[0].PlatInfo->ViewScreenMatrix=identity;
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&eViews[0].PlatInfo->WorldScreenMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&eViews[0].PlatInfo->WorldViewMatrix),
        reinterpret_cast<const D3DXMATRIX*>(&eViews[0].PlatInfo->ViewScreenMatrix));
    SetGraphicsWorldTransform(&identity,0);
    ePoly polygon;
    polygon.Vertices[0].x=0.0f;polygon.Vertices[0].y=0.0f;
    polygon.Vertices[1].x=640.0f;polygon.Vertices[1].y=0.0f;
    polygon.Vertices[2].x=640.0f;polygon.Vertices[2].y=480.0f;
    polygon.Vertices[3].x=0.0f;polygon.Vertices[3].y=480.0f;
    const float halfWidth=static_cast<float>(-0.5L/description.Width);
    const float halfHeight=static_cast<float>(-0.5L/description.Height);
    for (int i=0;i<4;++i)
    {
        polygon.Colours[i][0]=static_cast<unsigned char>(colour>>16);
        polygon.Colours[i][1]=static_cast<unsigned char>(colour>>8);
        polygon.Colours[i][2]=static_cast<unsigned char>(colour);
        polygon.Colours[i][3]=static_cast<unsigned char>(colour>>24);
    }
    polygon.UVs[0][0]=-halfWidth;polygon.UVs[0][1]=-halfHeight;
    polygon.UVs[1][0]=static_cast<float>(1.0L-halfWidth);polygon.UVs[1][1]=-halfHeight;
    polygon.UVs[2][0]=static_cast<float>(1.0L-halfWidth);polygon.UVs[2][1]=static_cast<float>(1.0L-halfHeight);
    polygon.UVs[3][0]=-halfWidth;polygon.UVs[3][1]=static_cast<float>(1.0L-halfHeight);
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,0);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,0);
    if (texture)
        effect->Effect->SetTexture(effect->Parameters[13].Handle,texture);
    else if (!useWorldEffect)
        BindGraphicsSingleTexture(GetTextureInfo(bStringHash("WHITE16X16_NOALPHA"),1,0),0);
    else
        graphicsDevice->SetTexture(0,0);
    if (!useWorldEffect)
    {
        SetGraphicsAlphaTest(0,1);
        SetGraphicsBlendState(blend,sourceBlend,destinationBlend);
        ApplyGraphicsBlendParameters();
    }
    DrawScreenPolygon(&polygon,0,0);
    effect->Cleanup();
    effect->Effect->End();
    currentGraphicsEffect=0;
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
}

float motionBlurVisualAmount;                      //00982C74
float motionBlurBlendAmount;                       //00982C6C
float motionBlurSpeedMinimum=25.0f;                 //008F9B10
float motionBlurSpeedMaximum=125.0f;                //008F9B14
float motionBlurMaximum=0.6499999761581421f;         //008F9B18
float motionBlurOffsetScale=0.0062500000931322575f;  //008F9B1C
float motionBlurFadeIn=0.019999999552965164f;         //008F9B20
float motionBlurFadeOut=0.009999999776482582f;        //008F9B24
extern bool NISMotionBlurEnabled;

// PC 006DBC05 calls the d3dx9_26 import thunk at 007E7D64.
// This translation unit needs the stdcall entry point for this call.
namespace D3DX
{
    extern "C" D3DXVECTOR4* __stdcall D3DXVec4Transform(
        D3DXVECTOR4*,const D3DXVECTOR4*,const D3DXMATRIX*);
}

// PC006DBB20..006DBEBD. Camera-space motion, both filter passes and the
// actual visual-treatment blend accumulator are retained without a time scale.
void RenderMotionBlur()
{
    const unsigned int flush=QueryFlushAccumulationBuffer();
    float desired=static_cast<float>(motionBlurVisualAmount)*0.20000000298023224f;
    if (flush || !NISMotionBlurEnabled) desired=0.0f;
    Camera* camera=eViews[1].pCamera;
    if (std::fabs(static_cast<float>(motionBlurBlendAmount)-desired)>0.003921568859368563f)
    {
        if (motionBlurBlendAmount<desired)
            motionBlurBlendAmount=static_cast<float>(static_cast<float>(motionBlurFadeIn)+motionBlurBlendAmount);
        else
            motionBlurBlendAmount=static_cast<float>(static_cast<float>(motionBlurBlendAmount)-motionBlurFadeOut);
    }
    const bVector3* velocity=camera->GetVelocityPosition();
    float strength=static_cast<float>(std::sqrt(static_cast<float>(velocity->x)*velocity->x+
        static_cast<float>(velocity->y)*velocity->y+static_cast<float>(velocity->z)*velocity->z));
    __declspec(align(16)) bVector4 direction={velocity->x,velocity->y,velocity->z,0.0f};
    D3DX::D3DXVec4Transform(reinterpret_cast<D3DXVECTOR4*>(&direction),
        reinterpret_cast<const D3DXVECTOR4*>(&direction),
        reinterpret_cast<const D3DXMATRIX*>(camera->GetCameraMatrix()));
    float offsets[4];
    if (strength>9.999999747378752e-06f)
    {
        __declspec(align(16)) bVector4 normalized;
        PcNormalizeVector4XYZ(&normalized,&direction);
        offsets[0]=static_cast<float>(static_cast<float>(normalized.x)+normalized.z);
        offsets[1]=static_cast<float>(static_cast<float>(normalized.y)+normalized.z);
        offsets[2]=static_cast<float>(static_cast<float>(normalized.x)-normalized.z);
        offsets[3]=static_cast<float>(static_cast<float>(normalized.y)-normalized.z);
    }
    else
    {
        std::memset(offsets,0,sizeof(offsets));
    }
    const float minimum=motionBlurSpeedMinimum,maximum=motionBlurSpeedMaximum;
    if (strength<=minimum) return;
    float weight;
    if (strength>=maximum) weight=1.0f;
    else weight=(static_cast<float>(strength)-minimum)/(static_cast<float>(maximum)-minimum);
    weight+=static_cast<long double>(motionBlurBlendAmount)*1.1;
    strength=static_cast<float>(weight);
    if (weight>motionBlurMaximum) strength=motionBlurMaximum;
    // PC 006DBCF8 skips values below one step. Equality still renders.
    if (strength<0.003921568859368563f) return;
    const float offsetScale=((motionBlurBlendAmount*0.5f+1.0f)*strength)*motionBlurOffsetScale;
    for (int i=0;i<4;++i)
        offsets[i]=static_cast<float>(static_cast<float>(offsets[i])*offsetScale*1.100000023841858f);
    unsigned int colour=0xFFFFFFFFu;
    graphicsDevice->StretchRect(backBufferSurface,0,postProcessSurfaces[0],0,D3DTEXF_NONE);
    float weights[4]={0.25f,0.25f,0.25f,0.25f};
    FilterTextureWithOffsets(postProcessSurfaces[1],postProcessTextures[0],4,weights,offsets);
    for (int i=0;i<4;++i) offsets[i]=static_cast<float>(static_cast<long double>(offsets[i])*4.0);
    FilterTextureWithOffsets(postProcessSurfaces[0],postProcessTextures[1],4,weights,offsets);
    if (strength>1.0f) strength=1.0f;
    const unsigned int byte=static_cast<unsigned int>(static_cast<long long>(static_cast<float>(strength)*255.0f));
    unsigned int blend=byte;
    blend=(blend<<8)|byte;blend=(blend<<8)|byte;blend=(blend<<8)|byte;
    graphicsDevice->SetRenderState(D3DRS_BLENDFACTOR,blend);
    if (depthOfFieldActive)
        CompositeTextures(backBufferSurface,1,postProcessTextures,&colour,1,8,7,0xFFFFFFFFu);
    else
        CompositeTextures(backBufferSurface,1,postProcessTextures,&colour,1,14,15,0xFFFFFFFFu);
}

// PC006D40E0..006D40FC. Actual single-filter call boundary, not a
// synthetic common helper. Its original name and source ownership are unknown.
void CopyFilteredTexture(IDirect3DSurface9* surface,IDirect3DTexture9* texture)
{
    FilterTexture(surface,texture,1,&singleFilterSample,0);
}

// PC006DAE20..006DB0D0. Both multisample and direct flare targets preserve
// the native explicit target/viewport restoration and effect lifetime order.
void RenderFilteredLightFlares()
{
    graphicsDevice->SetRenderTarget(0,sceneCaptureSurface);
    if (static_cast<int>(pcVideoSettingsWords[22])>0)
        graphicsDevice->SetDepthStencilSurface(0);
    TextureInfo* white=GetTextureInfo(bStringHash("WHITE16X16_NOALPHA"),1,0);
    TextureInfoPlatInfo* platform=white->PlatInfo;
    graphicsDevice->SetRenderState(D3DRS_BLENDFACTOR,0xFF786482u);
    IDirect3DTexture9* texture;
    std::memcpy(&texture,reinterpret_cast<unsigned char*>(platform)+0x18,sizeof(texture));
    unsigned int colour=0xFFFFFFFFu;
    CompositeTextures(sceneCaptureSurface,1,&texture,&colour,1,1,14,0xFFFFFFFFu);
    IDirect3DSurface9* target;
    if (static_cast<int>(pcVideoSettingsWords[22])>0)
    {
        CopyFilteredTexture(multisampleSceneCaptureSurface,sceneCaptureTexture);
        target=multisampleSceneCaptureSurface;
    }
    else target=sceneCaptureSurface;
    graphicsDevice->SetRenderTarget(0,target);
    graphicsDevice->SetDepthStencilSurface(backBufferDepthSurface);
    graphicsDevice->SetRenderState(D3DRS_COLORWRITEENABLE,7);
    GraphicsEffect* effect=graphicsEffects[17];
    currentGraphicsEffect=effect;
    effect->Setup();
    graphicsDevice->SetVertexDeclaration(effect->VertexDeclaration);
    unsigned int passes;
    effect->Effect->Begin(&passes,0);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,0);
    eRenderWorldLightFlares(&eViews[1],FLARE_NORM);
    RenderVehicleFlares(&eViews[1],0,0);
    CompleteVehicleFlarePass(&eViews[1],0);
    CompleteWorldFlarePass(&eViews[1],0);
    eRenderLightFlarePool(&eViews[1]);
    effect=graphicsEffects[17];
    effect->Cleanup();
    effect->Effect->End();
    currentGraphicsEffect=0;
    if (static_cast<int>(pcVideoSettingsWords[22])>0)
        graphicsDevice->StretchRect(multisampleSceneCaptureSurface,0,sceneCaptureSurface,0,D3DTEXF_NONE);
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
    FlushGraphicsSubmission();
    graphicsDevice->SetRenderTarget(0,RenderTargets[0].ColourSurface);
    graphicsDevice->SetDepthStencilSurface(RenderTargets[0].DepthSurface);
    D3DVIEWPORT9 viewport={0,0,RenderTargets[0].FrameWidth,RenderTargets[0].FrameHeight,0.0f,1.0f};
    graphicsDevice->SetViewport(&viewport);
    currentGraphicsEffect=0;
    currentRenderTarget=&RenderTargets[0];
    if (!pcVideoSettingsWords[19])
    {
        graphicsDevice->SetRenderState(D3DRS_COLORWRITEENABLE,7);
        CompositeTextures(backBufferSurface,1,&sceneCaptureTexture,&colour,1,2,2,0xFFFFFFFFu);
    }
}

void RenderRainScreen(bool finish)
{
    if (!eViews[EVIEW_PLAYER1].Precipitation->OSrain.GetNumOnScreen())
        return;
    const int source = postProcessTextureIndex;
    IDirect3DSurface9* target;
    if (finish)
        target = backBufferSurface;
    else
    {
        postProcessTextureIndex = (source + 1) % 2;
        target = postProcessSurfaces[postProcessTextureIndex];
    }
    IDirect3DTexture9* scene = postProcessTextures[source];
    FilterTexture(target,scene,1,&singleFilterSample,0);
    graphicsDevice->SetRenderTarget(0,target);
    graphicsDevice->SetDepthStencilSurface(0);
    GraphicsEffect* shader = graphicsEffects[14];
    currentGraphicsEffect = shader;
    shader->Setup();
    graphicsDevice->SetVertexDeclaration(shader->VertexDeclaration);
    unsigned int passes;
    shader->Effect->Begin(&passes,0);
    shader->Effect->SetTexture(shader->Parameters[13].Handle,scene);
    TextureInfo* texture = GetTextureInfo(bStringHash("RAINDROPPC"),1,0);
    shader->Effect->SetTexture(shader->Parameters[17].Handle,GetGraphicsTexture(texture));
    for (int i=0; i<eViews[EVIEW_PLAYER1].Precipitation->OSrain.GetNumOnScreen(); ++i)
    {
        float x,y,decay=1.0f,size=0.0f;
        eViews[EVIEW_PLAYER1].Precipitation->OSrain.GetData(i,&x,&y,&decay,&size,0);
        shader->Effect->SetFloat(shader->Parameters[66].Handle,3.0f*decay);
        const float left = x+x-1.0f;
        const float top = 1.0f-(y+y);
        const float extent = size*0.12f;
        const D3DXVECTOR4 offset = {x-0.25f*extent,y+0.25f*extent,extent,-extent};
        shader->Effect->SetVector(shader->Parameters[65].Handle,&offset);
        struct DropVertex
        {
            float x,y,z;
            unsigned int colour;
            float u,v;
        };
        const DropVertex vertices[] = {
            {left,top,0,0xffffffffu,0,0},
            {left+extent,top,0,0xffffffffu,1,0},
            {left,top+extent,0,0xffffffffu,0,1},
            {left+extent,top+extent,0,0xffffffffu,1,1}
        };
        currentGraphicsEffect->Effect->CommitChanges();
        shader->Effect->BeginPass(0);
        graphicsDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,vertices,sizeof(DropVertex));
        shader->Effect->EndPass();
    }
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE,1);
    graphicsDevice->SetRenderState(D3DRS_ZENABLE,1);
    shader->Cleanup();
    shader->Effect->End();
    currentGraphicsEffect = 0;
}

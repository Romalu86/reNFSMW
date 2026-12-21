#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/Texture.hpp"
#include "Scenery.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../../pc/src/ecstasy/GraphicsScene.hpp"
#include "../../../pc/src/ecstasy/GraphicsEffect.hpp"
#include "../camera/Camera.hpp"
#include "../ecstasy/eMath.hpp"
#include "../misc/Timer.hpp"
#include "Rain.hpp"
#include "../../../dependencies/DirectX9/D3DX26Math.hpp"
#include <cstdint>
#include <cstring>

// Original SkyRender.cpp enum/data names. PC sky layers and replacement entries.
#pragma bss_seg(push, ".bss$7BF")
eModel SkydomeModel; // PC00986F50
#pragma bss_seg(pop)
bMatrix4 SkydomeLocalWorld; // Original global0184DBAC; PC00987F10.
#pragma bss_seg(".bss$575")
bool skyModelLoaded; //00982BCC; same actual flag read by StuffSkyLayer
#pragma bss_seg()
float skyViewScale=1.0f; //008F935C
#pragma data_seg(push, ".data$906")
int DrawSky=1; //008F9360
#pragma data_seg(pop)
#pragma data_seg(push, ".data$907")
int drawSkyInEnvironmentViews=1; //008F9364
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$7BG")
unsigned short skyRotationAngle; //00988574
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$908")
float skyModulation[4]={1,1,1,1}; //008FADF0..008FADFC
#pragma data_seg(pop)
#pragma data_seg(push, ".data$909")
float skyBrightness=2.0f; //008FADE0
#pragma data_seg(pop)
// Original skylayer declaration0184DBF4: five arrays of four float[2] pairs.
#pragma data_seg(push, ".data$910")
float skylayer[5][4][2]={
    {{1,1},{1,1},{1,1},{1,1}},
    {{1,1},{1,1},{1,1},{0,1}},
    {{1,1},{1,1},{1,1},{1,0}},
    {{1,1},{1,1},{1,1},{1,1}},
    {{1,1},{1,1},{1,1},{1,1}}
}; //008F9370, exact160 initialized bytes
#pragma data_seg(pop)
#pragma data_seg(push, ".data$911")
eReplacementTextureTable SKYtextable[2]; // PC00901798, original default entry constructors
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$7BH")
unsigned int BaseSkyHash[2]; // PC0093E864
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$7BI")
unsigned int SkyHash[SKY_NUM_LAYERS][2]; // PC00982878
#pragma bss_seg(pop)

// PC006C0C70. No second PS2-only specular-model teardown is transplanted.
void NotifySkyUnloader()
{
    SkydomeModel.UnInit();
    SkydomeLocalWorld.v0.x=1;SkydomeLocalWorld.v0.y=0;SkydomeLocalWorld.v0.z=0;SkydomeLocalWorld.v0.w=0;
    SkydomeLocalWorld.v1.x=0;SkydomeLocalWorld.v1.y=1;SkydomeLocalWorld.v1.z=0;SkydomeLocalWorld.v1.w=0;
    SkydomeLocalWorld.v2.x=0;SkydomeLocalWorld.v2.y=0;SkydomeLocalWorld.v2.z=1;SkydomeLocalWorld.v2.w=0;
    SkydomeLocalWorld.v3.x=0;SkydomeLocalWorld.v3.y=0;SkydomeLocalWorld.v3.z=0;SkydomeLocalWorld.v3.w=1;
    skyLayerTextures[0]=0;
    skyLayerTextures[1]=0;
    skyLayerTextures[2]=0;
    skyModelLoaded=false;
}

// PC006C0AB0..006C0B5D; PS2 SkyInitModel__FP6eModelP8bMatrix4Ui.
int SkyInitModel(eModel* model,bMatrix4* matrix,unsigned int hash)
{
    if (model->NameHash) return 1;
    if (!eFindSolid(hash)) return 0;
    model->Init(hash);
    matrix->v0.x=1;matrix->v0.y=0;matrix->v0.z=0;matrix->v0.w=0;
    matrix->v1.x=0;matrix->v1.y=1;matrix->v1.z=0;matrix->v1.w=0;
    matrix->v2.x=0;matrix->v2.y=0;matrix->v2.z=1;matrix->v2.w=0;
    matrix->v3.x=0;matrix->v3.y=0;matrix->v3.z=0;matrix->v3.w=1;
    SceneryInstance* instance=FindSceneryInstance(hash);
    if (instance)
    {
        instance->GetMatrix(matrix);
        SceneryInfo* info=FindSceneryInfo(hash);
        for (int i=0;i<4;++i)
            if (info->pModel[i]) info->pModel[i]->UnInit();
    }
    return 1;
}

// PC006C0D50..006C0DB5; PS2 ReplaceSkyTextures__F9SKY_LAYER.
void ReplaceSkyTextures(SKY_LAYER layer)
{
    SKYtextable[0].hOldNameHash=BaseSkyHash[0];
    SKYtextable[1].hOldNameHash=BaseSkyHash[1];
    if (SkyHash[layer][0]!=SKYtextable[0].hNewNameHash) SKYtextable[0].hNewNameHash=SkyHash[layer][0];
    if (SkyHash[layer][1]!=SKYtextable[1].hNewNameHash) SKYtextable[1].hNewNameHash=SkyHash[layer][1];
    SKYtextable[0].pTextureInfo=reinterpret_cast<TextureInfo*>(~uintptr_t(0));
    SKYtextable[1].pTextureInfo=reinterpret_cast<TextureInfo*>(~uintptr_t(0));
    SkydomeModel.AttachReplacementTextureTable(SKYtextable,2,0);
}

// Original global spelling, FDR30 record0184E764; PC00982BD4.
#pragma bss_seg(push, ".bss$7BJ")
bool bSkyTexturesLoaded;
#pragma bss_seg(pop)
// PC006C0B60; callback and parameter are unused on PC.
void InitSkyHash(void (*)(int),int)
{
    if (bSkyTexturesLoaded) return;
    bSkyTexturesLoaded=true;
    BaseSkyHash[0]=bStringHash("SKY_MIDDAY_A_CLOUDS_A");
    BaseSkyHash[1]=bStringHash("SKY_MIDDAY_A_CAP_A");
    SkyHash[0][0]=bStringHash("SKY_MIDDAY_A_GRADIENT_A");
    SkyHash[0][1]=bStringHash("SKY_MIDDAY_A_CAP_A");
    SkyHash[1][0]=bStringHash("SKY_MIDDAY_A_CLOUDS_A");
    SkyHash[1][1]=bStringHash("SKY_MIDDAY_A_CAP_A");
    SkyHash[2][0]=bStringHash("SKY_MIDDAY_A_CLOUDS_B");
    SkyHash[2][1]=bStringHash("SKY_MIDDAY_A_CAP_B");
    SkyHash[3][0]=bStringHash("SKY_MIDDAY_A_ENVIRONMENT_A");
    SkyHash[3][1]=bStringHash("SKY_MIDDAY_A_ENVIRONMENT_CAP_A");
    SkyHash[4][0]=bStringHash("SKY_MIDDAY_A_REFLECTION");
    SkyHash[4][1]=bStringHash("SKY_MIDDAY_A_REFLECTION");
}

// Whole native006D1220..006D125B. Its original PC name/geometry record type
// is unproved; retain the exact observed platform pointer/count/stride accesses
// without inventing fields or a full platform allocation. This binding earns0.
static void SetSkyGeometryEffect(eModel* model)
{
    if(!model->Solid)return;
    unsigned char* platform=0;
    std::memcpy(&platform,model->Solid,sizeof(platform));
    int count;
    std::memcpy(&count,platform+0x10,4);
    for(unsigned int index=0,offset=0;static_cast<int>(index)<count;++index,offset+=0x68u) {
        unsigned char* geometry;
        std::memcpy(&geometry,platform+0x14,4);
        GraphicsEffect* effect=graphicsEffects[21];
        std::memcpy(geometry+offset+0x34,&effect,4);
        std::memcpy(&count,platform+0x10,4);
    }
}

// Whole native006C0C30..006C0C68; the four model pointers are not cleared
// after UnInit, matching the original. Descriptive extraction/name,0credit.
static void UninitializeSkySceneryModels(unsigned int hash)
{
    if(FindSceneryInstance(hash)) {
        SceneryInfo* info=FindSceneryInfo(hash);
        for(int index=0;index<4;++index)
            if(info->pModel[index])info->pModel[index]->UnInit();
    }
}

// Whole native006D1CF0..006D1DC2; own original SkyRender.cpp0184EB9C.
// Uses the real effect19 flag/effect21 pointer; no extra effect storage or guard.
void NotifySkyLoader()
{
    if(!bSkyTexturesLoaded) {
        InitSkyHash(0,0); // Full PC hash initializer ignores both PS2 args.
        bSkyTexturesLoaded=true;
    }
    unsigned char usesPixelShader;
    std::memcpy(&usesPixelShader,&graphicsEffects[19]->UsesPixelShader,1);
    const unsigned int modelHash=usesPixelShader?0xED85BA82u:0xBE43EDBBu;
    if(!SkyInitModel(&SkydomeModel,&SkydomeLocalWorld,modelHash))return;
    if(modelHash==0xBE43EDBBu)SetSkyGeometryEffect(&SkydomeModel);
    else UninitializeSkySceneryModels(0xED85BA82u);
    skyLayerTextures[0]=GetTextureInfo(bStringHash("SKY_NEXGEN_CAP_A"),1,0);
    skyLayerTextures[1]=GetTextureInfo(bStringHash("SKY_NEXGEN_CLOUDS_B"),1,0);
    skyLayerTextures[2]=GetTextureInfo(bStringHash("SKY_NEXGEN_CAP_B"),1,0);
    skyModelLoaded=true;
}

// PC006C0DC0..006C0E74; original GetLayerMod own scope018512CC.
void GetLayerMod(eView* view,SKY_LAYER layer,float* red,float* green,float* blue,float* alpha)
{
    float cloudAmount=0.0f;
    float clearAmount=1.0f;
    if (view->Precipitation)
    {
        cloudAmount=view->Precipitation->GetCloudIntensity();
        clearAmount=1.0f-cloudAmount;
    }
    if (skyCloudIntensityOverride>0.0f)
    {
        cloudAmount=skyCloudIntensityOverride;
        clearAmount=1.0f-cloudAmount;
    }
    *red=static_cast<float>(clearAmount*skylayer[layer][0][1]+cloudAmount*skylayer[layer][0][0]);
    *green=static_cast<float>(clearAmount*skylayer[layer][1][1]+cloudAmount*skylayer[layer][1][0]);
    *blue=static_cast<float>(clearAmount*skylayer[layer][2][1]+cloudAmount*skylayer[layer][2][0]);
    *alpha=static_cast<float>(clearAmount*skylayer[layer][3][1]+cloudAmount*skylayer[layer][3][0]);
}

// PC006DB310..006DB6B3. Original StuffSkyLayer own scope0184F6DC;
// the third float is a real PC argument, absent from the PS2 signature.
void StuffSkyLayer(eView* view,SKY_LAYER layer,float brightness)
{
    if (!skyModelLoaded) return;
    const float elapsed=WorldTimeElapsed;
    const bVector3* position=view->pCamera->GetPosition();
    const float x=position->x,y=position->y,z=position->z;
    { const bVector4 row={1,0,0,0}; SkydomeLocalWorld.v0=row; }
    { const bVector4 row={0,1,0,0}; SkydomeLocalWorld.v1=row; }
    { const bVector4 row={0,0,1,0}; SkydomeLocalWorld.v2=row; }
    { const bVector4 row={0,0,0,1}; SkydomeLocalWorld.v3=row; }
    const int viewID=view->ID;
    float scale=1.0f,heightOffset=0.0f;
    bool rotate=false;
    if (layer==SKY_LAYER_BLUE) scale=1.0f;
    else if (layer==SKY_LAYER_CLOUDS) scale=0.8999999761581421f;
    else if (layer==SKY_LAYER_OVERCAST) { scale=0.800000011920929f;rotate=true; }
    else if (layer==SKY_LAYER_REFLECTION)
    {
        scale=0.05999999865889549f;
        SkydomeLocalWorld.v2.z=-1.0f;
        heightOffset=130.0f;
        rotate=true;
    }
    if (viewID>=18 && viewID<=23)
    {
        scale=0.006500000134110451f;
        if (!drawSkyInEnvironmentViews) return;
    }
    else if (viewID==3) scale=0.029999999329447746f;
    SkydomeLocalWorld.v3.x=x;
    SkydomeLocalWorld.v3.y=y;
    SkydomeLocalWorld.v3.z=z;
    if (!graphicsEffects[19]->UsesPixelShader)
    {
        ReplaceSkyTextures(layer);
        float red,green,blue,alpha;
        GetLayerMod(view,layer,&red,&green,&blue,&alpha);
        const float redScaled=static_cast<float>(red)*brightness;
        green=static_cast<float>(static_cast<float>(green)*brightness);
        blue=static_cast<float>(static_cast<float>(blue)*brightness);
        if (layer==SKY_LAYER_OVERCAST && alpha==0.0f) return;
        ID3DXEffect* effect=graphicsEffects[21]->Effect;
        const std::uint32_t redByte=static_cast<std::uint32_t>(static_cast<long long>(redScaled*255.0f))&255u;
        const std::uint32_t alphaValue=static_cast<std::uint32_t>(static_cast<long long>(static_cast<float>(alpha)*255.0f));
        const std::uint32_t greenByte=static_cast<std::uint32_t>(static_cast<long long>(static_cast<float>(green)*255.0f))&255u;
        const std::uint32_t blueByte=static_cast<std::uint32_t>(static_cast<long long>(static_cast<float>(blue)*255.0f))&255u;
        const std::uint32_t colour=((((alphaValue<<8)|redByte)<<8)|greenByte)<<8|blueByte;
        effect->SetInt(graphicsEffects[21]->Parameters[27].Handle,static_cast<int>(colour));
    }
    if (viewID>=1 && viewID<=3)
    {
        if (!DrawSky) return;
        const float factor=static_cast<float>(skyViewScale)*scale;
        SkydomeLocalWorld.v0.x=static_cast<float>(SkydomeLocalWorld.v0.x*factor);
        SkydomeLocalWorld.v1.y=static_cast<float>(SkydomeLocalWorld.v1.y*factor);
        SkydomeLocalWorld.v2.z=static_cast<float>(SkydomeLocalWorld.v2.z*factor);
        SkydomeLocalWorld.v3.z=static_cast<float>(static_cast<float>(SkydomeLocalWorld.v3.z)+heightOffset);
        if (rotate)
        {
            skyRotationAngle=static_cast<unsigned short>(skyRotationAngle+
                static_cast<unsigned short>(static_cast<long long>(static_cast<float>(elapsed)*300.0f)));
            bMatrix4 rotation;
            eCreateRotationZ(&rotation,skyRotationAngle);
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&SkydomeLocalWorld),
                reinterpret_cast<D3DXMATRIX*>(&rotation),reinterpret_cast<D3DXMATRIX*>(&SkydomeLocalWorld));
        }
    }
    else
    {
        SkydomeLocalWorld.v0.x=static_cast<float>(static_cast<float>(SkydomeLocalWorld.v0.x)*scale);
        SkydomeLocalWorld.v1.y=static_cast<float>(static_cast<float>(SkydomeLocalWorld.v1.y)*scale);
        SkydomeLocalWorld.v2.z=static_cast<float>(static_cast<float>(SkydomeLocalWorld.v2.z)*scale);
        SkydomeLocalWorld.v3.z=static_cast<float>(static_cast<float>(SkydomeLocalWorld.v3.z)+heightOffset);
    }
    view->Render(&SkydomeModel,&SkydomeLocalWorld,0,0x20000,0);
}

// PC006DE210..006DE2FC. Save/restore each real sky modulation word; the
// native pixel-shader and three-pass fixed-function branches remain distinct.
#pragma optimize("y", off)
void RenderSkyLayers(eView* view,float brightness,SKY_LAYER layer)
{
    const float savedModulation[4]={skyModulation[0],skyModulation[1],skyModulation[2],skyModulation[3]};
    const float savedBrightness=skyBrightness;
    skyBrightness=brightness;
    if (graphicsEffects[19]->UsesPixelShader)
    {
        StuffSkyLayer(view,layer,brightness);
        FlushGraphicsSubmission();
    }
    else if (layer==SKY_LAYER_BLUE)
    {
        StuffSkyLayer(view,SKY_LAYER_BLUE,brightness);
        FlushGraphicsSubmission();
        StuffSkyLayer(view,SKY_LAYER_CLOUDS,brightness);
        FlushGraphicsSubmission();
        StuffSkyLayer(view,SKY_LAYER_OVERCAST,brightness);
        FlushGraphicsSubmission();
    }
    else if (layer==SKY_LAYER_REFLECTION)
    {
        StuffSkyLayer(view,layer,brightness);
        FlushGraphicsSubmission();
    }
    else if (layer==SKY_LAYER_LOWREZ)
    {
        StuffSkyLayer(view,layer,0.5f);
        FlushGraphicsSubmission();
    }
    skyModulation[1]=savedModulation[1];
    skyModulation[0]=savedModulation[0];
    skyModulation[2]=savedModulation[2];
    skyModulation[3]=savedModulation[3];
    skyBrightness=savedBrightness;
}
#pragma optimize("", on)

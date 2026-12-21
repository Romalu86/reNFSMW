#include "Texture.hpp"

extern unsigned int eLightFlareTextureNameHashes[3]; // PC 008F2434
extern TextureInfo* eLightFlareTextureInfos[3];      // PC 00915114

// PC 00505350..00505376. PS2 eLightUpdateTextures__Fv.
void eLightUpdateTextures()
{
    for (unsigned int i=0;i<3u;++i)
        eLightFlareTextureInfos[i]=GetTextureInfo(eLightFlareTextureNameHashes[i],0,0);
}

extern bTList<eLightMaterial> LightMaterialList; // PC 0091C170
extern eLightMaterial* DefaultLightMaterial; // PC 008F23E8

// PC 00502820..0050285F. PS2 elGetLightMaterial__FUi.
eLightMaterial* elGetLightMaterial(unsigned int name_hash)
{
    for (eLightMaterial* material=LightMaterialList.GetHead();
         material!=LightMaterialList.EndOfList(); material=static_cast<eLightMaterial*>(material->GetNext()))
    {
        if (material->NameHash==name_hash) return material;
    }
    return DefaultLightMaterial;
}

// PC 004FCA10..004FCA16. PS2 elGetDefaultLightMaterial__Fv.
eLightMaterial* elGetDefaultLightMaterial() { return DefaultLightMaterial; }
// R08 light resource and context definitions.
#include "eLight.hpp"
// Original PS2 SetCurrentSunInfo writes ELF symbol005EAB80. Its PC counterpart
// writes008F2404, preserving the initialized four float values below.
#pragma data_seg(push, ".data$W75")
float WorldLightDirectionVector[4]={-0.6275870203971863f,-0.5505149960517883f,
    0.36416199803352356f,1.0f};
#pragma data_seg(pop)
#include "bChunk.hpp"
#include "../misc/Timer.hpp"
#include <cstring>
#include <cmath>
extern eShaperLightRig* LoadedShaperLightRigs; // PC0091600C
extern int NumberOfLoadedShaperLightRigs; // PC00916010
extern eLightFlare PoolLightFlareList[50]; // PC00916A78
extern unsigned int PoolOfFlaresXcludeView[50]; // PC00915AA8
extern int ActivePoolIndex; // PC00916018
extern int blink[4]; // PC0091601C, original array declaration

// PC 004FC270..004FC29E; PS2 LoaderShaperLightRigs__FP6bChunk.
int LoaderShaperLightRigs(bChunk* chunk)
{
    if (chunk->ID==0x3B650u)
    {
        LoadedShaperLightRigs=reinterpret_cast<eShaperLightRig*>(chunk+1);
        NumberOfLoadedShaperLightRigs=static_cast<unsigned int>(chunk->Size)/sizeof(eShaperLightRig);
        return 1;
    }
    return 0;
}

// PC 004FC2A0..004FC2C0; PS2 UnloaderShaperLightRigs__FP6bChunk.
int UnloaderShaperLightRigs(bChunk* chunk)
{
    if (chunk->ID!=0x3B650u) return 0;
    LoadedShaperLightRigs=0;
    NumberOfLoadedShaperLightRigs=0;
    return 1;
}

// PC 004FC320..004FC3BB; PS2 SphericalToCartesian__FP8bVector3fff.
void SphericalToCartesian(bVector3* v,float theta,float phi,float radius)
{
    float cos_theta,sin_theta,cos_phi,sin_phi;
    bSinCos(&sin_theta,&cos_theta,static_cast<unsigned short>(static_cast<int>(theta*65536.0f)/360));
    bSinCos(&sin_phi,&cos_phi,static_cast<unsigned short>(static_cast<int>(phi*65536.0f)/360));
    v->x=(sin_phi*cos_theta)*radius;
    v->y=(sin_phi*sin_theta)*radius;
    v->z=cos_phi*radius;
}

// PC 004FC3C0..004FC43E; PS2 CartesianToSpherical__FP8bVector3fff.
void CartesianToSpherical(bVector3* v,float x,float y,float z)
{
    float result=static_cast<float>(std::sqrt((x*x+y*y)+z*z));
    float t=static_cast<float>(bATan(x,y));
    float p=static_cast<float>(static_cast<unsigned short>(0x4000u-bASin(z/result)));
    v->x=t;
    v->y=p;
    v->z=result;
}

// PC 004FC6C0..004FC6D0; PS2 elResetLightContext__FP20eDynamicLightContext.
void elResetLightContext(eDynamicLightContext* light_context)
{
    std::memset(light_context,0,304);
}

// PC 004FC780..004FC7AC; PS2 eGetNextLightFlareInPool__FUi.
eLightFlare* eGetNextLightFlareInPool(unsigned int XcludeViewIDs)
{
    if (ActivePoolIndex==50) return 0;
    PoolOfFlaresXcludeView[ActivePoolIndex]=XcludeViewIDs;
    eLightFlare* light=&PoolLightFlareList[ActivePoolIndex];
    ++ActivePoolIndex;
    return light;
}

// PC 004FC7B0..004FC7F5; PS2 eInitLightFlarePool__Fv.
void eInitLightFlarePool()
{
    static int done=0;
    if (done) return;
    done=1;
    for (int i=0;i<50;)
    {
        eLightFlare* flare=&PoolLightFlareList[i++];
        flare->Flags=0;
        flare->DirectionX=0.0f;
        flare->DirectionY=0.0f;
        flare->DirectionZ=-1.0f;
        flare->ReflectPosZ=999.0f;
    }
}

// PC 004FC800..004FC8BA; PS2 eResestLightFlarePool__Fv.
void eResestLightFlarePool()
{
    static float time[3]={0.0f,0.0f,0.0f};
    time[0] += WorldTimeElapsed;
    time[1] += WorldTimeElapsed;
    time[2] += WorldTimeElapsed;
    if (time[0]>0.5f) { time[0]=0.0f; blink[0]=~blink[0]; }
    if (time[1]>0.4f) { time[1]=0.0f; blink[1]=~blink[1]; }
    ActivePoolIndex=0;
    if (time[2]>0.45f) { time[2]=0.0f; blink[2]=~blink[2]; }
}

// PC 004FC940..004FC98A; PS2 RestoreShaperRig__FP15eShaperLightRigUiT0.
void RestoreShaperRig(eShaperLightRig* rig,unsigned int slot,eShaperLightRig* backup)
{
    rig->Lights[slot].CameraSpace=backup->Lights[slot].CameraSpace;
    rig->Lights[slot].Red=backup->Lights[slot].Red;
    rig->Lights[slot].Green=backup->Lights[slot].Green;
    rig->Lights[slot].Blue=backup->Lights[slot].Blue;
    rig->Lights[slot].Scale=backup->Lights[slot].Scale;
    rig->Lights[slot].Theta=backup->Lights[slot].Theta;
    rig->Lights[slot].Phi=backup->Lights[slot].Phi;
}

// PC 004FC990..004FC9F3; PS2 AddQuickDynamicLight__FP15eShaperLightRigUiffffP8bVector3.
void AddQuickDynamicLight(eShaperLightRig* ShaperRigP,unsigned int slot,float r,float g,float b,float intensity,bVector3* position)
{
    // PC 004FC990. The override slots are 2 and 3. CarRender uses Lightslot=3.
    ShaperRigP->NumOverideSlots|=1u<<(slot-2u);
    float y=position->y,z=position->z;
    ShaperRigP->position.x=position->x;
    ShaperRigP->position.y=y;
    ShaperRigP->position.z=z;
    ShaperRigP->Lights[slot].Red=r;
    ShaperRigP->Lights[slot].Green=g;
    ShaperRigP->Lights[slot].CameraSpace=LIGHT_WORLD_POSITION;
    ShaperRigP->Lights[slot].Blue=b;
    ShaperRigP->Lights[slot].Scale=intensity;
}

// PC 004FCA00..004FCA05; PS2 BuildData__14eLightMaterial.
void eLightMaterial::BuildData()
{
    UpdatePlatInfo();
}

// PC 004FCA20..004FCA3B; PS2 elInit__Fv.
void elInit()
{
    std::memset(DefaultLightMaterial,0,168);
    elInitPlat();
    eInitLightFlarePool();
}

// PC 004FCA40..004FCA45; PS2 elClose__Fv.
void elClose()
{
    elClosePlat();
}

// R09 original light resource definitions.
// Exact PC initialized records. The original shared symbols are independently
// named in PS2, and RenderModel's paired branches prove the latter two bindings.
eShaperLightRig ShaperLightsDefault( //008F2AB0
    LIGHT_WORLD_SPACE,0,0,0,0,0,0,
    LIGHT_SUN_DIRECTION,0,0,1,1,1,0.20000000298023224f,
    LIGHT_OPPOSITE_SUN_DIRECTION,0,0,1,1,1,0.20000000298023224f,
    LIGHT_CAMERA_SPACE,0,0,0,0,0,0);
eShaperLightRig ShaperLightsCarsInGame( //008F2E70
    LIGHT_WORLD_SPACE,0,0,0,0,0,0,
    LIGHT_SUN_DIRECTION,0,350,0.8500000238418579f,0.8999999761581421f,1,0.8299999833106995f,
    LIGHT_SUN_DIRECTION,50,220,0.550000011920929f,0.6000000238418579f,1,0.4000000059604645f,
    LIGHT_SUN_DIRECTION,310,220,0.6499999761581421f,0.699999988079071f,1,0.44999998807907104f);
eShaperLightRig ShaperLightsCharacters( //008F2F10
    LIGHT_WORLD_SPACE,0,0,0,0,0,0,
    LIGHT_CAMERA_SPACE,122.9000015258789f,194,0.5f,0.5f,0.5f,0.5299999713897705f,
    LIGHT_CAMERA_SPACE,28,0,1,1,1,0.5899999737739563f,
    LIGHT_CAMERA_SPACE,0,0,0,0,0,0);

// PC 004FC2C0..004FC304; PS2 GetLoadedShaperLightRig__FUi.
eShaperLightRig* GetLoadedShaperLightRig(unsigned int name_hash)
{
    if (LoadedShaperLightRigs && NumberOfLoadedShaperLightRigs>0)
        for (int i=0;i<NumberOfLoadedShaperLightRigs;++i)
            if (LoadedShaperLightRigs[i].NameHash==name_hash) return &LoadedShaperLightRigs[i];
    return &ShaperLightsDefault;
}

// PC 004FC310..004FC311; PS2 SetSelectCarLighting__Fifi.
void SetSelectCarLighting(int,float,int)
{

}

// PC 004FCA50..004FCA51; PS2 elBeginFrame__Fv.
void elBeginFrame()
{

}

// PC 00502810..00502811; PS2 AdjustQuickDynamicLight__FP15eShaperLightRigP8bVector3.
void AdjustQuickDynamicLight(eShaperLightRig*,bVector3*)
{

}

#include "../world/VisibleSection.hpp"
// Complete original volume declarations shared with the event consumer.
#include "../world/EventManager.hpp"
// Original resource lists00C4DD14/38; LoaderLights' actual insertions bind
// native0091757C/00917574. Both use the real list sentinel initialization.
bTList<eLightFlarePackHeader> LightFlarePackList;
bTList<eLightPack> LightPackList;
extern eLightMaterial DefaultLightMaterialData;
// Original local declarations, FDR11 C518D8 and C518F0; PC field accesses.
struct eLightQuery
{
    eLight* Lights[24];
    float Influences[24];
    float AmbientR,AmbientG,AmbientB,LightScale;
};
struct QueryLightHelperInfo
{
    __declspec(align(16)) bVector4 ambient_colours[11];
    bVector4* root_ambient_colour;
    bVector4* current_ambient_colour;
    bVector4* ambient_sentinel;
    float total_ambient_influence,smallest_root_ambient_distance,total_light_influence;
    int light_hits;
};

// PC 00501A10..00501BE7; PS2 LoaderLights__FP6bChunk.
int LoaderLights(bChunk* bchunk)
{
    if (bchunk->ID==0x135200u)
    {
        eLightMaterial* material=reinterpret_cast<eLightMaterial*>(bchunk+1);
        if (material->Version==3)
        {
            material->CreatePlatInfo();
            material->UpdatePlatInfo();
            LightMaterialList.AddTail(material);
            if (material->NameHash==0x2C420D64u) DefaultLightMaterial=material;
        }
        return 1;
    }
    if (bchunk->ID==0x80135100u)
    {
        bChunk* chunk=bchunk+1;
        bChunk* last=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk)+bchunk->Size);
        eLightFlarePackHeader* pack=0;
        for (;chunk!=last;chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
        {
            if (chunk->ID==0x135101u)
            {
                pack=reinterpret_cast<eLightFlarePackHeader*>(chunk->GetAlignedData(16));
                if (!pack->EndianSwapped) pack->EndianSwapped=1;
                if (pack->Version!=3) pack=0;
                else
                {
                    pack->LightFlareList.HeadNode.Next=&pack->LightFlareList.HeadNode;
                    pack->LightFlareList.HeadNode.Prev=&pack->LightFlareList.HeadNode;
                }
            }
            else if (chunk->ID==0x135102u && pack)
            {
                eLightFlare* flares=reinterpret_cast<eLightFlare*>(chunk->GetAlignedData(16));
                for (unsigned int i=0;i<pack->NumLightFlares;++i) pack->LightFlareList.AddTail(flares+i);
            }
        }
        if (pack)
        {
            LightFlarePackList.AddTail(pack);
            TheVisibleSectionManager.AllocateUserInfo(pack->ScenerySectionNumber)->pLightFlarePack=pack;
        }
        return 1;
    }
    if (bchunk->ID==0x80135000u)
    {
        bChunk* chunk=bchunk+1;
        bChunk* last=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk)+bchunk->Size);
        eLightPack* pack=0;
        bool swapped=false;
        for (;chunk!=last;chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
        {
            if (chunk->ID==0x135001u)
            {
                pack=reinterpret_cast<eLightPack*>(chunk->GetAlignedData(16));
                swapped=!pack->EndianSwapped;
                if (!pack->EndianSwapped) pack->EndianSwapped=1;
                if (pack->Version!=4) return 1;
            }
            else if (chunk->ID==0x135002u)
            {
                vAABBTree* tree=reinterpret_cast<vAABBTree*>(chunk->GetAlignedData(16));
                pack->LightTree=tree;
                tree->NodeArray=reinterpret_cast<vAABB*>(tree+1);
                if (swapped) tree->SwapEndian();
            }
            else if (chunk->ID==0x135003u) pack->LightArray=reinterpret_cast<eLight*>(chunk->GetAlignedData(16));
        }
        if (pack)
        {
            LightPackList.AddTail(pack);
            TheVisibleSectionManager.AllocateUserInfo(pack->ScenerySectionNumber)->pLightPack=pack;
        }
        return 1;
    }
    return 0;
}

// PC 00501BF0..00501CF6; PS2 UnloaderLights__FP6bChunk.
int UnloaderLights(bChunk* bchunk)
{
    if (bchunk->ID==0x135200u)
    {
        eLightMaterial* material=reinterpret_cast<eLightMaterial*>(bchunk+1);
        if (material->Version==3)
        {
            material->Remove();
            if (material->NameHash==0x2C420D64u) DefaultLightMaterial=&DefaultLightMaterialData;
        }
        return 1;
    }
    if (bchunk->ID==0x80135100u)
    {
        bChunk* chunk=bchunk+1;
        bChunk* last=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk)+bchunk->Size);
        while (chunk!=last)
        {
            if (chunk->ID==0x135101u)
            {
                eLightFlarePackHeader* pack=reinterpret_cast<eLightFlarePackHeader*>(chunk->GetAlignedData(16));
                if (pack->Version!=3) return 1;
                pack->Remove();
                TheVisibleSectionManager.GetUserInfo(pack->ScenerySectionNumber)->pLightFlarePack=0;
                TheVisibleSectionManager.UnallocateUserInfo(pack->ScenerySectionNumber);
                return 1;
            }
            chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size);
        }
        return 1;
    }
    if (bchunk->ID==0x80135000u)
    {
        bChunk* chunk=bchunk+1;
        bChunk* last=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk)+bchunk->Size);
        if (chunk!=last)
        {
            // PC 00501CB0 does not advance this search on a non-header chunk.
            const unsigned int id=chunk->ID;
            while (id!=0x135001u) {}
            eLightPack* pack=reinterpret_cast<eLightPack*>(chunk->GetAlignedData(16));
            if (pack->Version!=4) return 1;
            pack->Remove();
            TheVisibleSectionManager.GetUserInfo(pack->ScenerySectionNumber)->pLightPack=0;
            TheVisibleSectionManager.UnallocateUserInfo(pack->ScenerySectionNumber);
        }
        return 1;
    }
    return 0;
}

// PC 004FC020..004FC258; PS2 QueryLightHelper__FP11eLightQueryP20QueryLightHelperInfoP6eLightfff.
#pragma inline_depth(0)
void QueryLightHelper(eLightQuery* query,QueryLightHelperInfo* info,eLight* light,float pos_x,float pos_y,float pos_z)
{
    if (light->State!=ELIGHT_STATE_ON) return;
    float dx=std::fabs(pos_x-light->PositionX);
    float dy=std::fabs(pos_y-light->PositionY);
    float dz=std::fabs(pos_z-light->PositionZ);
    float radius_squared=light->Size*light->Size;
    float distance_squared=(dz*dz+dy*dy)+dx*dx;
    if (!(distance_squared<radius_squared)) return;
    float start_squared=light->FarStart*light->FarStart;
    float influence=1.0f;
    if (distance_squared>start_squared)
        influence=1.0f-(distance_squared-start_squared)/(radius_squared-start_squared);
    if (light->Type==ELIGHT_AMBIENT)
    {
        float red=static_cast<float>(light->Colour&255u);
        float green=static_cast<float>((light->Colour>>8)&255u);
        float blue=static_cast<float>((light->Colour>>16)&255u);
        float alpha=light->Intensity;
        if (light->AttenuationType==ELIGHT_ATTENUATION_FAR)
        {
            if (info->current_ambient_colour>=info->ambient_sentinel) return;
            info->current_ambient_colour->x=red*influence;
            info->current_ambient_colour->y=green*influence;
            info->current_ambient_colour->z=blue*influence;
            info->current_ambient_colour->w=alpha*influence;
            if (influence>0.0f)
            {
                ++info->current_ambient_colour;
                info->total_ambient_influence+=influence;
            }
        }
        else
        {
            if (!(distance_squared<info->smallest_root_ambient_distance)) return;
            info->root_ambient_colour->x=red;
            info->root_ambient_colour->y=green;
            info->root_ambient_colour->z=blue;
            info->root_ambient_colour->w=alpha;
            info->smallest_root_ambient_distance=distance_squared;
        }
    }
    else if ((light->Type==ELIGHT_OMNI || light->Type==ELIGHT_FREE_SPOT) && info->light_hits<24)
    {
        query->Lights[info->light_hits]=light;
        query->Influences[info->light_hits]=influence;
        ++info->light_hits;
    }
}
#pragma inline_depth()

#include "eMath.hpp"
#include "../misc/GameFlow.hpp"
#include <cfloat>
// Original00C5153C; eAddDynamicLightPack501D09..501D1F binds0091C0EC.
#pragma bss_seg(push, ".bss$W09")
bTList<eDynamicLightPack> DynamicLightPackList;
#pragma bss_seg(pop)
bVector4* bNormalize(bVector4*,const bVector4*);
int elSetupLights(eDynamicLightContext*,eShaperLightRig*,bVector3*,bMatrix4*,bMatrix4*,eView*);

#include "Ecstasy.hpp"
#include "../camera/Camera.hpp"
#include "../../../pc/src/ecstasy/GraphicsTimeOfDay.hpp"

// Native00916008 is a zero-initialized32-bit rendering control cell. The
// existing descriptive PC spelling is retained; no PS2 name claim is made.
int elDisable;

// PC00502130..0050250A. Original elSetupLights own eLight.cpp procedure.
int elSetupLights(eDynamicLightContext* context,eShaperLightRig* rig,bVector3* position,
    bMatrix4* localWorld,bMatrix4* viewMatrix,eView* view)
{
    if(!context)return -1;
    bMatrix4* cameraMatrix=viewMatrix;
    if(view&&view->pCamera)cameraMatrix=view->pCamera->GetCameraMatrix();
    __declspec(align(16)) bMatrix4 inverseCamera;
    eInvertRotationMatrix(&inverseCamera,cameraMatrix);
    __declspec(align(16)) bVector4 directions[3],colours[3],normalized[3];
    for(int slot=0;slot<3;++slot) {
        const eShaperLight& light=rig->Lights[slot+1];
        bVector3* direction=reinterpret_cast<bVector3*>(&directions[slot]);
        switch(light.CameraSpace) {
        case LIGHT_WORLD_SPACE:
            SphericalToCartesian(direction,static_cast<float>(light.Theta+180.0f),static_cast<float>(90.0f-light.Phi),1.0f);
            break;
        case LIGHT_WORLD_POSITION:
            directions[slot].x=rig->position.x-position->x;
            directions[slot].y=rig->position.y-position->y;
            directions[slot].z=rig->position.z-position->z;
            break;
        case LIGHT_CAMERA_SPACE: {
            SphericalToCartesian(direction,static_cast<float>(light.Theta+180.0f),static_cast<float>(90.0f-light.Phi),1.0f);
            const float x=directions[slot].x;
            directions[slot].x=-directions[slot].y;
            directions[slot].y=-directions[slot].z;
            directions[slot].z=x;
            bVector4 transformed={directions[slot].x,directions[slot].y,directions[slot].z,0.0f};
            eMulVector(&transformed,&inverseCamera,&transformed);
            directions[slot].x=transformed.x;directions[slot].y=transformed.y;directions[slot].z=transformed.z;
            break;
        }
        case LIGHT_SUN_DIRECTION:
        case LIGHT_OPPOSITE_SUN_DIRECTION: {
            float x,y,z;
            if(light.CameraSpace==LIGHT_SUN_DIRECTION) {
                std::memcpy(&z,pcTimeOfDayState+0x188,sizeof(z));
                std::memcpy(&y,pcTimeOfDayState+0x184,sizeof(y));
                std::memcpy(&x,pcTimeOfDayState+0x180,sizeof(x));
            } else {
                std::memcpy(&z,pcTimeOfDayState+0x188,sizeof(z));z=-z;
                std::memcpy(&y,pcTimeOfDayState+0x184,sizeof(y));y=-y;
                std::memcpy(&x,pcTimeOfDayState+0x180,sizeof(x));x=-x;
            }
            bVector3 spherical;
            CartesianToSpherical(&spherical,x,y,z);
            const float theta=static_cast<unsigned short>(static_cast<int>(spherical.x))*0.0054931640625f;
            const float phi=static_cast<unsigned short>(static_cast<int>(spherical.y))*0.0054931640625f+90.0f;
            const float adjustedTheta=static_cast<float>(theta+light.Theta);
            const float adjustedPhi=static_cast<float>(phi+light.Phi);
            SphericalToCartesian(direction,static_cast<float>(adjustedTheta+180.0f),static_cast<float>(90.0f-adjustedPhi),1.0f);
            break;
        }
        default: break; // The native switch leaves unknown modes' direction words untouched.
        }
        colours[slot].w=0.0f;
        colours[slot].x=static_cast<float>(light.Scale*light.Red*255.0f);
        colours[slot].y=static_cast<float>(light.Scale*light.Green*255.0f);
        colours[slot].z=static_cast<float>(light.Scale*light.Blue*255.0f);
    }
    if(localWorld) {
        __declspec(align(16)) bMatrix4 inverseWorld;
        eInvertRotationMatrix(&inverseWorld,localWorld);
        for(int slot=0;slot<3;++slot)
            eMulVector(reinterpret_cast<bVector3*>(&directions[slot]),&inverseWorld,reinterpret_cast<const bVector3*>(&directions[slot]));
    }
    for(int slot=0;slot<3;++slot) {
        PcNormalizeVector3(reinterpret_cast<bVector3*>(&normalized[slot]),reinterpret_cast<const bVector3*>(&directions[slot]));
        colours[slot].x=static_cast<float>(colours[slot].x*0.003921568859368563f);
        colours[slot].y=static_cast<float>(colours[slot].y*0.003921568859368563f);
        colours[slot].z=static_cast<float>(colours[slot].z*0.003921568859368563f);
        colours[slot].w=static_cast<float>(colours[slot].w*0.003921568859368563f);
    }
    context->LocalDirectionMatrix.v0.x=normalized[0].x;
    context->LocalDirectionMatrix.v1.x=normalized[0].y;
    context->LocalDirectionMatrix.v2.x=normalized[0].z;
    context->LocalDirectionMatrix.v0.y=normalized[1].x;
    context->LocalDirectionMatrix.v1.y=normalized[1].y;
    context->LocalDirectionMatrix.v2.y=normalized[1].z;
    context->LocalDirectionMatrix.v0.z=normalized[2].x;
    context->LocalDirectionMatrix.v1.z=normalized[2].y;
    context->LocalDirectionMatrix.v2.z=normalized[2].z;
    context->LocalColourMatrix.v0.x=colours[0].x;context->LocalColourMatrix.v0.y=colours[0].y;context->LocalColourMatrix.v0.z=colours[0].z;
    context->LocalColourMatrix.v1.x=colours[1].x;context->LocalColourMatrix.v1.y=colours[1].y;context->LocalColourMatrix.v1.z=colours[1].z;
    context->LocalColourMatrix.v2.x=colours[2].x;context->LocalColourMatrix.v2.y=colours[2].y;context->LocalColourMatrix.v2.z=colours[2].z;
    return 1;
}

// PC 00501D00..00501D25; PS2 eAddDynamicLightPack__FP17eDynamicLightPack.
int eAddDynamicLightPack(eDynamicLightPack* dynamic_light_pack)
{
    if (!dynamic_light_pack) return 0;
    DynamicLightPackList.AddTail(dynamic_light_pack);
    return 1;
}

// PC 00501D30..00501D4B; PS2 eRemoveDynamicLightPack__FP17eDynamicLightPack.
int eRemoveDynamicLightPack(eDynamicLightPack* dynamic_light_pack)
{
    if (!dynamic_light_pack) return 0;
    dynamic_light_pack->Remove();
    return 1;
}

// PC 00501D50..00502028; PS2 QueryLightDatabase__FP11eLightQueryP8bVector3.
int QueryLightDatabase(eLightQuery* query,bVector3* position)
{
    query->Lights[0]=0;
    query->Influences[0]=0.0f;
    query->AmbientR=0.0f;
    query->AmbientG=0.0f;
    query->AmbientB=0.0f;
    query->LightScale=0.0f;
    const float x=position->x,y=position->y,z=position->z;
    QueryLightHelperInfo info;
    info.root_ambient_colour=&info.ambient_colours[0];
    info.current_ambient_colour=&info.ambient_colours[1];
    info.ambient_sentinel=&info.ambient_colours[11];
    info.total_ambient_influence=0.0f;
    info.smallest_root_ambient_distance=FLT_MAX;
    info.total_light_influence=0.0f;
    info.light_hits=0;
    info.ambient_colours[0].x=0.0f;
    info.ambient_colours[0].y=0.0f;
    info.ambient_colours[0].z=0.0f;
    info.ambient_colours[0].w=1.0f;
    for (bNode* node=LightPackList.HeadNode.Next;node!=&LightPackList.HeadNode;node=node->Next)
    {
        if (info.light_hits>=10 || info.current_ambient_colour>=info.ambient_sentinel) break;
        eLightPack* pack=static_cast<eLightPack*>(node);
        vAABB* leaf=pack->LightTree->QueryLeaf(x,y,z);
        if (leaf)
            for (int i=0;i<-leaf->NumChildren && info.light_hits<10;++i)
                QueryLightHelper(query,&info,&pack->LightArray[leaf->ChildrenIndicies[i]],x,y,z);
    }
    for (bNode* node=DynamicLightPackList.HeadNode.Next;node!=&DynamicLightPackList.HeadNode;node=node->Next)
    {
        eDynamicLightPack* pack=static_cast<eDynamicLightPack*>(node);
        if (pack->Enabled)
            for (bNode* light_node=pack->DynamicLightList.HeadNode.Next;
                 light_node && light_node!=&pack->DynamicLightList.HeadNode;light_node=light_node->Next)
                QueryLightHelper(query,&info,static_cast<eDynamicLight*>(light_node),x,y,z);
    }
    float root_scale=1.0f-info.total_ambient_influence;
    float ambient_scale=info.total_ambient_influence;
    if (info.total_ambient_influence>1.0f)
    {
        root_scale=0.0f;
        ambient_scale=1.0f/info.total_ambient_influence;
    }
    float red=info.root_ambient_colour->x*root_scale;
    float green=info.root_ambient_colour->y*root_scale;
    float blue=info.root_ambient_colour->z*root_scale;
    float alpha=info.root_ambient_colour->w*root_scale;
    for (bVector4* colour=&info.ambient_colours[1];colour<info.current_ambient_colour;++colour)
    {
        red+=colour->x*ambient_scale;
        green+=colour->y*ambient_scale;
        blue+=colour->z*ambient_scale;
        alpha+=colour->w*ambient_scale;
    }
    query->AmbientR=red;
    query->AmbientB=blue;
    query->AmbientG=green;
    query->LightScale=alpha;
    return info.light_hits;
}

// PC 00502030..0050212C; PS2 elRotateLightContext__FP20eDynamicLightContextT0P8bMatrix4.
void elRotateLightContext(eDynamicLightContext* new_light_context,eDynamicLightContext* light_context,bMatrix4* rotate_matrix)
{
    *new_light_context=*light_context;
    bMatrix4 inverse;
    eInvertRotationMatrix(&inverse,rotate_matrix);
    __declspec(align(16)) bVector4 directions[3];
    directions[0].x=light_context->LocalDirectionMatrix.v0.x;
    directions[0].y=light_context->LocalDirectionMatrix.v1.x;
    directions[0].z=light_context->LocalDirectionMatrix.v2.x;
    directions[1].x=light_context->LocalDirectionMatrix.v0.y;
    directions[1].y=light_context->LocalDirectionMatrix.v1.y;
    directions[1].z=light_context->LocalDirectionMatrix.v2.y;
    directions[2].x=light_context->LocalDirectionMatrix.v0.z;
    directions[2].y=light_context->LocalDirectionMatrix.v1.z;
    directions[2].z=light_context->LocalDirectionMatrix.v2.z;
    directions[0].w=0.0f;
    directions[1].w=0.0f;
    directions[2].w=0.0f;
    eMulVector(&directions[0],&inverse,&directions[0]);
    eMulVector(&directions[1],&inverse,&directions[1]);
    eMulVector(&directions[2],&inverse,&directions[2]);
    new_light_context->LocalDirectionMatrix.v0.x=directions[0].x;
    new_light_context->LocalDirectionMatrix.v1.x=directions[0].y;
    new_light_context->LocalDirectionMatrix.v2.x=directions[0].z;
    new_light_context->LocalDirectionMatrix.v0.y=directions[1].x;
    new_light_context->LocalDirectionMatrix.v1.y=directions[1].y;
    new_light_context->LocalDirectionMatrix.v2.y=directions[1].z;
    new_light_context->LocalDirectionMatrix.v0.z=directions[2].x;
    new_light_context->LocalDirectionMatrix.v1.z=directions[2].y;
    new_light_context->LocalDirectionMatrix.v2.z=directions[2].z;
}

// PC 004FC530..004FC6BE; PS2 elSetupEnvMap__FP20eDynamicLightContextP8bMatrix4T1P8bVector4.
int elSetupEnvMap(eDynamicLightContext* light_context,bMatrix4* local_world,bMatrix4* world_view,bVector4* camera_world_position)
{
    bMatrix4 inverse;
    eInvertRotationMatrix(&inverse,local_world);
    if (camera_world_position)
    {
        bVector4 local_eye;
        local_eye.x=camera_world_position->x-local_world->v3.x;
        local_eye.y=camera_world_position->y-local_world->v3.y;
        local_eye.z=camera_world_position->z-local_world->v3.z;
        local_eye.w=1.0f;
        eMulVector(&local_eye,&inverse,&local_eye);
        float limit=TheGameFlowManager.IsInFrontend()?8.0f:2.78f;
        float distance=std::sqrt(((local_eye.w*local_eye.w+local_eye.z*local_eye.z)+local_eye.y*local_eye.y)+local_eye.x*local_eye.x);
        if (distance<2.78f) distance=2.78f;
        else if (distance>limit) distance=limit;
        local_eye.w=0.0f;
        PcNormalizeVector4XYZ(&local_eye,&local_eye);
        light_context->LocalEyePosition.w=1.0f;
        light_context->LocalEyePosition.z=local_eye.z*distance;
        light_context->LocalEyePosition.x=local_eye.x*distance;
        light_context->LocalEyePosition.y=local_eye.y*distance;
    }
    if (world_view && camera_world_position)
    {
        eMulMatrix(&light_context->EnvMapMatrix,local_world,world_view);
        light_context->EnvMapMatrix.v0.w=0.0f;
        light_context->EnvMapMatrix.v1.w=0.0f;
        light_context->EnvMapMatrix.v2.w=0.0f;
        light_context->EnvMapMatrix.v3.x=light_context->LocalEyePosition.x;
        light_context->EnvMapMatrix.v3.y=light_context->LocalEyePosition.y;
        light_context->EnvMapMatrix.v3.z=light_context->LocalEyePosition.z;
        light_context->EnvMapMatrix.v3.w=0.0f;
    }
    return 1;
}

// PC 00502520..0050257D; PS2 elSetupLightContext__FP20eDynamicLightContextP15eShaperLightRigP8bMatrix4T2P8bVector4P5eView.
int elSetupLightContext(eDynamicLightContext* light_context,eShaperLightRig* shaper_lights,bMatrix4* local_world,bMatrix4* world_view,bVector4* camera_world_position,eView* view)
{
    if (!light_context || !local_world || !shaper_lights) return 0;
    elResetLightContext(light_context);
    elSetupEnvMap(light_context,local_world,world_view,camera_world_position);
    elSetupLights(light_context,shaper_lights,reinterpret_cast<bVector3*>(&local_world->v3),local_world,world_view,view);
    return 1;
}

// PC 00502580..005025B2; PS2 elCloneLightContext__FP20eDynamicLightContextP8bMatrix4T1P8bVector4P5eViewT0.
int elCloneLightContext(eDynamicLightContext* context,bMatrix4* local_world,bMatrix4* view_matrix,bVector4* eye,eView*,eDynamicLightContext* source)
{
    elRotateLightContext(context,source,local_world);
    elSetupEnvMap(context,local_world,view_matrix,eye);
    return 1;
}

#include "../generated/attribsys/classes/light_flares_cg.h"
extern eLightFlareParams SingleLightFlareParameters[22];
extern int LightFlareParametersNeedUpdating;

// PC00502640. Whole original consumer; generated getters without individual
// own definition scopes stay named declaration boundaries and add no credit.
void UpdateLightFlareParameters()
{
    if (!LightFlareParametersNeedUpdating || !Attrib::Database::IsInitialized()) return;
    LightFlareParametersNeedUpdating=0;
    const unsigned int keys[22]={
        0x356F692Au,0xA95AB5ADu,0xB60DAC69u,0xD364E8ACu,0x30EA58B4u,0x35CE359Cu,
        0xF51BF17Fu,0xDDE4B816u,0x44C51B58u,0x93007A08u,0x0299E454u,0x47CB2AD7u,
        0xE9FAF022u,0x4FF2B81Cu,0x96147A22u,0x37B7C081u,0x8412720Eu,0x1E7FDC6Eu,
        0x20FC956Eu,0xD06FC6BBu,0xBF79F943u,0x55EAA808u
    };
    for (int i=0;i<21;++i) {
        Attrib::Gen::light_flares_cg attributes(keys[i],0,0);
        const UMath::Vector4 colour=attributes.colour();
        SingleLightFlareParameters[i].MaxColour[0]=colour.x*255.0f;
        SingleLightFlareParameters[i].MaxColour[1]=colour.y*255.0f;
        SingleLightFlareParameters[i].MaxColour[2]=colour.z*255.0f;
        SingleLightFlareParameters[i].MaxColour[3]=colour.w*255.0f;
        SingleLightFlareParameters[i].MaxScale=attributes.Maxscale();
        SingleLightFlareParameters[i].MinScale=attributes.MinScale();
        SingleLightFlareParameters[i].MaxSize=attributes.MaxSize();
        SingleLightFlareParameters[i].MinSize=attributes.MinSize();
        SingleLightFlareParameters[i].Power=attributes.Power();
        SingleLightFlareParameters[i].ZBias=attributes.ZBias();
        SingleLightFlareParameters[i].TextureID=static_cast<eLightFlareTextures>(attributes.flare_texture());
    }
}


#include "../misc/GameFlow.hpp"
#include "../world/Rain.hpp"
extern int DrawLightFlares;
float GetSunIntensity(eView*);

void eRenderWorldLightFlares(eView* view, flareType type)
{
    if (!DrawLightFlares || !TheGameFlowManager.IsInGame()) return;
    DrivableScenerySection* scenery_section = TheVisibleSectionManager.FindDrivableSection(
        reinterpret_cast<const bVector2*>(view->GetCamera()->GetPosition()));
    if (!scenery_section) return;
    for (int i = 0; i < scenery_section->NumVisibleSections; ++i)
    {
        VisibleSectionUserInfo* user_info = TheVisibleSectionManager.GetUserInfo(scenery_section->GetVisibleSection(i));
        if (user_info)
        {
            eLightFlarePackHeader* pack = user_info->pLightFlarePack;
            if (pack && view->GetVisibleStateSB(&pack->BBoxMin, &pack->BBoxMax, 0) != EVISIBLESTATE_NOT)
            {
                for (eLightFlare* light_flare = pack->LightFlareList.GetHead();
                     light_flare != pack->LightFlareList.EndOfList(); light_flare = light_flare->GetNext())
                    eRenderLightFlare(view,light_flare,&eMathIdentityMatrix,1.0f,REF_NONE,type,0.0f,0,1.0f);
            }
        }
    }
}
void eRenderLightFlarePool(eView* view)
{
    bMatrix4* local_world = &eMathIdentityMatrix;
    const unsigned int vid = 1u << (view->GetID() & 31);
    for (int i = 0; i < ActivePoolIndex; ++i)
    {
        float IntensityScale = 1.0f;
        eLightFlare* light_flare = &PoolLightFlareList[i];
        if (light_flare->Type == 18 && blink[0] == 0) continue;
        int a = static_cast<int>(static_cast<long long>(light_flare->PositionX)) % 3;
        if (a < 0) a = -a;
        if (light_flare->Type == 17 && blink[a] == 0) continue;
        if (light_flare->Type == 19 && blink[2] == 0) continue;
        if (light_flare->Type == 21)
        {
            if (eViews[1].Precipitation)
                IntensityScale = 1.0f - eViews[1].Precipitation->GetCloudIntensity();
            if (AmIinATunnel(&eViews[1],1))
                IntensityScale = 0.0f;
        }
        if ((PoolOfFlaresXcludeView[i] & vid) == 0)
        {
            if (view->GetID() == 3 || (view->GetID() >= 18 && view->GetID() <= 23))
                eRenderLightFlare(view,light_flare,local_world,IntensityScale,REF_NONE,FLARE_ENV,0.0f,0,1.0f);
            else if (view->GetID() == 4)
                eRenderLightFlare(view,light_flare,local_world,IntensityScale,REF_FAST,FLARE_REFLECT,0.0f,0,1.0f);
            else
                eRenderLightFlare(view,light_flare,local_world,1.0f,REF_NONE,
                    view->GetID() == 1 ? FLARE_CAT_P1 : FLARE_CAT_P2,0.0f,0,1.0f);
        }
    }
}


// Exact PC records; original own eLight.cpp variable names00C53354..A8.
eShaperLightRig ShaperLightsBackRoom( //Native008F2B50; original00C53354.
    static_cast<ESHAPER_LIGHT_MODE>(0),0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,
    static_cast<ESHAPER_LIGHT_MODE>(0),90.0f,48.0f,1.0f,1.0f,0.949999988079071f,0.9800000190734863f,
    static_cast<ESHAPER_LIGHT_MODE>(0),134.0f,185.0f,0.8299999833106995f,0.8299999833106995f,1.0f,0.5f,
    static_cast<ESHAPER_LIGHT_MODE>(0),27.0f,175.0f,0.8299999833106995f,0.8299999833106995f,1.0f,0.3499999940395355f);
eShaperLightRig ShaperLightsCarLot( //Native008F2BF0; original00C53360.
    static_cast<ESHAPER_LIGHT_MODE>(0),0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,
    static_cast<ESHAPER_LIGHT_MODE>(0),-90.0f,48.0f,1.0f,1.0f,0.949999988079071f,0.9800000190734863f,
    static_cast<ESHAPER_LIGHT_MODE>(0),-134.0f,185.0f,0.8299999833106995f,0.8299999833106995f,1.0f,0.5f,
    static_cast<ESHAPER_LIGHT_MODE>(0),-27.0f,175.0f,0.8299999833106995f,0.8299999833106995f,1.0f,0.3499999940395355f);
eShaperLightRig ShaperLightsCShop( //Native008F2C90; original00C5336C.
    static_cast<ESHAPER_LIGHT_MODE>(0),0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,
    static_cast<ESHAPER_LIGHT_MODE>(0),90.0f,48.0f,1.0f,1.0f,0.949999988079071f,0.9800000190734863f,
    static_cast<ESHAPER_LIGHT_MODE>(0),134.0f,185.0f,0.8299999833106995f,0.8299999833106995f,1.0f,0.5f,
    static_cast<ESHAPER_LIGHT_MODE>(0),27.0f,175.0f,0.8299999833106995f,0.8299999833106995f,1.0f,0.3499999940395355f);
eShaperLightRig ShaperLightsQRace( //Native008F2D30; original00C53378.
    static_cast<ESHAPER_LIGHT_MODE>(0),0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,
    static_cast<ESHAPER_LIGHT_MODE>(0),90.0f,48.0f,1.0f,1.0f,0.949999988079071f,0.9800000190734863f,
    static_cast<ESHAPER_LIGHT_MODE>(0),134.0f,185.0f,0.8299999833106995f,0.8299999833106995f,1.0f,0.5f,
    static_cast<ESHAPER_LIGHT_MODE>(0),27.0f,175.0f,0.8299999833106995f,0.8299999833106995f,1.0f,0.3499999940395355f);
eShaperLightRig ShaperLightsSafehouse( //Native008F2DD0; original00C53384.
    static_cast<ESHAPER_LIGHT_MODE>(0),0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,
    static_cast<ESHAPER_LIGHT_MODE>(0),90.0f,48.0f,1.0f,1.0f,0.949999988079071f,0.9800000190734863f,
    static_cast<ESHAPER_LIGHT_MODE>(0),134.0f,185.0f,0.8299999833106995f,0.8299999833106995f,1.0f,0.5f,
    static_cast<ESHAPER_LIGHT_MODE>(0),27.0f,175.0f,0.8299999833106995f,0.8299999833106995f,1.0f,0.3499999940395355f);
eShaperLightRig ShaperLightsCharactersBackup( //Native008F2FB0; original00C533A8.
    static_cast<ESHAPER_LIGHT_MODE>(0),0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,
    static_cast<ESHAPER_LIGHT_MODE>(2),0.0f,0.0f,1.0f,1.0f,1.0f,1.0f,
    static_cast<ESHAPER_LIGHT_MODE>(1),30.100000381469727f,0.0f,1.0f,1.0f,1.0f,0.6299999952316284f,
    static_cast<ESHAPER_LIGHT_MODE>(1),0.0f,0.0f,0.0f,0.0f,0.0f,0.0f);

// Native initialized light resources and their original PS2 eLight.cpp symbols.
// Static storage and the real list sentinel participate in existing loader lifetime.
#pragma bss_seg(push, ".bss$W08")
bTList<eLightMaterial> LightMaterialList; //0091C170
#pragma bss_seg(pop)
eLightMaterial DefaultLightMaterialData; //00917408,168 bytes
#pragma data_seg(push, ".data$508")
eLightMaterial* DefaultLightMaterial=&DefaultLightMaterialData; //008F23E8
#pragma data_seg(pop)
#pragma bss_seg(".bss$163")
eShaperLightRig* LoadedShaperLightRigs; //0091600C
#pragma bss_seg()
#pragma bss_seg(".bss$164")
int NumberOfLoadedShaperLightRigs; //00916010
#pragma bss_seg()
#pragma data_seg(push, ".data$509")
unsigned int eLightFlareTextureNameHashes[3]={2288543087u,2295916706u,865402466u};
#pragma data_seg(pop)
#pragma bss_seg(".bss$231")
TextureInfo* eLightFlareTextureInfos[3]; //00915114
#pragma bss_seg()
#pragma data_seg(push, ".data$512")
eLightFlareParams BackupHeadlight={0.0f,64.0f,{100.0f,120.0f,170.0f,80.0f},1.4500000476837158f,0.800000011920929f,0.009999999776482582f,0.014999999664723873f,static_cast<eLightFlareTextures>(0)};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$513")
eLightFlareParams BackupBrakelight={20.0f,30.0f,{128.0f,25.0f,25.0f,110.0f},0.44999998807907104f,0.20000000298023224f,0.009999999776482582f,0.019999999552965164f,static_cast<eLightFlareTextures>(2)};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$514")
eLightFlareParams SingleLightFlareParameters[22]={
    {0.0f,64.0f,{100.0f,120.0f,170.0f,80.0f},1.4500000476837158f,0.800000011920929f,0.009999999776482582f,0.04800000041723251f,static_cast<eLightFlareTextures>(0)},
    {28.0f,28.0f,{100.0f,120.0f,140.0f,20.0f},3.0f,0.800000011920929f,0.009999999776482582f,0.014999999664723873f,static_cast<eLightFlareTextures>(1)},
    {20.0f,30.0f,{128.0f,25.0f,25.0f,120.0f},0.44999998807907104f,0.20000000298023224f,0.009999999776482582f,0.029999999329447746f,static_cast<eLightFlareTextures>(2)},
    {20.0f,30.0f,{128.0f,25.0f,25.0f,120.0f},0.44999998807907104f,0.20000000298023224f,0.009999999776482582f,0.029999999329447746f,static_cast<eLightFlareTextures>(2)},
    {20.0f,20.0f,{255.0f,255.0f,255.0f,128.0f},1.2000000476837158f,0.20000000298023224f,0.004999999888241291f,0.009999999776482582f,static_cast<eLightFlareTextures>(2)},
    {20.0f,20.0f,{128.0f,128.0f,128.0f,128.0f},1.0f,0.20000000298023224f,0.004999999888241291f,0.009999999776482582f,static_cast<eLightFlareTextures>(2)},
    {40.0f,50.0f,{100.0f,20.0f,20.0f,150.0f},1.0f,1.0f,0.019999999552965164f,0.03999999910593033f,static_cast<eLightFlareTextures>(0)},
    {40.0f,50.0f,{12.0f,12.0f,150.0f,180.0f},1.0f,1.0f,0.029999999329447746f,0.03999999910593033f,static_cast<eLightFlareTextures>(0)},
    {30.0f,40.0f,{100.0f,100.0f,100.0f,128.0f},1.0f,1.0f,0.009999999776482582f,0.019999999552965164f,static_cast<eLightFlareTextures>(0)},
    {40.0f,50.0f,{128.0f,0.0f,0.0f,150.0f},1.0f,1.0f,0.009999999776482582f,0.019999999552965164f,static_cast<eLightFlareTextures>(0)},
    {40.0f,50.0f,{0.0f,0.0f,128.0f,150.0f},1.0f,1.0f,0.009999999776482582f,0.019999999552965164f,static_cast<eLightFlareTextures>(0)},
    {30.0f,40.0f,{128.0f,128.0f,128.0f,128.0f},1.0f,1.0f,0.009999999776482582f,0.019999999552965164f,static_cast<eLightFlareTextures>(0)},
    {30.0f,30.0f,{110.0f,100.0f,75.0f,110.0f},1.0f,4.0f,0.0010000000474974513f,0.10000000149011612f,static_cast<eLightFlareTextures>(2)},
    {1.0f,4.0f,{100.0f,120.0f,140.0f,16.0f},1.0f,0.0f,0.0f,0.10000000149011612f,static_cast<eLightFlareTextures>(1)},
    {10.0f,10.0f,{110.0f,75.0f,0.0f,150.0f},1.0f,2.700000047683716f,0.0010000000474974513f,0.10000000149011612f,static_cast<eLightFlareTextures>(2)},
    {10.0f,10.0f,{110.0f,0.0f,0.0f,150.0f},1.0f,4.0f,0.0010000000474974513f,0.10000000149011612f,static_cast<eLightFlareTextures>(2)},
    {10.0f,10.0f,{0.0f,0.0f,120.0f,150.0f},1.0f,4.0f,0.0010000000474974513f,0.10000000149011612f,static_cast<eLightFlareTextures>(2)},
    {30.0f,30.0f,{110.0f,75.0f,0.0f,150.0f},1.0f,4.0f,0.0010000000474974513f,0.10000000149011612f,static_cast<eLightFlareTextures>(2)},
    {30.0f,30.0f,{110.0f,10.0f,0.0f,150.0f},1.0f,4.0f,0.0010000000474974513f,0.10000000149011612f,static_cast<eLightFlareTextures>(2)},
    {1.0f,10.0f,{0.0f,100.5f,20.0f,70.0f},1.0f,1.0f,0.07000000029802322f,0.07000000029802322f,static_cast<eLightFlareTextures>(2)},
    {1.0f,10.0f,{105.0f,26.5f,0.0f,70.0f},1.0f,1.0f,0.07000000029802322f,0.07000000029802322f,static_cast<eLightFlareTextures>(2)},
    {1.0f,20.0f,{255.0f,255.5f,255.0f,255.0f},1.0f,5.0f,0.800000011920929f,1.0f,static_cast<eLightFlareTextures>(1)}
};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$515")
int LightFlareParametersNeedUpdating=1; //008F2860
#pragma data_seg(pop)
#pragma data_seg(push, ".data$516")
eLightFlareParams* LightFlareParameterIndicies[22][2]={
    {&SingleLightFlareParameters[0],&SingleLightFlareParameters[1]},
    {&SingleLightFlareParameters[2],0},
    {&SingleLightFlareParameters[3],0},
    {&SingleLightFlareParameters[4],0},
    {&SingleLightFlareParameters[5],0},
    {&SingleLightFlareParameters[6],0},
    {&SingleLightFlareParameters[7],0},
    {&SingleLightFlareParameters[8],0},
    {&SingleLightFlareParameters[0],&SingleLightFlareParameters[1]},
    {&SingleLightFlareParameters[0],&SingleLightFlareParameters[1]},
    {&SingleLightFlareParameters[9],0},
    {&SingleLightFlareParameters[10],0},
    {&SingleLightFlareParameters[11],0},
    {&SingleLightFlareParameters[12],0},
    {&SingleLightFlareParameters[14],0},
    {&SingleLightFlareParameters[15],0},
    {&SingleLightFlareParameters[16],0},
    {&SingleLightFlareParameters[17],0},
    {&SingleLightFlareParameters[18],0},
    {&SingleLightFlareParameters[19],0},
    {&SingleLightFlareParameters[20],0},
    {&SingleLightFlareParameters[21],0}
};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$510")
int DrawLightFlares=1; //008F2918
#pragma data_seg(pop)
float LightFlareEnvmapExpandSize=2.0f; //008F291C
float FlareSweep=240.0f; //008F2920
float RainInTheHeadlights=0.9599999785423279f; //008F2924
#pragma bss_seg(".bss$518")
eLightFlare PoolLightFlareList[50]; //00916A78
#pragma bss_seg()
#pragma bss_seg(".bss$453")
unsigned int PoolOfFlaresXcludeView[50]; //00915AA8
#pragma bss_seg()
#pragma bss_seg(".bss$166")
int ActivePoolIndex; //00916018
#pragma bss_seg()
#pragma bss_seg(".bss$355")
int blink[4]; //0091601C
#pragma bss_seg()
static_assert(sizeof(eLightMaterial)==168,"Complete native material storage");
static_assert(sizeof(eLightFlareParams)==44,"Native flare parameter stride");
static_assert(sizeof(eLightFlare)==48,"Native flare pool stride");


// Original PS2 globals00C4DD80/8C/98; paired PS2 accesses1FA928/34/48 and
// PC5053BA..5053CE establish the same reflection interpolation and defaults.
float reflectionStretch=10.0f,MINreflectionStretch=1.2000000476837158f,MAXreflectionStretch=10.0f;
// Own FlareRot00C588E0/ELF005EBA54; PS2 SWC1 at001FB0E0 corresponds to
// the PC00505BBB store of screen-position/width*FlareSweep, not uint16 LFangle.
float FlareRot;
// Native mutable intensity scratch0091599C; original identifier is unproved.
float LightFlareIntensityScale;
#include "eMath.hpp"
#include "../world/WCollisionMgr.h"
#include <new>

int eRenderLightFlare(eView* view,eLightFlare* light_flare,bMatrix4* local_world,
    float intensity_scale,eLightReflexionType ReflexionAction,flareType destinationType,
    float RefelectionOverride,unsigned int ColourOverRide,float sizescale)
{
    if (!DrawLightFlares) return 0;
    if (destinationType==FLARE_REFLECT)
    {
        const float dampness=view->Precipitation ? view->Precipitation->GetRoadDampness() : 0.0f;
        reflectionStretch=(MAXreflectionStretch-MINreflectionStretch)*dampness+MINreflectionStretch;
    }
    Camera* camera=view->GetCamera();
    if (!light_flare || !local_world || !camera) return 0;
    const int flare_type=static_cast<signed char>(light_flare->Type);
    const int flare_flags=static_cast<signed char>(light_flare->Flags);
    if (RefelectionOverride!=0.0f)
    {
        bVector3 position(light_flare->PositionX, light_flare->PositionY, light_flare->PositionZ, 0.0f);
        eMulVector(&position,local_world,&position);
        light_flare->ReflectPosZ=RefelectionOverride-(position.z-RefelectionOverride);
    }
    else if (light_flare->ReflectPosZ==999.0f || ReflexionAction==REF_TOPO)
    {
        bVector3 position(light_flare->PositionX, light_flare->PositionY, light_flare->PositionZ, 0.0f);
        eMulVector(&position,local_world,&position);
        const UMath::Vector3 usPoint={-position.y,position.z,position.x};
        if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING)
        {
            float height;
            WCollisionMgr collision(0,3);
            collision.GetWorldHeightAtPointRigorous(usPoint,height,0);
            light_flare->ReflectPosZ=height-(position.z-height);
        }
        else light_flare->ReflectPosZ=position.z;
    }
    const bVector3 flare_position(light_flare->PositionX, light_flare->PositionY, light_flare->PositionZ, 0.0f);
    bMatrix4 flocal_world;
    PcCopyMatrix4(&flocal_world,local_world);
    bVector3 world_position,flare_direction;
    if (destinationType==FLARE_REFLECT || destinationType==FLARE_ENV)
    {
        if (destinationType==FLARE_REFLECT &&
            (light_flare->ReflectPosZ==999.0f || light_flare->ReflectPosZ==9999.0f)) return 0;
        bMulMatrix(&world_position,&flocal_world,&flare_position);
        if (destinationType==FLARE_REFLECT) world_position.z=light_flare->ReflectPosZ;
        const float expandSize=destinationType==FLARE_REFLECT?reflectionStretch:LightFlareEnvmapExpandSize;
        bVector3 aabb_min,aabb_max;
        bInitializeBoundingBox(&aabb_min,&aabb_max,&world_position);
        bExpandBoundingBox(&aabb_min,&aabb_max,&world_position,expandSize);
        if (view->GetVisibleStateSB(&aabb_min,&aabb_max,0)==EVISIBLESTATE_NOT) return 0;
        flare_direction.x=light_flare->DirectionX;
        flare_direction.y=light_flare->DirectionY;
        flare_direction.z=destinationType==FLARE_REFLECT?-light_flare->DirectionZ:light_flare->DirectionZ;
    }
    else
    {
        if ((destinationType==FLARE_CAT_P1 || destinationType==FLARE_CAT_P2) &&
            flare_type!=17 && flare_type!=18 && flare_type!=20 && flare_type!=19)
        {
            CameraMover* cameraMover=view->GetCameraMover();
            CameraAnchor* cameraAnchor=cameraMover?cameraMover->GetAnchor():0;
            if (cameraAnchor)
            {
                bVector3 catVect=*light_flare->GetPosition()-*cameraAnchor->GetGeometryPosition();
                PcNormalizeVector3(&catVect,&catVect);
                const bVector3& forward=*cameraAnchor->GetForwardVector();
                const float facing=catVect.y*forward.y+catVect.z*forward.z+catVect.x*forward.x;
                if (facing<RainInTheHeadlights) return 0;
                intensity_scale=(facing-RainInTheHeadlights)/(1.0f-RainInTheHeadlights);
            }
        }
        bMulMatrix(&world_position,&flocal_world,&flare_position);
        if (view->GetVisibleStateSB(&world_position,0)==EVISIBLESTATE_NOT) return 0;
        flare_direction.x=light_flare->DirectionX;
        flare_direction.y=light_flare->DirectionY;
        flare_direction.z=light_flare->DirectionZ;
    }
    bVector3 normal_view_dir=*camera->GetPosition()-world_position;
    const float distance=normal_view_dir.z*normal_view_dir.z+
        normal_view_dir.y*normal_view_dir.y+normal_view_dir.x*normal_view_dir.x;
    const float FlareFalloffDist=destinationType==FLARE_ENV?3900.0f:32000.0f;
    const float FlareCutoffDist=destinationType==FLARE_ENV?4000.0f:40000.0f;
    if (distance>FlareCutoffDist) return 0;
    float falloff_scale=1.0f;
    if (distance>FlareFalloffDist)
        falloff_scale=1.0f-(distance-FlareFalloffDist)/(FlareCutoffDist-FlareFalloffDist);
    PcNormalizeVector3(&normal_view_dir,&normal_view_dir);
    bMatrix4 tempM;
    PcCopyMatrix4(&tempM,local_world);
    { const bVector4 row = {0,0,0,0}; tempM.v3 = row; }
    bVector3 world_direction;
    bMulMatrix(&world_direction,&tempM,&flare_direction);
    float dot=world_direction.z*normal_view_dir.z+world_direction.y*normal_view_dir.y+
              world_direction.x*normal_view_dir.x;
    if (flare_flags&1) dot=std::fabs(dot);
    else if (dot<0.0f) dot=0.0f;
    const bMatrix4& cameraMatrix=*camera->GetCameraMatrix();
    bVector3 basis_x(cameraMatrix.v0.x, cameraMatrix.v1.x, cameraMatrix.v2.x, 0.0f);
    bVector3 basis_y(cameraMatrix.v0.y, cameraMatrix.v1.y, cameraMatrix.v2.y, 0.0f);
    bVector3 basis_z(cameraMatrix.v0.z, cameraMatrix.v1.z, cameraMatrix.v2.z, 0.0f);
    bMatrix4 fworld_view;
    PcCopyMatrix4(&fworld_view,&cameraMatrix);
    bVector3 view_position;
    bMulMatrix(&view_position,&fworld_view,&world_position);
    float scale_amount=view_position.z/view->H;
    const bVector3 tworld_position=world_position;
    const bVector3 tnormal_cam_dir=normal_view_dir;
    for (int layer=0;layer<2;++layer)
    {
        eLightFlareParams* flare_params=LightFlareParameterIndicies[flare_type][layer];
        if (!flare_params) continue;
        TextureInfo* texture=destinationType==FLARE_REFLECT ?
            GetTextureInfo(0x3394FE62u,0,0):eLightFlareTextureInfos[flare_params->TextureID];
        if (!texture) continue;
        LightFlareIntensityScale=intensity_scale;
        if (flare_flags&4)
        {
            LightFlareIntensityScale=static_cast<float>(std::pow(static_cast<double>(dot),
                static_cast<double>(flare_params->Power))*intensity_scale);
            if (LightFlareIntensityScale>1.0f) LightFlareIntensityScale=1.0f;
        }
        float flare_size=(flare_params->MaxSize-flare_params->MinSize)*LightFlareIntensityScale+
            flare_params->MinSize;
        if (flare_size<=0.0f) continue;
        bVector3 centre;
        PcScaleAddVector3(&centre,&tworld_position,&tnormal_cam_dir,flare_params->ZBias);
        if (scale_amount<flare_params->MinScale) scale_amount=flare_params->MinScale;
        if (scale_amount>flare_params->MaxScale) scale_amount=flare_params->MaxScale;
        flare_size=flare_size*scale_amount*sizescale;
        ePoly poly;
        const float fr=LightFlareIntensityScale*flare_params->MaxColour[0];
        const float fg=LightFlareIntensityScale*flare_params->MaxColour[1];
        const float fb=LightFlareIntensityScale*flare_params->MaxColour[2];
        float fa=LightFlareIntensityScale*flare_params->MaxColour[3]*falloff_scale*2.0f;
        if (fa>255.0f) fa=255.0f;
        if (destinationType==FLARE_NORM)
        {
            PcNormalizeVector3(&basis_z,&basis_z);
            bVector3 position2d;
            view->GetScreenPosition(&position2d,&tworld_position);
            FlareRot=position2d.x/view->GetPixelWidth()*FlareSweep;
            const int angle=static_cast<int>(FlareRot*65536.0f)/360;
            bMatrix4 RMat;
            eCreateAxisRotationMatrix(&RMat,basis_z,static_cast<unsigned short>(angle));
            eMulVector(&basis_x,&RMat,&basis_x);
            eMulVector(&basis_y,&RMat,&basis_y);
        }
        basis_x*=flare_size;
        basis_y*=flare_size;
        if (destinationType==FLARE_REFLECT)
            basis_y*=light_flare->PositionZ-light_flare->ReflectPosZ<4.0f ?
                reflectionStretch*0.5f:reflectionStretch;
        unsigned int abgr=static_cast<unsigned int>(static_cast<long long>(fa));
        if (ColourOverRide) abgr=(abgr<<24)|ColourOverRide;
        else
        {
            abgr=(abgr<<8)|static_cast<unsigned int>(static_cast<long long>(fb));
            abgr=(abgr<<8)|static_cast<unsigned int>(static_cast<long long>(fg));
            abgr=(abgr<<8)|static_cast<unsigned int>(static_cast<long long>(fr));
        }
        for (unsigned idx=0;idx<sizeof(poly.Colours)/sizeof(poly.Colours[0]);++idx) std::memcpy(poly.Colours[idx],&abgr,sizeof(abgr));
        poly.Vertices[0]=centre+(-basis_x-basis_y);
        poly.Vertices[1]=centre+(basis_x-basis_y);
        poly.Vertices[2]=centre+(basis_x+basis_y);
        poly.Vertices[3]=centre+(-basis_x+basis_y);
        view->Render(&poly,texture,&eMathIdentityMatrix,0,0.0f);
    }
    return 1;
}

bChunkLoader bChunkLoaderLightMaterial(0x00135200u, LoaderLights, UnloaderLights);
bChunkLoader bChunkLoaderLightFlares(0x80135100u, LoaderLights, UnloaderLights);
bChunkLoader bChunkLoaderLights(0x80135000u, LoaderLights, UnloaderLights);

#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/Texture.hpp"
#include "../camera/Camera.hpp"
#include "../../bware/inc/bChunk.hpp"
#include "../../bware/inc/bware.hpp"
#include "Rain.hpp"
#include "../ecstasy/eLight.hpp"
#include <cmath>
#include <cstring>

#include "SunTypes.hpp"

#pragma bss_seg(push, ".bss$715")
SunChunkInfo* SunInfoTable; // PC0091604C
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$716")
int NumSunInfo; // PC00916050
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$717")
SunChunkInfo* SunInfo; // PC00916054
#pragma bss_seg(pop)
TextureInfo* SunTextures[5]; // PC00915A18
#pragma bss_seg(push, ".bss$721")
bVector3 SunPosition; // PC009175A0
#pragma bss_seg(pop)
// Original enum from TimeOfDay.cpp, PS2 FDR31 0198D628.
enum eTimeOfDay { eTOD_ERROR=-1,eTOD_MIDDAY=0,eTOD_SUNSET=1,eTOD_NUM_TIMES_OF_DAY=2 };
eTimeOfDay GetCurrentTimeOfDay();
void SetCurrentSunInfo(unsigned int);
extern eView eViews[];
// Registered temporary identity of the PC-only runtime-state pointer9B392C.
// Its class and original name are unproved; no synthetic object layout is used.
extern unsigned char* pcTimeOfDayState;

// PC004FD370..004FD42F; original own procedure00C6D91C.
// Last matching entry wins. A missing match returns before updating the
// world light direction, while a bad version normalizes the cleared vector.
void SetCurrentSunInfo(unsigned int hash)
{
    SunInfo=0;
    if (hash)
        for (int index=0;index<NumSunInfo;++index)
            if (SunInfoTable[index].NameHash==hash) SunInfo=&SunInfoTable[index];
    if (!SunInfo)
    {
        SunPosition.x=0.0f;
        SunPosition.y=0.0f;
        SunPosition.z=0.0f;
        return;
    }
    if (SunInfo->Version!=2)
    {
        SunInfo=0;
        SunPosition.x=0.0f;
        SunPosition.y=0.0f;
        SunPosition.z=0.0f;
    }
    else
    {
        SunPosition.x=SunInfo->PositionX;
        SunPosition.y=SunInfo->PositionY;
        SunPosition.z=SunInfo->PositionZ;
    }
    PcNormalizeVector3(reinterpret_cast<bVector3*>(WorldLightDirectionVector),&SunPosition);
    WorldLightDirectionVector[3]=0.0f;
}

// PC00503830. The PC adds two flares and keeps different x87 rounding stages
// for X, Y and Z. The original source locals retain their verified names.
void RenderSunAsFlare()
{
    SunChunkInfo* pc_sun_info=SunInfo;
    if (!pc_sun_info) return;
    bVector3 ToSun;
    std::memcpy(&ToSun,pcTimeOfDayState+0x170,12);
    bVector3 CamPos;
    std::memcpy(&CamPos,eViews[1].GetCamera()->GetPosition(),12);
    float pc_recipdistance2sun_extended=1.0f/std::sqrt(
        (static_cast<float>(ToSun.z)*ToSun.z+
         static_cast<float>(ToSun.y)*ToSun.y)+
         static_cast<float>(ToSun.x)*ToSun.x);
    float recipdistance2sun=static_cast<float>(pc_recipdistance2sun_extended);
    ToSun.x=static_cast<float>(static_cast<float>(ToSun.x)*pc_recipdistance2sun_extended);
    ToSun.x=static_cast<float>(static_cast<float>(ToSun.x)*40.0f);
    ToSun.y=static_cast<float>((static_cast<float>(ToSun.y)*recipdistance2sun)*40.0f);
    float pc_position_z=(static_cast<float>(ToSun.z)*recipdistance2sun)*40.0f+CamPos.z;
    bVector3 position3d;
    position3d.x=static_cast<float>(static_cast<float>(ToSun.x)+CamPos.x);
    position3d.y=static_cast<float>(static_cast<float>(ToSun.y)+CamPos.y);
    eLightFlare* light_flare=eGetNextLightFlareInPool(0x000000feu);
    if (light_flare)
    {
        light_flare->PositionZ=static_cast<float>(pc_position_z);
        light_flare->PositionX=position3d.x;
        light_flare->Flags=2;
        light_flare->PositionY=position3d.y;
        light_flare->Type=21;
    }

    ToSun.x=pc_sun_info->PositionX;
    ToSun.y=pc_sun_info->PositionY;
    ToSun.z=pc_sun_info->PositionZ;
    ToSun.x=static_cast<float>(static_cast<float>(ToSun.x)*recipdistance2sun);
    ToSun.x=static_cast<float>(static_cast<float>(ToSun.x)*60.0f);
    ToSun.y=static_cast<float>((static_cast<float>(ToSun.y)*recipdistance2sun)*60.0f);
    pc_position_z=(static_cast<float>(ToSun.z)*recipdistance2sun)*60.0f+CamPos.z;
    position3d.x=static_cast<float>(static_cast<float>(ToSun.x)+CamPos.x);
    position3d.y=static_cast<float>(static_cast<float>(ToSun.y)+CamPos.y);
    light_flare=eGetNextLightFlareInPool(0x00fc00f6u);
    if (light_flare)
    {
        light_flare->PositionZ=static_cast<float>(pc_position_z);
        light_flare->Flags=2;
        light_flare->PositionX=position3d.x;
        light_flare->PositionY=position3d.y;
        light_flare->Type=21;
    }
}

// PC004FD330..004FD36F; PS2 LoaderSun__FP6bChunk.
int LoaderSun(bChunk* chunk)
{
    if (chunk->ID!=0x34202u) return 0;
    SunInfoTable=reinterpret_cast<SunChunkInfo*>(chunk->GetAlignedData(16));
    const unsigned int bytes=static_cast<unsigned int>(chunk->GetAlignedSize(16));
    NumSunInfo=static_cast<int>(bytes/sizeof(SunChunkInfo));
    return 1;
}

// PC004FD430..004FD464; PS2 SetCurrentSunInfo__Fv.
void SetCurrentSunInfo()
{
    unsigned int hash=bStringHash("MIDDAY");
    if (GetCurrentTimeOfDay()==eTOD_SUNSET) hash=bStringHash("SUNSET");
    SetCurrentSunInfo(hash);
}

// PC004FD470..004FD490; PS2 UnloaderSun__FP6bChunk.
int UnloaderSun(bChunk* chunk)
{
    if (chunk->ID!=0x34202u) return 0;
    SunInfoTable=0;
    NumSunInfo=0;
    return 1;
}

// PC00503790..00503823; PS2 SunTrackLoader__Fv.
void SunTrackLoader()
{
    SetCurrentSunInfo();
    SunTextures[0]=GetTextureInfo(0x47BEB4B6u,1,0);
    SunTextures[1]=GetTextureInfo(0xD4D26C59u,1,0);
    SunTextures[2]=GetTextureInfo(0x1744B82Du,1,0);
    SunTextures[3]=GetTextureInfo(0xAD3C5239u,1,0);
    SunTextures[4]=GetTextureInfo(0xD4D80A65u,1,0);
}

// PC004FD490..004FD4AC; PS2 SunTrackUnloader__Fv.
void SunTrackUnloader()
{
    SunTextures[0]=0;SunTextures[1]=0;SunTextures[2]=0;
    SunTextures[3]=0;SunTextures[4]=0;
}

// PC004FD4B0..004FD4EE; PS2 GetSunIntensity__FP5eView.
// eView tail ABI is still explicitly partial; all named operations are present.
float GetSunIntensity(eView* view)
{
    float amount=1.0f;
    if (view->Precipitation) amount=1.0f-view->Precipitation->GetCloudIntensity();
    if (AmIinATunnel(view,1)) return 0.0f;
    return amount;
}

// PC004FD4F0..004FD573; PS2 GetSunPos__FP5eViewPfT1T1.
void GetSunPos(eView* view,float* x,float* y,float* z)
{
    if (!SunInfo) return;
    if (view)
    {
        const bVector3& cameraPosition=*view->GetCamera()->GetPosition();
        __declspec(align(16)) bVector3 position;
        position.x=cameraPosition.x;
        position.y=cameraPosition.y;
        position.z=cameraPosition.z;
        *x=SunInfo->PositionX+position.x;
        *y=SunInfo->PositionY+position.y;
        *z=SunInfo->PositionZ+position.z;
    }
    else
    {
        *x=SunInfo->PositionX;
        *y=SunInfo->PositionY;
        *z=SunInfo->PositionZ;
    }
}

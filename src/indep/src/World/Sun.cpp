#include "../Identifiers/RenderingFlags.hpp"
#include "../Identifiers/Gameplay.hpp"
#include "../Identifiers/Resources.hpp"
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
SunChunkInfo* SunInfoTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$716")
int NumSunInfo;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$717")
SunChunkInfo* SunInfo;
#pragma bss_seg(pop)
TextureInfo* SunTextures[5];
#pragma bss_seg(push, ".bss$721")
bVector3 SunPosition;
#pragma bss_seg(pop)

enum eTimeOfDay { eTOD_ERROR=-1,eTOD_MIDDAY=0,eTOD_SUNSET=1,eTOD_NUM_TIMES_OF_DAY=2 };
eTimeOfDay GetCurrentTimeOfDay();
void SetCurrentSunInfo(unsigned int name_hash);
extern eView eViews[];

extern unsigned char* pcTimeOfDayState;

void SetCurrentSunInfo(unsigned int name_hash)
{
    SunInfo=0;
    if (name_hash)
        for (int index=0;index<NumSunInfo;++index)
            if (SunInfoTable[index].NameHash==name_hash) SunInfo=&SunInfoTable[index];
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

void RenderSunAsFlare()
{
    SunChunkInfo* pc_sun_info=SunInfo;
    if (!pc_sun_info) return;
    bVector3 ToSun;
    std::memcpy(&ToSun,pcTimeOfDayState+TIME_OF_DAY_OFFSET_SUN_STATE,12);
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
    eLightFlare* light_flare=eGetNextLightFlareInPool(WORLD_VISUAL_KEY_SUN_FLARE);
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
    light_flare=eGetNextLightFlareInPool(WORLD_VISUAL_KEY_SUN_SECONDARY_FLARE);
    if (light_flare)
    {
        light_flare->PositionZ=static_cast<float>(pc_position_z);
        light_flare->Flags=2;
        light_flare->PositionX=position3d.x;
        light_flare->PositionY=position3d.y;
        light_flare->Type=21;
    }
}

int LoaderSun(bChunk* chunk)
{
    if (chunk->ID!=WORLD_CHUNK_SUN_INFO) return 0;
    SunInfoTable=reinterpret_cast<SunChunkInfo*>(chunk->GetAlignedData(16));
    const unsigned int bytes=static_cast<unsigned int>(chunk->GetAlignedSize(16));
    NumSunInfo=static_cast<int>(bytes/sizeof(SunChunkInfo));
    return 1;
}

void SetCurrentSunInfo()
{
    unsigned int hash=bStringHash("MIDDAY");
    if (GetCurrentTimeOfDay()==eTOD_SUNSET) hash=bStringHash("SUNSET");
    SetCurrentSunInfo(hash);
}

int UnloaderSun(bChunk* chunk)
{
    if (chunk->ID!=WORLD_CHUNK_SUN_INFO) return 0;
    SunInfoTable=0;
    NumSunInfo=0;
    return 1;
}

void SunTrackLoader()
{
    SetCurrentSunInfo();
    SunTextures[0]=GetTextureInfo(WORLD_VISUAL_KEY_SUN_CENTER,1,0);
    SunTextures[1]=GetTextureInfo(WORLD_VISUAL_KEY_SUN_HALO,1,0);
    SunTextures[2]=GetTextureInfo(WORLD_VISUAL_KEY_SUN_MAJOR_RAYS,1,0);
    SunTextures[3]=GetTextureInfo(WORLD_VISUAL_KEY_SUN_MINOR_RAYS,1,0);
    SunTextures[4]=GetTextureInfo(WORLD_VISUAL_KEY_SUN_RING,1,0);
}

void SunTrackUnloader()
{
    SunTextures[0]=0;SunTextures[1]=0;SunTextures[2]=0;
    SunTextures[3]=0;SunTextures[4]=0;
}

float GetSunIntensity(eView* view)
{
    float amount=1.0f;
    if (view->Precipitation) amount=1.0f-view->Precipitation->GetCloudIntensity();
    if (AmIinATunnel(view,1)) return 0.0f;
    return amount;
}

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

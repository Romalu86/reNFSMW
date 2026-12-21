#include "ScreenEffects.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "Rain.hpp"
#include "../misc/GameFlow.hpp"
#include "../camera/CameraMover.hpp"
#include "TrackPath.hpp"
#include "WeatherMan.hpp"
#include "WCollisionMgr.h"
#include <cmath>

// Original FDR29 0178F7CC, PC009031F0; shared by tunnel bloom/rain curtain.
float TUNHEIGHT=10.0f;

#pragma bss_seg(".bss$536")
unsigned int FACflush;
#pragma bss_seg(MW_ZERO_SECTION)
ScreenEffectPaletteDef SE_PaletteFile[3];

ScreenEffectDB::ScreenEffectDB()
{
    SE_time=0.0f;
    for (int i=0;i<SE_NUM_TYPES;++i)
    {
        SE_inf[i].active=0;
        SE_data[i].r=0.0f;
        SE_data[i].g=0.0f;
        SE_data[i].b=0.0f;
        SE_data[i].a=0.0f;
        for (int j=0;j<14;++j) SE_data[i].data[j]=0.0f;
        SE_data[i].intensity=0.0f;
        SE_data[i].UpdateFnc=0;
        numType[i]=0;
    }
}
void ScreenEffectDB::Update(float deltatime)
{
    SE_time+=deltatime;
    for (int i=0;i<SE_NUM_TYPES;++i)
    {
        ScreenEffectType type=static_cast<ScreenEffectType>(i);
        if (IsActive(type)==1)
        {
            ++SE_inf[i].frameNum;
            switch(GetController(type))
            {
                case SEC_FRAME:
                case SEC_FUNCTION: RemoveScreenEffect(type);break;
                default:break;
            }
        }
    }
}
void ScreenEffectDB::AddScreenEffect(ScreenEffectType type,float intensity,float r,float g,float b)
{
    ScreenEffectDef info;
    info.intensity=intensity;
    info.r=r;
    info.g=g;
    info.b=b;
    info.UpdateFnc=0;
    AddScreenEffect(type,&info,1,SEC_FRAME);
}
void ScreenEffectDB::AddScreenEffect(ScreenEffectType type,ScreenEffectDef* info,unsigned int lock,ScreenEffectControl controller)
{
    if (lock)
    {
        if (info) SE_data[type]=*info;
        numType[type]=1;
    }
    else
    {
        ++numType[type];
        float influence=static_cast<float>(numType[type])/static_cast<float>(numType[type]+1);
        float invFluence=1.0f-influence;
        SE_data[type].r=influence*SE_data[type].r+invFluence*info->r;
        SE_data[type].g=influence*SE_data[type].g+invFluence*info->g;
        SE_data[type].b=influence*SE_data[type].b+invFluence*info->b;
        SE_data[type].a=influence*SE_data[type].a+invFluence*info->a;
        SE_data[type].intensity=influence*SE_data[type].intensity+invFluence*info->intensity;
    }
    SE_inf[type].active=1;
    if (SE_data[type].UpdateFnc) SE_data[type].UpdateFnc(type,this);
    else SetController(type,controller);
    if (SE_data[type].intensity<0.01f) SE_inf[type].active=0;
}
void ScreenEffectDB::AddPaletteEffect(ScreenEffectPalette palette)
{
    AddPaletteEffect(&SE_PaletteFile[palette]);
}
void ScreenEffectDB::AddPaletteEffect(ScreenEffectPaletteDef* palette)
{
    for (int i=0;i<palette->NumEffects;++i)
        AddScreenEffect(palette->SE_type[i],&palette->SE_Def[i],1,palette->SE_Controller[i]);
}
void ScreenEffectDB::RemovePaletteEffect(ScreenEffectPalette palette)
{
    RemovePaletteEffect(&SE_PaletteFile[palette]);
}
void ScreenEffectDB::RemovePaletteEffect(ScreenEffectPaletteDef* palette)
{
    for (int i=0;i<palette->NumEffects;++i) RemoveScreenEffect(palette->SE_type[i]);
}
void FlushAccumulationBuffer() { FACflush=1; }
void AccumulationBufferFlushed() { FACflush=0; }
unsigned int QueryFlushAccumulationBuffer() { return FACflush; }


#pragma bss_seg(".bss$535")
int debugflash; // Original PC9A3AB8.
#pragma bss_seg(MW_ZERO_SECTION)
// PC0072CC50.
void TickSFX()
{
    static unsigned int ticS = 0;
    if (TheGameFlowManager.IsInGame())
    {
        if (ticS != eFrameCounter - 1) UpdateAllScreenEFX();
        ticS = eFrameCounter;
    }
}
// PC0072AA70. Exactly two player views, original stride70 remains eView ABI gate.
void UpdateAllScreenEFX()
{
    for (int i = 1; i <= 2; ++i)
    {
        eView* view = eGetView(i,false);
        if (view->IsActive())
        {
            view->ScreenEffects->Update(0.033333335071802139f);
            if (debugflash)
            {
                debugflash = 0;
                view->ScreenEffects->AddPaletteEffect(EFX_CAMERA_FLASH);
            }
        }
    }
}
// PC00725580. No IsRainDisabled guard exists in this PC body.
void DoTinting(eView* view)
{
    const float intensity = view->Precipitation ? view->Precipitation->GetCloudIntensity() : 0.0f;
    if (intensity > 0.0f)
    {
        unsigned int r,g,b;
        view->Precipitation->GetPrecipFogColour(&r,&g,&b);
        ScreenEffectDef effect;
        effect.r = static_cast<float>(r);
        effect.g = static_cast<float>(g);
        effect.b = static_cast<float>(b);
        effect.a = 128.0f;
        effect.intensity = intensity;
        effect.UpdateFnc = 0;
        view->ScreenEffects->AddScreenEffect(SE_TINT,&effect,1,SEC_FRAME);
    }
}

// Original public method declaration: FDR11 record00C318A4. Its complete
// native inline operation is006C3876/006C38A2..006C38B1 in the glare caller.
float ScreenEffectDB::GetIntensity(ScreenEffectType type)
{
    if (!SE_inf[type].active)
        return 0.0f;
    return SE_data[type].intensity;
}

float GlareFalloff=0.019999999552965164f;
float GlareFallon=0.03999999910593033f;
extern TrackPathZone* CachedTrackPathZones[2];

namespace {
struct TunnelBloomCorner { float x,y,z; };
#pragma bss_seg(".bss$U01")
TunnelBloomCorner tunnelBloomCorners[2][4];
#pragma bss_seg(MW_ZERO_SECTION)
GenericRegion* tunnelBloomRegions[2];
#pragma bss_seg(".bss$U02")
bVector3 previousTunnelCameraPositions[2];
#pragma bss_seg(MW_ZERO_SECTION)

GenericRegion* QueryTunnelBloomRegion(eView* view,bVector3* position,float* facing)
{
    const bVector3& cameraPosition=*view->GetCamera()->GetPosition();
    cPos.x=cameraPosition.x;cPos.y=cameraPosition.y;cPos.z=cameraPosition.z;
    const bVector3 direction=*view->GetCamera()->GetDirection();
    bTList<GenericRegion>& regions=RegionLists[REGION_BLOOM];
    regions.Sort(DepthRegion);
    CameraMover* mover=view->GetCameraMover();
    if(!mover || !mover->GetAnchor()) return 0;
    GenericRegion* selected=0;
    float nearest=99999.0f;
    for(GenericRegion* region=regions.GetHead();region!=regions.EndOfList();region=region->GetNext()) {
        bVector3 displacement;
        displacement.x=region->PositionX-cPos.x;
        displacement.y=region->PositionY-cPos.y;
        displacement.z=region->PositionZ-cPos.z;
        bVector3 normalized;
        PcNormalizeVector3(&normalized,&displacement);
        const long double alignment=static_cast<long double>(normalized.z)*direction.z+
            static_cast<long double>(normalized.x)*direction.x+static_cast<long double>(normalized.y)*direction.y;
        if(alignment>0.0L) {
            const long double distance=std::sqrt(static_cast<long double>(displacement.z)*displacement.z+
                static_cast<long double>(displacement.y)*displacement.y+static_cast<long double>(displacement.x)*displacement.x);
            if(distance<nearest) {
                nearest=static_cast<float>(distance);
                selected=region;
                *facing=static_cast<float>(alignment);
            }
        }
    }
    if(selected) {
        position->x=selected->PositionX;position->y=selected->PositionY;position->z=selected->PositionZ;
    }
    return selected;
}

void SetTunnelBloomCorners(ScreenEffectDef& effect,const TunnelBloomCorner* corners)
{
    for(int corner=0;corner<4;++corner) {
        effect.data[2+corner*3]=corners[corner].x;
        effect.data[3+corner*3]=corners[corner].y;
        effect.data[4+corner*3]=corners[corner].z;
    }
}
}

void DoTunnelBloom(eView* view)
{
    const int player=view->GetID()==EVIEW_PLAYER1?0:1;
    if(!view->IsActive()) return;
    CameraMover* mover=view->GetCameraMover();
    if(!mover) return;
    CameraAnchor* anchor=mover->GetAnchor();
    if(!anchor) return;
    const bVector3& cameraPosition=*view->GetCamera()->GetPosition();
    const bVector3& direction=*view->GetCamera()->GetDirection();
    const bVector2 point(cameraPosition.x, cameraPosition.y);
    TrackPathZone* zone=CachedTrackPathZones[player];
    if(!zone || !bIsPointInPoly(&point,zone->Points,zone->NumPoints))
        zone=TheTrackPathManager.FindZone(&point,TRACK_PATH_ZONE_TUNNEL,0);
    ScreenEffectDB* effects=view->ScreenEffects;
    if(zone && zone->Elevation>anchor->GetGeometryPosition()->z) {
        previousTunnelCameraPositions[player].x=cameraPosition.x;
        previousTunnelCameraPositions[player].y=cameraPosition.y;
        previousTunnelCameraPositions[player].z=cameraPosition.z;
        bVector3 regionPosition;
        float facing;
        GenericRegion* region=QueryTunnelBloomRegion(view,&regionPosition,&facing);
        if(!region) return;
        bVector2 boundaryPoint(regionPosition.x, regionPosition.y),first,second;
        const float distance=zone->GetSegmentNextTo(&boundaryPoint,&first,&second);
        if(distance==-1.0f || !(distance<40.0f)) return;
        const UMath::Vector3 collisionPoint={-regionPosition.y,regionPosition.z,regionPosition.x};
        float height=facing;
        WCollisionMgr collision(0,3);
        collision.GetWorldHeightAtPointRigorous(collisionPoint,height,0);
        TunnelBloomCorner* corners=tunnelBloomCorners[player];
        { const TunnelBloomCorner point={static_cast<float>(static_cast<long double>(first.x)+direction.x),
            static_cast<float>(static_cast<long double>(first.y)+direction.y),
            static_cast<float>(static_cast<long double>(height)+direction.z)}; corners[0]=point; }
        { const TunnelBloomCorner point={static_cast<float>(static_cast<long double>(second.x)+direction.x),
            static_cast<float>(static_cast<long double>(second.y)+direction.y),corners[0].z}; corners[1]=point; }
        { const TunnelBloomCorner point={corners[0].x,corners[0].y,static_cast<float>(static_cast<long double>(height)+TUNHEIGHT+direction.z)}; corners[2]=point; }
        { const TunnelBloomCorner point={corners[1].x,corners[1].y,corners[2].z}; corners[3]=point; }
        ScreenEffectDef* glare=effects->GetData(SE_GLARE);
        if(tunnelBloomRegions[player]!=region) glare->data[1]=0.0f;
        tunnelBloomRegions[player]=region;
        if(CachedTrackPathZones[player]!=zone) glare->data[1]=0.0f;
        CachedTrackPathZones[player]=zone;
        const bVector2 offset(first.x-point.x, first.y-point.y);
        bVector2 normal(second.y-first.y, -(second.x-first.x));
        bNormalize(&normal,&normal);
        const long double boundaryDistance=std::fabs(static_cast<long double>(offset.x)*normal.x+
            static_cast<long double>(normal.y)*offset.y);
        long double intensity;
        if(boundaryDistance<17.0L) intensity=boundaryDistance*0.05882352963089943f*glare->data[1];
        else intensity=glare->data[1]<1.0f?static_cast<long double>(GlareFallon)+glare->data[1]:1.0L;
        ScreenEffectDef effect;
        effect.r=effect.g=effect.b=effect.a=128.0f;
        effect.intensity=effect.data[1]=static_cast<float>(intensity);
        effect.data[0]=0.0f;
        effect.UpdateFnc=0;
        SetTunnelBloomCorners(effect,corners);
        effects->AddScreenEffect(SE_GLARE,&effect,1,SEC_FRAME);
        Rain* rain=view->Precipitation;
        if(rain && rain->GetRainIntensity()>0.0f) {
            rain->IsValidRainCurtainPos=CT_OVERIDE;
            rain->AttachRainCurtain(corners[2].x,corners[2].y,corners[2].z,corners[3].x,corners[3].y,corners[3].z,
                corners[0].x,corners[0].y,corners[0].z,corners[1].x,corners[1].y,corners[1].z);
        }
    } else {
        const float currentIntensity=effects->GetData(SE_GLARE)->intensity;
        if(!(currentIntensity>0.0f)) return;
        const float intensity=static_cast<float>(static_cast<long double>(currentIntensity)-GlareFalloff);
        bVector3 displacement=cameraPosition-previousTunnelCameraPositions[player];
        const bVector3 forward=direction*1.0f;
        const long double x=static_cast<long double>(displacement.x)+forward.x;
        displacement.y=static_cast<float>(static_cast<long double>(displacement.y)+forward.y);
        displacement.z=static_cast<float>(static_cast<long double>(displacement.z)+forward.z);
        if(!(intensity>0.0f)) return;
        TunnelBloomCorner corners[4];
        for(int corner=0;corner<4;++corner) {
            { const TunnelBloomCorner point={static_cast<float>(x+tunnelBloomCorners[player][corner].x),
                static_cast<float>(static_cast<long double>(displacement.y)+tunnelBloomCorners[player][corner].y),
                static_cast<float>(static_cast<long double>(displacement.z)+tunnelBloomCorners[player][corner].z)}; corners[corner]=point; }
        }
        ScreenEffectDef effect;
        effect.r=effect.g=effect.b=effect.a=128.0f;
        effect.intensity=effect.data[1]=intensity;
        effect.data[0]=0.0f;
        effect.UpdateFnc=0;
        SetTunnelBloomCorners(effect,corners);
        effects->AddScreenEffect(SE_GLARE,&effect,1,SEC_FRAME);
    }
}


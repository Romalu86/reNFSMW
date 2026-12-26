#include "../../../../Identifiers/FrontEndFlags.hpp"
#include "../../../../Identifiers/InterfaceLimits.hpp"
#include "uiTrackMapStreamer.hpp"
#include "../../../../feng/FEMultiImage.h"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../Gameplay/GRaceDatabase.h"
#include "../../../../ecstasy/Texture.hpp"
#include "../../../../misc/Timer.hpp"

unsigned int CalcLanguageHash(const char* prefix,GRaceParameters* pRaceParams);
unsigned int FEngHashString(const char* fmt,...);
static UITrackMapStreamer* pInstance;

unsigned int UITrackMapStreamer::CalcMapTextureHash()
{
    if(pCurrentTrack) return CalcLanguageHash("TRACK_MAP_",pCurrentTrack);
    if(RegionUnlock) return FEngHashString("TRACK_MAP_UNLOCK_%d",RegionUnlock);
    return FEHashUpper("TRACK_MAP");
}

#pragma inline_depth(0)
void UITrackMapStreamer::UpdateMap()
{
    if(!TrackMap) return;
    bVector2 zoom,pan;
    ZoomCubic.GetVal(&zoom);
    PanCubic.GetVal(&pan);
    float left=pan.x-zoom.x*0.5f;
    float top=pan.y-zoom.y*0.5f;
    float right=pan.x+zoom.x*0.5f;
    float halfWidth=(right-left)*0.5f;
    float halfHeight=(pan.y+zoom.y*0.5f-top)*0.5f;
    float radius=halfWidth>halfHeight ? halfWidth : halfHeight;
    float centerX=left+halfWidth;
    float centerY=top+halfHeight;
    FEVector2 minUV(centerX-radius,centerY-radius);
    FEVector2 maxUV(centerX+radius,centerY+radius);
    TrackMap->SetTopLeft(minUV,false);
    TrackMap->SetBottomRight(maxUV,false);
}
#pragma inline_depth()

void UITrackMapStreamer::CalcBoundsForRace(bVector2& top_left,bVector2& bottom_right)
{
    if(pCurrentTrack) {
        UMath::Vector2 minimum,maximum;
        pCurrentTrack->GetBoundingBox(minimum,maximum);
        top_left.x=minimum.x-0.125f;
        top_left.y=minimum.y+0.125f;
        bottom_right.x=maximum.x+0.125f;
        bottom_right.y=maximum.y-0.125f;
    }
}

void UITrackMapStreamer::UpdateAnimation()
{
    cPoint::SplineSeek(&ZoomCubic,RealTimeElapsed);
    cPoint::SplineSeek(&PanCubic,RealTimeElapsed);
    UpdateMap();
}

void UITrackMapStreamer::GetPan(bVector2& pan)
{
    PanCubic.GetVal(&pan);
    pan.x-=0.5f;
    pan.y-=0.5f;
}

void UITrackMapStreamer::ZoomToTrack()
{
    bUsingTrackForAnim=true;
    bVector2 minimum(0.0f, 0.0f),maximum(1.0f, 1.0f);
    CalcBoundsForRace(minimum,maximum);
    bVector2 zoom(maximum.x-minimum.x, minimum.y-maximum.y);
    ZoomCubic.SetValDesired(&zoom);
}

void UITrackMapStreamer::PanToTrack()
{
    bUsingTrackForAnim=true;
    bVector2 maximum,minimum;
    minimum.x=0.0f;minimum.y=0.0f;
    maximum.x=1.0f;maximum.y=1.0f;
    CalcBoundsForRace(minimum,maximum);
    bVector2 pan;
    pan.x=(maximum.x+minimum.x)*0.5f;
    pan.y=(maximum.y+minimum.y)*0.5f;
    PanCubic.SetValDesired(&pan);
}

#pragma optimize("s", on)
void UITrackMapStreamer::SetMapLoaded(unsigned int texture)
{
    unsigned int desired=CalcMapTextureHash();
    if(desired!=texture) {
        unsigned int old=texture;
        eUnloadStreamingTexture(&old,1);
        MapHash=desired;
        FEngSetInvisible(TrackMap);
        unsigned int current=MapHash;
        eLoadStreamingTexture(&current,1,MapLoadCallback,MapHash,MemPoolNum);
        return;
    }
    bLoadingMap=false;
    if(TrackMap && TrackMap->Handle!=texture) {
        TrackMap->Handle=texture;
        TrackMap->Flags|=FE_DIRTY_AND_CODE;
    }
    FEngSetVisible(TrackMap);
    if(bUsingTrackForAnim) {
        ZoomToTrack();
        PanToTrack();
    }
}
#pragma optimize("", on)

void UITrackMapStreamer::MapLoadCallback(unsigned int texture)
{
    pInstance->SetMapLoaded(texture);
}

void UITrackMapStreamer::SetMapPackLoaded()
{
    if(eIsStreamingTexturePackLoaded("TRACKS\\L2RA\\TrackMaps.bin")) {
        bMapPackLoaded=true;
        MapHash=CalcMapTextureHash();
        unsigned int hash=MapHash;
        eLoadStreamingTexture(&hash,1,MapLoadCallback,MapHash,MemPoolNum);
        bLoadingMap=true;
    }
}

void UITrackMapStreamer::Init(GRaceParameters* track,FEMultiImage* map,int unused,int region_unlock)
{
    RegionUnlock=region_unlock;
    pCurrentTrack=track;
    TrackMap=map;
    FEngSetInvisible(map);
    if(bMapPackLoaded && !bLoadingMap) {
        unsigned int hash=MapHash;
        eUnloadStreamingTexture(&hash,1);
        eWaitForStreamingTexturePackLoading("TRACKS\\L2RA\\TrackMaps.bin");
        MapHash=CalcMapTextureHash();
        hash=MapHash;
        eLoadStreamingTexture(&hash,1,MapLoadCallback,MapHash,MemPoolNum);
        bLoadingMap=true;
    }
}

void UITrackMapStreamer::MapPackLoadCallback(unsigned int screenPtr)
{
    reinterpret_cast<UITrackMapStreamer*>(screenPtr)->SetMapPackLoaded();
}

#include "../../../../misc/GameFlow.hpp"
#include "../../../../world/TrackStreamer.hpp"
#include <cstdint>

UITrackMapStreamer::UITrackMapStreamer():bMapPackLoaded(false),bLoadingMap(false),pCurrentTrack(0),TrackMap(0),MapHash(0),ZoomCubic(1,1.0f),PanCubic(1,1.0f)
{
    bUsingTrackForAnim=true;
    ZoomCubic.SetDuration(1.0f);PanCubic.SetDuration(1.0f);
    ZoomCubic.SetFlags(0);PanCubic.SetFlags(0);
    pInstance=this;ZoomCubic.SetVal(1.0f,1.0f);
    MemPoolNum=0;spaceInPoolComplete_=false;
    bUseTrackStreamerMem=TheGameFlowManager.IsInGame();
    if(bUseTrackStreamerMem) {
        MemPoolNum=7;TheTrackStreamer.DisableZoneSwitching();
        TheTrackStreamer.MakeSpaceInPool(FE_TEXTURE_STREAMING_RESERVE_BYTES,MakeSpaceInPoolCallbackBridge,static_cast<int>(reinterpret_cast<std::uintptr_t>(this)));
    } else eLoadStreamingTexturePack("TRACKS\\L2RA\\TrackMaps.bin",MapPackLoadCallback,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
}

void UITrackMapStreamer::MakeSpaceInPoolCallback()
{
    spaceInPoolComplete_=true;
    eLoadStreamingTexturePack("TRACKS\\L2RA\\TrackMaps.bin",MapPackLoadCallback,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
}

UITrackMapStreamer::~UITrackMapStreamer()
{
    if(bUseTrackStreamerMem) {
        if(!spaceInPoolComplete_) TheTrackStreamer.WaitForCurrentLoadingToComplete();
        TheTrackStreamer.EnableZoneSwitching();TheTrackStreamer.RefreshLoading();
    }
    eWaitForStreamingTexturePackLoading("TRACKS\\L2RA\\TrackMaps.bin");
    unsigned int hash=MapHash;eUnloadStreamingTexture(&hash,1);
    eUnloadAllStreamingTextures("TRACKS\\L2RA\\TrackMaps.bin");
    if(bMapPackLoaded) eUnloadStreamingTexturePack("TRACKS\\L2RA\\TrackMaps.bin");
    pInstance=0;
}

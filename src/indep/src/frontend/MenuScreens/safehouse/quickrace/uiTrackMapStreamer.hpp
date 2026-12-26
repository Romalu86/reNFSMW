#pragma once
#include "../../../../misc/Point.hpp"
class GRaceParameters;
class FEMultiImage;

class UITrackMapStreamer
{
protected:
    bool bMapPackLoaded,spaceInPoolComplete_,bLoadingMap,bUseTrackStreamerMem;
    int MemPoolNum;
    GRaceParameters* pCurrentTrack;
    FEMultiImage* TrackMap;
    unsigned int MapHash;
    int RegionUnlock;
    tCubic2D ZoomCubic,PanCubic;
    bool bUsingTrackForAnim;
public:
    UITrackMapStreamer();
    virtual ~UITrackMapStreamer();
    static void MakeSpaceInPoolCallbackBridge(int param);
    void MakeSpaceInPoolCallback();
    void Init(GRaceParameters* track,FEMultiImage* map,int unused,int region_unlock);
    void UpdateAnimation();
    bool IsZooming();
    float GetZoomFactor();
    void GetPan(bVector2& pan);
    void ZoomTo(const bVector2& factor);
    void PanTo(const bVector2& pos);
    void ZoomToTrack();
    void PanToTrack();
    void SetZoom(const bVector2& factor);
    void SetPan(const bVector2& pos);
    void SetZoomSpeed(float sec);
    void SetPanSpeed(float sec);
    void ResetZoom(bool use_track);
    void ResetPan(bool use_track);
    void SetMapPackLoaded();
    void SetMapLoaded(unsigned int texture);
protected:
    static void MapLoadCallback(unsigned int texture);
    static void MapPackLoadCallback(unsigned int screenPtr);
    void UpdateMap();
    void CalcBoundsForRace(bVector2& top_left,bVector2& bottom_right);
private:
    unsigned int CalcMapTextureHash();
};

inline bool UITrackMapStreamer::IsZooming() { return !ZoomCubic.HasArrived(); }

inline void UITrackMapStreamer::MakeSpaceInPoolCallbackBridge(int manager) { reinterpret_cast<UITrackMapStreamer*>(manager)->MakeSpaceInPoolCallback(); }

inline void UITrackMapStreamer::ResetZoom(bool use_track)
{
    bUsingTrackForAnim=use_track;
    if(use_track) ZoomToTrack();
    else {
        bVector2 value(1.0f, 1.0f);
        ZoomCubic.SetValDesired(&value);
    }
    ZoomCubic.Snap();
}

inline void UITrackMapStreamer::ZoomTo(const bVector2& factor)
{
    ZoomCubic.SetValDesired(const_cast<bVector2*>(&factor));
}

inline void UITrackMapStreamer::PanTo(const bVector2& pos)
{
    PanCubic.SetValDesired(const_cast<bVector2*>(&pos));
}

inline void UITrackMapStreamer::ResetPan(bool use_track)
{
    bUsingTrackForAnim=use_track;
    if(use_track) { PanToTrack(); PanCubic.Snap(); return; }
    {
        bVector2 value(0.5f, 0.5f);
        PanCubic.SetValDesired(&value);
    }
    PanCubic.Snap();
}

inline void UITrackMapStreamer::SetZoom(const bVector2& factor)
{
    ZoomCubic.SetValDesired(const_cast<bVector2*>(&factor));
    ZoomCubic.Snap();
}

inline void UITrackMapStreamer::SetPanSpeed(float duration)
{
    PanCubic.x.duration=duration;
    PanCubic.y.duration=duration;
}

inline void UITrackMapStreamer::SetZoomSpeed(float duration)
{
    ZoomCubic.x.duration=duration;
    ZoomCubic.y.duration=duration;
}

inline float UITrackMapStreamer::GetZoomFactor()
{
    bVector2 zoom;
    ZoomCubic.GetVal(&zoom);
    if(zoom.x==0.0f) return 1.0f;
    return 1.0f/zoom.x;
}

inline void UITrackMapStreamer::SetPan(const bVector2& pos)
{
    PanCubic.SetValDesired(const_cast<bVector2*>(&pos));
    PanCubic.Snap();
}

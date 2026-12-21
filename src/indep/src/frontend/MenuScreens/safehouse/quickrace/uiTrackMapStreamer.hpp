#pragma once
#include "../../../../misc/Point.hpp"
class GRaceParameters;
class FEMultiImage;
// Complete PC208-byte layout: four flags+4..7, native cubics+1C/+74,
// and final animation flag+CC. PC-only pool-completion flag has a registered
// temporary spelling; no padding member or unknown virtual slot is fabricated.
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
    static void MakeSpaceInPoolCallbackBridge(int);
    void MakeSpaceInPoolCallback();
    void Init(GRaceParameters*,FEMultiImage*,int,int);
    void UpdateAnimation();
    bool IsZooming();
    float GetZoomFactor();
    void GetPan(bVector2&);
    void ZoomTo(const bVector2&);
    void PanTo(const bVector2&);
    void ZoomToTrack();
    void PanToTrack();
    void SetZoom(const bVector2&);
    void SetPan(const bVector2&);
    void SetZoomSpeed(float);
    void SetPanSpeed(float);
    void ResetZoom(bool);
    void ResetPan(bool);
    void SetMapPackLoaded();
    void SetMapLoaded(unsigned int);
protected:
    static void MapLoadCallback(unsigned int);
    static void MapPackLoadCallback(unsigned int);
    void UpdateMap();
    void CalcBoundsForRace(bVector2&,bVector2&);
private:
    unsigned int CalcMapTextureHash();
};


inline bool UITrackMapStreamer::IsZooming() { return !ZoomCubic.HasArrived(); }


inline void UITrackMapStreamer::MakeSpaceInPoolCallbackBridge(int manager) { reinterpret_cast<UITrackMapStreamer*>(manager)->MakeSpaceInPoolCallback(); }

// PC 00510ED0.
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

// PC 00510D10.
inline void UITrackMapStreamer::ZoomTo(const bVector2& factor)
{
    ZoomCubic.SetValDesired(const_cast<bVector2*>(&factor));
}

// PC 00510D20.
inline void UITrackMapStreamer::PanTo(const bVector2& pos)
{
    PanCubic.SetValDesired(const_cast<bVector2*>(&pos));
}

// PC 00510F60.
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

// PC 00510E20.
inline void UITrackMapStreamer::SetZoom(const bVector2& factor)
{
    ZoomCubic.SetValDesired(const_cast<bVector2*>(&factor));
    ZoomCubic.Snap();
}

// PC 00510EB0.
inline void UITrackMapStreamer::SetPanSpeed(float duration)
{
    PanCubic.x.duration=duration;
    PanCubic.y.duration=duration;
}

// PC 00510EA0.
inline void UITrackMapStreamer::SetZoomSpeed(float duration)
{
    ZoomCubic.x.duration=duration;
    ZoomCubic.y.duration=duration;
}

// PC 00510CA0.
inline float UITrackMapStreamer::GetZoomFactor()
{
    bVector2 zoom;
    ZoomCubic.GetVal(&zoom);
    if(zoom.x==0.0f) return 1.0f;
    return 1.0f/zoom.x;
}

// PC 00510E60.
inline void UITrackMapStreamer::SetPan(const bVector2& pos)
{
    PanCubic.SetValDesired(const_cast<bVector2*>(&pos));
    PanCubic.Snap();
}

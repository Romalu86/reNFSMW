#pragma once
#include "../Identifiers/WorldFlags.hpp"
#include "../../libs/support/utility/UMath.h"

#if defined(WROADNETWORK_NATIVE_SCALE_STORAGE)
#pragma bss_seg(push, ".bss$RN1")
static float kFloatScaleDown;
#pragma bss_seg(pop)
#else
static float kFloatScaleDown = 100.0f / 8191.0f;
#endif

extern float roadSegmentLengthUnit;

struct WRoad
{
    float GetScale() const
    { return static_cast<float>(static_cast<unsigned int>(nScale)<<8)*(1.0f/65536.0f); }
    float GetLength() const;
    float GetMinimumWidth() const;
    void SetScale(float scale); void SetLength(float length); void SetMinimumWidth(float minimumWidth);
    unsigned short nScale,nLength;
    unsigned char nShortcut,nMinWidth;
    unsigned short nSpeechId;
};
struct WRoadNetworkInfo
{
    unsigned short fNumProfiles,fNumNodes,fNumSegments,fNumIntersections,fNumRoads,fNumJunctions;
    char fPad[2];
};
struct WRoadLane
{
    int GetType() const { return GetBits(0,4); }
    float GetWidth() const { return GetBitsSigned(4,14) * kFloatScaleDown; }
    float GetOffset() const { return GetBitsSigned(18,14) * kFloatScaleDown; }
    void SetType(int type); void SetWidth(float width); void SetOffset(float offset);
    unsigned int& GetBits(); void SwapEndian();
private:
    unsigned int GetBits(int n_offset,int n_bits) const
    { return (nBits>>n_offset)&~(~0u<<n_bits); }
    int GetBitsSigned(int n_offset,int n_bits) const
    { int extra=32-(n_offset+n_bits); return static_cast<int>(nBits<<extra)>>(n_offset+extra); }
    void SetBits(int bitOffset,int bitCount,int value);
    unsigned int nBits;
};
struct WRoadProfile
{
    int GetMiddleZone(bool inverted) const
    { return inverted?fNumZones-fMiddleZone:fMiddleZone; }
    int GetLaneNumber(int lane,bool inverted) const
    { return inverted?fNumZones-lane-1:lane; }
    float GetLaneWidth(int lane,bool inverted) const
    { return mLanes[GetLaneNumber(lane,inverted)].GetWidth(); }
    float GetLaneOffset(int lane,bool inverted) const
    { return mLanes[GetLaneNumber(lane,inverted)].GetOffset(); }
    int GetLaneType(int lane,bool inverted) const
    { return mLanes[GetLaneNumber(lane,inverted)].GetType(); }
    float GetRawLaneOffset(int lane) const { return mLanes[lane].GetOffset(); }
    float GetRawLaneWidth(int lane) const { return mLanes[lane].GetWidth(); }
    float GetRelativeLaneOffset(int lane,bool inverted) const
    {
        float offset = GetLaneOffset(lane,inverted);
        return lane < GetMiddleZone(inverted) ? -offset : offset;
    }
    int GetNumForwardLanes() const { return fNumZones-fMiddleZone; }
    int GetNumBackwardLanes() const { return fMiddleZone; }
    int GetNthForwardLane(int n) const
    { int lane=fMiddleZone+n; if(lane>=fNumZones)lane=fNumZones-1; return lane; }
    int GetNthBackwardLane(int n) const
    { int lane=fMiddleZone-1-n; if(lane<0)lane=0; return lane; }
    int GetNumTrafficLanes(bool forward) const;
    int GetNumTrafficLanes(bool forward,bool inverted) const
    { return GetNumTrafficLanes(forward^inverted); }
    int GetNthTrafficLane(int n,bool forward) const;
    int GetNthTrafficLane(int n,bool forward,bool inverted) const
    { return GetNthTrafficLane(n,forward^inverted); }
    int GetNthTrafficLaneFromCurb(int n,bool forward) const;
    int GetNthTrafficLaneFromCurb(int n,bool forward,bool inverted) const
    { return GetNthTrafficLaneFromCurb(n,forward^inverted); }
    int GetNumLanes(bool forward) const
    { return forward?GetNumForwardLanes():GetNumBackwardLanes(); }
    int GetNumLanes(bool forward,bool inverted) const
    { return GetNumLanes(forward^inverted); }
    int GetNthLane(int n,bool forward) const
    { return forward?GetNthForwardLane(n):GetNthBackwardLane(n); }
    int GetNthLane(int n,bool forward,bool inverted) const
    { return GetNthLane(n,forward^inverted); }
    unsigned char fNumZones,fMiddleZone;
private:
    unsigned char nPadding[2];
    WRoadLane mLanes[15];
};
struct WRoadSegment
{
    bool IsDecision() const { return (fFlags&1)!=0; }
    bool IsEntrance() const;
    bool CopsXorTraffic() const { return (fFlags&ROAD_SEGMENT_COPS_XOR_TRAFFIC)!=0; }
    bool IsTrafficAllowed() const { return (fFlags&2)==0; }
    bool ShouldCopsConsider() const { return IsTrafficAllowed()^CopsXorTraffic(); }

    bool RaceRouteForward() const { return (fFlags&4)!=0; }
    void SetRaceRouteForward(bool forward);
    bool ShouldChopperStayLow() const;
    bool CrossesBarrier() const { return (fFlags&ROAD_SEGMENT_CROSSES_BARRIER)!=0; }
    bool CrossesDriveThroughBarrier() const { return (fFlags&ROAD_SEGMENT_CROSSES_DRIVE_THROUGH_BARRIER)!=0; }
    bool CrossesBarrier(bool player) const
    { bool result=CrossesBarrier(); if(player)result|=CrossesDriveThroughBarrier(); return result; }
    void SetCrossesBarrier(bool value)
    { if(value)fFlags|=ROAD_SEGMENT_CROSSES_BARRIER;else fFlags&=~ROAD_SEGMENT_CROSSES_BARRIER; }
    void SetCrossesDriveThroughBarrier(bool value)
    { if(value)fFlags|=ROAD_SEGMENT_CROSSES_DRIVE_THROUGH_BARRIER;else fFlags&=~ROAD_SEGMENT_CROSSES_DRIVE_THROUGH_BARRIER; }
    float GetLength() const { return static_cast<float>(nLength)*(1000.0f/65535.0f); }
    void SetLength(float length);
    bool IsInRace() const { return (fFlags&ROAD_SEGMENT_IN_RACE)!=0; }
    void SetInRace(bool inRace);
    bool IsShortcut() const { return (fFlags&ROAD_SEGMENT_SHORTCUT)!=0; }
    void SetShortcut(bool value) { if(value)fFlags|=ROAD_SEGMENT_SHORTCUT;else fFlags&=~ROAD_SEGMENT_SHORTCUT; }
    bool IsOneWay() const { return (fFlags&ROAD_SEGMENT_ONE_WAY)!=0; }
    void SetOneWay(bool oneWay);
    bool IsEndInverted() const { return (fFlags&ROAD_SEGMENT_END_INVERTED)!=0; }
    bool IsStartInverted() const { return (fFlags&ROAD_SEGMENT_START_INVERTED)!=0; }
    bool IsProfileInverted(int which) const
    { return which==0?IsStartInverted():IsEndInverted(); }
    void GetEndControl(UMath::Vector3& v) const
    {
        static const float handleLengthUnit=500.0f / 65535.0f;
        float scale=static_cast<float>(fEndHandleLength)*static_cast<const volatile float&>(static_cast<const volatile float&>(handleLengthUnit))*(1.0f/127.0f);
        const UMath::Vector3 value={scale*vEndHandle[0],scale*vEndHandle[1],scale*vEndHandle[2]};
        v=value;
    }
    void GetStartControl(UMath::Vector3& v) const
    {
        static const float handleLengthUnit=500.0f / 65535.0f;
        float scale=static_cast<float>(fStartHandleLength)*static_cast<const volatile float&>(static_cast<const volatile float&>(handleLengthUnit))*(1.0f/127.0f);
        const UMath::Vector3 value={scale*vStartHandle[0],scale*vStartHandle[1],scale*vStartHandle[2]};
        v=value;
    }
    void GetEndRightVec(UMath::Vector3& v) const
    {
        const UMath::Vector3 value={(-1.0f/127.0f)*vEndHandle[2],0.0f,(1.0f/127.0f)*vEndHandle[0]};
        v=value;
    }
    void GetStartRightVec(UMath::Vector3& v) const
    {
        const UMath::Vector3 value={(1.0f/127.0f)*vStartHandle[2],0.0f,(-1.0f/127.0f)*vStartHandle[0]};
        v=value;
    }
    void GetEndForwardVec(UMath::Vector2& v) const
    {
        const UMath::Vector2 value={(-1.0f/127.0f)*vEndHandle[0],(-1.0f/127.0f)*vEndHandle[2]};
        v=value;
    }
    void GetStartForwardVec(UMath::Vector2& v) const
    {
        const UMath::Vector2 value={(1.0f/127.0f)*vStartHandle[0],(1.0f/127.0f)*vStartHandle[2]};
        v=value;
    }
    void GetEndForwardVec(UMath::Vector3& v) const
    {
        const UMath::Vector3 value={(-1.0f/127.0f)*vEndHandle[0],(-1.0f/127.0f)*vEndHandle[1],(-1.0f/127.0f)*vEndHandle[2]};
        v=value;
    }
    void GetStartForwardVec(UMath::Vector3& v) const
    {
        const UMath::Vector3 value={(1.0f/127.0f)*vStartHandle[0],(1.0f/127.0f)*vStartHandle[1],(1.0f/127.0f)*vStartHandle[2]};
        v=value;
    }
    void GetControl(int which,UMath::Vector3& v) const;
    void GetRightVec(int which,UMath::Vector3& v) const;
    void GetForwardVec(int which,UMath::Vector2& v) const
    { if(which==0)GetStartForwardVec(v);else GetEndForwardVec(v); }
    void GetForwardVec(int which,UMath::Vector3& v) const;
    unsigned short fNodeIndex[2],nLength;
    short fRoadID,fIndex;
    unsigned short fFlags,fEndHandleLength,fStartHandleLength;
    char vEndHandle[3],vStartHandle[3];
};
#pragma inline_depth(0)
inline void WRoadSegment::GetControl(int which,UMath::Vector3& v) const
{ if(which==0)GetStartControl(v);else GetEndControl(v); }
inline void WRoadSegment::GetRightVec(int which,UMath::Vector3& v) const
{ if(which==0)GetStartRightVec(v);else GetEndRightVec(v); }
inline void WRoadSegment::GetForwardVec(int which,UMath::Vector3& v) const
{ if(which==0)GetStartForwardVec(v);else GetEndForwardVec(v); }
#pragma inline_depth()

struct WRoadNode
{
    bool IsSegment(unsigned short id) const
    { for(int i=0;i<fNumSegments;++i)if(fSegmentIndex[i]==id)return true;return false; }
    UMath::Vector3 fPosition;
    short fIndex,fProfileIndex;
    unsigned char fNumSegments;
    unsigned short fSegmentIndex[7];
};
struct WRoadIntersection
{
    UMath::Vector3 fPosition;
    short fIndex;
    unsigned char fNumConnected;
    short fConnected[7];
    unsigned char fNumEntrances;
    short fEntrances[7];
    unsigned char fOccupied[7];
    char fPad[9];
};

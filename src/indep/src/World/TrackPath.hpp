#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bChunk.hpp"

enum eTrackPathZoneType
{
    TRACK_PATH_ZONE_RESET=0, TRACK_PATH_ZONE_RESET_TO_POINT=1,
    TRACK_PATH_ZONE_GUIDED_RESET=2, TRACK_PATH_ZONE_TUNNEL=3,
    TRACK_PATH_ZONE_OVERPASS=4, TRACK_PATH_ZONE_OVERPASS_SMALL=5,
    TRACK_PATH_ZONE_STREAMER_PREDICTION=6, TRACK_PATH_ZONE_GARAGE=7,
    TRACK_PATH_ZONE_HIDDEN=8, TRACK_PATH_ZONE_TRAFFIC_PATTERN=9,
    TRACK_PATH_ZONE_DYNAMIC=10, TRACK_PATH_ZONE_NEIGHBOURHOOD=11,
    TRACK_PATH_ZONE_JUMP_CAM=12, TRACK_PACH_ZONE_NO_COP_SPAWN=13,
    TRACK_PATH_ZONE_PURSUIT_START=14, NUM_TRACK_PATH_ZONES=15
};
struct TrackPathZone
{
    eTrackPathZoneType Type;
    bVector2 Position,Direction;
    float Elevation;
    signed char ZoneSource,CachedIndex;
    short VisitInfo;
    void SetVisitInfo(int pc_visit_info);
    void* pUserData;
    bVector2 BBoxMin,BBoxMax;
    int Data[4];
    short NumPoints,MemoryImageSize;
    bVector2 Points[64];
    bool IsPointOnBoundary(const bVector2* point);
    bool IsPointInside(const bVector2* point);
    void GetOpposite(bVector2* first,bVector2* second,bVector2* oppositeFirst,bVector2* oppositeSecond);
    bool GetIntercept(bVector2& result,const bVector2* first,const bVector2* second);
    float GetSegmentNextTo(bVector2* point,bVector2* first,bVector2* second);
};

// Original header definition at line99; PC event fragment 00621792.
inline void TrackPathZone::SetVisitInfo(int pc_visit_info)
{
    VisitInfo=static_cast<short>(pc_visit_info);
}
struct TrackPathBarrier
{
    bVector2 Points[2];
    signed char Enabled,Pad,PlayerBarrier,LeftHanded;
    unsigned int GroupHash;
};
class TrackPathManager
{
    struct ZoneInfo
    {
        int NumZones;
        TrackPathZone* pFirstZone;
        TrackPathZone* pLastZone;
        bVector2 CachedBBoxMin,CachedBBoxMax;
        int NumCachedZones,NumCacheHits,NumCacheRebuilds,NumFullRebuilds;
        TrackPathZone* CachedZones[8];
    };
    int NumZones,SizeofZones;
    TrackPathZone* pZones;
    ZoneInfo ZoneInfoTable[15];
    int MostCachedZones,NumBarriers;
    TrackPathBarrier* pBarriers;
public:
    ~TrackPathManager();
    void Clear();
    int Loader(bChunk* chunk);
    int Unloader(bChunk* chunk);
    void DisableAllBarriers();
    void EnableBarriers(const char* group);
    void BuildZoneInfoTable();
    int GetNumBarriers() { return NumBarriers; }
    TrackPathBarrier* GetBarrier(int index) { return &pBarriers[index]; }
    TrackPathZone* FindZone(const bVector2* point,eTrackPathZoneType type,TrackPathZone* previous);
    void ResetZoneVisitInfos();
};
extern TrackPathManager TheTrackPathManager;
bool DoLinesIntersect(const bVector2& a,const bVector2& b,const bVector2& c,const bVector2& d);
int LoaderTrackPath(bChunk* chunk);
int UnloaderTrackPath(bChunk* chunk);
static_assert(sizeof(TrackPathBarrier)==24,"PC barrier chunk divides data size by24");
static_assert(sizeof(TrackPathManager)==1164,"PC zones+0xC, barriers+0x484/+0x488");

#include "TrackPath.hpp"
#include "Scenery.hpp"
#include "../../bware/inc/bware.hpp"
#include <cmath>
#include <cstring>

void NotifyGameZonesChanged();

// PC009A3A24/28: two cached zone pointers reset by Clear and consulted by
// the indexed zone query at0072AB83. Original variable spelling is unknown.
#pragma bss_seg(push, ".bss$862")
TrackPathZone* CachedTrackPathZones[2];
#pragma bss_seg(pop)

// Original own global0174AF64; native wrapper00723325 supplies009AA540.
// The original object is BSS0x48C. Existing Clear owns explicit region resets.
#pragma bss_seg(push, ".bss$866")
TrackPathManager TheTrackPathManager;
#pragma bss_seg(pop)

// Original own destructor0174AF88. Native registered callback0088EC00 is
// exactly RET; the manager owns resource-image pointers and performs no teardown
// here. Retain the nontrivial C++ lifetime/exit registration,0new author credit.
TrackPathManager::~TrackPathManager() {}

// PC00722A70..00722AAB; own PS2 Clear0174B000.
void TrackPathManager::Clear()
{
    NumZones=0;
    SizeofZones=0;
    pZones=0;
    std::memset(ZoneInfoTable,0,sizeof(ZoneInfoTable));
    MostCachedZones=0;
    pBarriers=0;
    NumBarriers=0;
    CachedTrackPathZones[0]=0;
    CachedTrackPathZones[1]=0;
}

// PC00722AB0..00722B28; own PS2 Unloader0174BE10.
int TrackPathManager::Unloader(bChunk* chunk)
{
    if(chunk->ID==0x80034147u) {
        Clear();
        NotifyGameZonesChanged();
        return 1;
    }
    if(chunk->ID==0x3414Du) {
        pBarriers=0;
        NumBarriers=0;
        return 1;
    }
    return 0;
}

// PC 00722980 | PS2 DoLinesIntersect__FRC8bVector2T0T0T0
bool DoLinesIntersect(const bVector2& a,const bVector2& b,const bVector2& c,const bVector2& d)
{
    float dx=b.x-a.x;
    float denominator=dx*(d.y-c.y)-(b.y-a.y)*(d.x-c.x);
    if(denominator==0.0f)return false;
    float difference=a.x-c.x;
    float inverse=1.0f/denominator;
    float first=((a.y-c.y)*(d.x-c.x)-(d.y-c.y)*difference)*inverse;
    if(first<0.0f||first>1.0f)return false;
    float second=((a.y-c.y)*dx-(b.y-a.y)*difference)*inverse;
    if(second<0.0f||second>1.0f)return false;
    return true;
}
// PC 00722B30 | PS2 DisableAllBarriers__16TrackPathManager
void TrackPathManager::DisableAllBarriers()
{
    for(int i=0;i<NumBarriers;++i)pBarriers[i].Enabled=0;
}
// PC 0072BA80 | PS2 EnableBarriers__16TrackPathManagerPCc
#pragma optimize("s", on)
#pragma inline_depth(1)
void TrackPathManager::EnableBarriers(const char* group_name)
{
    unsigned int hash=bStringHash(group_name);
    for(int i=0;i<NumBarriers;++i)
    {
        TrackPathBarrier* barrier=pBarriers+i;
        if(barrier->GroupHash!=hash)continue;
        barrier->Enabled=1;
        SceneryGroup* scenery=FindSceneryGroup(hash);
        barrier->PlayerBarrier=scenery&&scenery->DriveThroughBarrierFlag?1:0;
    }
}
#pragma inline_depth()
#pragma optimize("", on)
// PC 00722DB0 | PS2 BuildZoneInfoTable__16TrackPathManager
void TrackPathManager::BuildZoneInfoTable()
{
    for(int type=0;type<15;++type)
    {
        ZoneInfo& info=ZoneInfoTable[type];
        info.NumZones=0;
        TrackPathZone* zone=pZones;
        while(reinterpret_cast<unsigned int>(zone)<reinterpret_cast<unsigned int>(pZones)+SizeofZones)
        {
            if(static_cast<int>(zone->Type)==type)
            {
                if(!info.NumZones)info.pFirstZone=zone;
                info.pLastZone=reinterpret_cast<TrackPathZone*>(reinterpret_cast<char*>(zone)+zone->MemoryImageSize);
                ++info.NumZones;
            }
            zone=reinterpret_cast<TrackPathZone*>(reinterpret_cast<char*>(zone)+zone->MemoryImageSize);
        }
    }
    NotifyGameZonesChanged();
}
// PC 00722E10 | PS2 ResetZoneVisitInfos__16TrackPathManager
void TrackPathManager::ResetZoneVisitInfos()
{
    TrackPathZone* zone=pZones;
    while(reinterpret_cast<unsigned int>(zone)<reinterpret_cast<unsigned int>(pZones)+SizeofZones)
    {
        zone->VisitInfo=0;
        zone=reinterpret_cast<TrackPathZone*>(reinterpret_cast<char*>(zone)+zone->MemoryImageSize);
    }
}
// PC 00722E40 | PS2 IsPointOnBoundary__13TrackPathZonePC8bVector2
bool TrackPathZone::IsPointOnBoundary(const bVector2* point)
{
    for(int i=0;i<NumPoints;++i)if(bEqual(Points+i,point,0.001f))return true;
    return false;
}
// PC 007232F0 | PS2 IsPointInside__13TrackPathZonePC8bVector2
bool TrackPathZone::IsPointInside(const bVector2* point)
{
    return bIsPointInPoly(point,Points,NumPoints);
}
// PC 00722E90 | PS2 GetOpposite__13TrackPathZoneP8bVector2T1T1T1
void TrackPathZone::GetOpposite(bVector2* in0,bVector2* in1,bVector2* opp0,bVector2* opp1)
{
    bVector2 direction(in0->x-in1->x, in0->y-in1->y);
    bNormalize(&direction,&direction);
    float best=0.0f;
    int selected=0;
    for(int i=0;i<NumPoints;++i)
    {
        const bVector2& a=Points[i%NumPoints];
        const bVector2& b=Points[(i+1)%NumPoints];
        if(a.x==in0->x&&a.y==in0->y&&b.x==in1->x&&b.y==in1->y)continue;
        if(a.x==in1->x&&a.y==in1->y&&b.x==in0->x&&b.y==in0->y)continue;
        bVector2 edge(a.x-b.x, a.y-b.y);
        bNormalize(&edge,&edge);
        float alignment=std::fabs(edge.x*direction.x+edge.y*direction.y);
        if(alignment>best){best=alignment;selected=i;}
    }
    *opp0=Points[selected%NumPoints];
    *opp1=Points[(selected+1)%NumPoints];
}
// PC 00723330 | PS2 GetSegmentNextTo__13TrackPathZoneP8bVector2T1T1
float TrackPathZone::GetSegmentNextTo(bVector2* point,bVector2* s0,bVector2* s1)
{
    int selectedFirst=-1,selectedSecond=-1;
    float closest=99999.0f;
    for(int i=0;i<NumPoints;++i)
    {
        const bVector2& a=Points[i%NumPoints];
        const bVector2& b=Points[(i+1)%NumPoints];
        bVector2 difference(a.x-point->x, a.y-point->y);
        bVector2 normal(b.y-a.y, -(b.x-a.x));
        bNormalize(&normal,&normal);
        float distance=normal.x*difference.x+normal.y*difference.y;
        float negativeScale=-1.1f*distance,positiveScale=1.1f*distance;
        bVector2 negativeOffset(normal.x*negativeScale, normal.y*negativeScale);
        bVector2 positiveOffset(normal.x*positiveScale, normal.y*positiveScale);
        bVector2 negativePoint(point->x+negativeOffset.x, point->y+negativeOffset.y);
        bVector2 positivePoint(point->x+positiveOffset.x, point->y+positiveOffset.y);
        float magnitude=std::fabs(distance);
        if(magnitude<closest&&(bIsPointInPoly(&negativePoint,Points,NumPoints)||bIsPointInPoly(&positivePoint,Points,NumPoints)))
        {closest=magnitude;selectedFirst=i%NumPoints;selectedSecond=(i+1)%NumPoints;}
    }
    if (selectedFirst==-1) return -1.0f;
    if (selectedSecond==-1) return -1.0f;
    *s0=Points[selectedFirst];*s1=Points[selectedSecond];
    return closest;
}
// PC 007273C0 | PS2 Loader__16TrackPathManagerP6bChunk
int TrackPathManager::Loader(bChunk* chunk)
{
    if(chunk->ID==0x80034147u)
    {
        bChunk* end=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size);
        for(bChunk* sub=chunk+1;sub!=end;
            sub=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(sub+1)+sub->Size))
            if(sub->ID==0x3414au)
            {
                pZones=reinterpret_cast<TrackPathZone*>(sub+1);
                SizeofZones=sub->Size;
                NumZones=0;
                TrackPathZone* zone=pZones;
                while(reinterpret_cast<unsigned int>(zone)<reinterpret_cast<unsigned int>(pZones)+SizeofZones)
                {
                    ++NumZones;
                    zone=reinterpret_cast<TrackPathZone*>(reinterpret_cast<char*>(zone)+zone->MemoryImageSize);
                }
            }
        BuildZoneInfoTable();
        return 1;
    }
    if(chunk->ID==0x3414du)
    {
        pBarriers=reinterpret_cast<TrackPathBarrier*>(chunk+1);
        NumBarriers=static_cast<unsigned int>(chunk->Size)/24u;
        return 1;
    }
    return 0;
}
// PC 00727670 | PS2 LoaderTrackPath__FP6bChunk
int LoaderTrackPath(bChunk* chunk)
{
    return TheTrackPathManager.Loader(chunk);
}
// PC 00723320 | PS2 UnloaderTrackPath__FP6bChunk
int UnloaderTrackPath(bChunk* chunk)
{
    return TheTrackPathManager.Unloader(chunk);
}
// PC 00727480 | PS2 FindZone__16TrackPathManagerPC8bVector218eTrackPathZoneTypeP13TrackPathZone
#pragma optimize("y", off)
TrackPathZone* TrackPathManager::FindZone(const bVector2* position,eTrackPathZoneType zone_type,TrackPathZone* prev_zone)
{
    ZoneInfo& info=ZoneInfoTable[static_cast<int>(zone_type)];
    bool useCache=false;
    if(position)
    {
        if(bBoundingBoxIsInside(&info.CachedBBoxMin,&info.CachedBBoxMax,position,0.0f))
            useCache=info.NumCachedZones<=8;
        else
        {
            info.CachedBBoxMin.x=position->x-64.0f;
            info.CachedBBoxMin.y=position->y-64.0f;
            info.CachedBBoxMax.x=position->x+64.0f;
            info.CachedBBoxMax.y=position->y+64.0f;
            info.NumCachedZones=0;
            ++info.NumCacheRebuilds;
            for(TrackPathZone* zone=info.pFirstZone;
                reinterpret_cast<unsigned int>(zone)<reinterpret_cast<unsigned int>(info.pLastZone);
                zone=reinterpret_cast<TrackPathZone*>(reinterpret_cast<char*>(zone)+zone->MemoryImageSize))
                if(bBoundingBoxOverlapping(&info.CachedBBoxMin,&info.CachedBBoxMax,&zone->BBoxMin,&zone->BBoxMax))
                {
                    if(info.NumCachedZones<8)
                    {
                        zone->CachedIndex=static_cast<signed char>(info.NumCachedZones);
                        info.CachedZones[info.NumCachedZones]=zone;
                    }
                    ++info.NumCachedZones;
                }
            useCache=info.NumCachedZones<=8;
            if(info.NumCachedZones>MostCachedZones)MostCachedZones=info.NumCachedZones;
        }
    }
    if(!useCache)
    {
        ++info.NumFullRebuilds;
        TrackPathZone* zone=prev_zone?reinterpret_cast<TrackPathZone*>(reinterpret_cast<char*>(prev_zone)+prev_zone->MemoryImageSize):info.pFirstZone;
        for(;reinterpret_cast<unsigned int>(zone)<reinterpret_cast<unsigned int>(info.pLastZone);
            zone=reinterpret_cast<TrackPathZone*>(reinterpret_cast<char*>(zone)+zone->MemoryImageSize))
            if(!position||(bBoundingBoxIsInside(&zone->BBoxMin,&zone->BBoxMax,position,0.0f)&&zone->IsPointInside(position)))return zone;
    }
    else
    {
        ++info.NumCacheHits;
        for(int i=prev_zone?prev_zone->CachedIndex+1:0;i<info.NumCachedZones;++i)
        {
            TrackPathZone* zone=info.CachedZones[i];
            if(bBoundingBoxIsInside(&zone->BBoxMin,&zone->BBoxMax,position,0.0f)&&zone->IsPointInside(position))return zone;
        }
    }
    return 0;
}
#pragma optimize("", on)


void TrackPathInitRemoteCaffeineConnection() {}

bChunkLoader bChunkLoaderTrackPath(0x80034147u, LoaderTrackPath, UnloaderTrackPath);
bChunkLoader bChunkLoaderTrackPathBarriers(0x0003414Du, LoaderTrackPath, UnloaderTrackPath);

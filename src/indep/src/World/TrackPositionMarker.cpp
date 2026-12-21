#include "Track.hpp"
#include "TrackInfo.hpp"
#include "../../bware/inc/bware.hpp"

void NotifyTrackMarkersChanged();

// PC 007270B0 | PS2 LoaderTrackPositionMarkers__FP6bChunk
int LoaderTrackPositionMarkers(bChunk* chunk)
{
    if(chunk->ID!=0x34146)return 0;
    TrackPositionMarker* markers=reinterpret_cast<TrackPositionMarker*>(chunk->GetAlignedData(16));
    int count=(reinterpret_cast<char*>(chunk+1)+chunk->Size-reinterpret_cast<char*>(markers))/sizeof(TrackPositionMarker);
    for(int i=0;i<count;++i)TrackPositionMarkerList.AddTail(&markers[i]);
    NotifyTrackMarkersChanged();
    return 1;
}
// PC 00727110 | PS2 UnloaderTrackPositionMarkers__FP6bChunk
int UnloaderTrackPositionMarkers(bChunk* chunk)
{
    if(chunk->ID!=0x34146)return 0;
    TrackPositionMarker* markers=reinterpret_cast<TrackPositionMarker*>(chunk->GetAlignedData(16));
    int count=(reinterpret_cast<char*>(chunk+1)+chunk->Size-reinterpret_cast<char*>(markers))/sizeof(TrackPositionMarker);
    for(int i=0;i<count;++i)markers[i].Remove();
    NotifyTrackMarkersChanged();
    return 1;
}
// PC 00727170 | PS2 GetNumTrackPositionMarkers__FiUi
int GetNumTrackPositionMarkers(int track_number,unsigned int name_hash)
{
    int count=0;
    for(bNode* node=TrackPositionMarkerList.HeadNode.Next;node!=&TrackPositionMarkerList.HeadNode;node=node->Next)
    {
        TrackPositionMarker* marker=static_cast<TrackPositionMarker*>(node);
        if(marker->NameHash==name_hash&&(track_number==0||marker->TrackNumber==track_number))++count;
    }
    return count;
}
// PC 007271B0 | PS2 GetNumTrackPositionMarkers__FiPCc
int GetNumTrackPositionMarkers(int track_number,const char* name)
{
    return GetNumTrackPositionMarkers(track_number,bStringHash(name));
}
// PC 007271D0 | PS2 GetNumTrackPositionMarkers__FUi
int GetNumTrackPositionMarkers(unsigned int name_hash)
{
    int track=TrackInfo::LoadedTrackInfo?TrackInfo::LoadedTrackInfo->TrackNumber:0;
    return GetNumTrackPositionMarkers(track,name_hash);
}
// PC 00727200 | PS2 GetNumTrackPositionMarkers__FPCc
int GetNumTrackPositionMarkers(const char* name)
{
    unsigned int hash=bStringHash(name);
    int track=TrackInfo::LoadedTrackInfo?TrackInfo::LoadedTrackInfo->TrackNumber:0;
    return GetNumTrackPositionMarkers(track,hash);
}
// PC 00727240 | PS2 ForEachTrackPositionMarker__FPFP19TrackPositionMarkerUi_bUi
void ForEachTrackPositionMarker(TrackPositionMarkerCallback callback,unsigned int tag)
{
    for(bNode* node=TrackPositionMarkerList.HeadNode.Next;node!=&TrackPositionMarkerList.HeadNode;node=node->Next)
        if(!callback(static_cast<TrackPositionMarker*>(node),tag))break;
}
// PC 00727280 | PS2 GetTrackPositionMarker__FiUii
TrackPositionMarker* GetTrackPositionMarker(int track_number,unsigned int name_hash,int index)
{
    int count=0;
    for(bNode* node=TrackPositionMarkerList.HeadNode.Next;node!=&TrackPositionMarkerList.HeadNode;node=node->Next)
    {
        TrackPositionMarker* marker=static_cast<TrackPositionMarker*>(node);
        if(marker->NameHash==name_hash&&(marker->TrackNumber==0||marker->TrackNumber==track_number))
        {
            if(count==index)return marker;
            ++count;
        }
    }
    return 0;
}
// PC 007272D0 | PS2 GetTrackPositionMarker__FiPCci
TrackPositionMarker* GetTrackPositionMarker(int track_number,const char* name,int index)
{
    return GetTrackPositionMarker(track_number,bStringHash(name),index);
}
// PC 00727300 | PS2 GetTrackPositionMarker__FUii
TrackPositionMarker* GetTrackPositionMarker(unsigned int name_hash,int index)
{
    int track=TrackInfo::LoadedTrackInfo?TrackInfo::LoadedTrackInfo->TrackNumber:0;
    return GetTrackPositionMarker(track,name_hash,index);
}
// PC 00727340 | PS2 GetTrackPositionMarker__FPCci
TrackPositionMarker* GetTrackPositionMarker(const char* name,int index)
{
    unsigned int hash=bStringHash(name);
    int track=TrackInfo::LoadedTrackInfo?TrackInfo::LoadedTrackInfo->TrackNumber:0;
    return GetTrackPositionMarker(track,hash,index);
}

// Original global017486C0; native9AA494 uses the actual self-linked list lifetime.
#pragma bss_seg(push, ".bss$W52")
bTList<TrackPositionMarker> TrackPositionMarkerList;
#pragma bss_seg(pop)

bChunkLoader bChunkLoaderTrackPositionMarkers(0x00034146u, LoaderTrackPositionMarkers, UnloaderTrackPositionMarkers);

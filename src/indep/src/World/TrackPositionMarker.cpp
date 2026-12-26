#include "../Identifiers/Resources.hpp"
#include "Track.hpp"
#include "TrackInfo.hpp"
#include "../../bware/inc/bware.hpp"

void NotifyTrackMarkersChanged();

int LoaderTrackPositionMarkers(bChunk* chunk)
{
    if(chunk->ID!=WORLD_CHUNK_TRACK_POSITION_MARKERS)return 0;
    TrackPositionMarker* markers=reinterpret_cast<TrackPositionMarker*>(chunk->GetAlignedData(16));
    int count=(reinterpret_cast<char*>(chunk+1)+chunk->Size-reinterpret_cast<char*>(markers))/sizeof(TrackPositionMarker);
    for(int i=0;i<count;++i)TrackPositionMarkerList.AddTail(&markers[i]);
    NotifyTrackMarkersChanged();
    return 1;
}

int UnloaderTrackPositionMarkers(bChunk* chunk)
{
    if(chunk->ID!=WORLD_CHUNK_TRACK_POSITION_MARKERS)return 0;
    TrackPositionMarker* markers=reinterpret_cast<TrackPositionMarker*>(chunk->GetAlignedData(16));
    int count=(reinterpret_cast<char*>(chunk+1)+chunk->Size-reinterpret_cast<char*>(markers))/sizeof(TrackPositionMarker);
    for(int i=0;i<count;++i)markers[i].Remove();
    NotifyTrackMarkersChanged();
    return 1;
}

int GetNumTrackPositionMarkers(int track_number,unsigned int name_hash)
{
    int count=0;
    for(bNode* listNode=TrackPositionMarkerList.HeadNode.Next;listNode!=&TrackPositionMarkerList.HeadNode;listNode=listNode->Next)
    {
        TrackPositionMarker* marker=static_cast<TrackPositionMarker*>(listNode);
        if(marker->NameHash==name_hash&&(track_number==0||marker->TrackNumber==track_number))++count;
    }
    return count;
}

int GetNumTrackPositionMarkers(int track_number,const char* name)
{
    return GetNumTrackPositionMarkers(track_number,bStringHash(name));
}

int GetNumTrackPositionMarkers(unsigned int name_hash)
{
    int track=TrackInfo::LoadedTrackInfo?TrackInfo::LoadedTrackInfo->TrackNumber:0;
    return GetNumTrackPositionMarkers(track,name_hash);
}

int GetNumTrackPositionMarkers(const char* name)
{
    unsigned int hash=bStringHash(name);
    int track=TrackInfo::LoadedTrackInfo?TrackInfo::LoadedTrackInfo->TrackNumber:0;
    return GetNumTrackPositionMarkers(track,hash);
}

void ForEachTrackPositionMarker(TrackPositionMarkerCallback callback,unsigned int tag)
{
    for(bNode* listNode=TrackPositionMarkerList.HeadNode.Next;listNode!=&TrackPositionMarkerList.HeadNode;listNode=listNode->Next)
        if(!callback(static_cast<TrackPositionMarker*>(listNode),tag))break;
}

TrackPositionMarker* GetTrackPositionMarker(int track_number,unsigned int name_hash,int index)
{
    int count=0;
    for(bNode* listNode=TrackPositionMarkerList.HeadNode.Next;listNode!=&TrackPositionMarkerList.HeadNode;listNode=listNode->Next)
    {
        TrackPositionMarker* marker=static_cast<TrackPositionMarker*>(listNode);
        if(marker->NameHash==name_hash&&(marker->TrackNumber==0||marker->TrackNumber==track_number))
        {
            if(count==index)return marker;
            ++count;
        }
    }
    return 0;
}

TrackPositionMarker* GetTrackPositionMarker(int track_number,const char* name,int index)
{
    return GetTrackPositionMarker(track_number,bStringHash(name),index);
}

TrackPositionMarker* GetTrackPositionMarker(unsigned int name_hash,int index)
{
    int track=TrackInfo::LoadedTrackInfo?TrackInfo::LoadedTrackInfo->TrackNumber:0;
    return GetTrackPositionMarker(track,name_hash,index);
}

TrackPositionMarker* GetTrackPositionMarker(const char* name,int index)
{
    unsigned int hash=bStringHash(name);
    int track=TrackInfo::LoadedTrackInfo?TrackInfo::LoadedTrackInfo->TrackNumber:0;
    return GetTrackPositionMarker(track,hash,index);
}

#pragma bss_seg(push, ".bss$W52")
bTList<TrackPositionMarker> TrackPositionMarkerList;
#pragma bss_seg(pop)

bChunkLoader bChunkLoaderTrackPositionMarkers(WORLD_CHUNK_TRACK_POSITION_MARKERS_UINT, LoaderTrackPositionMarkers, UnloaderTrackPositionMarkers);

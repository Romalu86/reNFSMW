#include "../Identifiers/Resources.hpp"
#include "TrackInfo.hpp"

#pragma bss_seg(push, ".bss$860")
TrackInfo* TrackInfo::TrackInfoTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$861")
int TrackInfo::NumTrackInfo;
#pragma bss_seg(pop)
int TrackInfo::MaxTrackInfo;
TrackInfo* TrackInfo::LoadedTrackInfo;

#pragma optimize("s", on)
TrackInfo* TrackInfo::GetTrackInfo(int track_number)
{
    for(int i=0;i<NumTrackInfo;++i)
        if(TrackInfoTable[i].TrackNumber==track_number)return &TrackInfoTable[i];
    return 0;
}
#pragma optimize("", on)

TrackInfo* TrackInfo::GetNthTrackInfo(int n)
{
    if(!TrackInfoTable||n<0||n>=NumTrackInfo)return 0;
    return TrackInfoTable+n;
}

int TrackInfo::LoaderTrackInfo(bChunk* chunk)
{
    if (chunk->ID == WORLD_CHUNK_TRACK_INFO) {
        TrackInfoTable=reinterpret_cast<TrackInfo*>(chunk+1);
        NumTrackInfo=static_cast<unsigned int>(chunk->Size)/sizeof(TrackInfo);
        return 1;
    }
    return 0;
}

int TrackInfo::UnloaderTrackInfo(bChunk* chunk)
{
    if(chunk->ID!=WORLD_CHUNK_TRACK_INFO)return 0;
    TrackInfoTable=0;
    NumTrackInfo=0;
    return 1;
}

#pragma bss_seg(push, ".bss$X58")
bChunkLoader bChunkLoaderTrackInfo(WORLD_CHUNK_TRACK_INFO_UINT, TrackInfo::LoaderTrackInfo, TrackInfo::UnloaderTrackInfo);
#pragma bss_seg(pop)

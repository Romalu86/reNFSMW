#include "TrackInfo.hpp"

#pragma bss_seg(push, ".bss$860")
TrackInfo* TrackInfo::TrackInfoTable;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$861")
int TrackInfo::NumTrackInfo;
#pragma bss_seg(pop)
int TrackInfo::MaxTrackInfo;
TrackInfo* TrackInfo::LoadedTrackInfo;

// PC 00722840 | PS2 GetTrackInfo__9TrackInfoi
#pragma optimize("s", on)
TrackInfo* TrackInfo::GetTrackInfo(int track)
{
    for(int i=0;i<NumTrackInfo;++i)
        if(TrackInfoTable[i].TrackNumber==track)return &TrackInfoTable[i];
    return 0;
}
#pragma optimize("", on)
// PC 00722880 | PS2 GetNthTrackInfo__9TrackInfoi
TrackInfo* TrackInfo::GetNthTrackInfo(int n)
{
    if(!TrackInfoTable||n<0||n>=NumTrackInfo)return 0;
    return TrackInfoTable+n;
}
// PC 007228B0 | PS2 LoaderTrackInfo__9TrackInfoP6bChunk
int TrackInfo::LoaderTrackInfo(bChunk* chunk)
{
    if (chunk->ID == 0x34201) {
        TrackInfoTable=reinterpret_cast<TrackInfo*>(chunk+1);
        NumTrackInfo=static_cast<unsigned int>(chunk->Size)/sizeof(TrackInfo);
        return 1;
    }
    return 0;
}
// PC 007228E0 | PS2 UnloaderTrackInfo__9TrackInfoP6bChunk
int TrackInfo::UnloaderTrackInfo(bChunk* chunk)
{
    if(chunk->ID!=0x34201)return 0;
    TrackInfoTable=0;
    NumTrackInfo=0;
    return 1;
}

#pragma bss_seg(push, ".bss$X58")
bChunkLoader bChunkLoaderTrackInfo(0x00034201u, TrackInfo::LoaderTrackInfo, TrackInfo::UnloaderTrackInfo);
#pragma bss_seg(pop)

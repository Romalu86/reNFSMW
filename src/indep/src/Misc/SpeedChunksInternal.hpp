#pragma once
#include "../../bware/inc/bware.hpp"
struct PcChunkNameEntry { int id; const char* name; };
extern PcChunkNameEntry pcChunkNameTable[1];
extern char pcUnknownChunkNames[4][20];
extern unsigned int pcUnknownChunkNameIndex;
inline const char* GetChunkName(int bchunk_id)
{
    for(int i=0;i<1;++i)
        if(pcChunkNameTable[i].id==bchunk_id)
            return pcChunkNameTable[i].name;
    pcUnknownChunkNameIndex=(pcUnknownChunkNameIndex+1u)&3u;
    bSPrintf(pcUnknownChunkNames[pcUnknownChunkNameIndex],"BCHUNK_0x%08X",bchunk_id);
    return pcUnknownChunkNames[pcUnknownChunkNameIndex];
}

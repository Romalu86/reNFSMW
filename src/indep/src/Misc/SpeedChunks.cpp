#include "../../bware/inc/bChunk.hpp"
#include "../../bware/inc/bware.hpp"

// Native008F7EF8 has exactly one ID/name pair. These PC data spellings are provisional.
#include "SpeedChunksInternal.hpp"
PcChunkNameEntry pcChunkNameTable[1]={{0,"BCHUNK_NULL"}};
char pcUnknownChunkNames[4][20]; // Native00925EA0, zero-fill.
#pragma bss_seg(".bss$130")
unsigned int pcUnknownChunkNameIndex; // Native00925EF0.
#pragma bss_seg(MW_ZERO_SECTION)



int GetChunkID(const char* chunk_name)
{
    for(int i=0;i<1;++i)
        if(bStrCmp(pcChunkNameTable[i].name,chunk_name)==0)
            return pcChunkNameTable[i].id;
    return -1;
}

int GetRequiredChunkAlignment(int bchunk_id)
{
    if (bchunk_id == 0x33320003) return 4096;
    if (bchunk_id == 0x33320002) return 128;
    if (bchunk_id == 0x0003B400) return 128;
    if (bchunk_id == 0x00134802) return 32;
    if (bchunk_id == 0x00134B04) return 128;
    if (bchunk_id == 0x00134B01) return 128;
    if (bchunk_id == 0x00134B03) return 32;
    return 16;
}

int GetRequiredChunkAlignment(bChunk* chunks,int sizeof_chunks)
{
    int max_alignment=16;
    bChunk* last_chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunks)+sizeof_chunks);
    for(bChunk* chunk=chunks;chunk<last_chunk;
        chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
    {
        const int alignment=(chunk->ID&0x80000000u)
            ? GetRequiredChunkAlignment(chunk->GetFirstChunk(),chunk->GetSize())
            : GetRequiredChunkAlignment(static_cast<int>(chunk->ID));
        if(alignment>max_alignment) max_alignment=alignment;
    }
    return max_alignment;
}

int GetMaxRequiredChunkAlignment(const char* platform_name)
{
    return bStrICmp(platform_name,"XENON")==0 ? 4096 : 128;
}

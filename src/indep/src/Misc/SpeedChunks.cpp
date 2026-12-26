#include "../Identifiers/MemoryFlags.hpp"
#include "../Identifiers/Resources.hpp"
#include "../../bware/inc/bChunk.hpp"
#include "../../bware/inc/bware.hpp"

#include "SpeedChunksInternal.hpp"
PcChunkNameEntry pcChunkNameTable[1]={{0,"BCHUNK_NULL"}};
char pcUnknownChunkNames[4][20];
#pragma bss_seg(".bss$130")
unsigned int pcUnknownChunkNameIndex;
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
    if (bchunk_id == CHUNK_TEXTURE_STREAM_PIXELS) return 4096;
    if (bchunk_id == CHUNK_TEXTURE_PIXELS) return 128;
    if (bchunk_id == CHUNK_ALIGNED_WORLD_DATA) return 128;
    if (bchunk_id == CHUNK_PLATFORM_MESH_DATA) return 32;
    if (bchunk_id == CHUNK_PLATFORM_GEOMETRY_EXTRAS) return 128;
    if (bchunk_id == CHUNK_GEOMETRY_VERTICES) return 128;
    if (bchunk_id == CHUNK_GEOMETRY_INDICES) return 32;
    return 16;
}

int GetRequiredChunkAlignment(bChunk* chunks,int sizeof_chunks)
{
    int max_alignment=16;
    bChunk* last_chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunks)+sizeof_chunks);
    for(bChunk* chunk=chunks;chunk<last_chunk;
        chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size))
    {
        const int alignment=(chunk->ID&CHUNK_CONTAINER_BIT)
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

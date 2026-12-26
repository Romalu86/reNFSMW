#include "../../Identifiers/MemoryFlags.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "FeMinimapStreamer.hpp"
ChoppedMiniMapManager* gChoppedMiniMapManager;
#include "../../../bware/inc/bware.hpp"
#include "../../misc/ResourceLoader.hpp"
struct LZHeader { unsigned int ID; unsigned char Version,HeaderSize; unsigned short Flags; unsigned int UncompressedSize,CompressedSize; };
unsigned int LZDecompress(unsigned char* pSrc,unsigned char* pDst);

void ChoppedMiniMapManager::Init()
{
    if (!gChoppedMiniMapManager)
        gChoppedMiniMapManager = ::new (__FILE__, __LINE__) ChoppedMiniMapManager(9);
}

ChoppedMiniMapManager::ChoppedMiniMapManager(int numSections)
{
    NumSections = numSections; LoadingChopNum = 0;
    for (int i=0;i<64;++i) CompressedMiniMaps[i] = 0;
}

ChoppedMiniMapManager::~ChoppedMiniMapManager()
{
    NumSections = 0; LoadingChopNum = 0;
}

int ChoppedMiniMapManager::Loader(bChunk* chunk)
{
    if (chunk->ID == FE_KEY_MINIMAP_CHUNK)
    {
        CompressedMiniMaps[LoadingChopNum] = reinterpret_cast<LZHeader*>(chunk->GetData());
        ++LoadingChopNum;
        return 1;
    }
    return 0;
}

int ChoppedMiniMapManager::Unloader(bChunk* chunk)
{
    if (chunk->ID != FE_KEY_MINIMAP_CHUNK) return 0;
    --LoadingChopNum; CompressedMiniMaps[LoadingChopNum] = 0;
    if (LoadingChopNum == 0) UncompressMaps(0,0);
    return 1;
}

void ChoppedMiniMapManager::SetMapHeader(char* header)
{
    bSNPrintf(map_header,64,header);
}

void ChoppedMiniMapManager::GetTextureName(char* buffer, int buffer_size, int chop_num)
{
    bSNPrintf(buffer,buffer_size,"%s_CHOP%d",map_header,chop_num);
}

int ChoppedMiniMapManager::CountAllocated()
{
    int allocated=0;
    for (int i=0;i<NumSections;++i) if (UncompressedMiniMaps[i].Chunks) ++allocated;
    return allocated;
}

void ChoppedMiniMapManager::UncompressMaps(short* chop_nums, int num_chops)
{
    for (int i=0;i<NumSections;++i)
    {
        UncompressedMiniMap& section=UncompressedMiniMaps[i];
        if (section.Chunks)
        {
            int found=-1;
            for (int j=0;j<num_chops;++j)
                if (chop_nums[j] == static_cast<short>(section.ChopNum)) { found=j; break; }
            if (found < 0)
            {
                UnloadChunks(section.Chunks,section.SizeofChunks,"MiniMap Chop");
                bFree(section.Chunks); section.Chunks=0; section.SizeofChunks=0;
            }
        }
    }
    for (int i=0;i<num_chops;++i)
    {
        int chop=chop_nums[i]; UncompressedMiniMap* free_section=0; int j;
        for (j=0;j<NumSections;++j)
        {
            UncompressedMiniMap& section=UncompressedMiniMaps[j];
            if (section.Chunks && section.ChopNum == chop) break;
            if (!section.Chunks) free_section=&section;
        }
        if (j == NumSections && chop >= 0)
        {
            LZHeader* compressed=CompressedMiniMaps[chop];
            if (compressed)
            {
                free_section->ChopNum=chop; free_section->SizeofChunks=compressed->UncompressedSize;
                free_section->Chunks=static_cast<bChunk*>(bMalloc(free_section->SizeofChunks,B_MEMORY_ALIGN_128));
                LZDecompress(reinterpret_cast<unsigned char*>(compressed),reinterpret_cast<unsigned char*>(free_section->Chunks));
                LoadChunks(free_section->Chunks, free_section->SizeofChunks, "MiniMap Chop embedded");
            }
        }
    }
}

void ChoppedMiniMapManager::Resize(int newNumSections )
{
    for (int i=0;i<NumSections;++i)
    {
        UncompressedMiniMap& section=UncompressedMiniMaps[i];
        if (section.Chunks)
        {
            UnloadChunks(section.Chunks,section.SizeofChunks,"MiniMap Chop");
            bFree(section.Chunks); section.Chunks=0; section.SizeofChunks=0;
        }
    }
}

void ChoppedMiniMapManager::Close()
{
    delete gChoppedMiniMapManager;
}

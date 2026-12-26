#pragma once
#include "../../../bware/inc/bChunk.hpp"
struct LZHeader;
class UncompressedMiniMap
{
public:
    int ChopNum; bChunk* Chunks; int SizeofChunks;
    UncompressedMiniMap();
};

class ChoppedMiniMapManager
{
public:
    ChoppedMiniMapManager(int numSections); ~ChoppedMiniMapManager();
    static void Init(); static void Close(); void Resize(int newNumSections); bool IsLoaded();
    int Loader(bChunk* chunk); int Unloader(bChunk* chunk); void GetTextureName(char* buffer,int buffer_size,int chop_num);
    int CountAllocated(); void UncompressMaps(short* chop_nums,int num_chops); void RemoveUncompressedMaps(); void SetMapHeader(char* header);
private:
    int LoadingChopNum,NumSections; char map_header[64];
    LZHeader* CompressedMiniMaps[64]; UncompressedMiniMap UncompressedMiniMaps[9];
};
extern ChoppedMiniMapManager* gChoppedMiniMapManager;

inline UncompressedMiniMap::UncompressedMiniMap() : ChopNum(0),Chunks(0),SizeofChunks(0) {}

inline void ChoppedMiniMapManager::RemoveUncompressedMaps()
{
    UncompressMaps(0,0);
}

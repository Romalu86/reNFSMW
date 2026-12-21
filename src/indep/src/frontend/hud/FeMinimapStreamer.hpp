#pragma once
#include "../../../bware/inc/bChunk.hpp"
struct LZHeader;
class UncompressedMiniMap
{
public:
    int ChopNum; bChunk* Chunks; int SizeofChunks;
    UncompressedMiniMap();
};
// Native storage1B4; nine original cache slots,64 compressed references.
class ChoppedMiniMapManager
{
public:
    ChoppedMiniMapManager(int); ~ChoppedMiniMapManager();
    static void Init(); static void Close(); void Resize(int); bool IsLoaded();
    int Loader(bChunk*); int Unloader(bChunk*); void GetTextureName(char*,int,int);
    int CountAllocated(); void UncompressMaps(short*,int); void RemoveUncompressedMaps(); void SetMapHeader(char*);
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

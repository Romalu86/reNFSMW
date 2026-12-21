#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bChunk.hpp"
#include "../../bware/inc/bSlotPool.hpp"

class ResourceFile;
struct eSolidListHeader;
struct TexturePackHeader;
class eStreamPackLoader;
extern SlotPool* eStreamingPackSlotPool;
struct eStreamingEntry
{
    unsigned int NameHash;
    unsigned int ChunkByteOffset;
    int ChunkByteSize;
    int UncompressedSize;
    unsigned char UserFlags;
    unsigned char Flags;
    unsigned short RefCount;
    unsigned char* ChunkData;
};
struct eStreamingPackHeaderLoadingInfo
{
    int HeaderChunksSize;
    int HeaderChunksMemCopied;
    void (*LoadingDoneCallback)(unsigned int);
    unsigned int LoadingDoneCallbackParam;
};
class eStreamingPack : public bTNode<eStreamingPack>
{
public:
    const char* Filename;
    short HeaderMemoryPoolNum;
    signed char DisabledFlag;
    eStreamingPackHeaderLoadingInfo* LoadingInfo;
    int HeaderLoaded;
    int HeaderSize;
    bChunk* HeaderChunks;
    ResourceFile* pResourceFile;
    eStreamingEntry* StreamingEntryTable;
    int StreamingEntryNumEntries;
    int NumLoadsPending;
    int NumLoadedStreamingEntries;
    int NumLoadedBytes;
    int RefCount;
    eSolidListHeader* SolidListHeader;
    TexturePackHeader* pTexturePackHeader;
    // PC 004FB100..004FB115. PS2 __dl__14eStreamingPackPv.
    static void operator delete(void* ptr) { bFree(eStreamingPackSlotPool,ptr); }
    static void* operator new(unsigned int) { return bOMalloc(eStreamingPackSlotPool); }
    void RegisterLoadStreamingEntry(eStreamingEntry* entry)
    { ++NumLoadedStreamingEntries; NumLoadedBytes+=entry->ChunkByteSize; }
    void RegisterUnloadStreamingEntry(eStreamingEntry* entry)
    { --NumLoadedStreamingEntries; NumLoadedBytes-=entry->ChunkByteSize; }
    void InitForHibernation();
    bool IsHeaderInMemoryPool(void* base, int size);
    int GetHeaderMemoryEntries(void** entries, int count);
};
struct eStreamingPackHeaderLoadingInfoPhase1
{
    const char* Filename;
    bChunk* TempHeaderChunks;
    int NextLoadPosition;
    int NextLoadAmount;
};
struct eStreamingPackHeaderLoadingInfoPhase2
{
    const char* Filename;
    bChunk* HeaderChunks;
    int HeaderChunksMemCopied;
    eStreamingPack* pStreamingPack;
    eStreamingEntry* StreamingEntryTable;
    int StreamingEntryNumEntries;
    eSolidListHeader* SolidListHeader;
    TexturePackHeader* pTexturePackHeader;
    int LoadResourceFilePosition;
    int LoadResourceFileAmount;
};
struct eStreamingPackLoadTable
{
    signed char MemoryPoolNum;
    signed char Locked;
    short NumLoadsPending;
    void (*Callback)(unsigned int);
    unsigned int Param;
    eStreamPackLoader* StreamPackLoader;
};
struct eStreamPackLoadEntryInfo : public bTNode<eStreamPackLoadEntryInfo>
{
    eStreamingPack* StreamingPack;
    eStreamingEntry* StreamingEntry;
    unsigned int FileOffset;
};
class eStreamPackLoader
{
public:
    int RequiredChunkAlignment;
    void (*LoadedStreamingEntryCallback)(bChunk*,eStreamingEntry*,eStreamingPack*);
    void (*UnloadedStreamingEntryCallback)(bChunk*,eStreamingEntry*,eStreamingPack*);
    void (*LoadingHeaderPhase1Callback)(eStreamingPackHeaderLoadingInfoPhase1*);
    void (*LoadingHeaderPhase2Callback)(eStreamingPackHeaderLoadingInfoPhase2*);
    void (*UnloadingHeaderCallback)(eStreamingPack*);
    bTList<eStreamingPack> LoadedStreamingPackList;
    int PrintLoading;
    int PrintInventory;
    const char* (*DebugGetNameFunc)(unsigned int);
    int NumLoadedStreamingPacks;
    int NumLoadedStreamingEntries;
    int NumLoadedBytes;
    eStreamPackLoader(int,void (*)(bChunk*,eStreamingEntry*,eStreamingPack*),void (*)(bChunk*,eStreamingEntry*,eStreamingPack*),void (*)(eStreamingPackHeaderLoadingInfoPhase1*),void (*)(eStreamingPackHeaderLoadingInfoPhase2*),void (*)(eStreamingPack*));
    ~eStreamPackLoader();
    void RegisterLoadStreamingEntry(eStreamingEntry* entry)
    { ++NumLoadedStreamingEntries; NumLoadedBytes+=entry->ChunkByteSize; }
    void RegisterUnloadStreamingEntry(eStreamingEntry* entry)
    { --NumLoadedStreamingEntries; NumLoadedBytes-=entry->ChunkByteSize; }
    int GetMemoryEntries(unsigned int* hashes,int number,void** entries,int count);
    eStreamingPack* GetLoadedStreamingPack(const char* filename);
    eStreamingPack* GetLoadedStreamingPack(unsigned int hash);
    eStreamingEntry* GetStreamingEntry(unsigned int hash,eStreamingPack* pack);
    eStreamingEntry* GetStreamingEntry(unsigned int hash);
    bChunk* GetAlignedChunkDataPtr(unsigned char* data);
    eStreamingPackLoadTable* GetStreamPackLoadingTable();
    static void InternalLoadedStreamingEntryCallback(int loader,int status,int table);
    void InternalLoadStreamingEntry(eStreamingPackLoadTable*,eStreamingPack*,eStreamingEntry*);
    void LoadStreamingEntry(unsigned int* hashes,int number,void (*callback)(unsigned int),unsigned int parameter,int pool);
    void LoadStreamingEntry(unsigned int hash,void (*callback)(unsigned int),unsigned int parameter,int pool);
    void InternalUnloadStreamingEntry(eStreamingPack*,eStreamingEntry*);
    int IsLoaded(unsigned int hash);
    void UnloadStreamingEntry(unsigned int hash,eStreamingPack* pack);
    void UnloadStreamingEntry(unsigned int* hashes,int number);
    void UnloadAllStreamingEntries(const char* filename);
    int IsLoading(const char* filename);
    int TestLoadStreamingEntry(unsigned int* hashes,int number,int pool,bool assertOnFailure);
    bool DefragmentAllocation(void* memory);
    void WaitForLoadingToFinish(const char* filename);
    eStreamingPack* CreateStreamingPack(const char*,void (*)(unsigned int),unsigned int,int);
    static void InternalLoadingHeaderPhase1Callback(int loader,int status,int pack);
    static void InternalLoadingHeaderPhase2Callback(int loader,int status,int pack);
    static void InternalLoadingHeaderPhase3Callback(int pack);
    int DeleteStreamingPack(const char*);
    void PrintLoadedStreamPacks(int);
};
extern eStreamingPackLoadTable QueuedLoadingTables[64];
extern SlotPool* eStreamingPackSlotPool;
extern int AllowCompressedStreamingTexturesInThisPoolNum;
void InitStreamingPacks();
void CloseStreamingPacks();
void PrintStreamingPackMemoryWarning(const char*,int,int);
void* ScanHashTableKey32(unsigned int,void*,int,int,int);
void* ScanHashTableKey16(unsigned short,void*,int,int,int);
void* ScanHashTableKey8(unsigned char,void*,int,int,int);
int eStreamPackLoaderSortLoadEntries(eStreamPackLoadEntryInfo*,eStreamPackLoadEntryInfo*);

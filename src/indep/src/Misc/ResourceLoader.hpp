#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bChunk.hpp"
#include "../../bware/inc/bSlotPool.hpp"

class bFile;
struct LoadedHotFileEntry;
enum ResourceFileType
{
    RESOURCE_FILE_NONE = 0,
    RESOURCE_FILE_GLOBAL = 1,
    RESOURCE_FILE_FRONTEND = 2,
    RESOURCE_FILE_INGAME = 3,
    RESOURCE_FILE_TRACK = 4,
    RESOURCE_FILE_NIS = 5,
    RESOURCE_FILE_CAR = 6,
    RESOURCE_FILE_LANGUAGE = 7,
    RESOURCE_FILE_REPLAY = 8
};
extern SlotPool* ResourceFileSlotPool;

// Layout independently established by PC constructor and field accesses (80 bytes).
class ResourceFile : public bTNode<ResourceFile>
{
public:
    bool mEnableFreeMemory;
    ResourceFileType Type;
    int Flags;
    int FileOffset;
    int FileSize;
    const char* Filename;
    const char* HotFilename;
    const char* AllocationName;
    int AllocationParams;
    int FileTransfersInProgress;
    int LoadingFinishedFlag;
    void (*Callback)(int);
    int CallbackParam;
    bChunk* pFirstChunk;
    int SizeofChunks;
    LoadedHotFileEntry* pLoadedHotFileEntries;
    int NumLoadedHotFileEntries;
    int HotFileNumber;

    ResourceFile(const char* filename, ResourceFileType type, int flags, int fileOffset, int fileSize);
    ~ResourceFile();
    // PC 0064A420..0064A435. PS2 __dl__12ResourceFilePv.
    static void operator delete(void* memory) { bFree(ResourceFileSlotPool, memory); }
    static void* operator new(std::size_t size);
    int IsFinishedLoading();
    void CallCallback();
    const char* GetFilename();
    ResourceFileType GetType();
    void ChangeFilenameForHotChunking(const char* filename);
    void SetAllocationParams(int params, const char* name);
    // Original own ResourceLoader.hpp definition, PS2 FDR 1:008885C0.
    // Native inline body 0044A551..0044A563 retains SetAllocationParams.
    void AssignMemory(void* mem, int allocation_params, const char* debug_name)
    {
        pFirstChunk = static_cast<bChunk*>(mem);
        SetAllocationParams(allocation_params, debug_name);
    }
    void AllocateMemory(bool temporary);
    bool IsFreeMemoryEnabled();
    void SetFreeMemoryEnabled(bool enabled);
    void FreeMemory();
    void BeginLoading(void (*callback)(int), int parameter);
    void ManualUnload();
    void ManualReload(bChunk* chunks);
    void LoadResourceIfFileTransferFinished();
    static void FileTransferCallback(int parameter, int status);
    int GetSize(int id, int* count);
};

int IsChunkValid(bChunk* chunks, int size, const char* debugName);
int CallChunkLoader(bChunk* chunk);
int CallChunkUnloader(bChunk* chunk);
void LoadChunks(bChunk* chunks, int size, const char* debugName);
void UnloadChunks(bChunk* chunks, int size, const char* debugName);
void MoveChunksRange(bChunk* chunks, int size, int offset, const char* debugName);
void MoveChunks(bChunk* destination, bChunk* source, int size, const char* debugName);
void LoadEmbeddedChunks(bChunk* chunks, int size, const char* debugName);
bool IsTempChunk(bChunk* chunk);
int SplitPermTempChunks(bool temporary, bChunk* chunks, int size, unsigned char* output, int offset, int level);
void ClobberPermChunks(bChunk* chunks, int size);
void PostLoadFixup();
void HotChunksPostLoadFixup();
void ScratchPadMemCpy(void* destination, const void* source, unsigned int size);
bool LoadTempPermChunks(bChunk** chunks, int* size, int allocationParams, const char* debugName);
void InitResourceLoader();
void CloseResourceLoader();
ResourceFile* CreateResourceFile(const char* filename, ResourceFileType type, int flags, int fileOffset, int fileSize);
ResourceFile* LoadResourceFile(const char* filename, ResourceFileType type, int flags, void (*callback)(int), int parameter, int fileOffset, int fileSize);
void UnloadResourceFile(ResourceFile* file);
int ServiceResourceLoading();
int IsResourceLoadingComplete();
void WaitForResourceLoadingComplete();
void SetDelayedResourceCallback(void (*callback)(int), int parameter);
ResourceFile* FindResourceFile(const char* filename);
ResourceFile* FindResourceFile(ResourceFileType type);
int GetResourceFileSize(ResourceFileType type, int id, int* count);
int GetResourceFileSize(int id, int* count);
void PrintResourceFiles(ResourceFileType type);
bool IsCurrentlyHotChunking();

void EndianSwapChunkHeader(bChunk* chunk);
void EndianSwapChunkHeadersRecursive(bChunk* first,bChunk* end);

ResourceFile* PcLoadResourceFileDefaults(const char* filename,ResourceFileType type,int flags);

int PcGetChunkMovementOffset();
int PcIsChunkMovementActive();

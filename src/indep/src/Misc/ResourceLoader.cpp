#include "../Identifiers/CommonValues.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include "../Identifiers/Resources.hpp"
#include <cstring>
#include "../world/WCollisionAssets.h"
#include "ResourceLoader.hpp"
#include "bFile.hpp"
#include "QueuedFile.hpp"
#include "../../bware/inc/bware.hpp"
#include <new>
#include <stdint.h>
#include <string.h>

struct LZHeader;
int LZValidHeader(LZHeader* header);
unsigned int LZDecompress(unsigned char* source, unsigned char* destination);
void THREAD_yield(int ticks);
void eWaitUntilRenderingDone();
void eLightUpdateTextures();
void eFixUpTables();
#include "SpeedChunksInternal.hpp"
extern int eDirtyTextures;
#pragma bss_seg(push, ".bss$W13")
bool PostLoadFixupDisabled;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$305")
int ChunkMovementOffset;
#pragma bss_seg()
float MoveChunkMemcpyTime = 0.0f;
float MoveChunkMemcpyAmount = 0.0f;

extern int (*LoaderTable[26])(bChunk*);
extern int (*UnloaderTable[26])(bChunk*);

#pragma bss_seg(".bss$303")
int NumResourcesBeingLoaded;
#pragma bss_seg()
#pragma bss_seg(".bss$304")
int NumDelayedResourceCallbacks;
#pragma bss_seg()
#pragma bss_seg(".bss$307")
SlotPool* ResourceFileSlotPool;
#pragma bss_seg()
#pragma bss_seg(".bss$308")
int CurrentlyHotChunking;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$W12")
bTList<ResourceFile> ResourceFileList;
#pragma bss_seg(pop)
struct DelayedResourceCallback
{
    void (*pCallback)(int);
    int Param;
};
#pragma bss_seg(push, ".bss$775")
DelayedResourceCallback DelayedResourceCallbacks[8];
#pragma bss_seg(pop)

int IsChunkValid(bChunk* chunks, int sizeof_chunks, const char* debug_name) { return 1; }

int LoaderStub(bChunk* chunk)
{
    return chunk->ID == CHUNK_SCENERY_AUXILIARY || chunk->ID == CHUNK_WORLD_AUXILIARY || chunk->ID == CHUNK_SCENE_AUXILIARY;
}

int LoaderFEngFont(bChunk* chunk);
int LoaderEventManager(bChunk* bchunk);
int LoaderVisibleSections(bChunk* chunk);
int LoaderEAGLAnimations(bChunk* chunk);
int LoaderEAGLSkeletons(bChunk* chunk);
int LoaderAnimSceneData(bChunk* chunk);
int LoaderAnimDirectoryData(bChunk* chunk);
int LoaderWorldAnimEntityData(bChunk* chunk);
int LoaderWorldAnimDirectoryData(bChunk* chunk);
int LoaderWorldAnimTreeMarker(bChunk* chunk);
int LoaderWorldAnimInstanceEntry(bChunk* chunk);
int LoaderSun(bChunk* chunk);
int LoaderCarInfo(bChunk* chunk);
int LoaderLanguage(bChunk* chunk);
int LoaderWeatherMan(bChunk* bchunk);
int LoaderFEngPackage(bChunk* chunk);
int LoaderQuickSpline(bChunk* pChunk);
int LoaderICECameras(bChunk* pChunk);
int LoaderSoundStichs(bChunk* chunk);
int LoaderFEPresetCars(bChunk* chunk);
int LoaderParameterMaps(bChunk* chunk);
int LoaderWCollisionPack(bChunk* chunk);
int LoaderBounds(bChunk* chunk);
int LoaderTrigger(bChunk* chunk);
int LoaderColourCube(bChunk* chunk);
int UnloaderFEngFont(bChunk* chunk);
int UnloaderEventManager(bChunk* bchunk);
int UnloaderVisibleSections(bChunk* chunk);
int UnloaderEAGLAnimations(bChunk* chunk);
int UnloaderEAGLSkeletons(bChunk* chunk);
int UnloaderAnimSceneData(bChunk* chunk);
int UnloaderAnimDirectoryData(bChunk* chunk);
int UnloaderWorldAnimEntityData(bChunk* chunk);
int UnloaderWorldAnimDirectoryData(bChunk* chunk);
int UnloaderWorldAnimTreeMarker(bChunk* chunk);
int UnloaderWorldAnimInstanceEntry(bChunk* chunk);
int UnloaderSun(bChunk* chunk);
int UnloaderCarInfo(bChunk* chunk);
int UnloaderLanguage(bChunk* chunk);
int UnloaderWeatherMan(bChunk* bchunk);
int UnloaderFEngPackage(bChunk* chunk);
int UnloaderQuickSpline(bChunk* pChunk);
int UnloaderICECameras(bChunk* pChunk);
int UnloaderSoundStichs(bChunk* chunk);
int UnloaderFEPresetCars(bChunk* chunk);
int UnloaderParameterMaps(bChunk* chunk);
int UnloaderWCollisionPack(bChunk* chunk);
int UnloaderBounds(bChunk* chunk);
int UnloaderTrigger(bChunk* chunk);
int UnloaderColourCube(bChunk* chunk);

int (*LoaderTable[26])(bChunk*) = {
    LoaderFEngFont,
    LoaderEventManager,
    LoaderVisibleSections,
    LoaderEAGLAnimations,
    LoaderEAGLSkeletons,
    LoaderAnimSceneData,
    LoaderAnimDirectoryData,
    LoaderWorldAnimEntityData,
    LoaderWorldAnimDirectoryData,
    LoaderWorldAnimTreeMarker,
    LoaderWorldAnimInstanceEntry,
    LoaderSun,
    LoaderCarInfo,
    LoaderLanguage,
    LoaderWeatherMan,
    LoaderFEngPackage,
    LoaderQuickSpline,
    LoaderICECameras,
    LoaderSoundStichs,
    LoaderFEPresetCars,
    LoaderParameterMaps,
    LoaderWCollisionPack,
    LoaderBounds,
    LoaderTrigger,
    LoaderColourCube,
    LoaderStub
};

int (*UnloaderTable[26])(bChunk*) = {
    UnloaderFEngFont,
    UnloaderEventManager,
    UnloaderVisibleSections,
    UnloaderEAGLAnimations,
    UnloaderEAGLSkeletons,
    UnloaderAnimSceneData,
    UnloaderAnimDirectoryData,
    UnloaderWorldAnimEntityData,
    UnloaderWorldAnimDirectoryData,
    UnloaderWorldAnimTreeMarker,
    UnloaderWorldAnimInstanceEntry,
    UnloaderSun,
    UnloaderCarInfo,
    UnloaderLanguage,
    UnloaderWeatherMan,
    UnloaderFEngPackage,
    UnloaderQuickSpline,
    UnloaderICECameras,
    UnloaderSoundStichs,
    UnloaderFEPresetCars,
    UnloaderParameterMaps,
    UnloaderWCollisionPack,
    UnloaderBounds,
    UnloaderTrigger,
    UnloaderColourCube,
    LoaderStub
};

int CallChunkLoader(bChunk* chunk)
{
    if (!chunk->ID) return 1;
    bChunkLoader* loader = bChunkLoader::FindLoader(chunk->ID);
    if (loader) {
        int (*callback)(bChunk*)=loader->LoaderFunction;
        return callback(chunk);
    }
    for (int i = 0; i < 26; ++i)
    {
        int (*callback)(bChunk*)=LoaderTable[i];
        if (callback(chunk)) return 1;
    }
    return 0;
}

int CallChunkUnloader(bChunk* chunk)
{
    if (!chunk->ID) return 1;
    bChunkLoader* loader = bChunkLoader::FindLoader(chunk->ID);
    if (loader) {
        int (*callback)(bChunk*)=loader->UnloaderFunction;
        return callback(chunk);
    }
    for (int i = 0; i < 26; ++i)
    {
        int (*callback)(bChunk*)=UnloaderTable[i];
        if (callback(chunk)) return 1;
    }
    return 0;
}

void ScratchPadMemCpy(void* dest, const void* src, unsigned int numbytes)
{
    bMemCpy(dest, src, numbytes);
}

void PostLoadFixup()
{
    if (PostLoadFixupDisabled) return;
    bGetTicker();
    if (eDirtyTextures) eLightUpdateTextures();
    eFixUpTables();
}

void HotChunksPostLoadFixup() {}

void LoadChunks(bChunk* chunks,int sizeof_chunks,const char* debug_name)
{
    unsigned char* end=reinterpret_cast<unsigned char*>(chunks)+sizeof_chunks;
    for (bChunk* chunk=chunks;reinterpret_cast<unsigned char*>(chunk)<end;
         chunk=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8))
    {
        bGetTicker();
        if (!CallChunkLoader(chunk))
        {
            bBreak();
        }
    }
    PostLoadFixup();
}

void UnloadChunks(bChunk* chunks,int sizeof_chunks,const char* debug_name)
{
    bChunk* recent[64];
    eWaitUntilRenderingDone();
    unsigned char* end=reinterpret_cast<unsigned char*>(chunks)+sizeof_chunks;
    while (reinterpret_cast<unsigned char*>(chunks)<end)
    {
        int count=0;
        for (bChunk* chunk=chunks;reinterpret_cast<unsigned char*>(chunk)<end;
             chunk=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8))
            recent[count++%64]=chunk;
        int number=count;
        if (number>64) number=64;
        if (number>0)
        for (int i=count-1;number>0;--i,--number)
        {
            bChunk* chunk=recent[i%64];
            GetChunkName(static_cast<int>(chunk->ID));
            bGetTicker();
            if (!CallChunkUnloader(chunk))
            {
                bBreak();
            }
            end=reinterpret_cast<unsigned char*>(chunk);
        }
    }
    PostLoadFixup();
}

void MoveChunksRange(bChunk* source_chunks,int sizeof_chunks,int movement_offset,const char* debug_name)
{
    UnloadChunks(source_chunks,sizeof_chunks,debug_name);
    unsigned int start=bGetTicker();
    bChunk* destination=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(source_chunks)+movement_offset);
    bMemCpy(destination,source_chunks,sizeof_chunks);
    const float duration=bGetTickerDifference(start);
    MoveChunkMemcpyTime+=duration;
    MoveChunkMemcpyAmount+=static_cast<float>(sizeof_chunks);
    LoadChunks(destination,sizeof_chunks,debug_name);
}

void MoveChunks(bChunk* dest_chunks,bChunk* source_chunks,int sizeof_chunks,const char* debug_name)
{
    bChunk* ranges[128];
    int number=0,previousType=-1;
    unsigned char* end=reinterpret_cast<unsigned char*>(source_chunks)+sizeof_chunks;
    for (bChunk* chunk=source_chunks;reinterpret_cast<unsigned char*>(chunk)<end;
         chunk=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8))
    {
        unsigned int id=chunk->ID;
        int type = 0;
        if (id!=0) {
            if (id==CHUNK_SOLID_LIST) type=1;
            else if (id==CHUNK_TEXTURE_PACK) type=2;
            else if (id==CHUNK_TEXTURE_ANIMATIONS_UINT) type=2;
        } else {
            if (previousType!=-1) continue;
            type=0;
        }
        if (type!=previousType || id==CHUNK_SOLID_LIST || id==CHUNK_TEXTURE_PACK)
        {
            ranges[number++]=chunk;
            previousType=type;
        }
    }
    int offset=static_cast<int>(reinterpret_cast<uintptr_t>(dest_chunks)-reinterpret_cast<uintptr_t>(source_chunks));
    ChunkMovementOffset=offset;
    ranges[number]=reinterpret_cast<bChunk*>(end);
    if (offset<0)
    {
        for (int i=0;i<number;++i)
            MoveChunksRange(ranges[i],static_cast<int>(reinterpret_cast<unsigned char*>(ranges[i+1])-reinterpret_cast<unsigned char*>(ranges[i])),offset,debug_name);
    }
    else
    {
        for (int i=number-1;i>=0;--i)
            MoveChunksRange(ranges[i],static_cast<int>(reinterpret_cast<unsigned char*>(ranges[i+1])-reinterpret_cast<unsigned char*>(ranges[i])),offset,debug_name);
    }
    ChunkMovementOffset=0;
}

void LoadEmbeddedChunks(bChunk* chunk,int sizeof_chunks,const char* debug_name) {}

int SplitPermTempChunks(bool split_temp,bChunk* source_chunks,int source_chunks_size,unsigned char* dest_buffer,int dest_position,int depth)
{
    if (++depth>10) bBreak();
    unsigned char* end=reinterpret_cast<unsigned char*>(source_chunks)+source_chunks_size;
    for (bChunk* chunk=source_chunks;reinterpret_cast<unsigned char*>(chunk)<end;
         chunk=chunk->GetNext())
    {
        bool isTemporary=IsTempChunk(chunk);
        if (isTemporary==split_temp)
        {
            int padding=static_cast<int>((reinterpret_cast<uintptr_t>(chunk)-static_cast<unsigned int>(dest_position))&127);
            if (padding && padding<=8) padding+=128;
            if (dest_buffer && padding)
            {
                bChunk* pad=reinterpret_cast<bChunk*>(dest_buffer+dest_position);
                pad->ID=0;pad->Size=padding-8;
                memset(pad+1,RESOURCE_CHUNK_PADDING_BYTE,padding-8);
            }
            dest_position+=padding;
        }
        if ((chunk->ID&CHUNK_CONTAINER_BIT) && !isTemporary)
        {
            int after=SplitPermTempChunks(split_temp,chunk->GetFirstChunk(),chunk->GetSize(),dest_buffer,dest_position+8,depth);
            if (after!=dest_position+8)
            {
                if (dest_buffer)
                {
                    bChunk* copied=reinterpret_cast<bChunk*>(dest_buffer+dest_position);
                    copied->ID=chunk->ID;copied->Size=after-dest_position-8;
                }
                dest_position=after;
            }
        }
        else if (isTemporary==split_temp)
        {
            if (dest_buffer) std::memcpy(dest_buffer+dest_position,chunk,chunk->Size+8);
            dest_position+=chunk->Size+8;
        }
    }
    return dest_position;
}

void ClobberPermChunks(bChunk* source_chunks,int source_chunks_size)
{
    unsigned char* end=reinterpret_cast<unsigned char*>(source_chunks)+source_chunks_size;
    for (bChunk* chunk=source_chunks;reinterpret_cast<unsigned char*>(chunk)<end;)
    {
        bChunk* next=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8);
        bool temporary=IsTempChunk(chunk);
        if ((chunk->ID&CHUNK_CONTAINER_BIT) && !temporary)
        {
            ClobberPermChunks(chunk+1,chunk->Size);
            chunk->Size=0;
        }
        if (!temporary) chunk->ID=0;
        chunk=next;
    }
}

bool LoadTempPermChunks(bChunk** ppchunks,int* psizeof_chunks,int allocation_params,const char* debug_name)
{
    bChunk* original=*ppchunks;
    int originalSize=*psizeof_chunks;
    if (!original || !originalSize) return false;
    int permanentSize=SplitPermTempChunks(false,original,originalSize,0,0,0);
    int temporarySize=SplitPermTempChunks(true,original,originalSize,0,0,0);
    if (!temporarySize) { LoadChunks(original,originalSize,debug_name);return false; }
    bChunk* permanent=static_cast<bChunk*>(bMalloc(permanentSize,allocation_params));
    SplitPermTempChunks(false,original,originalSize,reinterpret_cast<unsigned char*>(permanent),0,0);
    ClobberPermChunks(original,originalSize);
    LoadChunks(original,originalSize,debug_name);
    LoadChunks(permanent,permanentSize,debug_name);
    UnloadChunks(original,originalSize,debug_name);
    bFree(original);
    *psizeof_chunks=permanentSize;*ppchunks=permanent;
    return true;
}

void InitResourceLoader()
{
    ResourceFileSlotPool = bNewSlotPool(80, 80, "ResourceFileSlotPool", 0);
}

void CloseResourceLoader()
{
    bDeleteSlotPool(ResourceFileSlotPool);
    ResourceFileSlotPool = 0;
}

ResourceFile::ResourceFile(const char* filename, ResourceFileType type, int flags, int file_offset, int file_size)
{
    mEnableFreeMemory = true;
    Type = type;
    Flags = flags;
    FileOffset = file_offset;
    FileSize = file_size;
    Filename = bAllocateSharedString(filename);
    HotFilename = 0;
    FileTransfersInProgress = 0;
    LoadingFinishedFlag = 0;
    HotFileNumber = 0;
    pLoadedHotFileEntries = 0;
    NumLoadedHotFileEntries = 0;
    Callback = 0;
    CallbackParam = 0;
    AllocationParams = B_MEMORY_ALIGN_128;
    AllocationName = bAllocateSharedString(filename);
    HotFilename = 0;
    SizeofChunks = bFileSize(Filename);
    if (SizeofChunks < 0) SizeofChunks = 0;
    pFirstChunk = 0;
    if (SizeofChunks && FileSize) SizeofChunks = FileSize;
}

void ResourceFile::SetAllocationParams(int allocation_params, const char* debug_name)
{
    AllocationParams = allocation_params;
    AllocationName = bAllocateSharedString(debug_name);
}

void ResourceFile::AllocateMemory(bool loading_compressed_file)
{
    if (!SizeofChunks) return;
    int params = AllocationParams;
    if (Flags & 2) params |= B_MEMORY_FROM_TOP;
    int pool = params & 15;
    if (loading_compressed_file)
    {
        params |= B_MEMORY_FROM_TOP;
        if (pool) params &= ~15;
    }
    else if (pool && SizeofChunks > bLargestMalloc(params)) params &= ~15;
    pFirstChunk = static_cast<bChunk*>(bMalloc(SizeofChunks, params));
}

bool ResourceFile::IsFreeMemoryEnabled() { return mEnableFreeMemory; }

void ResourceFile::SetFreeMemoryEnabled(bool enable) { mEnableFreeMemory = enable; }

void ResourceFile::FreeMemory()
{
    if (mEnableFreeMemory && pFirstChunk)
    {
        bFree(pFirstChunk);
        pFirstChunk = 0;
    }
}

void ResourceFile::BeginLoading(void (*callback)(int), int callback_param)
{
    Callback = callback;
    CallbackParam = callback_param;
    ++NumResourcesBeingLoaded;
    if (!pFirstChunk) AllocateMemory((Flags & 8) != 0);
    if (SizeofChunks)
    {
        ++FileTransfersInProgress;
        AddQueuedFile(pFirstChunk, Filename, FileOffset, SizeofChunks, FileTransferCallback,
                      static_cast<int>(reinterpret_cast<uintptr_t>(this)), 0);
    }
}

void ResourceFile::ManualUnload()
{
    UnloadChunks(pFirstChunk, SizeofChunks, Filename);
    pFirstChunk = 0;
}

void ResourceFile::ManualReload(bChunk* new_chunks)
{
    pFirstChunk = new_chunks;
    LoadChunks(new_chunks, SizeofChunks, Filename);
}

ResourceFile::~ResourceFile()
{
    if (pFirstChunk)
    {
        UnloadChunks(pFirstChunk, SizeofChunks, Filename);
        if (mEnableFreeMemory && pFirstChunk)
        {
            bFree(pFirstChunk);
            pFirstChunk = 0;
        }
    }
    bFreeSharedString(Filename);
    bFreeSharedString(HotFilename);
    bFreeSharedString(AllocationName);
}

void ResourceFile::LoadResourceIfFileTransferFinished()
{
    if (LoadingFinishedFlag || FileTransfersInProgress) return;
    if (Flags & 8) {
        unsigned char* compressed = reinterpret_cast<unsigned char*>(pFirstChunk);
        if (compressed && LZValidHeader(reinterpret_cast<LZHeader*>(compressed))) {
            SizeofChunks = *reinterpret_cast<int*>(compressed + 8);
            pFirstChunk = 0;
            if (SizeofChunks)
            {
                AllocateMemory(false);
                LZDecompress(compressed, reinterpret_cast<unsigned char*>(pFirstChunk));
            }
            bFree(compressed);
        }
    }
    LoadTempPermChunks(&pFirstChunk, &SizeofChunks, AllocationParams, AllocationName);
    if (Flags & 4)
    {
        if (pFirstChunk) FreeMemory();
        SizeofChunks = 0;
    }
    LoadingFinishedFlag = 1;
}

void ResourceFile::FileTransferCallback(int parameter, int error_status)
{
    --reinterpret_cast<ResourceFile*>(static_cast<uintptr_t>(parameter))->FileTransfersInProgress;
}

int ResourceFile::GetSize(int chunk_id, int* pnum_chunks)
{
    bChunk* chunk = pFirstChunk;
    int size = 0;
    int number = 0;
    if (chunk)
    {
        unsigned char* end = reinterpret_cast<unsigned char*>(chunk) + SizeofChunks;
        for (; reinterpret_cast<unsigned char*>(chunk) != end;
             chunk = chunk->GetNext())
            if (!chunk_id || chunk->ID == static_cast<unsigned int>(chunk_id)) { size += chunk->Size; ++number; }
    }
    if (pnum_chunks) *pnum_chunks = number;
    return size;
}

ResourceFile* CreateResourceFile(const char* filename, ResourceFileType type, int flags, int file_offset, int file_size)
{
    ResourceFile* file = new ResourceFile(filename, type, flags, file_offset, file_size);
    bNode* tail = ResourceFileList.HeadNode.Prev;
    tail->Next = file;
    ResourceFileList.HeadNode.Prev = file;
    file->Prev = tail;
    file->Next = &ResourceFileList.HeadNode;
    return file;
}

ResourceFile* LoadResourceFile(const char* filename, ResourceFileType type, int flags, void (*callback)(int), int callback_param, int file_offset, int file_size)
{
    ResourceFile* file = CreateResourceFile(filename, type, flags, file_offset, file_size);
    file->BeginLoading(callback, callback_param);
    return file;
}

void UnloadResourceFile(ResourceFile* resource_file)
{
    if (!resource_file) return;
    while (!resource_file->LoadingFinishedFlag) ServiceResourceLoading();
    resource_file->Remove();
    delete resource_file;
}

int ServiceResourceLoading()
{
    while (NumDelayedResourceCallbacks)
    {
        void (*callback)(int) = DelayedResourceCallbacks[0].pCallback;
        int parameter = DelayedResourceCallbacks[0].Param;
        if (NumDelayedResourceCallbacks > 1)
            bMemCpy(DelayedResourceCallbacks, DelayedResourceCallbacks + 1, NumDelayedResourceCallbacks * 8);
        --NumDelayedResourceCallbacks;
        callback(parameter);
    }
    CheckQueuedFileCallbacks();
    StartQueuedFileReading();
    if (NumResourcesBeingLoaded)
    {
        for (bNode* listNode = ResourceFileList.HeadNode.Next; listNode != &ResourceFileList.HeadNode; listNode = listNode->Next)
        {
            ResourceFile* file = static_cast<ResourceFile*>(listNode);
            if (file->LoadingFinishedFlag) continue;
            file->LoadResourceIfFileTransferFinished();
            if (file->LoadingFinishedFlag)
            {
                --NumResourcesBeingLoaded;
                if (file->Callback) file->Callback(file->CallbackParam);
            }
            return NumResourcesBeingLoaded;
        }
    }
    return 0;
}

int IsResourceLoadingComplete() { return !NumResourcesBeingLoaded && !NumDelayedResourceCallbacks; }

void WaitForResourceLoadingComplete()
{
    for (;;)
    {
        ServiceResourceLoading();
        if (!NumResourcesBeingLoaded && !NumDelayedResourceCallbacks) return;
        THREAD_yield(8);
    }
}

void SetDelayedResourceCallback(void (*callback)(int), int parameter)
{
    DelayedResourceCallback* entry = &DelayedResourceCallbacks[NumDelayedResourceCallbacks++];
    entry->pCallback = callback;
    entry->Param = parameter;
}

ResourceFile* FindResourceFile(const char* filename)
{
    for (bNode* listNode = ResourceFileList.HeadNode.Prev; listNode != &ResourceFileList.HeadNode; listNode = listNode->Prev)
    {
        ResourceFile* file = static_cast<ResourceFile*>(listNode);
        if (!bStrCmp(file->Filename, filename)) return file;
    }
    return 0;
}

ResourceFile* FindResourceFile(ResourceFileType type)
{
    for (bNode* listNode = ResourceFileList.HeadNode.Prev; listNode != &ResourceFileList.HeadNode; listNode = listNode->Prev)
        if (static_cast<ResourceFile*>(listNode)->Type == type) return static_cast<ResourceFile*>(listNode);
    return 0;
}

int GetResourceFileSize(ResourceFileType type, int chunk_id, int* pnum_chunks)
{
    int size = 0;
    int number = 0;
    for (bNode* listNode = ResourceFileList.HeadNode.Prev; listNode != &ResourceFileList.HeadNode; listNode = listNode->Prev)
    {
        ResourceFile* file = static_cast<ResourceFile*>(listNode);
        if (file->Type != type && type != RESOURCE_FILE_NONE) continue;
        int chunkCount;
        int chunkSize = file->GetSize(chunk_id, &chunkCount);
        size+=chunkSize; number+=chunkCount;
    }
    if (pnum_chunks) *pnum_chunks = number;
    return size;
}

int GetResourceFileSize(int chunk_id, int* pnum_chunks) { return GetResourceFileSize(RESOURCE_FILE_NONE, chunk_id, pnum_chunks); }

void PrintResourceFiles(ResourceFileType type)
{
    for (bNode* listNode = ResourceFileList.HeadNode.Prev; listNode != &ResourceFileList.HeadNode; listNode = listNode->Prev) {}
}

bool IsCurrentlyHotChunking() { return CurrentlyHotChunking != 0; }

int LoaderColourCube(bChunk* chunk) { return chunk->ID == CHUNK_COLOUR_CUBE; }

int UnloaderColourCube(bChunk* chunk) { return chunk->ID == CHUNK_COLOUR_CUBE_UNLOAD; }

void EndianSwapChunkHeader(bChunk* chunk) {}

void EndianSwapChunkHeadersRecursive(bChunk* firstChunk,bChunk* lastChunk) {}

int LoaderWCollisionPack(bChunk* chunk)
{
    if (chunk->GetID() == CHUNK_WORLD_COLLISION_PACK) {
        WCollisionAssets::Get().LoadCollisionPack(chunk);
        return 1;
    }
    return 0;
}
int UnloaderWCollisionPack(bChunk* chunk)
{
    if (chunk->GetID() == CHUNK_WORLD_COLLISION_PACK) {
        WCollisionAssets::Get().UnLoadCollisionPack(chunk);
        return 1;
    }
    return 0;
}

void* ResourceFile::operator new(std::size_t size )
{
    return bOMalloc(ResourceFileSlotPool);
}
int ResourceFile::IsFinishedLoading() { return LoadingFinishedFlag; }
void ResourceFile::CallCallback()
{
    if (Callback)
        Callback(CallbackParam);
}
const char* ResourceFile::GetFilename() { return Filename; }
ResourceFileType ResourceFile::GetType() { return Type; }
void ResourceFile::ChangeFilenameForHotChunking(const char* filename)
{
    bFreeSharedString(Filename);
    Filename = bAllocateSharedString(filename);
}

#pragma data_seg(push, ".data$W16")
bool gPcNisPreloadChunkFlag=true;
#pragma data_seg(pop)
bool IsTempChunk(bChunk* chunk)
{
    return chunk->ID == CHUNK_TEXTURE_PACK_DATA_UINT ? gPcNisPreloadChunkFlag : false;
}

#pragma inline_depth(0)
ResourceFile* PcLoadResourceFileDefaults(const char* filename,ResourceFileType type,int flags)
{
    return LoadResourceFile(filename,type,flags,0,0,0,0);
}
#pragma inline_depth()

int PcGetChunkMovementOffset() { return ChunkMovementOffset; }
int PcIsChunkMovementActive() { return ChunkMovementOffset != 0; }

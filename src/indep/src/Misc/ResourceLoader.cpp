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
bool PostLoadFixupDisabled; // PC 00925874, original N_GSYM 0x012E1FE0
#pragma bss_seg(pop)
#pragma bss_seg(".bss$305")
int ChunkMovementOffset; // Original PS2 int; PC zero-filled word00925860.
#pragma bss_seg()
float MoveChunkMemcpyTime = 0.0f;
float MoveChunkMemcpyAmount = 0.0f; // PC 00925864 / 00925868

// Original data declarations. The PC contains 26 pointers in each table.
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

// PC 0064A8A0..0064A8A6. PS2 IsChunkValid__FP6bChunkiPCc.
int IsChunkValid(bChunk*, int, const char*) { return 1; }

// PC 00658970..00658994. PS2 LoaderStub__FP6bChunk.
int LoaderStub(bChunk* chunk)
{
    return chunk->ID == 0x00034026u || chunk->ID == 0x00034A07u || chunk->ID == 0x00034B00u;
}

// Native dispatch order from both 26-entry PC tables.
int LoaderFEngFont(bChunk*);
int LoaderEventManager(bChunk*);
int LoaderVisibleSections(bChunk*);
int LoaderEAGLAnimations(bChunk*);
int LoaderEAGLSkeletons(bChunk*);
int LoaderAnimSceneData(bChunk*);
int LoaderAnimDirectoryData(bChunk*);
int LoaderWorldAnimEntityData(bChunk*);
int LoaderWorldAnimDirectoryData(bChunk*);
int LoaderWorldAnimTreeMarker(bChunk*);
int LoaderWorldAnimInstanceEntry(bChunk*);
int LoaderSun(bChunk*);
int LoaderCarInfo(bChunk*);
int LoaderLanguage(bChunk*);
int LoaderWeatherMan(bChunk*);
int LoaderFEngPackage(bChunk*);
int LoaderQuickSpline(bChunk*);
int LoaderICECameras(bChunk*);
int LoaderSoundStichs(bChunk*);
int LoaderFEPresetCars(bChunk*);
int LoaderParameterMaps(bChunk*);
int LoaderWCollisionPack(bChunk*);
int LoaderBounds(bChunk*);
int LoaderTrigger(bChunk*);
int LoaderColourCube(bChunk*);
int UnloaderFEngFont(bChunk*);
int UnloaderEventManager(bChunk*);
int UnloaderVisibleSections(bChunk*);
int UnloaderEAGLAnimations(bChunk*);
int UnloaderEAGLSkeletons(bChunk*);
int UnloaderAnimSceneData(bChunk*);
int UnloaderAnimDirectoryData(bChunk*);
int UnloaderWorldAnimEntityData(bChunk*);
int UnloaderWorldAnimDirectoryData(bChunk*);
int UnloaderWorldAnimTreeMarker(bChunk*);
int UnloaderWorldAnimInstanceEntry(bChunk*);
int UnloaderSun(bChunk*);
int UnloaderCarInfo(bChunk*);
int UnloaderLanguage(bChunk*);
int UnloaderWeatherMan(bChunk*);
int UnloaderFEngPackage(bChunk*);
int UnloaderQuickSpline(bChunk*);
int UnloaderICECameras(bChunk*);
int UnloaderSoundStichs(bChunk*);
int UnloaderFEPresetCars(bChunk*);
int UnloaderParameterMaps(bChunk*);
int UnloaderWCollisionPack(bChunk*);
int UnloaderBounds(bChunk*);
int UnloaderTrigger(bChunk*);
int UnloaderColourCube(bChunk*);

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

// PC 0064A8B0..0064A902. PS2 CallChunkLoader__FP6bChunk.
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

// PC 0064A910..0064A962. PS2 CallChunkUnloader__FP6bChunk.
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

// PC 0064A970..0064A975. PS2 ScratchPadMemCpy__FPvPCvUi.
void ScratchPadMemCpy(void* dest, const void* src, unsigned int numbytes)
{
    bMemCpy(dest, src, numbytes);
}

// PC 0064AB60..0064AB82. PS2 PostLoadFixup__Fv.
void PostLoadFixup()
{
    if (PostLoadFixupDisabled) return;
    bGetTicker();
    if (eDirtyTextures) eLightUpdateTextures();
    eFixUpTables();
}

// PC 0064AB90..0064AB91. PS2 HotChunksPostLoadFixup__Fv.
void HotChunksPostLoadFixup() {}

// PC 006589A0..006589F7. PS2 LoadChunks__FP6bChunkiPCc.
void LoadChunks(bChunk* chunks,int size,const char*)
{
    unsigned char* end=reinterpret_cast<unsigned char*>(chunks)+size;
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

// PC 00658A00..00658B50. PS2 UnloadChunks__FP6bChunkiPCc.
void UnloadChunks(bChunk* chunks,int size,const char*)
{
    bChunk* recent[64];
    eWaitUntilRenderingDone();
    unsigned char* end=reinterpret_cast<unsigned char*>(chunks)+size;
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

// PC 00658B50..00658BBA. PS2 MoveChunksRange__FP6bChunkiiPCc.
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

// PC 00658BC0..00658DB4. PS2 MoveChunks__FP6bChunkT0iPCc.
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
            if (id==0x80134000u) type=1;
            else if (id==0xB3300000u) type=2;
            else if (id==0xB0300100u) type=2;
        } else {
            if (previousType!=-1) continue;
            type=0;
        }
        if (type!=previousType || id==0x80134000u || id==0xB3300000u)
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

// PC 00658DC0..00658DC1. PS2 LoadEmbeddedChunks__FP6bChunkiPCc.
void LoadEmbeddedChunks(bChunk*,int,const char*) {}

// PC 0064A9C0..0064AAF9. PS2 SplitPermTempChunks__FbP6bChunkiPUcii.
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
                memset(pad+1,0x11,padding-8);
            }
            dest_position+=padding;
        }
        if ((chunk->ID&0x80000000u) && !isTemporary)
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

// PC 0064AB00..0064AB5E. PS2 ClobberPermChunks__FP6bChunki.
void ClobberPermChunks(bChunk* source_chunks,int source_chunks_size)
{
    unsigned char* end=reinterpret_cast<unsigned char*>(source_chunks)+source_chunks_size;
    for (bChunk* chunk=source_chunks;reinterpret_cast<unsigned char*>(chunk)<end;)
    {
        bChunk* next=reinterpret_cast<bChunk*>(reinterpret_cast<unsigned char*>(chunk)+chunk->Size+8);
        bool temporary=IsTempChunk(chunk);
        if ((chunk->ID&0x80000000u) && !temporary)
        {
            ClobberPermChunks(chunk+1,chunk->Size);
            chunk->Size=0;
        }
        if (!temporary) chunk->ID=0;
        chunk=next;
    }
}

// PC 00658DD0..00658E96. PS2 LoadTempPermChunks__FPP6bChunkPiiPCc.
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

// PC 0064ABA0..0064ABB9. PS2 InitResourceLoader__Fv.
void InitResourceLoader()
{
    ResourceFileSlotPool = bNewSlotPool(80, 80, "ResourceFileSlotPool", 0);
}

// PC 0064ABC0..0064ABD9. PS2 CloseResourceLoader__Fv.
void CloseResourceLoader()
{
    bDeleteSlotPool(ResourceFileSlotPool);
    ResourceFileSlotPool = 0;
}

// PC 0065FCA0..0065FD2F. PS2 __12ResourceFilePCc16ResourceFileTypeiii.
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
    AllocationParams = 0x2000;
    AllocationName = bAllocateSharedString(filename);
    HotFilename = 0;
    SizeofChunks = bFileSize(Filename);
    if (SizeofChunks < 0) SizeofChunks = 0;
    pFirstChunk = 0;
    if (SizeofChunks && FileSize) SizeofChunks = FileSize;
}

// PC 0064ABE0..0064ABFE. PS2 SetAllocationParams__12ResourceFileiPCc.
void ResourceFile::SetAllocationParams(int allocation_params, const char* debug_name)
{
    AllocationParams = allocation_params;
    AllocationName = bAllocateSharedString(debug_name);
}

// PC 0064AC00..0064AC58. PS2 AllocateMemory__12ResourceFileb.
void ResourceFile::AllocateMemory(bool loading_compressed_file)
{
    if (!SizeofChunks) return;
    int params = AllocationParams;
    if (Flags & 2) params |= 0x40;
    int pool = params & 15;
    if (loading_compressed_file)
    {
        params |= 0x40;
        if (pool) params &= ~15;
    }
    else if (pool && SizeofChunks > bLargestMalloc(params)) params &= ~15;
    pFirstChunk = static_cast<bChunk*>(bMalloc(SizeofChunks, params));
}

// PC 0064AC60..0064AC64. PS2 IsFreeMemoryEnabled__12ResourceFile.
bool ResourceFile::IsFreeMemoryEnabled() { return mEnableFreeMemory; }

// PC 0064AC70..0064AC7A. PS2 SetFreeMemoryEnabled__12ResourceFileb.
void ResourceFile::SetFreeMemoryEnabled(bool enabled) { mEnableFreeMemory = enabled; }

// PC 0064AC80..0064ACA3. PS2 FreeMemory__12ResourceFile.
void ResourceFile::FreeMemory()
{
    if (mEnableFreeMemory && pFirstChunk)
    {
        bFree(pFirstChunk);
        pFirstChunk = 0;
    }
}

// PC 006616F0..00661751. PS2 BeginLoading__12ResourceFilePFi_vi.
void ResourceFile::BeginLoading(void (*callback)(int), int parameter)
{
    Callback = callback;
    CallbackParam = parameter;
    ++NumResourcesBeingLoaded;
    if (!pFirstChunk) AllocateMemory((Flags & 8) != 0);
    if (SizeofChunks)
    {
        ++FileTransfersInProgress;
        AddQueuedFile(pFirstChunk, Filename, FileOffset, SizeofChunks, FileTransferCallback,
                      static_cast<int>(reinterpret_cast<uintptr_t>(this)), 0);
    }
}

// PC 00658EA0..00658EC0. PS2 ManualUnload__12ResourceFile.
void ResourceFile::ManualUnload()
{
    UnloadChunks(pFirstChunk, SizeofChunks, Filename);
    pFirstChunk = 0;
}

// PC 00658EC0..00658EDB. PS2 ManualReload__12ResourceFileP6bChunk.
void ResourceFile::ManualReload(bChunk* new_chunks)
{
    pFirstChunk = new_chunks;
    LoadChunks(new_chunks, SizeofChunks, Filename);
}

// PC 00658EE0..00658F39. PS2 _$_12ResourceFile.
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

// PC 00658F40..00658FE1. PS2 LoadResourceIfFileTransferFinished__12ResourceFile.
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

// PC 0064ACB0..0064ACB8. PS2 FileTransferCallback__12ResourceFileii.
void ResourceFile::FileTransferCallback(int parameter, int)
{
    --reinterpret_cast<ResourceFile*>(static_cast<uintptr_t>(parameter))->FileTransfersInProgress;
}

// PC 0064ACC0..0064AD07. PS2 GetSize__12ResourceFileiPi.
int ResourceFile::GetSize(int id, int* count)
{
    bChunk* chunk = pFirstChunk;
    int size = 0;
    int number = 0;
    if (chunk)
    {
        unsigned char* end = reinterpret_cast<unsigned char*>(chunk) + SizeofChunks;
        for (; reinterpret_cast<unsigned char*>(chunk) != end;
             chunk = chunk->GetNext())
            if (!id || chunk->ID == static_cast<unsigned int>(id)) { size += chunk->Size; ++number; }
    }
    if (count) *count = number;
    return size;
}

// PC 0065FD30..0065FDAC. PS2 CreateResourceFile__FPCc16ResourceFileTypeiii.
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

// PC 00661760..00661799. PS2 LoadResourceFile__FPCc16ResourceFileTypeiPFi_viii.
ResourceFile* LoadResourceFile(const char* filename, ResourceFileType type, int flags, void (*callback)(int), int parameter, int fileOffset, int fileSize)
{
    ResourceFile* file = CreateResourceFile(filename, type, flags, fileOffset, fileSize);
    file->BeginLoading(callback, parameter);
    return file;
}

// PC 00663F00..00663F3E. PS2 UnloadResourceFile__FP12ResourceFile.
void UnloadResourceFile(ResourceFile* resource_file)
{
    if (!resource_file) return;
    while (!resource_file->LoadingFinishedFlag) ServiceResourceLoading();
    resource_file->Remove();
    delete resource_file;
}

// PC 006626B0..00662763. PS2 ServiceResourceLoading__Fv.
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
        for (bNode* node = ResourceFileList.HeadNode.Next; node != &ResourceFileList.HeadNode; node = node->Next)
        {
            ResourceFile* file = static_cast<ResourceFile*>(node);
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

// PC 0064AD20..0064AD3B. PS2 IsResourceLoadingComplete__Fv.
int IsResourceLoadingComplete() { return !NumResourcesBeingLoaded && !NumDelayedResourceCallbacks; }

// PC 00662770..00662794. PS2 WaitForResourceLoadingComplete__Fv.
void WaitForResourceLoadingComplete()
{
    for (;;)
    {
        ServiceResourceLoading();
        if (!NumResourcesBeingLoaded && !NumDelayedResourceCallbacks) return;
        THREAD_yield(8);
    }
}

// PC 0064AD40..0064AD62. PS2 SetDelayedResourceCallback__FPFi_vi.
void SetDelayedResourceCallback(void (*callback)(int), int parameter)
{
    DelayedResourceCallback* entry = &DelayedResourceCallbacks[NumDelayedResourceCallbacks++];
    entry->pCallback = callback;
    entry->Param = parameter;
}

// PC 00659020..0065905A. PS2 FindResourceFile__FPCc.
ResourceFile* FindResourceFile(const char* filename)
{
    for (bNode* node = ResourceFileList.HeadNode.Prev; node != &ResourceFileList.HeadNode; node = node->Prev)
    {
        ResourceFile* file = static_cast<ResourceFile*>(node);
        if (!bStrCmp(file->Filename, filename)) return file;
    }
    return 0;
}

// PC 00659060..00659082. PS2 FindResourceFile__F16ResourceFileType.
ResourceFile* FindResourceFile(ResourceFileType type)
{
    for (bNode* node = ResourceFileList.HeadNode.Prev; node != &ResourceFileList.HeadNode; node = node->Prev)
        if (static_cast<ResourceFile*>(node)->Type == type) return static_cast<ResourceFile*>(node);
    return 0;
}

// PC 00659090..00659128. PS2 GetResourceFileSize__F16ResourceFileTypeiPi.
int GetResourceFileSize(ResourceFileType type, int chunk_id, int* pnum_chunks)
{
    int size = 0;
    int number = 0;
    for (bNode* node = ResourceFileList.HeadNode.Prev; node != &ResourceFileList.HeadNode; node = node->Prev)
    {
        ResourceFile* file = static_cast<ResourceFile*>(node);
        if (file->Type != type && type != RESOURCE_FILE_NONE) continue;
        int chunkCount;
        int chunkSize = file->GetSize(chunk_id, &chunkCount);
        size+=chunkSize; number+=chunkCount;
    }
    if (pnum_chunks) *pnum_chunks = number;
    return size;
}

// PC 00659130..00659145. PS2 GetResourceFileSize__FiPi.
int GetResourceFileSize(int id, int* count) { return GetResourceFileSize(RESOURCE_FILE_NONE, id, count); }

// PC 00659150..0065916B. PS2 PrintResourceFiles__F16ResourceFileType.
void PrintResourceFiles(ResourceFileType)
{
    for (bNode* node = ResourceFileList.HeadNode.Prev; node != &ResourceFileList.HeadNode; node = node->Prev) {}
}

// PC 0064AD70..0064AD7E. PS2 IsCurrentlyHotChunking__Fv.
bool IsCurrentlyHotChunking() { return CurrentlyHotChunking != 0; }

// PC 0064ADE0..0064ADF2. PS2 LoaderColourCube__FP6bChunk.
int LoaderColourCube(bChunk* chunk) { return chunk->ID == 0x00017006u; }

// PC 0064AE00..0064AE12. PS2 UnloaderColourCube__FP6bChunk.
int UnloaderColourCube(bChunk* chunk) { return chunk->ID == 0x00030201u; }

// PC 0064A980..0064A981. PS2 EndianSwapChunkHeader__FP6bChunk.
void EndianSwapChunkHeader(bChunk*) {}

// PC 0064A990..0064A991. PS2 EndianSwapChunkHeadersRecursive__FP6bChunkT0.
void EndianSwapChunkHeadersRecursive(bChunk*,bChunk*) {}

int LoaderWCollisionPack(bChunk* chunk)
{
    if (chunk->GetID() == 0x3B801) {
        WCollisionAssets::Get().LoadCollisionPack(chunk);
        return 1;
    }
    return 0;
}
int UnloaderWCollisionPack(bChunk* chunk)
{
    if (chunk->GetID() == 0x3B801) {
        WCollisionAssets::Get().UnLoadCollisionPack(chunk);
        return 1;
    }
    return 0;
}


// R26 complete standalone resource-file header operations.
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

// PC 008F7DD4. Arrest preloading retains the texture payload until NIS release.
#pragma data_seg(push, ".data$W16")
bool gPcNisPreloadChunkFlag=true;
#pragma data_seg(pop)
bool IsTempChunk(bChunk* chunk)
{
    return chunk->ID == 0xB3320000u ? gPcNisPreloadChunkFlag : false;
}


// Actual native three-argument convenience entry; exact original name unproved.
#pragma inline_depth(0)
ResourceFile* PcLoadResourceFileDefaults(const char* filename,ResourceFileType type,int flags)
{
    return LoadResourceFile(filename,type,flags,0,0,0,0);
}
#pragma inline_depth()


int PcGetChunkMovementOffset() { return ChunkMovementOffset; }
int PcIsChunkMovementActive() { return ChunkMovementOffset != 0; }

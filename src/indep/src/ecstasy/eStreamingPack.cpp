#include "../Identifiers/GraphicsValues.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include "../Identifiers/RenderingFlags.hpp"
#include "eStreamingPack.hpp"
#include "../misc/ResourceLoader.hpp"
#include "../misc/QueuedFile.hpp"
#include "../misc/bFile.hpp"
#include "../../bware/inc/bware.hpp"
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <new>

#pragma bss_seg(push, ".bss$713")
SlotPool* eStreamingPackSlotPool;
#pragma bss_seg(pop)

int AllowCompressedStreamingTexturesInThisPoolNum;

eStreamingPackLoadTable QueuedLoadingTables[64];

void eWaitUntilRenderingDone();
void* MoveDefragmentAllocation(void* allocation);
unsigned int LZDecompress(unsigned char* pSrc,unsigned char* pDst);

void InitStreamingPacks()
{
    memset(QueuedLoadingTables,0,sizeof(QueuedLoadingTables));
    eStreamingPackSlotPool=bNewSlotPool(68,64,"eStreamingPackSlotPool",0);
}

void CloseStreamingPacks() { bDeleteSlotPool(eStreamingPackSlotPool); }

void PrintStreamingPackMemoryWarning(const char* malloc_name,int malloc_size,int memory_pool_num) { bGetMemoryPoolNum("LanguageMemoryPool"); }

void* ScanHashTableKey32(unsigned int key_value,void* table_start,int table_length,int entry_key_offset,int entry_size)
{
    if (!table_start || table_length<=0 || static_cast<unsigned int>(entry_key_offset+4)>static_cast<unsigned int>(entry_size)) return 0;
    int low=0,high=table_length-1;
    while (low<=high)
    {
        int middle=(low+high)/2;
        unsigned char* entry=static_cast<unsigned char*>(table_start)+middle*entry_size;
        unsigned int current=*reinterpret_cast<unsigned int*>(entry+entry_key_offset);
        if (key_value<current) high=middle-1;
        else if (key_value>current) low=middle+1;
        else
        {
            while (middle>0 && *reinterpret_cast<unsigned int*>(entry-entry_size+entry_key_offset)==key_value) { entry-=entry_size; --middle; }
            return entry;
        }
    }
    return 0;
}

void* ScanHashTableKey16(unsigned short key_value,void* table_start,int table_length,int entry_key_offset,int entry_size)
{
    if (!table_start || table_length<=0 || static_cast<unsigned int>(entry_key_offset+2)>static_cast<unsigned int>(entry_size)) return 0;
    int low=0,high=table_length-1;
    while (low<=high)
    {
        int middle=(low+high)/2;
        unsigned char* entry=static_cast<unsigned char*>(table_start)+middle*entry_size;
        unsigned short current=*reinterpret_cast<unsigned short*>(entry+entry_key_offset);
        if (key_value<current) high=middle-1;
        else if (key_value>current) low=middle+1;
        else
        {
            while (middle>0 && *reinterpret_cast<unsigned short*>(entry-entry_size+entry_key_offset)==key_value) { entry-=entry_size; --middle; }
            return entry;
        }
    }
    return 0;
}

void* ScanHashTableKey8(unsigned char key_value,void* table_start,int table_length,int entry_key_offset,int entry_size)
{
    if (!table_start || table_length<=0 || static_cast<unsigned int>(entry_key_offset+1)>static_cast<unsigned int>(entry_size)) return 0;
    int low=0,high=table_length-1;
    while (low<=high)
    {
        int middle=(low+high)/2;
        unsigned char* entry=static_cast<unsigned char*>(table_start)+middle*entry_size;
        unsigned char current=*reinterpret_cast<unsigned char*>(entry+entry_key_offset);
        if (key_value<current) high=middle-1;
        else if (key_value>current) low=middle+1;
        else
        {
            while (middle>0 && *reinterpret_cast<unsigned char*>(entry-entry_size+entry_key_offset)==key_value) { entry-=entry_size; --middle; }
            return entry;
        }
    }
    return 0;
}

void eStreamingPack::InitForHibernation()
{
    memset(this,0,68);
    HeaderLoaded=1;
}

bool eStreamingPack::IsHeaderInMemoryPool(void* mem,int mem_size)
{
    const uintptr_t begin=reinterpret_cast<uintptr_t>(mem);
    if (HeaderChunks)
    {
        const uintptr_t header=reinterpret_cast<uintptr_t>(HeaderChunks);
        if (header<begin || header>begin+mem_size) return false;
    }
    if (pResourceFile)
    {
        const uintptr_t first=reinterpret_cast<uintptr_t>(pResourceFile->pFirstChunk);
        if (first<begin || first>begin+mem_size) return false;
    }
    return true;
}

int eStreamingPack::GetHeaderMemoryEntries(void** memory_entries,int num_memory_entries)
{
    if (HeaderChunks) memory_entries[num_memory_entries++]=HeaderChunks;
    if (pResourceFile) memory_entries[num_memory_entries++]=pResourceFile->pFirstChunk;
    return num_memory_entries;
}

eStreamPackLoader::eStreamPackLoader(int required_chunk_alignment,void (*loaded_streaming_entry_callback)(bChunk*,eStreamingEntry*,eStreamingPack*),void (*unloaded_streaming_entry_callback)(bChunk*,eStreamingEntry*,eStreamingPack*),void (*loading_header_phase1_callback)(eStreamingPackHeaderLoadingInfoPhase1*),void (*loading_header_phase2_callback)(eStreamingPackHeaderLoadingInfoPhase2*),void (*unloading_header_callback)(eStreamingPack*))
{
    PrintLoading=0;
    NumLoadedStreamingPacks=0;
    NumLoadedStreamingEntries=0;
    NumLoadedBytes=0;
    RequiredChunkAlignment=required_chunk_alignment;
    LoadedStreamingEntryCallback=loaded_streaming_entry_callback;
    UnloadedStreamingEntryCallback=unloaded_streaming_entry_callback;
    LoadingHeaderPhase1Callback=loading_header_phase1_callback;
    LoadingHeaderPhase2Callback=loading_header_phase2_callback;
    UnloadingHeaderCallback=unloading_header_callback;
}

eStreamPackLoader::~eStreamPackLoader() {}

int eStreamPackLoader::GetMemoryEntries(unsigned int* name_hash_table,int num_hashes,void** memory_entries,int num_memory_entries)
{
    for (int i=0;i<num_hashes;++i)
        if (name_hash_table[i])
        {
            eStreamingEntry* entry=GetStreamingEntry(name_hash_table[i]);
            if (entry && entry->ChunkData) memory_entries[num_memory_entries++]=entry->ChunkData;
        }
    return num_memory_entries;
}

eStreamingPack* eStreamPackLoader::GetLoadedStreamingPack(const char* filename)
{
    bNode* head=&LoadedStreamingPackList.HeadNode;
    for (bNode* listNode=head->Next;listNode!=head;listNode=listNode->Next)
    {
        eStreamingPack* streaming_pack=static_cast<eStreamingPack*>(listNode);
        if (bStrCmp(filename,streaming_pack->Filename)==0)
        {
            bNode* next_node=listNode->Next;
            bNode* prev_node=listNode->Prev;
            prev_node->Next=next_node;
            next_node->Prev=prev_node;
            bNode* new_next=head->Next;
            head->Next=listNode;
            new_next->Prev=listNode;
            listNode->Prev=head;
            listNode->Next=new_next;
            return streaming_pack;
        }
    }
    return 0;
}

eStreamingPack* eStreamPackLoader::GetLoadedStreamingPack(unsigned int name_hash)
{
    bNode* head=&LoadedStreamingPackList.HeadNode;
    for (bNode* listNode=head->Next;listNode!=head;listNode=listNode->Next)
    {
        eStreamingPack* pack=static_cast<eStreamingPack*>(listNode);
        if (!pack->DisabledFlag && pack->StreamingEntryTable && ScanHashTableKey32(name_hash,pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24))
        {
            bNode* next=listNode->Next;
            bNode* prev=listNode->Prev;
            prev->Next=next;
            next->Prev=prev;
            bNode* first=head->Next;
            head->Next=listNode;
            first->Prev=listNode;
            listNode->Prev=head;
            listNode->Next=first;
            return pack;
        }
    }
    return 0;
}

eStreamingEntry* eStreamPackLoader::GetStreamingEntry(unsigned int name_hash,eStreamingPack* streaming_pack)
{
    if (!streaming_pack->DisabledFlag && streaming_pack->StreamingEntryTable) {
        eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(name_hash,streaming_pack->StreamingEntryTable,streaming_pack->StreamingEntryNumEntries,0,24));
        if (entry) return entry;
    }
    return 0;
}

eStreamingEntry* eStreamPackLoader::GetStreamingEntry(unsigned int name_hash)
{
    bNode* head=&LoadedStreamingPackList.HeadNode;
    for (bNode* listNode=head->Next;listNode!=head;listNode=listNode->Next)
    {
        eStreamingPack* pack=static_cast<eStreamingPack*>(listNode);
        if (!pack->DisabledFlag && pack->StreamingEntryTable)
        {
            eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(name_hash,pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24));
            if (entry) return entry;
        }
    }
    return 0;
}

bChunk* eStreamPackLoader::GetAlignedChunkDataPtr(unsigned char* chunk_data)
{
    const uintptr_t mask=RequiredChunkAlignment-1;
    return reinterpret_cast<bChunk*>((reinterpret_cast<uintptr_t>(chunk_data)+mask)&~mask);
}

eStreamingPackLoadTable* eStreamPackLoader::GetStreamPackLoadingTable()
{
    for (int i=0;i<64;++i)
        if (!QueuedLoadingTables[i].Locked)
        {
            QueuedLoadingTables[i].StreamPackLoader=this;
            QueuedLoadingTables[i].Locked=1;
            return &QueuedLoadingTables[i];
        }
    return 0;
}

int eStreamPackLoaderSortLoadEntries(eStreamPackLoadEntryInfo* first,eStreamPackLoadEntryInfo* second)
{
    if (reinterpret_cast<uintptr_t>(second->StreamingPack)<reinterpret_cast<uintptr_t>(first->StreamingPack)) return 0;
    if (second->StreamingPack==first->StreamingPack && second->FileOffset<first->FileOffset) return 0;
    return 1;
}

void eStreamPackLoader::InternalUnloadStreamingEntry(eStreamingPack* streaming_pack,eStreamingEntry* streaming_entry)
{
    if (!(streaming_entry->Flags&ESTREAMENTRY_QUEUED_UNLOAD))
    {
        const uintptr_t entry=static_cast<uintptr_t>(RequiredChunkAlignment-1);
        bChunk* chunk=reinterpret_cast<bChunk*>((reinterpret_cast<uintptr_t>(streaming_entry->ChunkData)+entry)&~entry);
        UnloadedStreamingEntryCallback(chunk,streaming_entry,streaming_pack);
    }
    bFree(streaming_entry->ChunkData);streaming_entry->ChunkData=0;
    --streaming_pack->NumLoadedStreamingEntries;streaming_pack->NumLoadedBytes-=streaming_entry->ChunkByteSize;
    --NumLoadedStreamingEntries;NumLoadedBytes-=streaming_entry->ChunkByteSize;
}

int eStreamPackLoader::IsLoaded(unsigned int name_hash)
{
    eStreamingPack* pack=GetLoadedStreamingPack(name_hash);
    if (!pack || pack->DisabledFlag || !pack->StreamingEntryTable) return 0;
    eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(name_hash,pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24));
    return entry && entry->ChunkData ? 1:0;
}

void eStreamPackLoader::UnloadStreamingEntry(unsigned int name_hash,eStreamingPack* streaming_pack)
{
    if (!name_hash) return;
    if (!streaming_pack) streaming_pack=GetLoadedStreamingPack(name_hash);
    if (!streaming_pack || streaming_pack->DisabledFlag || !streaming_pack->StreamingEntryTable) return;
    eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(name_hash,streaming_pack->StreamingEntryTable,streaming_pack->StreamingEntryNumEntries,0,24));
    if (!entry || --entry->RefCount) return;
    eWaitUntilRenderingDone();
    if (entry->Flags&ESTREAMENTRY_LOADING) entry->Flags|=ESTREAMENTRY_QUEUED_UNLOAD;
    else InternalUnloadStreamingEntry(streaming_pack,entry);
}

void eStreamPackLoader::UnloadStreamingEntry(unsigned int* name_hash_table,int num_hashes)
{
    for (int i=0;i<num_hashes;++i)
    {
        unsigned int hash=name_hash_table[i];
        if (!hash) continue;
        eStreamingPack* pack=GetLoadedStreamingPack(hash);
        if (!pack || pack->DisabledFlag || !pack->StreamingEntryTable) continue;
        eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(hash,pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24));
        if (!entry || --entry->RefCount) continue;
        eWaitUntilRenderingDone();
        if (entry->Flags&ESTREAMENTRY_LOADING) entry->Flags|=ESTREAMENTRY_QUEUED_UNLOAD;
        else InternalUnloadStreamingEntry(pack,entry);
    }
}

void eStreamPackLoader::UnloadAllStreamingEntries(const char* filename)
{
    eStreamingPack* streaming_pack = GetLoadedStreamingPack(filename);
    if (!streaming_pack) return;
    int num_entries = streaming_pack->StreamingEntryNumEntries;
    eStreamingEntry* streaming_entry = streaming_pack->StreamingEntryTable;
    for (int i = 0; i < num_entries; ++i, ++streaming_entry)
    {
        if (streaming_entry->ChunkData)
        {
            streaming_entry->RefCount = 1;
            UnloadStreamingEntry(streaming_entry->NameHash, streaming_pack);
        }
    }
}

int eStreamPackLoader::IsLoading(const char* filename)
{
    bNode* head=&LoadedStreamingPackList.HeadNode;
    for (bNode* listNode=head->Next;listNode!=head;listNode=listNode->Next)
    {
        eStreamingPack* pack=static_cast<eStreamingPack*>(listNode);
        if ((!filename || !bStrCmp(filename,pack->Filename)) && (!pack->HeaderLoaded || pack->NumLoadsPending>0)) return 1;
    }
    return 0;
}

bool eStreamPackLoader::DefragmentAllocation(void* allocation)
{
    bNode* head=&LoadedStreamingPackList.HeadNode;
    for (bNode* listNode=head->Next;listNode!=head;listNode=listNode->Next)
    {
        eStreamingPack* pack=static_cast<eStreamingPack*>(listNode);
        for (int i=0;i<pack->StreamingEntryNumEntries;++i)
        {
            eStreamingEntry* entry=&pack->StreamingEntryTable[i];
            if (entry->ChunkData!=allocation) continue;
            if (pack->NumLoadsPending) bBreak();
            bChunk* aligned=reinterpret_cast<bChunk*>((reinterpret_cast<uintptr_t>(entry->ChunkData)+RequiredChunkAlignment-1)&~static_cast<uintptr_t>(RequiredChunkAlignment-1));
            UnloadedStreamingEntryCallback(aligned,entry,pack);
            entry->ChunkData=static_cast<unsigned char*>(MoveDefragmentAllocation(allocation));
            aligned=reinterpret_cast<bChunk*>((reinterpret_cast<uintptr_t>(entry->ChunkData)+RequiredChunkAlignment-1)&~static_cast<uintptr_t>(RequiredChunkAlignment-1));
            LoadedStreamingEntryCallback(aligned,entry,pack);
            listNode->Prev->Next=listNode->Next;listNode->Next->Prev=listNode->Prev;
            listNode->Next=head->Next;listNode->Prev=head;head->Next->Prev=listNode;head->Next=listNode;
            return true;
        }
    }
    return false;
}

void eStreamPackLoader::WaitForLoadingToFinish(const char* filename)
{
    while (IsLoading(filename)) { bThreadYield(8);ServiceResourceLoading(); }
}

void eStreamPackLoader::InternalLoadingHeaderPhase3Callback(int callback_param)
{
    eStreamingPack* pack=reinterpret_cast<eStreamingPack*>(callback_param);
    eStreamingPackHeaderLoadingInfo* loading=pack->LoadingInfo;
    void (*callback)(unsigned int)=loading->LoadingDoneCallback;
    unsigned int parameter=loading->LoadingDoneCallbackParam;
    pack->HeaderLoaded=1;
    bFree(loading);pack->LoadingInfo=0;
    if (callback) callback(parameter);
}

void eStreamPackLoader::InternalLoadedStreamingEntryCallback(int callback_param,int error_status,int callback_param2)
{
    eStreamingEntry* entry=reinterpret_cast<eStreamingEntry*>(callback_param);
    eStreamingPackLoadTable* table=reinterpret_cast<eStreamingPackLoadTable*>(callback_param2);
    eStreamPackLoader* loader=table->StreamPackLoader;
    eStreamingPack* pack=loader->GetLoadedStreamingPack(entry->NameHash);
    entry->Flags&=~ESTREAMENTRY_LOADING;
    if (!error_status)
    {
        ++loader->NumLoadedStreamingEntries;
        loader->NumLoadedBytes+=entry->ChunkByteSize;
        if (entry->Flags&ESTREAMENTRY_QUEUED_UNLOAD)
        {
            loader->InternalUnloadStreamingEntry(pack,entry);
            entry->Flags&=~ESTREAMENTRY_QUEUED_UNLOAD;
        }
        else
        {
            uintptr_t mask=loader->RequiredChunkAlignment-1;
            unsigned char* aligned=reinterpret_cast<unsigned char*>((reinterpret_cast<uintptr_t>(entry->ChunkData)+mask)&~mask);
            if (entry->Flags&1)
            {
                char name[128];bSPrintf(name,"%s",pack->Filename);
                int size=entry->UncompressedSize+loader->RequiredChunkAlignment;
                int parameters=B_MEMORY_ALIGN_128;
                if (table->MemoryPoolNum)
                {
                    if (bLargestMalloc(table->MemoryPoolNum)>size) parameters|=table->MemoryPoolNum&15;
                    else bGetMemoryPoolNum("LanguageMemoryPool");
                }
                unsigned char* old=entry->ChunkData;
                entry->ChunkData=static_cast<unsigned char*>(bMalloc(size,parameters));
                unsigned char* destination=reinterpret_cast<unsigned char*>((reinterpret_cast<uintptr_t>(entry->ChunkData)+mask)&~mask);
                LZDecompress(aligned,destination);bFree(old);aligned=destination;
            }
            loader->LoadedStreamingEntryCallback(reinterpret_cast<bChunk*>(aligned),entry,pack);
        }
    }
    if (pack) --pack->NumLoadsPending;
    if (--table->NumLoadsPending==0)
    {
        if (table->Callback) table->Callback(table->Param);
        table->StreamPackLoader=0;table->Locked=0;table->NumLoadsPending=0;table->Callback=0;table->Param=0;
    }
}

void eStreamPackLoader::InternalLoadStreamingEntry(eStreamingPackLoadTable* loading_table,eStreamingPack* streaming_pack,eStreamingEntry* streaming_entry)
{
    if (!loading_table || !streaming_pack || !streaming_entry) return;
    if (streaming_entry->RefCount) { ++streaming_entry->RefCount;return; }
    if (streaming_entry->Flags&ESTREAMENTRY_LOADING)
    {
        streaming_entry->Flags&=~ESTREAMENTRY_QUEUED_UNLOAD;streaming_entry->RefCount=1;
    }
    else
    {
        char name[128];bSPrintf(name,"%s%s",streaming_pack->Filename,streaming_entry->Flags&1?" - Compressed":"");
        int size=streaming_entry->ChunkByteSize+RequiredChunkAlignment;
        int pool=loading_table->MemoryPoolNum,parameters=B_MEMORY_ALIGN_128;
        bool tryPool=true;
        if (streaming_entry->Flags&1)
        {
            parameters=B_MEMORY_ALIGN_128_FROM_TOP;
            if (pool!=AllowCompressedStreamingTexturesInThisPoolNum) tryPool=false;
        }
        if (tryPool && pool)
        {
            if (bLargestMalloc(pool)>size) parameters|=pool&15;
            else bGetMemoryPoolNum("LanguageMemoryPool");
        }
        streaming_entry->ChunkData=static_cast<unsigned char*>(bMalloc(size,parameters));
        ++streaming_entry->RefCount;++streaming_pack->NumLoadsPending;++loading_table->NumLoadsPending;
        streaming_entry->Flags|=ESTREAMENTRY_LOADING;
        uintptr_t mask=RequiredChunkAlignment-1;
        void* aligned=reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(streaming_entry->ChunkData)+mask)&~mask);
        AddQueuedFile2(aligned,streaming_pack->Filename,streaming_entry->ChunkByteOffset,streaming_entry->ChunkByteSize,InternalLoadedStreamingEntryCallback,reinterpret_cast<int>(streaming_entry),reinterpret_cast<int>(loading_table),0);
    }
    ++streaming_pack->NumLoadedStreamingEntries;streaming_pack->NumLoadedBytes+=streaming_entry->ChunkByteSize;
}

eStreamingPack* eStreamPackLoader::CreateStreamingPack(const char* filename,void (*callback_function)(unsigned int),unsigned int callback_param,int memory_pool_num)
{
    eStreamingPack* pack=GetLoadedStreamingPack(filename);
    if (pack) {
        ++pack->RefCount;
        return pack;
    }
    bFile* file=bOpen(filename,1,1);
    if (!file)
    {
        return 0;
    }
    int size=bFileSize(file);bClose(file);
    if (size<=64)
    {
        return 0;
    }
    eStreamingPackHeaderLoadingInfo* loading=static_cast<eStreamingPackHeaderLoadingInfo*>(bMalloc(16,B_MEMORY_FROM_TOP));
    memset(loading,0,16);loading->LoadingDoneCallback=callback_function;loading->LoadingDoneCallbackParam=callback_param;
    pack=static_cast<eStreamingPack*>(bOMalloc(eStreamingPackSlotPool));
    memset(pack,0,68);
    pack->Filename=bAllocateSharedString(filename);pack->HeaderMemoryPoolNum=static_cast<short>(memory_pool_num);
    pack->HeaderSize=0;pack->RefCount=1;pack->LoadingInfo=loading;
    bNode* head=&LoadedStreamingPackList.HeadNode;
    bNode* previous=head->Prev;
    previous->Next=pack;head->Prev=pack;pack->Prev=previous;pack->Next=head;
    ++NumLoadedStreamingPacks;
    int header_size=size;
    if (header_size>=STREAMING_PACK_INITIAL_HEADER_LIMIT) header_size=STREAMING_PACK_INITIAL_HEADER_LIMIT;
    pack->HeaderChunks=static_cast<bChunk*>(bMalloc(header_size,B_MEMORY_ALIGN_128_FROM_TOP));loading->HeaderChunksSize=header_size;
    AddQueuedFile2(pack->HeaderChunks,pack->Filename,0,header_size,InternalLoadingHeaderPhase1Callback,reinterpret_cast<int>(this),reinterpret_cast<int>(pack),0);
    return pack;
}

int eStreamPackLoader::DeleteStreamingPack(const char* filename)
{
    eStreamingPack* pack=GetLoadedStreamingPack(filename);
    if (!pack) return 0;
    if (--pack->RefCount==0)
    {
        pack->DisabledFlag=0;
        UnloadAllStreamingEntries(filename);UnloadingHeaderCallback(pack);
        pack->Prev->Next=pack->Next;pack->Next->Prev=pack->Prev;
        if (pack->HeaderChunks) bFree(pack->HeaderChunks);
        if (pack->pResourceFile) UnloadResourceFile(pack->pResourceFile);
        bFreeSharedString(pack->Filename);bFree(eStreamingPackSlotPool,pack);
        --NumLoadedStreamingPacks;
    }
    return 1;
}

void eStreamPackLoader::InternalLoadingHeaderPhase1Callback(int callback_param,int error_status,int callback_param2)
{
    eStreamPackLoader* loader=reinterpret_cast<eStreamPackLoader*>(callback_param);
    eStreamingPack* pack=reinterpret_cast<eStreamingPack*>(callback_param2);
    eStreamingPackHeaderLoadingInfo* loading=pack->LoadingInfo;
    eStreamingPackHeaderLoadingInfoPhase1 info={pack->Filename,pack->HeaderChunks,0,0};
    loader->LoadingHeaderPhase1Callback(&info);
    char name[256];bSPrintf(name,"%s: StrmHdrChks",pack->Filename);
    int offset=info.NextLoadPosition,size=info.NextLoadAmount;
    pack->HeaderSize=size;
    int parameters=B_MEMORY_ALIGN_128;
    if (pack->HeaderMemoryPoolNum && bLargestMalloc(pack->HeaderMemoryPoolNum)>size) parameters=B_MEMORY_ALIGN_128_FROM_TOP|(pack->HeaderMemoryPoolNum&15);
    bChunk* destination=static_cast<bChunk*>(bMalloc(size,parameters));
    if (offset+size<=loading->HeaderChunksSize)
    {
        memcpy(destination,reinterpret_cast<unsigned char*>(pack->HeaderChunks)+offset,size);
        loading->HeaderChunksMemCopied=1;
    }
    bFree(pack->HeaderChunks);pack->HeaderChunks=destination;
    if (!loading->HeaderChunksMemCopied)
        AddQueuedFile2(destination,pack->Filename,offset,size,InternalLoadingHeaderPhase2Callback,callback_param,callback_param2,0);
    if (loading->HeaderChunksMemCopied) InternalLoadingHeaderPhase2Callback(callback_param,0,callback_param2);
}

void eStreamPackLoader::InternalLoadingHeaderPhase2Callback(int callback_param,int error_status,int callback_param2)
{
    eStreamPackLoader* loader=reinterpret_cast<eStreamPackLoader*>(callback_param);
    eStreamingPack* pack=reinterpret_cast<eStreamingPack*>(callback_param2);
    eStreamingPackHeaderLoadingInfoPhase2 info={};
    info.Filename=pack->Filename;info.HeaderChunks=pack->HeaderChunks;
    info.HeaderChunksMemCopied=pack->LoadingInfo->HeaderChunksMemCopied;info.pStreamingPack=pack;
    loader->LoadingHeaderPhase2Callback(&info);
    pack->StreamingEntryTable=info.StreamingEntryTable;pack->StreamingEntryNumEntries=info.StreamingEntryNumEntries;
    pack->SolidListHeader=info.SolidListHeader;pack->pTexturePackHeader=info.pTexturePackHeader;
    if (info.LoadResourceFileAmount)
    {
        pack->pResourceFile=CreateResourceFile(pack->Filename,RESOURCE_FILE_CAR,0,info.LoadResourceFilePosition,info.LoadResourceFileAmount);
        char name[1024];bSPrintf(name,"%s: StrmHdrRes",pack->Filename);
        int parameters=B_MEMORY_ALIGN_128;
        if (pack->HeaderMemoryPoolNum && bLargestMalloc(pack->HeaderMemoryPoolNum)>info.LoadResourceFileAmount) parameters=B_MEMORY_ALIGN_128_FROM_TOP|(pack->HeaderMemoryPoolNum&15);
        pack->pResourceFile->SetAllocationParams(parameters,name);
        pack->pResourceFile->BeginLoading(InternalLoadingHeaderPhase3Callback,callback_param2);
    }
    if (!pack->pResourceFile)
    {
        eStreamingPackHeaderLoadingInfo* loading=pack->LoadingInfo;
        void (*callback)(unsigned int)=loading->LoadingDoneCallback;
        unsigned int parameter=loading->LoadingDoneCallbackParam;
        pack->HeaderLoaded=1;bFree(loading);pack->LoadingInfo=0;
        if (callback) callback(parameter);
    }
}

#pragma inline_depth(0)
void eStreamPackLoader::LoadStreamingEntry(unsigned int* name_hash_table,int num_hashes,void (*callback)(unsigned int),unsigned int parameter,int memory_pool_num)
{
    eStreamingPackLoadTable* table=0;
    for (int i=0;i<64;++i)
        if (!QueuedLoadingTables[i].Locked)
        {
            table=&QueuedLoadingTables[i];table->StreamPackLoader=this;table->Locked=1;break;
        }
    if (!table)
    {
        return;
    }
    table->MemoryPoolNum=static_cast<signed char>(memory_pool_num);table->Callback=callback;table->Param=parameter;
    bList list;list.HeadNode.Next=list.HeadNode.Prev=&list.HeadNode;
    eStreamPackLoadEntryInfo* storage=static_cast<eStreamPackLoadEntryInfo*>(bMalloc(num_hashes*20,B_MEMORY_FROM_TOP));
    eStreamPackLoadEntryInfo* current=storage;
    unsigned int lowest=STREAM_PACK_LOWEST_OFFSET_INITIAL;
    for (int i=0;i<num_hashes;++i)
    {
        eStreamingPack* pack=GetLoadedStreamingPack(name_hash_table[i]);
        if (!pack || pack->DisabledFlag || !pack->StreamingEntryTable) continue;
        eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(name_hash_table[i],pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24));
        if (!entry) continue;
        current->StreamingPack=pack;current->StreamingEntry=entry;current->FileOffset=entry->ChunkByteOffset;
        if (current->FileOffset<lowest) lowest=current->FileOffset;
        current->Prev=list.HeadNode.Prev;current->Next=&list.HeadNode;list.HeadNode.Prev->Next=current;list.HeadNode.Prev=current;
        ++current;
    }
    if (!memory_pool_num) bLargestMalloc(0);
    list.Sort(reinterpret_cast<int (*)(bNode*,bNode*)>(eStreamPackLoaderSortLoadEntries));
    for (bNode* node=list.HeadNode.Next;node!=&list.HeadNode;node=node->Next)
    {
        eStreamPackLoadEntryInfo* item=static_cast<eStreamPackLoadEntryInfo*>(node);
        InternalLoadStreamingEntry(table,item->StreamingPack,item->StreamingEntry);
    }
    list.HeadNode.Next=list.HeadNode.Prev=&list.HeadNode;bFree(storage);
    if (!table->NumLoadsPending && callback)
    {
        table->Locked=0;
        SetDelayedResourceCallback(reinterpret_cast<void (*)(int)>(callback),static_cast<int>(parameter));
    }

    while (list.HeadNode.Next!=&list.HeadNode)
    {
        bNode* node=list.HeadNode.Next;node->Prev->Next=node->Next;node->Next->Prev=node->Prev;
        ::operator delete(node);
    }
}
#pragma inline_depth()

void eStreamPackLoader::LoadStreamingEntry(unsigned int name_hash,void (*callback)(unsigned int),unsigned int parameter,int memory_pool_num)
{
    LoadStreamingEntry(&name_hash,1,callback,parameter,memory_pool_num);
}

int eStreamPackLoader::TestLoadStreamingEntry(unsigned int* name_hash_table,int num_hashes,int memory_pool_num,bool error_if_out_in_main_pool)
{
    bList list;list.HeadNode.Next=list.HeadNode.Prev=&list.HeadNode;
    int required=0,baseRequired=0;
    eStreamPackLoadEntryInfo* storage=static_cast<eStreamPackLoadEntryInfo*>(bMalloc(num_hashes*20,B_MEMORY_FROM_TOP));
    eStreamPackLoadEntryInfo* current=storage;
    for (int i=0;i<num_hashes;++i)
    {
        eStreamingPack* pack=GetLoadedStreamingPack(name_hash_table[i]);
        if (!pack || pack->DisabledFlag || !pack->StreamingEntryTable) continue;
        eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(name_hash_table[i],pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24));
        if (!entry) continue;
        current->StreamingPack=pack;current->StreamingEntry=entry;current->FileOffset=entry->ChunkByteOffset;
        current->Prev=list.HeadNode.Prev;current->Next=&list.HeadNode;list.HeadNode.Prev->Next=current;list.HeadNode.Prev=current;
        ++current;
    }
    list.Sort(reinterpret_cast<int (*)(bNode*,bNode*)>(eStreamPackLoaderSortLoadEntries));
    for (int pass=0;pass<3;++pass)
    {
        unsigned int previous=0;
        for (bNode* node=list.HeadNode.Next;node!=&list.HeadNode;node=node->Next)
        {
            eStreamPackLoadEntryInfo* item=static_cast<eStreamPackLoadEntryInfo*>(node);
            eStreamingEntry* entry=item->StreamingEntry;
            if (entry->RefCount || (entry->Flags&ESTREAMENTRY_LOADING) || entry->NameHash==previous) continue;
            previous=entry->NameHash;
            if (pass==0)
            {
                char name[128];bSPrintf(name,"%s%s",item->StreamingPack->Filename,entry->Flags&1?" - Compressed":"");
                int size=entry->ChunkByteSize+RequiredChunkAlignment;
                int parameters=B_MEMORY_ALIGN_128;
                if (entry->Flags&1) parameters=B_MEMORY_ALIGN_128_FROM_TOP;
                else if (memory_pool_num) parameters|=memory_pool_num&15;
                if (bLargestMalloc(parameters)>size) entry->ChunkData=static_cast<unsigned char*>(bMalloc(size,parameters));
                else
                {
                    if (!(parameters&15)) baseRequired+=size;
                    required+=size;
                }
            }
            else if (pass==1)
            {
                if (!(entry->Flags&1)) continue;
                char name[128];bSPrintf(name,"%s",item->StreamingPack->Filename);
                int size=entry->UncompressedSize+RequiredChunkAlignment;
                int parameters=B_MEMORY_ALIGN_128;if (memory_pool_num) parameters|=memory_pool_num&15;
                unsigned char* old=entry->ChunkData;entry->ChunkData=0;
                if (bLargestMalloc(parameters)>size) entry->ChunkData=static_cast<unsigned char*>(bMalloc(size,parameters));
                else
                {
                    required+=size;
                    if (!(parameters&15)) baseRequired+=size;
                }
                if (old) bFree(old);
            }
            else if (entry->ChunkData) { bFree(entry->ChunkData);entry->ChunkData=0; }
        }
    }
    list.HeadNode.Next=list.HeadNode.Prev=&list.HeadNode;bFree(storage);
    if (error_if_out_in_main_pool && baseRequired) bBreak();
    while (list.HeadNode.Next!=&list.HeadNode)
    {
        bNode* node=list.HeadNode.Next;node->Prev->Next=node->Next;node->Next->Prev=node->Prev;
        ::operator delete(node);
    }
    return required;
}

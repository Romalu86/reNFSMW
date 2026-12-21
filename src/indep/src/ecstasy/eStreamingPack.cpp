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
SlotPool* eStreamingPackSlotPool; // Original PS2 global; PC zero-initialized pointer at 00915FB0.
#pragma bss_seg(pop)
// Original PS2 name/type; PC initial word00915FAC is zero before runtime configuration.
int AllowCompressedStreamingTexturesInThisPoolNum;
// Whole native InitStreamingPacks clears exactly1024 bytes at915B70.
// Existing producer chooses64 entries of16 bytes; one owner for both loaders.
eStreamingPackLoadTable QueuedLoadingTables[64];

// Original external engine functions; bodies remain with their real owners.
void eWaitUntilRenderingDone(); // PC 006CB2A0, psx2/src/ecstasy/EcstasyE.cpp name evidence
void* MoveDefragmentAllocation(void*); // PC 0073A7D0, world/CarLoader.cpp
unsigned int LZDecompress(unsigned char*,unsigned char*);
static_assert(sizeof(eStreamingEntry)==24,"PC entry stride");
static_assert(sizeof(eStreamingPack)==68,"PC slot size");
static_assert(sizeof(eStreamPackLoader)==56,"PC global loader extent");
static_assert(sizeof(eStreamingPackLoadTable)==16,"PC queue stride");
static_assert(offsetof(eStreamPackLoader,LoadedStreamingPackList)==24,"PC list offset");

// PC 004FB1C0..004FB1E8. PS2 InitStreamingPacks__Fv.
void InitStreamingPacks()
{
    memset(QueuedLoadingTables,0,sizeof(QueuedLoadingTables));
    eStreamingPackSlotPool=bNewSlotPool(68,64,"eStreamingPackSlotPool",0);
}

// PC 004FB1F0..004FB1FD. PS2 CloseStreamingPacks__Fv.
void CloseStreamingPacks() { bDeleteSlotPool(eStreamingPackSlotPool); }

// PC 004FB200..004FB20C. PS2 PrintStreamingPackMemoryWarning__FPCcii.
void PrintStreamingPackMemoryWarning(const char*,int,int) { bGetMemoryPoolNum("LanguageMemoryPool"); }

// PC 004FB210..004FB298. PS2 ScanHashTableKey32__FUiPviii.
void* ScanHashTableKey32(unsigned int key,void* table,int count,int offset,int stride)
{
    if (!table || count<=0 || static_cast<unsigned int>(offset+4)>static_cast<unsigned int>(stride)) return 0;
    int low=0,high=count-1;
    while (low<=high)
    {
        int middle=(low+high)/2;
        unsigned char* entry=static_cast<unsigned char*>(table)+middle*stride;
        unsigned int current=*reinterpret_cast<unsigned int*>(entry+offset);
        if (key<current) high=middle-1;
        else if (key>current) low=middle+1;
        else
        {
            while (middle>0 && *reinterpret_cast<unsigned int*>(entry-stride+offset)==key) { entry-=stride; --middle; }
            return entry;
        }
    }
    return 0;
}

// PC 004FB2A0..004FB329. PS2 ScanHashTableKey16__FUsPviii.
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

// PC 004FB330..004FB3B7. PS2 ScanHashTableKey8__FUcPviii.
void* ScanHashTableKey8(unsigned char key,void* table,int count,int offset,int stride)
{
    if (!table || count<=0 || static_cast<unsigned int>(offset+1)>static_cast<unsigned int>(stride)) return 0;
    int low=0,high=count-1;
    while (low<=high)
    {
        int middle=(low+high)/2;
        unsigned char* entry=static_cast<unsigned char*>(table)+middle*stride;
        unsigned char current=*reinterpret_cast<unsigned char*>(entry+offset);
        if (key<current) high=middle-1;
        else if (key>current) low=middle+1;
        else
        {
            while (middle>0 && *reinterpret_cast<unsigned char*>(entry-stride+offset)==key) { entry-=stride; --middle; }
            return entry;
        }
    }
    return 0;
}

// PC 004FB3C0..004FB3D7. PS2 InitForHibernation__14eStreamingPack.
void eStreamingPack::InitForHibernation()
{
    memset(this,0,68);
    HeaderLoaded=1;
}

// PC 004FB3E0..004FB41D. PS2 IsHeaderInMemoryPool__14eStreamingPackPvi.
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

// PC 004FB420..004FB446. PS2 GetHeaderMemoryEntries__14eStreamingPackPPvi.
int eStreamingPack::GetHeaderMemoryEntries(void** entries,int count)
{
    if (HeaderChunks) entries[count++]=HeaderChunks;
    if (pResourceFile) entries[count++]=pResourceFile->pFirstChunk;
    return count;
}

// PC 005068D0..00506914. PS2 __17eStreamPackLoaderiPFP6bChunkP15eStreamingEntryP14eStreamingPack_vT2PFP37eStreamingPackHeaderLoadingInfoPhase1_vPFP37eStreamingPackHeaderLoadingInfoPhase2_vPFP14eStreamingPack_v.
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

// PC 00506920..00506928. PS2 _$_17eStreamPackLoader.
// The emitted tail call is destruction of the original bTList member at +18.
eStreamPackLoader::~eStreamPackLoader() {}

// PC 00504D20..00504D76. PS2 GetMemoryEntries__17eStreamPackLoaderPUiiPPvi.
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

// PC 00500B00..00500B4E. PS2 GetLoadedStreamingPack__17eStreamPackLoaderPCc.
eStreamingPack* eStreamPackLoader::GetLoadedStreamingPack(const char* filename)
{
    bNode* head=&LoadedStreamingPackList.HeadNode;
    for (bNode* node=head->Next;node!=head;node=node->Next)
    {
        eStreamingPack* streaming_pack=static_cast<eStreamingPack*>(node);
        if (bStrCmp(filename,streaming_pack->Filename)==0)
        {
            bNode* next_node=node->Next;
            bNode* prev_node=node->Prev;
            prev_node->Next=next_node;
            next_node->Prev=prev_node;
            bNode* new_next=head->Next;
            head->Next=node;
            new_next->Prev=node;
            node->Prev=head;
            node->Next=new_next;
            return streaming_pack;
        }
    }
    return 0;
}


// PC 00500B50..00500BB1. PS2 GetLoadedStreamingPack__17eStreamPackLoaderUi.
eStreamingPack* eStreamPackLoader::GetLoadedStreamingPack(unsigned int name_hash)
{
    bNode* head=&LoadedStreamingPackList.HeadNode;
    for (bNode* node=head->Next;node!=head;node=node->Next)
    {
        eStreamingPack* pack=static_cast<eStreamingPack*>(node);
        if (!pack->DisabledFlag && pack->StreamingEntryTable && ScanHashTableKey32(name_hash,pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24))
        {
            bNode* next=node->Next;
            bNode* prev=node->Prev;
            prev->Next=next;
            next->Prev=prev;
            bNode* first=head->Next;
            head->Next=node;
            first->Prev=node;
            node->Prev=head;
            node->Next=first;
            return pack;
        }
    }
    return 0;
}

// PC 004FB460..004FB491. PS2 GetStreamingEntry__17eStreamPackLoaderUiP14eStreamingPack.
eStreamingEntry* eStreamPackLoader::GetStreamingEntry(unsigned int name_hash,eStreamingPack* streaming_pack)
{
    if (!streaming_pack->DisabledFlag && streaming_pack->StreamingEntryTable) {
        eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(name_hash,streaming_pack->StreamingEntryTable,streaming_pack->StreamingEntryNumEntries,0,24));
        if (entry) return entry;
    }
    return 0;
}

// PC 00500BC0..00500C02. PS2 GetStreamingEntry__17eStreamPackLoaderUi.
eStreamingEntry* eStreamPackLoader::GetStreamingEntry(unsigned int name_hash)
{
    bNode* head=&LoadedStreamingPackList.HeadNode;
    for (bNode* node=head->Next;node!=head;node=node->Next)
    {
        eStreamingPack* pack=static_cast<eStreamingPack*>(node);
        if (!pack->DisabledFlag && pack->StreamingEntryTable)
        {
            eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(name_hash,pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24));
            if (entry) return entry;
        }
    }
    return 0;
}

// PC 004FB4A0..004FB4B0. PS2 GetAlignedChunkDataPtr__17eStreamPackLoaderPUc.
bChunk* eStreamPackLoader::GetAlignedChunkDataPtr(unsigned char* chunk_data)
{
    const uintptr_t mask=RequiredChunkAlignment-1;
    return reinterpret_cast<bChunk*>((reinterpret_cast<uintptr_t>(chunk_data)+mask)&~mask);
}

// PC 004FB4B0..004FB4E1. PS2 GetStreamPackLoadingTable__17eStreamPackLoader.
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

// PC 004FB4F0..004FB518. PS2 eStreamPackLoaderSortLoadEntries__FP24eStreamPackLoadEntryInfoT0.
int eStreamPackLoaderSortLoadEntries(eStreamPackLoadEntryInfo* first,eStreamPackLoadEntryInfo* second)
{
    if (reinterpret_cast<uintptr_t>(second->StreamingPack)<reinterpret_cast<uintptr_t>(first->StreamingPack)) return 0;
    if (second->StreamingPack==first->StreamingPack && second->FileOffset<first->FileOffset) return 0;
    return 1;
}

// PC 004FB530..004FB595. PS2 InternalUnloadStreamingEntry__17eStreamPackLoaderP14eStreamingPackP15eStreamingEntry.
void eStreamPackLoader::InternalUnloadStreamingEntry(eStreamingPack* streaming_pack,eStreamingEntry* streaming_entry)
{
    if (!(streaming_entry->Flags&0x20))
    {
        const uintptr_t entry=static_cast<uintptr_t>(RequiredChunkAlignment-1);
        bChunk* data=reinterpret_cast<bChunk*>((reinterpret_cast<uintptr_t>(streaming_entry->ChunkData)+entry)&~entry);
        UnloadedStreamingEntryCallback(data,streaming_entry,streaming_pack);
    }
    bFree(streaming_entry->ChunkData);streaming_entry->ChunkData=0;
    --streaming_pack->NumLoadedStreamingEntries;streaming_pack->NumLoadedBytes-=streaming_entry->ChunkByteSize;
    --NumLoadedStreamingEntries;NumLoadedBytes-=streaming_entry->ChunkByteSize;
}

// PC 00500EF0..00500F39. PS2 IsLoaded__17eStreamPackLoaderUi.
int eStreamPackLoader::IsLoaded(unsigned int name_hash)
{
    eStreamingPack* pack=GetLoadedStreamingPack(name_hash);
    if (!pack || pack->DisabledFlag || !pack->StreamingEntryTable) return 0;
    eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(name_hash,pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24));
    return entry && entry->ChunkData ? 1:0;
}

// PC 00500F40..00500FB8. PS2 UnloadStreamingEntry__17eStreamPackLoaderUiP14eStreamingPack.
void eStreamPackLoader::UnloadStreamingEntry(unsigned int name_hash,eStreamingPack* streaming_pack)
{
    if (!name_hash) return;
    if (!streaming_pack) streaming_pack=GetLoadedStreamingPack(name_hash);
    if (!streaming_pack || streaming_pack->DisabledFlag || !streaming_pack->StreamingEntryTable) return;
    eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(name_hash,streaming_pack->StreamingEntryTable,streaming_pack->StreamingEntryNumEntries,0,24));
    if (!entry || --entry->RefCount) return;
    eWaitUntilRenderingDone();
    if (entry->Flags&0x10) entry->Flags|=0x20;
    else InternalUnloadStreamingEntry(streaming_pack,entry);
}

// PC 00500FC0..00501046. PS2 UnloadStreamingEntry__17eStreamPackLoaderPUii.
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
        if (entry->Flags&0x10) entry->Flags|=0x20;
        else InternalUnloadStreamingEntry(pack,entry);
    }
}

// PC 00501050..00501097. PS2 UnloadAllStreamingEntries__17eStreamPackLoaderPCc.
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

// PC 005010A0..005010ED. PS2 IsLoading__17eStreamPackLoaderPCc.
int eStreamPackLoader::IsLoading(const char* filename)
{
    bNode* head=&LoadedStreamingPackList.HeadNode;
    for (bNode* node=head->Next;node!=head;node=node->Next)
    {
        eStreamingPack* pack=static_cast<eStreamingPack*>(node);
        if ((!filename || !bStrCmp(filename,pack->Filename)) && (!pack->HeaderLoaded || pack->NumLoadsPending>0)) return 1;
    }
    return 0;
}

// PC 005010F0..00501191. PS2 DefragmentAllocation__17eStreamPackLoaderPv.
bool eStreamPackLoader::DefragmentAllocation(void* allocation)
{
    bNode* head=&LoadedStreamingPackList.HeadNode;
    for (bNode* node=head->Next;node!=head;node=node->Next)
    {
        eStreamingPack* pack=static_cast<eStreamingPack*>(node);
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
            node->Prev->Next=node->Next;node->Next->Prev=node->Prev;
            node->Next=head->Next;node->Prev=head;head->Next->Prev=node;head->Next=node;
            return true;
        }
    }
    return false;
}

// PC 005011A0..005011D2. PS2 WaitForLoadingToFinish__17eStreamPackLoaderPCc.
void eStreamPackLoader::WaitForLoadingToFinish(const char* filename)
{
    while (IsLoading(filename)) { bThreadYield(8);ServiceResourceLoading(); }
}

// PC 004FB5A0..004FB5D5. PS2 InternalLoadingHeaderPhase3Callback__17eStreamPackLoaderi.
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

// PC 00500C10..00500D77. PS2 InternalLoadedStreamingEntryCallback__17eStreamPackLoaderiii.
void eStreamPackLoader::InternalLoadedStreamingEntryCallback(int callback_param,int error_status,int callback_param2)
{
    eStreamingEntry* entry=reinterpret_cast<eStreamingEntry*>(callback_param);
    eStreamingPackLoadTable* table=reinterpret_cast<eStreamingPackLoadTable*>(callback_param2);
    eStreamPackLoader* loader=table->StreamPackLoader;
    eStreamingPack* pack=loader->GetLoadedStreamingPack(entry->NameHash);
    entry->Flags&=~0x10;
    if (!error_status)
    {
        ++loader->NumLoadedStreamingEntries;
        loader->NumLoadedBytes+=entry->ChunkByteSize;
        if (entry->Flags&0x20)
        {
            loader->InternalUnloadStreamingEntry(pack,entry);
            entry->Flags&=~0x20;
        }
        else
        {
            uintptr_t mask=loader->RequiredChunkAlignment-1;
            unsigned char* aligned=reinterpret_cast<unsigned char*>((reinterpret_cast<uintptr_t>(entry->ChunkData)+mask)&~mask);
            if (entry->Flags&1)
            {
                char name[128];bSPrintf(name,"%s",pack->Filename);
                int size=entry->UncompressedSize+loader->RequiredChunkAlignment;
                int parameters=0x2000;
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

// PC 00500D80..00500EE6. PS2 InternalLoadStreamingEntry__17eStreamPackLoaderP23eStreamingPackLoadTableP14eStreamingPackP15eStreamingEntry.
void eStreamPackLoader::InternalLoadStreamingEntry(eStreamingPackLoadTable* loading_table,eStreamingPack* streaming_pack,eStreamingEntry* streaming_entry)
{
    if (!loading_table || !streaming_pack || !streaming_entry) return;
    if (streaming_entry->RefCount) { ++streaming_entry->RefCount;return; }
    if (streaming_entry->Flags&0x10)
    {
        streaming_entry->Flags&=~0x20;streaming_entry->RefCount=1;
    }
    else
    {
        char name[128];bSPrintf(name,"%s%s",streaming_pack->Filename,streaming_entry->Flags&1?" - Compressed":"");
        int size=streaming_entry->ChunkByteSize+RequiredChunkAlignment;
        int pool=loading_table->MemoryPoolNum,parameters=0x2000;
        bool tryPool=true;
        if (streaming_entry->Flags&1)
        {
            parameters=0x2040;
            if (pool!=AllowCompressedStreamingTexturesInThisPoolNum) tryPool=false;
        }
        if (tryPool && pool)
        {
            if (bLargestMalloc(pool)>size) parameters|=pool&15;
            else bGetMemoryPoolNum("LanguageMemoryPool");
        }
        streaming_entry->ChunkData=static_cast<unsigned char*>(bMalloc(size,parameters));
        ++streaming_entry->RefCount;++streaming_pack->NumLoadsPending;++loading_table->NumLoadsPending;
        streaming_entry->Flags|=0x10;
        uintptr_t mask=RequiredChunkAlignment-1;
        void* aligned=reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(streaming_entry->ChunkData)+mask)&~mask);
        AddQueuedFile2(aligned,streaming_pack->Filename,streaming_entry->ChunkByteOffset,streaming_entry->ChunkByteSize,InternalLoadedStreamingEntryCallback,reinterpret_cast<int>(streaming_entry),reinterpret_cast<int>(loading_table),0);
    }
    ++streaming_pack->NumLoadedStreamingEntries;streaming_pack->NumLoadedBytes+=streaming_entry->ChunkByteSize;
}

// PC 00506930..00506A57. PS2 CreateStreamingPack__17eStreamPackLoaderPCcPFUi_vUii.
eStreamingPack* eStreamPackLoader::CreateStreamingPack(const char* filename,void (*callback)(unsigned int),unsigned int parameter,int pool)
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
    eStreamingPackHeaderLoadingInfo* loading=static_cast<eStreamingPackHeaderLoadingInfo*>(bMalloc(16,0x40));
    memset(loading,0,16);loading->LoadingDoneCallback=callback;loading->LoadingDoneCallbackParam=parameter;
    pack=static_cast<eStreamingPack*>(bOMalloc(eStreamingPackSlotPool));
    memset(pack,0,68);
    pack->Filename=bAllocateSharedString(filename);pack->HeaderMemoryPoolNum=static_cast<short>(pool);
    pack->HeaderSize=0;pack->RefCount=1;pack->LoadingInfo=loading;
    bNode* head=&LoadedStreamingPackList.HeadNode;
    bNode* previous=head->Prev;
    previous->Next=pack;head->Prev=pack;pack->Prev=previous;pack->Next=head;
    ++NumLoadedStreamingPacks;
    int header_size=size;
    if (header_size>=0x8000) header_size=0x8000;
    pack->HeaderChunks=static_cast<bChunk*>(bMalloc(header_size,0x2040));loading->HeaderChunksSize=header_size;
    AddQueuedFile2(pack->HeaderChunks,pack->Filename,0,header_size,InternalLoadingHeaderPhase1Callback,reinterpret_cast<int>(this),reinterpret_cast<int>(pack),0);
    return pack;
}

// PC 00506A60..00506AE8. PS2 DeleteStreamingPack__17eStreamPackLoaderPCcPFUi_vUi.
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

// PC 00504D80..00504EBB. PS2 InternalLoadingHeaderPhase1Callback__17eStreamPackLoaderiii.
void eStreamPackLoader::InternalLoadingHeaderPhase1Callback(int loaderValue,int,int packValue)
{
    eStreamPackLoader* loader=reinterpret_cast<eStreamPackLoader*>(loaderValue);
    eStreamingPack* pack=reinterpret_cast<eStreamingPack*>(packValue);
    eStreamingPackHeaderLoadingInfo* loading=pack->LoadingInfo;
    eStreamingPackHeaderLoadingInfoPhase1 info={pack->Filename,pack->HeaderChunks,0,0};
    loader->LoadingHeaderPhase1Callback(&info);
    char name[256];bSPrintf(name,"%s: StrmHdrChks",pack->Filename);
    int offset=info.NextLoadPosition,size=info.NextLoadAmount;
    pack->HeaderSize=size;
    int parameters=0x2000;
    if (pack->HeaderMemoryPoolNum && bLargestMalloc(pack->HeaderMemoryPoolNum)>size) parameters=0x2040|(pack->HeaderMemoryPoolNum&15);
    bChunk* destination=static_cast<bChunk*>(bMalloc(size,parameters));
    if (offset+size<=loading->HeaderChunksSize)
    {
        memcpy(destination,reinterpret_cast<unsigned char*>(pack->HeaderChunks)+offset,size);
        loading->HeaderChunksMemCopied=1;
    }
    bFree(pack->HeaderChunks);pack->HeaderChunks=destination;
    if (!loading->HeaderChunksMemCopied)
        AddQueuedFile2(destination,pack->Filename,offset,size,InternalLoadingHeaderPhase2Callback,loaderValue,packValue,0);
    if (loading->HeaderChunksMemCopied) InternalLoadingHeaderPhase2Callback(loaderValue,0,packValue);
}

// PC 005011F0..00501330. PS2 InternalLoadingHeaderPhase2Callback__17eStreamPackLoaderiii.
void eStreamPackLoader::InternalLoadingHeaderPhase2Callback(int loaderValue,int,int packValue)
{
    eStreamPackLoader* loader=reinterpret_cast<eStreamPackLoader*>(loaderValue);
    eStreamingPack* pack=reinterpret_cast<eStreamingPack*>(packValue);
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
        int parameters=0x2000;
        if (pack->HeaderMemoryPoolNum && bLargestMalloc(pack->HeaderMemoryPoolNum)>info.LoadResourceFileAmount) parameters=0x2040|(pack->HeaderMemoryPoolNum&15);
        pack->pResourceFile->SetAllocationParams(parameters,name);
        pack->pResourceFile->BeginLoading(InternalLoadingHeaderPhase3Callback,packValue);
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

// PC 00508560..00508776. PS2 LoadStreamingEntry__17eStreamPackLoaderPUiiPFUi_vUii.
#pragma inline_depth(0)
void eStreamPackLoader::LoadStreamingEntry(unsigned int* hashes,int number,void (*callback)(unsigned int),unsigned int parameter,int pool)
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
    table->MemoryPoolNum=static_cast<signed char>(pool);table->Callback=callback;table->Param=parameter;
    bList list;list.HeadNode.Next=list.HeadNode.Prev=&list.HeadNode;
    eStreamPackLoadEntryInfo* storage=static_cast<eStreamPackLoadEntryInfo*>(bMalloc(number*20,0x40));
    eStreamPackLoadEntryInfo* current=storage;
    unsigned int lowest=0x7FFFFFFFu;
    for (int i=0;i<number;++i)
    {
        eStreamingPack* pack=GetLoadedStreamingPack(hashes[i]);
        if (!pack || pack->DisabledFlag || !pack->StreamingEntryTable) continue;
        eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(hashes[i],pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24));
        if (!entry) continue;
        current->StreamingPack=pack;current->StreamingEntry=entry;current->FileOffset=entry->ChunkByteOffset;
        if (current->FileOffset<lowest) lowest=current->FileOffset;
        current->Prev=list.HeadNode.Prev;current->Next=&list.HeadNode;list.HeadNode.Prev->Next=current;list.HeadNode.Prev=current;
        ++current;
    }
    if (!pool) bLargestMalloc(0);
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
    // The original generic-list destructor is inlined on this PC caller path.
    while (list.HeadNode.Next!=&list.HeadNode)
    {
        bNode* node=list.HeadNode.Next;node->Prev->Next=node->Next;node->Next->Prev=node->Prev;
        ::operator delete(node);
    }
}
#pragma inline_depth()

// PC 00508780..0050879E. PS2 LoadStreamingEntry__17eStreamPackLoaderUiPFUi_vUii.
void eStreamPackLoader::LoadStreamingEntry(unsigned int hash,void (*callback)(unsigned int),unsigned int parameter,int pool)
{
    LoadStreamingEntry(&hash,1,callback,parameter,pool);
}

// PC 005087A0..00508AD9. PS2 TestLoadStreamingEntry__17eStreamPackLoaderPUiiib.
int eStreamPackLoader::TestLoadStreamingEntry(unsigned int* hashes,int number,int pool,bool assertOnFailure)
{
    bList list;list.HeadNode.Next=list.HeadNode.Prev=&list.HeadNode;
    int required=0,baseRequired=0;
    eStreamPackLoadEntryInfo* storage=static_cast<eStreamPackLoadEntryInfo*>(bMalloc(number*20,0x40));
    eStreamPackLoadEntryInfo* current=storage;
    for (int i=0;i<number;++i)
    {
        eStreamingPack* pack=GetLoadedStreamingPack(hashes[i]);
        if (!pack || pack->DisabledFlag || !pack->StreamingEntryTable) continue;
        eStreamingEntry* entry=static_cast<eStreamingEntry*>(ScanHashTableKey32(hashes[i],pack->StreamingEntryTable,pack->StreamingEntryNumEntries,0,24));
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
            if (entry->RefCount || (entry->Flags&0x10) || entry->NameHash==previous) continue;
            previous=entry->NameHash;
            if (pass==0)
            {
                char name[128];bSPrintf(name,"%s%s",item->StreamingPack->Filename,entry->Flags&1?" - Compressed":"");
                int size=entry->ChunkByteSize+RequiredChunkAlignment;
                int parameters=0x2000;
                if (entry->Flags&1) parameters=0x2040;
                else if (pool) parameters|=pool&15;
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
                int parameters=0x2000;if (pool) parameters|=pool&15;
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
    if (assertOnFailure && baseRequired) bBreak();
    while (list.HeadNode.Next!=&list.HeadNode)
    {
        bNode* node=list.HeadNode.Next;node->Prev->Next=node->Next;node->Next->Prev=node->Prev;
        ::operator delete(node);
    }
    return required;
}

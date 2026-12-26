#include "../Identifiers/GraphicsValues.hpp"
#include "../Identifiers/EngineLimits.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include "../Identifiers/RenderingFlags.hpp"
#include "../Identifiers/Resources.hpp"
#include "TrackStreamer.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bFunk.hpp"
#include <cstring>

unsigned char CurrentVisibleSectionTableMem[350];

#pragma bss_seg(push, ".bss$867")
TrackStreamer TheTrackStreamer;
#pragma bss_seg(pop)

TrackStreamer::TrackStreamer()
{
    pTrackStreamingSections=0;
    NumTrackStreamingSections=0;
    pDiscBundleSections=0;
    pLastDiscBundleSection=0;
    NumSectionsLoaded=0;
    NumSectionsLoading=0;
    NumSectionsActivated=0;
    NumSectionsOutOfMemory=0;
    NumSectionsMoved=0;
    std::memset(StreamFilenames,0,sizeof(StreamFilenames));
    SplitScreen=false;
    PermFileLoading=false;
    PermFilename=0;
    PermFileChunks=0;
    PermFileSize=0;
    NumBarriers=0;
    pBarriers=0;
    NumCurrentStreamingSections=0;
    NumHibernatingSections=0;
    CurrentZoneNeedsRefreshing=false;
    ZoneSwitchingDisabled=false;
    LastWaitUntilRenderingDoneFrameCount=0;
    LastPrintedFrameCount=0;
    SkipNextHandleLoad=false;
    ClearCurrentZones();
    ClearStreamingPositions();
    pMemoryPoolMem=0;
    MemoryPoolSize=0;
    UserMemoryAllocationSize=0;
    pMemoryPool=0;
    CurrentVisibleSectionTable.Init(CurrentVisibleSectionTableMem,2800);
    CurrentVisibleSectionTable.ClearTable();
    std::memset(KeepSectionTable,0,sizeof(KeepSectionTable));
    pCallback=0;
    CallbackParam=0;
    MakeSpaceInPoolCallback=0;
    MakeSpaceInPoolCallbackParam=0;
    MakeSpaceInPoolSize=0;
}

extern int bMemoryTracing;
void bFunkCallASync(const char* server,int function,const void* data,int size);

struct bMemoryTraceNewPoolPacket { int PoolID; char Name[32]; };
struct bMemoryTraceDeletePoolPacket { int PoolID; };
struct bMemoryTraceFreePacket { int PoolID,MemoryAddress,Size; };
struct bMemoryTraceAllocatePacket
{
    int PoolID,MemoryAddress,Size,DebugLine,AllocationNumber;
    char DebugText[48];
};

class TSMemoryNode : public bTNode<TSMemoryNode>
{
public:
    bool IsFree();
    bool IsAllocated();
    bool Contains(int address);
    int GetAddress(bool forward,int size);
    int Address,Size;
    bool Allocated;
    char DebugName[32];
};
class TSMemoryPool
{
    int PoolNum;
    const char* DebugName;
    int TotalSize;
    bool TracingEnabled,Updated;
    int AllocationNumber,AmountFree,LargestFree;
    bool NeedToRecalcLargestFree;
    bTList<TSMemoryNode> UnusedNodeList,NodeList;
    TSMemoryNode MemoryNodes[192];
    MemoryPoolOverrideInfo OverrideInfo;
public:
    TSMemoryPool(int address,int size,const char* debug_name,int pool_num);
    ~TSMemoryPool();
    void* Malloc(int size,const char* debug_name,bool best_fit,bool allocate_from_top,int address);
    void Free(void* memory);
    int GetAmountFree();
    int GetLargestFreeBlock();
    unsigned int GetPoolChecksum();
    void DebugPrint();
    bool IsUpdated();
    void EnableTracing(bool enabled);
    TSMemoryNode* GetNextNode(bool start_from_top,TSMemoryNode* node);
    TSMemoryNode* GetNextFreeNode(bool start_from_top,TSMemoryNode* node);
    TSMemoryNode* GetNextAllocatedNode(bool start_from_top,TSMemoryNode* node);
private:
    TSMemoryNode* GetNewNode(int address,int size,bool allocated,const char* debug_name);
    void RemoveNode(TSMemoryNode* node);
    static void* OverrideMalloc(void* pool,int size,const char* debug_text,int debug_line,int allocation_params);
    static void OverrideFree(void* pool,void* memory);
    static int OverrideGetAmountFree(void* pool);
    static int OverrideGetLargestFreeBlock(void* pool);
};

unsigned int TSMemoryPool::GetPoolChecksum() { return 0; }

void TSMemoryPool::DebugPrint()
{
    for (TSMemoryNode* node=NodeList.GetHead();node!=NodeList.EndOfList();node=node->GetNext()) {}
}

void TrackStreamer::InitMemoryPool(int size)
{
    MemoryPoolSize=size;
    pMemoryPoolMem=bMalloc(size,B_MEMORY_ALIGN_128);
    pMemoryPool=new ("TSMemoryPool", 0) TSMemoryPool(reinterpret_cast<int>(pMemoryPoolMem),MemoryPoolSize,"Track Streaming",7);
}

#pragma optimize("s", on)
int TrackStreamer::CountUserAllocations(const char** pfragmented_user_allocation)
{
    if(pfragmented_user_allocation)*pfragmented_user_allocation=0;
    int total=0;
    for(TSMemoryNode* node=pMemoryPool->GetNextAllocatedNode(false,0);node;
        node=pMemoryPool->GetNextAllocatedNode(false,node))
    {
        if(!FindSectionByAddress(node->Address))
        {
            total+=node->Size;
            if(pMemoryPool->GetNextFreeNode(false,node)&&pMemoryPool->GetNextFreeNode(true,node)&&pfragmented_user_allocation)
                *pfragmented_user_allocation=node->DebugName;
        }
    }
    return total;
}
#pragma optimize("", on)

int TrackStreamer::GetMemoryPoolSize()
{
    if(pMemoryPool->IsUpdated())UserMemoryAllocationSize=CountUserAllocations(0);
    return MemoryPoolSize-UserMemoryAllocationSize;
}

void TrackStreamer::DiscBundleLoadedCallback(int manager,int error_status )
{
    TheTrackStreamer.DiscBundleLoadedCallback(reinterpret_cast<DiscBundleSection*>(manager));
}

bool TrackStreamer::JettisonLeastImportantSection()
{
    TrackStreamingSection* section=ChooseSectionToJettison();
    if (section) {
        JettisonSection(section);
        return true;
    }
    return false;
}

#pragma optimize("y", off)
TSMemoryNode* TSMemoryPool::GetNewNode(int address,int size,bool allocated,const char* debug_name)
{
    TSMemoryNode* node=static_cast<TSMemoryNode*>(UnusedNodeList.HeadNode.Next);
    node->Prev->Next=node->Next;
    node->Next->Prev=node->Prev;
    node->Address=address; node->Size=size; node->Allocated=allocated;
    bSafeStrCpy(node->DebugName,debug_name,32);
    return node;
}
#pragma optimize("", on)

void TSMemoryPool::RemoveNode(TSMemoryNode* node)
{
    bNode* head=&UnusedNodeList.HeadNode;
    bNode* tail=head->Prev;
    tail->Next=node;
    head->Prev=node;
    node->Prev=tail;
    node->Next=head;
}

TSMemoryPool::TSMemoryPool(int address,int size,const char* debug_name,int pool_num)
{
    TotalSize=size; TracingEnabled=true; AmountFree=size; LargestFree=size;
    PoolNum=pool_num; DebugName=debug_name; AllocationNumber=0;
    Updated=false; NeedToRecalcLargestFree=false;
    for(int n=0;n<192;++n) RemoveNode(&MemoryNodes[n]);
    if(TracingEnabled && bMemoryTracing)
    {
        bMemoryTraceNewPoolPacket packet;
        packet.PoolID=reinterpret_cast<int>(this);
        std::memset(packet.Name,0,sizeof(packet.Name));
        bStrNCpy(packet.Name,debug_name,31);
        bFunkCallASync("CODEINE",25,&packet,sizeof(packet));
    }
    TSMemoryNode* node=GetNewNode(address,size,false,0);
    bNode* tail=NodeList.HeadNode.Prev;
    tail->Next=node; NodeList.HeadNode.Prev=node;
    node->Prev=tail; node->Next=&NodeList.HeadNode;
    if(TracingEnabled && bMemoryTracing)
    {
        bMemoryTraceFreePacket packet={reinterpret_cast<int>(this),address,size};
        bFunkCallASync("CODEINE",27,&packet,sizeof(packet));
    }
    std::memset(&OverrideInfo,0,sizeof(OverrideInfo));
    OverrideInfo.Name=DebugName; OverrideInfo.Pool=this;
    OverrideInfo.Address=address; OverrideInfo.Size=size;
    OverrideInfo.Malloc=OverrideMalloc; OverrideInfo.Free=OverrideFree;
    OverrideInfo.GetAmountFree=OverrideGetAmountFree;
    OverrideInfo.GetLargestFreeBlock=OverrideGetLargestFreeBlock;
    bSetMemoryPoolOverrideInfo(PoolNum,&OverrideInfo);
}

TSMemoryPool::~TSMemoryPool()
{
    NodeList.HeadNode.Next=NodeList.HeadNode.Prev=&NodeList.HeadNode;
    UnusedNodeList.HeadNode.Next=UnusedNodeList.HeadNode.Prev=&UnusedNodeList.HeadNode;
    if(TracingEnabled && bMemoryTracing)
    {
        bMemoryTraceDeletePoolPacket packet={reinterpret_cast<int>(this)};
        bFunkCallASync("CODEINE",26,&packet,sizeof(packet));
    }
    bSetMemoryPoolOverrideInfo(PoolNum,0);
}

void* TSMemoryPool::Malloc(int size,const char* debug_name,bool best_fit,bool allocate_from_top,int address)
{
    size=static_cast<int>((static_cast<unsigned int>(size)+127)&~127u);
    TSMemoryNode* found_node=0;
    bNode* end=&NodeList.HeadNode;
    if(address)
    {
        for(bNode* next=end->Next;next!=end;next=next->Next)
        {
            TSMemoryNode* node=static_cast<TSMemoryNode*>(next);
            if(!node->Allocated && node->Size>=size && address>=node->Address && address<node->Address+node->Size)
            { found_node=node; break; }
        }
    }
    else if(best_fit)
    {
        for(bNode* next=end->Next;next!=end;next=next->Next)
        {
            TSMemoryNode* node=static_cast<TSMemoryNode*>(next);
            if(!node->Allocated && node->Size>=size && (!found_node || found_node->Size-size>node->Size-size)) found_node=node;
        }
    }
    else
    {
        for(bNode* next=allocate_from_top?end->Next:end->Prev;next!=end;next=allocate_from_top?next->Next:next->Prev)
        {
            TSMemoryNode* node=static_cast<TSMemoryNode*>(next);
            if(!node->Allocated && node->Size>=size) { found_node=node; break; }
        }
    }
    if(!found_node) return 0;
    if(!address) address=allocate_from_top?found_node->Address:found_node->Address+found_node->Size-size;
    AmountFree-=size;
    if(found_node->Size==LargestFree) NeedToRecalcLargestFree=true;
    TSMemoryNode* new_node=GetNewNode(address,size,true,debug_name);
    bNode* next=found_node->Next;
    found_node->Next=new_node; next->Prev=new_node; new_node->Next=next; new_node->Prev=found_node;
    int new_top_size=found_node->Address-size-address+found_node->Size;
    int new_bottom_size=address-found_node->Address;
    found_node->Size=new_bottom_size;
    if(!new_bottom_size)
    {
        found_node->Prev->Next=found_node->Next;
        found_node->Next->Prev=found_node->Prev;
        RemoveNode(found_node);
    }
    if(new_top_size)
    {
        TSMemoryNode* top_node=GetNewNode(address+size,new_top_size,false,0);
        next=new_node->Next;
        new_node->Next=top_node; next->Prev=top_node; top_node->Prev=new_node; top_node->Next=next;
    }
    if(TracingEnabled && bMemoryTracing)
    {
        bMemoryTraceAllocatePacket packet;
        packet.PoolID=reinterpret_cast<int>(this); packet.MemoryAddress=address; packet.Size=size;
        packet.DebugLine=0; packet.AllocationNumber=AllocationNumber;
        std::memset(packet.DebugText,0,sizeof(packet.DebugText));
        std::memset(packet.DebugText,0,sizeof(packet.DebugText));
        if(debug_name) bStrNCpy(packet.DebugText,debug_name,47);
        int extra_len=47-bStrLen(packet.DebugText);
        bFunkCallASync("CODEINE",28,&packet,sizeof(packet)-extra_len);
    }
    ++AllocationNumber; Updated=true;
    return reinterpret_cast<void*>(address);
}

#pragma optimize("s", on)
void TSMemoryPool::Free(void* ptr)
{
    Updated=true;
    bNode* end=&NodeList.HeadNode;
    for(bNode* next=end->Next;next!=end;next=next->Next)
    {
        TSMemoryNode* node=static_cast<TSMemoryNode*>(next);
        if(node->Address!=reinterpret_cast<int>(ptr)) continue;
        int size=node->Size;
        node->Allocated=false; node->DebugName[0]=0;
        if(node->Prev!=end && !static_cast<TSMemoryNode*>(node->Prev)->Allocated)
        {
            TSMemoryNode* previous=static_cast<TSMemoryNode*>(node->Prev);
            node->Address-=previous->Size; node->Size+=previous->Size;
            previous->Prev->Next=previous->Next; previous->Next->Prev=previous->Prev;
            RemoveNode(previous);
        }
        if(node->Next!=end && !static_cast<TSMemoryNode*>(node->Next)->Allocated)
        {
            TSMemoryNode* following=static_cast<TSMemoryNode*>(node->Next);
            node->Size+=following->Size;
            following->Prev->Next=following->Next; following->Next->Prev=following->Prev;
            RemoveNode(following);
        }
        AmountFree+=size;
        if(node->Size>LargestFree) LargestFree=node->Size;
        if(TracingEnabled && bMemoryTracing)
        {
            bMemoryTraceFreePacket packet={reinterpret_cast<int>(this),reinterpret_cast<int>(ptr),size};
            bFunkCallASync("CODEINE",27,&packet,sizeof(packet));
        }
        return;
    }
}
#pragma optimize("", on)

int TSMemoryPool::GetAmountFree()
{
    for(bNode* listNode=NodeList.HeadNode.Next;listNode!=&NodeList.HeadNode;listNode=listNode->Next) {}
    return AmountFree;
}

int TSMemoryPool::GetLargestFreeBlock()
{
    if(NeedToRecalcLargestFree)
    {
        int largest=0;
        for(bNode* node=NodeList.HeadNode.Next;node!=&NodeList.HeadNode;node=node->Next)
        {
            TSMemoryNode* current=static_cast<TSMemoryNode*>(node);
            if(!current->Allocated && current->Size>largest) largest=current->Size;
        }
        NeedToRecalcLargestFree=false; LargestFree=largest;
    }
    int largest=0;
    for(bNode* node=NodeList.HeadNode.Next;node!=&NodeList.HeadNode;node=node->Next)
    {
        TSMemoryNode* current=static_cast<TSMemoryNode*>(node);
        if(!current->Allocated && current->Size>largest) largest=current->Size;
    }
    return LargestFree;
}

TSMemoryNode* TSMemoryPool::GetNextNode(bool start_from_top,TSMemoryNode* node)
{
    bNode* next=start_from_top ? (node?node->Next:NodeList.HeadNode.Next) : (node?node->Prev:NodeList.HeadNode.Prev);
    return next==&NodeList.HeadNode ? 0 : static_cast<TSMemoryNode*>(next);
}

TSMemoryNode* TSMemoryPool::GetNextFreeNode(bool start_from_top,TSMemoryNode* node)
{
    do
    {
        bNode* next=start_from_top ? (node?node->Next:NodeList.HeadNode.Next) : (node?node->Prev:NodeList.HeadNode.Prev);
        if (next==&NodeList.HeadNode) return 0;
        node=static_cast<TSMemoryNode*>(next);
    } while (node && node->Allocated);
    return node;
}

TSMemoryNode* TSMemoryPool::GetNextAllocatedNode(bool start_from_top,TSMemoryNode* node)
{
    do
    {
        bNode* next=start_from_top ? (node?node->Next:NodeList.HeadNode.Next) : (node?node->Prev:NodeList.HeadNode.Prev);
        if (next==&NodeList.HeadNode) return 0;
        node=static_cast<TSMemoryNode*>(next);
    } while (node && !node->Allocated);
    return node;
}

void* TSMemoryPool::OverrideMalloc(void* pool,int size,const char* debug_text,int debug_line ,int allocation_params)
{
    const int offset=(allocation_params>>17)&MEMORY_ALLOC_ALIGNMENT_OFFSET_MASK;
    TSMemoryPool* memoryPool=static_cast<TSMemoryPool*>(pool);
    if(offset)
    {
        void* result=memoryPool->Malloc(size+128,debug_text,(allocation_params&128)!=0,(allocation_params&64)!=0,0);
        return reinterpret_cast<void*>(reinterpret_cast<unsigned int>(result)+128-offset);
    }
    return memoryPool->Malloc(size,debug_text,(allocation_params&128)!=0,(allocation_params&64)!=0,0);
}

void TSMemoryPool::OverrideFree(void* pool,void* ptr)
{
    static_cast<TSMemoryPool*>(pool)->Free(reinterpret_cast<void*>(reinterpret_cast<unsigned int>(ptr)&~127u));
}

int TSMemoryPool::OverrideGetAmountFree(void* pool) { return static_cast<TSMemoryPool*>(pool)->GetAmountFree(); }

int TSMemoryPool::OverrideGetLargestFreeBlock(void* pool) { return static_cast<TSMemoryPool*>(pool)->GetLargestFreeBlock(); }

static char* LoadingPhaseNames[7]={
    const_cast<char*>("LOADING_IDLE"),
    const_cast<char*>("ALLOCATING_TEXTURE_SECTIONS"),
    const_cast<char*>("LOADING_TEXTURE_SECTIONS"),
    const_cast<char*>("ALLOCATING_GEOMETRY_SECTIONS"),
    const_cast<char*>("LOADING_GEOMETRY_SECTIONS"),
    const_cast<char*>("ALLOCATING_REGULAR_SECTIONS"),
    const_cast<char*>("LOADING_REGULAR_SECTIONS")
};

TrackStreamingSection* TrackStreamer::FindSection(int section_number)
{
    for(int i=0;i<NumTrackStreamingSections;++i)
    {
        TrackStreamingSection* current=&pTrackStreamingSections[i];
        if(current->SectionNumber==static_cast<short>(section_number)) return current;
    }
    return 0;
}

TrackStreamingSection* TrackStreamer::FindSectionByAddress(int address)
{
    for(int i=0;i<NumCurrentStreamingSections;++i)
    {
        TrackStreamingSection* current=CurrentStreamingSections[i];
        if(reinterpret_cast<int>(current->pMemory)==address) return current;
    }
    for(int i=0;i<NumTrackStreamingSections;++i)
    {
        TrackStreamingSection* current=&pTrackStreamingSections[i];
        if(reinterpret_cast<int>(current->pMemory)==address) return current;
    }
    return 0;
}

void* TrackStreamer::AllocateMemory(TrackStreamingSection* section,int allocation_params)
{
    const int size=section->Size;
    void* memory=bMalloc(size,allocation_params|B_MEMORY_POOL7_ALIGN_128);
    if(!memory)bBreak();
    return memory;
}

char* TrackStreamer::GetLoadingPhaseName(eLoadingPhase phase)
{
    return LoadingPhaseNames[phase];
}

void TrackStreamer::RemoveCurrentStreamingSections()
{
    for(int i=0;i<NumCurrentStreamingSections;++i)
        CurrentStreamingSections[i]->CurrentlyVisible=0;
    NumCurrentStreamingSections=0;
    CurrentVisibleSectionTable.ClearTable();
}

void TrackStreamer::FreeSectionMemory()
{
    NumSectionsOutOfMemory=0;
    for(int i=0;i<NumTrackStreamingSections;++i)
    {
        TrackStreamingSection& section=pTrackStreamingSections[i];
        if(section.Status==TrackStreamingSection::ALLOCATED)
        {
            bFree(section.pMemory);
            section.pDiscBundle=0;
            section.pMemory=0;
            section.Status=TrackStreamingSection::UNLOADED;
        }
    }
}

void* TrackStreamer::AllocateUserMemory(int size,const char* debug_name ,int alignment)
{
    if(size>bLargestMalloc(7))
        return bMalloc(size,static_cast<int>(((static_cast<unsigned int>(alignment)&MEMORY_ALLOC_ALIGNMENT_OFFSET_MASK)<<17)+B_MEMORY_ALIGN_128));
    return bMalloc(size,static_cast<int>(((static_cast<unsigned int>(alignment)&MEMORY_ALLOC_ALIGNMENT_OFFSET_MASK)<<17)+B_MEMORY_POOL7_ALIGN_128_FROM_TOP));
}

bool TrackStreamer::IsUserMemory(void* mem)
{
    int offset=static_cast<int>(reinterpret_cast<unsigned int>(mem)-reinterpret_cast<unsigned int>(pMemoryPoolMem));
    return pMemoryPoolMem&&offset>=0&&offset<MemoryPoolSize;
}

bool TrackStreamer::AreAllSectionsActivated()
{
    return LoadingPhase==LOADING_IDLE&&NumSectionsActivated+NumSectionsOutOfMemory>=NumCurrentStreamingSections;
}

void TrackStreamer::SetLoadingCallback(void (*callback)(int),int parameter)
{
    pCallback=callback;
    CallbackParam=parameter;
}

void TrackStreamer::CalculateLoadingBacklog()
{
    float backlog=0.0f;
    for(int i=0;i<NumCurrentStreamingSections;++i)
    {
        TrackStreamingSection* section=CurrentStreamingSections[i];
        if(section->CurrentlyVisible&&section->Status!=TrackStreamingSection::LOADED&&section->Status!=TrackStreamingSection::ACTIVATED)
        {
            float amount=static_cast<float>(section->Size/1024)*0.0001f;
            if(section->BaseLoadingPriority==1)amount*=0.4f;
            if(section->BaseLoadingPriority==2)amount*=0.2f;
            backlog+=amount;
        }
    }
    LoadingBacklog=backlog;
}

void TrackStreamer::AddKeepSection(int section_number)
{
    for(int i=0;i<4;++i)
        if(!KeepSectionTable[i])
        {
            KeepSectionTable[i]=static_cast<short>(section_number);
            return;
        }
}

void TrackStreamer::RemoveKeepSection(int section_number)
{
    for(int i=0;i<4;++i)
        if(KeepSectionTable[i]==section_number)
        {
            KeepSectionTable[i]=0;
            return;
        }
}

void TrackStreamer::FlushHibernatingSections()
{
    for(int i=0;i<NumHibernatingSections;++i)bFree(HibernatingSections[i].pMemory);
    NumHibernatingSections=0;
}

#include "VisibleSection.hpp"
#include "../misc/Timer.hpp"

extern unsigned int eFrameCounter;

#pragma optimize("y", off)
int TrackStreamer::GetCombinedSectionNumber(int section_number)
{
    signed char letter=static_cast<signed char>(section_number/100+64);
    int number=section_number%100;
    if(letter>='A'&&letter<='T'&&number>=1&&number<ScenerySectionLODOffset)
    {
        int combined=section_number+ScenerySectionLODOffset;
        if(!FindSection(section_number)&&FindSection(combined))return combined;
    }
    return section_number;
}
#pragma optimize("", on)

bool TrackStreamer::WillUnloadBlock(TrackStreamingSection* section)
{
    if (section->UnactivatedFrameCount&&section->UnactivatedFrameCount==eFrameCounter&&LastWaitUntilRenderingDoneFrameCount!=eFrameCounter) return true;
    return false;
}

const char* TrackStreamer::GetPrintHeader()
{
    static char text[64];
    if(LastPrintedFrameCount!=eFrameCounter)LastPrintedFrameCount=eFrameCounter;
    GetDebugRealTime();
    bSPrintf(text,"TRACKSTREAMER: ");
    return text;
}

#include "../misc/ResourceLoader.hpp"
#include "../misc/QueuedFile.hpp"
extern int AllowDuplicateSolids;
#pragma bss_seg(push, ".bss$709")
bool WaitUntilRenderingDoneDisabled;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$710")
bool WaitForFrameBufferSwapDisabled;
#pragma bss_seg(pop)
void SetDuplicateTextureWarning(int enabled);
void eWaitUntilRenderingDone();
void bThreadYield(int ticks);

void TrackStreamer::ActivateSection(TrackStreamingSection* section)
{
    ++NumSectionsActivated;
    ++AllowDuplicateSolids;
    SetDuplicateTextureWarning(0);
    bChunk* chunks=static_cast<bChunk*>(section->pMemory);
    int size=section->LoadedSize;
    LoadTempPermChunks(&chunks,&size,B_MEMORY_POOL7_ALIGN_128_BEST_FIT,section->SectionName);
    section->pMemory=chunks;
    section->LoadedSize=size;
    section->Status=TrackStreamingSection::ACTIVATED;
    section->LoadedTime=0;
    --AllowDuplicateSolids;
    SetDuplicateTextureWarning(1);
}

void TrackStreamer::UnloadSection(TrackStreamingSection* section)
{
    if(section->Status==TrackStreamingSection::ACTIVATED)UnactivateSection(section);
    if(section->Status==TrackStreamingSection::LOADED)
    {
        if(WillUnloadBlock(section))
        {
            WaitForFrameBufferSwapDisabled=true;
            eWaitUntilRenderingDone();
            WaitForFrameBufferSwapDisabled=false;
            LastWaitUntilRenderingDoneFrameCount=eFrameCounter;
        }
        section->UnactivatedFrameCount=0;
        bFree(section->pMemory);
        section->pMemory=0;
        section->Status=TrackStreamingSection::UNLOADED;
        section->LoadedTime=0;
        --NumSectionsLoaded;
    }
}

void TrackStreamer::UnactivateSection(TrackStreamingSection* section)
{
    section->UnactivatedFrameCount=0;
    WaitUntilRenderingDoneDisabled=true;
    section->UnactivatedFrameCount=eFrameCounter;
    UnloadChunks(static_cast<bChunk*>(section->pMemory),section->LoadedSize,section->SectionName);
    WaitUntilRenderingDoneDisabled=false;
    --NumSectionsActivated;
    section->Status=TrackStreamingSection::LOADED;
    UnloadSection(section);
}

void TrackStreamer::SetLoadingPhase(eLoadingPhase phase)
{
    LoadingPhase=phase;
    if (phase==LOADING_IDLE || phase==LOADING_REGULAR_SECTIONS) SetQueuedFileMinPriority(0);
    else SetQueuedFileMinPriority(QueuedFileDefaultPriority);
}

void TrackStreamer::UnJettisonSections()
{
    for(int n=0;n<NumJettisonedSections;++n)
    {
        TrackStreamingSection* section=JettisonedSections[n];
        CurrentStreamingSections[NumCurrentStreamingSections++]=section;
        section->CurrentlyVisible=1;
    }
    NumJettisonedSections=0;
    AmountJettisoned=0;
}

void TrackStreamer::JettisonSection(TrackStreamingSection* section)
{
    AmountJettisoned+=section->Size;
    JettisonedSections[NumJettisonedSections++]=section;
    if(section->Status==TrackStreamingSection::ACTIVATED)UnactivateSection(section);
    if(section->Status==TrackStreamingSection::LOADED)UnloadSection(section);
    section->CurrentlyVisible=0;
    int i=0;
    while(CurrentStreamingSections[i]!=section)++i;
    for(;i<NumCurrentStreamingSections-1;++i)CurrentStreamingSections[i]=CurrentStreamingSections[i+1];
    --NumCurrentStreamingSections;
}

void TrackStreamer::DiscBundleLoadedCallback(DiscBundleSection* disc_bundle)
{
    NumSectionsLoading+=disc_bundle->NumMembers-1;
    for(int n=0;n<disc_bundle->NumMembers;++n)
    {
        TrackStreamingSection* member=disc_bundle->Members[n].pSection;
        member->pDiscBundle=0;
        SectionLoadedCallback(member);
    }
}

void TrackStreamer::SectionLoadedCallback(int param,int error_status )
{
    TheTrackStreamer.SectionLoadedCallback(reinterpret_cast<TrackStreamingSection*>(param));
}

void TrackStreamer::FreeUserMemory(void* mem)
{
    pMemoryPool->GetAmountFree();
    bFree(mem);
    pMemoryPool->GetAmountFree();
}

void TrackStreamer::UnloadEverything()
{
    while(NumSectionsLoading)ServiceResourceLoading();
    for(int n=0;n<NumTrackStreamingSections;++n)
    {
        TrackStreamingSection* section=&pTrackStreamingSections[n];
        if(section->Status==TrackStreamingSection::LOADED||section->Status==TrackStreamingSection::ACTIVATED)UnloadSection(section);
    }
    FreeSectionMemory();
    ClearCurrentZones();
}

void TrackStreamer::ForceSectionToUnload(int section_number)
{
    while(NumSectionsLoading)ServiceResourceLoading();
    TrackStreamingSection* section=FindSection(section_number);
    if(section)UnloadSection(section);
    ClearCurrentZones();
}

void TrackStreamer::WaitForCurrentLoadingToComplete()
{
    while(!AreAllSectionsActivated())
    {
        HandleLoading();
        ServiceResourceLoading();
        bThreadYield(8);
    }
}

void TrackStreamer::ServiceNonGameState()
{
    GetDebugRealTime();
    HandleLoading();
    GetDebugRealTime();
}

bool TrackStreamer::IsLoadingInProgress()
{
    bool loading_in_progress=!AreAllSectionsActivated();
    if(!loading_in_progress)
    {
        while(!AreAllSectionsActivated())
        {
            ServiceResourceLoading();
            ServiceNonGameState();
        }
    }
    return loading_in_progress;
}

int TrackStreamer::UnloadLeastRecentlyUsedSection()
{
    TrackStreamingSection* oldest_section=0;
    for(int n=0;n<NumTrackStreamingSections;++n)
    {
        TrackStreamingSection* section=&pTrackStreamingSections[n];
        if(section->Status==TrackStreamingSection::LOADED&&!section->CurrentlyVisible&&
           (!oldest_section||section->LastNeededTimestamp<oldest_section->LastNeededTimestamp))oldest_section=section;
    }
    if(!oldest_section)return 0;
    UnloadSection(oldest_section);
    return oldest_section->LoadedSize;
}

void TrackStreamer::AddCurrentStreamingSections(short* sections_to_load,int num_sections_to_load,int position_number)
{
    for(int n=0;n<num_sections_to_load;++n)
    {
        CurrentVisibleSectionTable.Set(sections_to_load[n]);
        if(SplitScreen)sections_to_load[n]=static_cast<short>(Get2PlayerSectionNumber(sections_to_load[n],"PC"));
        TrackStreamingSection* section=FindSection(sections_to_load[n]);
        if(!section)continue;
        section->LastNeededTimestamp=RealTimeFrames;
        if(!section->CurrentlyVisible)CurrentStreamingSections[NumCurrentStreamingSections++]=section;
        if(!(section->CurrentlyVisible&(1<<position_number)))
        {
            section->CurrentlyVisible=static_cast<signed char>(section->CurrentlyVisible|(1<<position_number));
            if(section->Status<=TrackStreamingSection::LOADING)
            {
                ++StreamingPositionEntries[position_number].NumSectionsToLoad;
                StreamingPositionEntries[position_number].AmountToLoad+=section->Size;
            }
        }
    }
}

extern unsigned int SeeulatorToolActive,ScenerySectionToBlink;

#pragma optimize("y", off)
void TrackStreamer::DetermineStreamingSections()
{
    RemoveCurrentStreamingSections();
    short sections[384];
    sections[0]=2500; sections[1]=2400; sections[2]=2600;
    int num_sections=3;
    if(SeeulatorToolActive&&ScenerySectionToBlink)sections[num_sections++]=static_cast<short>(ScenerySectionToBlink);
    for(int n=0;n<4;++n)if(KeepSectionTable[n])sections[num_sections++]=KeepSectionTable[n];
    AddCurrentStreamingSections(sections,num_sections,0);
    AddCurrentStreamingSections(sections,num_sections,1);
    for(int entry_number=0;entry_number<2;++entry_number)
    {
        num_sections=0;
        int zone=StreamingPositionEntries[entry_number].CurrentZone;
        if(zone>0)
        {
            LoadingSection* loading=TheVisibleSectionManager.FindLoadingSection(zone);
            if(loading)num_sections=TheVisibleSectionManager.GetSectionsToLoad(loading,sections,384);
            else
            {
                DrivableScenerySection* drivable=TheVisibleSectionManager.FindDrivableSection(zone);
                for(int n=0;n<drivable->GetNumVisibleSections();++n)
                    sections[num_sections++]=static_cast<short>(drivable->GetVisibleSection(n));
            }
            AddCurrentStreamingSections(sections,num_sections,entry_number);
        }
    }
}
#pragma optimize("", on)

bool TrackStreamer::DetermineCurrentZones(short* current_zones)
{
    bool zones_changed=false;
    for(int n=0;n<2;++n)
    {
        StreamingPositionEntry* entry=&StreamingPositionEntries[n];
        short predicted_zone=entry->PositionSet?GetPredictedZone(entry):static_cast<short>(-1);
        if(predicted_zone==entry->PredictedZone)++entry->PredictedZoneValidTime;
        else
        {
            entry->PredictedZone=predicted_zone;
            entry->PredictedZoneValidTime=entry->PredictedZoneValidTime==-1?1000:1;
        }
        if(predicted_zone!=entry->CurrentZone)
        {
            if(entry->PredictedZoneValidTime<0)predicted_zone=entry->CurrentZone;
            if(predicted_zone!=entry->CurrentZone)zones_changed=true;
        }
        current_zones[n]=predicted_zone;
    }
    if (CurrentZoneNeedsRefreshing||zones_changed) return true;
    return false;
}

int TrackStreamer::Loader(bChunk* chunk)
{
    if(chunk->ID==WORLD_CHUNK_STREAMING_SECTIONS)
    {
        pTrackStreamingSections=reinterpret_cast<TrackStreamingSection*>(chunk+1);
        NumTrackStreamingSections=chunk->Size/sizeof(TrackStreamingSection);
        for(int n=0;n<NumHibernatingSections;++n)
        {
            TrackStreamingSection* section=FindSection(HibernatingSections[n].SectionNumber);
            *section=HibernatingSections[n];
            ++NumSectionsLoaded;
            ActivateSection(section);
            CurrentStreamingSections[NumCurrentStreamingSections++]=section;
        }
        NumHibernatingSections=0;
        return 1;
    }
    if(chunk->ID==WORLD_CHUNK_DISC_BUNDLE_SECTIONS)
    {
        pDiscBundleSections=reinterpret_cast<DiscBundleSection*>(chunk+1);
        pLastDiscBundleSection=reinterpret_cast<DiscBundleSection*>(reinterpret_cast<unsigned char*>(chunk+1)+chunk->Size);
        for(DiscBundleSection* disc_bundle=pDiscBundleSections;disc_bundle<pLastDiscBundleSection;disc_bundle=disc_bundle->GetMemoryImageNext())
            for(int i=0;i<disc_bundle->NumMembers;++i)
            {
                DiscBundleSectionMember& value=disc_bundle->Members[i];
                value.pSection=FindSection(value.SectionNumber);
            }
        return 1;
    }
    if(chunk->ID==WORLD_CHUNK_TRACK_STREAMING_INFO)
    {
        pInfo=reinterpret_cast<TrackStreamingInfo*>(chunk+1);
        return 1;
    }
    if(chunk->ID==WORLD_CHUNK_STREAMING_BARRIERS)
    {
        pBarriers=reinterpret_cast<TrackStreamingBarrier*>(chunk+1);
        NumBarriers=chunk->Size/sizeof(TrackStreamingBarrier);
        return 1;
    }
    return 0;
}

int TrackStreamer::Unloader(bChunk* chunk)
{
    if(chunk->ID==WORLD_CHUNK_STREAMING_SECTIONS)
    {
        UnloadEverything();
        pTrackStreamingSections=0;
        NumTrackStreamingSections=0;
        return 1;
    }
    if(chunk->ID==WORLD_CHUNK_DISC_BUNDLE_SECTIONS)
    {
        pDiscBundleSections=0; pLastDiscBundleSection=0;
        return 1;
    }
    if(chunk->ID==WORLD_CHUNK_TRACK_STREAMING_INFO)
    {
        pInfo=0;
        return 1;
    }
    if(chunk->ID==WORLD_CHUNK_STREAMING_BARRIERS)
    {
        pBarriers=0; NumBarriers=0;
        return 1;
    }
    return 0;
}

int LoaderTrackStreamer(bChunk* chunk) { return TheTrackStreamer.Loader(chunk); }

int UnloaderTrackStreamer(bChunk* chunk) { return TheTrackStreamer.Unloader(chunk); }

void TrackStreamer::HandleZoneSwitching()
{
    if(!ZoneSwitchingDisabled&&pMemoryPoolMem)
    {
        short zones[2];
        if(DetermineCurrentZones(zones))SwitchZones(zones);
    }
}

void TrackStreamer::RefreshLoading()
{
    CurrentZoneNeedsRefreshing=true;
    for(int i=0;i<2;++i) StreamingPositionEntries[i].PredictedZoneValidTime=-1;
    HandleZoneSwitching();
}

void RefreshTrackStreamer() { TheTrackStreamer.RefreshLoading(); }

void TrackStreamer::BlockUntilLoadingComplete()
{
    RefreshLoading();
    WaitForCurrentLoadingToComplete();
}

void TrackStreamer::ServiceGameState()
{
    GetDebugRealTime();
    HandleZoneSwitching();
    GetDebugRealTime();
    AmountNotRendered=0;
    for(int n=0;n<NumCurrentStreamingSections;++n)
    {
        TrackStreamingSection* section=CurrentStreamingSections[n];
        signed char section_letter=static_cast<signed char>(section->SectionNumber/100+64);
        if(!section->WasRendered&&section_letter>='A'&&section_letter<='T')AmountNotRendered+=section->Size;
        section->WasRendered=0;
    }
}

int ForceHoleFillerMethod=-1;

void TrackStreamer::SectionLoadedCallback(TrackStreamingSection* section)
{
    section->LoadedSize=section->Size;
    section->Status=TrackStreamingSection::LOADED;
    LoadEmbeddedChunks(static_cast<bChunk*>(section->pMemory),section->Size,0);
    --NumSectionsLoading;
    ++NumSectionsLoaded;
    section->LoadedTime=RealTimeFrames;
    if(section->CurrentlyVisible) ActivateSection(section);
    if(section->CurrentlyVisible&1) {
        ++StreamingPositionEntries[0].NumSectionsLoaded;
        StreamingPositionEntries[0].AmountLoaded+=section->Size;
    }
    if(section->CurrentlyVisible&2) {
        ++StreamingPositionEntries[1].NumSectionsLoaded;
        StreamingPositionEntries[1].AmountLoaded+=section->Size;
    }
    CalculateLoadingBacklog();
}

void TrackStreamer::LoadDiscBundle(DiscBundleSection* disc_bundle)
{
    void* memory=0;
    for(int i=0;i<disc_bundle->NumMembers;++i) {
        TrackStreamingSection* section=disc_bundle->Members[i].pSection;
        if(i==0) memory=section->pMemory;
        section->Status=TrackStreamingSection::LOADING;
    }
    ++NumSectionsLoading;
    AddQueuedFile(memory,StreamFilenames[1],disc_bundle->FileOffset,disc_bundle->FileSize,DiscBundleLoadedCallback,reinterpret_cast<int>(disc_bundle),0);
}

void TrackStreamer::StartLoadingSections()
{
    bool continueLoading=true;
    while(NumSectionsLoading<2 && continueLoading) {
        TrackStreamingSection* selected=0;
        int priority=TRACK_STREAMER_INITIAL_PRIORITY;
        for(int i=0;i<NumCurrentStreamingSections;++i) {
            TrackStreamingSection* section=CurrentStreamingSections[i];
            if(section->Status==TrackStreamingSection::ALLOCATED) {
                int current=section->pDiscBundle?-1:section->LoadingPriority;
                if(current<priority) { priority=current; selected=section; }
            } else if(section->Status==TrackStreamingSection::LOADED) TheTrackStreamer.ActivateSection(section);
        }
        if(!selected) continueLoading=false;
        else if(selected->pDiscBundle) LoadDiscBundle(selected->pDiscBundle);
        else LoadSection(selected);
    }
}

void TrackStreamer::AssignLoadingPriority()
{
    for(int i=0;i<NumCurrentStreamingSections;++i) {
        TrackStreamingSection* section=CurrentStreamingSections[i];
        int priority=99;
        for(int position=0;position<2;++position) {
            if(section->CurrentlyVisible&(1<<position)) {
                int current=GetLoadingPriority(section,&StreamingPositionEntries[position],false);
                if(current<priority) priority=current;
            }
        }
        section->LoadingPriority=priority*100000+section->SectionPriority;
    }
}

bool TrackStreamer::MakeSpaceInPool(int size,bool force_unloading)
{
    WaitForCurrentLoadingToComplete();
    while(size>bCountFreeMemory(7)) {
        if(UnloadLeastRecentlyUsedSection()==0 && (!force_unloading || !JettisonLeastImportantSection())) break;
    }
    ForceHoleFillerMethod=-1;
    return static_cast<bool>(size<=bLargestMalloc(7));
}

void TrackStreamer::MakeSpaceInPool(int size,void (*callback)(int),int parameter)
{
    if(LoadingPhase==LOADING_IDLE) IsLoadingInProgress();
    if(!IsLoadingInProgress()) {
        MakeSpaceInPool(size,true);
        callback(parameter);
    } else {
        MakeSpaceInPoolSize=size;
        MakeSpaceInPoolCallback=callback;
        MakeSpaceInPoolCallbackParam=parameter;
        pCallback=ReadyToMakeSpaceInPoolBridge;
        CallbackParam=reinterpret_cast<int>(this);
    }
}

void TrackStreamer::ReadyToMakeSpaceInPool()
{
    MakeSpaceInPool(MakeSpaceInPoolSize,true);
    void (*callback)(int)=MakeSpaceInPoolCallback;
    const int parameter=MakeSpaceInPoolCallbackParam;
    MakeSpaceInPoolCallback=0;
    MakeSpaceInPoolCallbackParam=0;
    MakeSpaceInPoolSize=0;
    callback(parameter);
}

void TrackStreamer::SetStreamingPosition(int position_number,const bVector3* position)
{
    StreamingPositionEntry* position_entry=&StreamingPositionEntries[position_number];
    position_entry->Position.x=position->x;
    position_entry->Position.y=position->y;
    position_entry->Elevation=position->z;
    position_entry->Velocity.x=0.0f;
    position_entry->Velocity.y=0.0f;
    position_entry->Direction.x=0.0f;
    position_entry->Direction.y=0.0f;
    position_entry->PositionSet=true;
    position_entry->FollowingCar=false;
    position_entry->PredictedZoneValidTime=-1;
    position_entry->PredictedZone=0;
    CurrentZoneNeedsRefreshing=true;
}

#pragma optimize("y", off)
void TrackStreamer::SetStreamingPosition(int position_number,const bVector2* position)
{
    StreamingPositionEntry* position_entry=&StreamingPositionEntries[position_number];
    position_entry->Position.x=position->x;
    position_entry->Position.y=position->y;
    position_entry->Elevation=0.0f;
    position_entry->Velocity.x=0.0f;
    position_entry->Velocity.y=0.0f;
    position_entry->Direction.x=0.0f;
    position_entry->Direction.y=0.0f;
    position_entry->PositionSet=true;
    position_entry->FollowingCar=false;
    position_entry->PredictedZoneValidTime=-1;
    position_entry->PredictedZone=0;
    CurrentZoneNeedsRefreshing=true;
}
#pragma optimize("", on)

void TrackStreamer::PredictStreamingPosition(int position_number,const bVector3* position,const bVector3* velocity,const bVector3* direction,bool valid)
{
    StreamingPositionEntry* position_entry=&StreamingPositionEntries[position_number];
    position_entry->Position.x=position->x;
    position_entry->Position.y=position->y;
    position_entry->Elevation=position->z;
    position_entry->Velocity.x=velocity->x;
    position_entry->Velocity.y=velocity->y;
    position_entry->Direction.x=direction->x;
    position_entry->Direction.y=direction->y;
    position_entry->PositionSet=true;
    position_entry->FollowingCar=valid;
}

void TrackStreamer::ClearStreamingPositions()
{
    StreamingPositionEntries[0].PositionSet=false;
    StreamingPositionEntries[0].FollowingCar=false;
    StreamingPositionEntries[1].PositionSet=false;
    StreamingPositionEntries[1].FollowingCar=false;
}

void TrackStreamer::ClearCurrentZones()
{
    for (int position_number=0;position_number<2;++position_number) {
        StreamingPositionEntries[position_number].CurrentZone=0;
        StreamingPositionEntries[position_number].BeginLoadingTime=0.0f;
        StreamingPositionEntries[position_number].BeginLoadingPosition.x=0.0f;
        StreamingPositionEntries[position_number].BeginLoadingPosition.y=0.0f;
        StreamingPositionEntries[position_number].NumSectionsToLoad=0;
        StreamingPositionEntries[position_number].NumSectionsLoaded=0;
        StreamingPositionEntries[position_number].AmountToLoad=0;
        StreamingPositionEntries[position_number].AmountLoaded=0;
    }
    LoadingPhase=LOADING_IDLE;
    LoadingBacklog=0.0f;
    CurrentZoneOutOfMemory=false;
    CurrentZoneAllocatedButIncomplete=false;
    CurrentZoneNonReplayLoad=false;
    CurrentZoneFarLoad=true;
    CurrentZoneName[0]=0;
    StartLoadingTime=0.0f;
    MemorySafetyMargin=0;
    AmountJettisoned=0;
    NumJettisonedSections=0;
    std::memset(JettisonedSections,0,sizeof(JettisonedSections));
    RemoveCurrentStreamingSections();
}

void NotifySkyLoader();

void TrackStreamer::FinishedLoading()
{
    LoadingPhase=LOADING_IDLE;
    CurrentZoneNonReplayLoad=false;
    CurrentZoneFarLoad=false;
    NotifySkyLoader();
    for (int position_number = 0; position_number < 2; ++position_number)
        StreamingPositionEntries[position_number].BeginLoadingTime = 0.0f;
    if (pCallback) {
        SetDelayedResourceCallback(pCallback,CallbackParam);
        pCallback=0;
        CallbackParam=0;
    }
}

void TrackStreamer::LoadSection(TrackStreamingSection* section)
{
    ++NumSectionsLoading;
    section->Status=TrackStreamingSection::LOADING;
    if (section->CompressedSize==section->Size) {
        AddQueuedFile(section->pMemory,StreamFilenames[section->FileType],section->FileOffset,
                      section->Size,SectionLoadedCallback,reinterpret_cast<int>(section),0);
    } else {
        QueuedFileParams params;
        params.UncompressedSize=section->Size;
        params.Priority=QueuedFileDefaultPriority;
        params.BlockSize=TRACK_STREAMER_BLOCK_SIZE_LIMIT;
        params.Compressed=true;
        AddQueuedFile(section->pMemory,StreamFilenames[section->FileType],section->FileOffset,
                      section->CompressedSize,SectionLoadedCallback,reinterpret_cast<int>(section),&params);
    }
}
int TrackStreamerEmptyCaffeineLayers;

void TrackStreamer::EmptyCaffeineLayers() { TrackStreamerEmptyCaffeineLayers=0; }

void TrackStreamer::InitRegion(const char* region_stream_filename,bool split_screen)
{
    bool flush_hibernating_sections=false;
    if (SplitScreen!=split_screen) {
        flush_hibernating_sections=true;
        SplitScreen=split_screen;
    }
    if (bStrICmp(StreamFilenames[1],region_stream_filename)!=0) {
        bStrCpy(StreamFilenames[1],region_stream_filename);
        flush_hibernating_sections=true;
    }
    if (flush_hibernating_sections) FlushHibernatingSections();
    if (PermFileLoading) BlockWhileQueuedFileBusy();
    ClearCurrentZones();
    ClearStreamingPositions();
    for (int position_number=0;position_number<2;++position_number) {
        StreamingPositionEntries[position_number].PredictedZone=0;
        StreamingPositionEntries[position_number].PredictedZoneValidTime=0;
        StreamingPositionEntries[position_number].AudioReading=false;
        StreamingPositionEntries[position_number].AudioReadingTime=0.0f;
        StreamingPositionEntries[position_number].AudioReadingPosition.x=0.0f;
        StreamingPositionEntries[position_number].AudioReadingPosition.y=0.0f;
        StreamingPositionEntries[position_number].AudioBlocking=false;
        StreamingPositionEntries[position_number].AudioBlockingTime=0.0f;
        StreamingPositionEntries[position_number].AudioBlockingPosition.x=0.0f;
        StreamingPositionEntries[position_number].AudioBlockingPosition.y=0.0f;
    }
    for (int section_index=0;section_index<NumTrackStreamingSections;++section_index) {
        TrackStreamingSection* section=&pTrackStreamingSections[section_index];
        int boundary_section_number=GetBoundarySectionNumber(section->SectionNumber,"PC");
        section->pBoundary=TheVisibleSectionManager.FindBoundary(boundary_section_number);
    }
    EmptyCaffeineLayers();
}

#include "TrackPath.hpp"
#include <cmath>
extern bool PostLoadFixupDisabled;

bool TrackStreamer::HandleMemoryAllocation()
{
    int total_amount_unloaded=0;
    int total_needing_allocation=0;
    bool have_allocation_total=false;
    int amount_unloaded;
    do { amount_unloaded=UnloadLeastRecentlyUsedSection(); } while(amount_unloaded!=0);
    NumSectionsMoved=0;
    int out_of_memory_size;
    for(;;)
    {
        FreeSectionMemory();
        out_of_memory_size=AllocateSectionMemory(&total_needing_allocation);
        if(!CurrentZoneAllocatedButIncomplete)have_allocation_total=true;
        if(out_of_memory_size==0)break;
        if (total_amount_unloaded>TRACK_STREAMER_UNLOAD_LIMIT) return false;
        if (NumSectionsMoved>=16) return false;
        FreeSectionMemory();
        amount_unloaded=UnloadLeastRecentlyUsedSection();
        total_amount_unloaded+=amount_unloaded;
        if(amount_unloaded>0)continue;

        for(;;)
        {
            const int available=bCountFreeMemory(7);
            if(!have_allocation_total ||
               static_cast<int>(static_cast<unsigned int>(total_needing_allocation)+TRACK_SECTION_MEMORY_RESERVE_BYTES)<=available)break;
            CurrentZoneOutOfMemory=true;
            if(!JettisonLeastImportantSection())break;
            AllocateSectionMemory(&total_needing_allocation);
            if(!CurrentZoneAllocatedButIncomplete)have_allocation_total=true;
            FreeSectionMemory();
        }
        CurrentZoneOutOfMemory=true;
        if(!JettisonLeastImportantSection())
        {
            AllocateSectionMemory(&total_needing_allocation);
            break;
        }
    }
    MemorySafetyMargin=0;
    out_of_memory_size+=AmountJettisoned;
    int free_memory=bCountFreeMemory(7)-out_of_memory_size;
    for(int n=0;n<NumTrackStreamingSections;++n)
    {
        TrackStreamingSection* section=&pTrackStreamingSections[n];
        if(!section->CurrentlyVisible && section->Status!=TrackStreamingSection::UNLOADED)
            free_memory+=section->PermSize;
    }
    MemorySafetyMargin=free_memory;
    return true;
}

int TrackStreamer::GetLoadingPriority(TrackStreamingSection* section,StreamingPositionEntry* position_entry,bool calculating_jettison)
{
    VisibleSectionBoundary* boundary=section->pBoundary;
    if(!boundary)return 0;
    float speed=static_cast<float>(std::sqrt(position_entry->Velocity.y*position_entry->Velocity.y+
                                           position_entry->Velocity.x*position_entry->Velocity.x));
    if(calculating_jettison)speed=100.0f;
    else if(speed<1.0f)return 0;
    bVector2 predict_pos;
    predict_pos.x=position_entry->Velocity.x+position_entry->Position.x;
    predict_pos.y=position_entry->Velocity.y+position_entry->Position.y;
    const float distance=boundary->GetDistanceOutside(&predict_pos,999.0f);
    bVector2 direction;
    bNormalize(&direction,calculating_jettison?&position_entry->Direction:&position_entry->Velocity);
    bVector2 v;
    v.x=section->Centre.x-predict_pos.x;
    v.y=section->Centre.y-predict_pos.y;
    bVector2 normalizedCentre;
    bNormalize(&normalizedCentre,&v);
    const float dot=static_cast<float>(direction.y*normalizedCentre.y+
                                         direction.x*normalizedCentre.x);
    speed*=0.01666666753590106964111328125f;
    if(!(speed<1.0f)) speed=1.0f;
    const unsigned short angleBits=static_cast<unsigned short>(ANGLE_TURN_QUARTER-bASin(dot));
    float angle_factor=static_cast<float>(angleBits)*0.0054931640625f;
    if(angle_factor>20.0f) {
        if(!(angle_factor<=90.0f)) angle_factor=90.0f;
    } else angle_factor=20.0f;
    const float adjusted_distance=(1.0f-(((90.0f-angle_factor)*0.014285714365541934967041015625f)*
        speed)*0.66999995708465576171875f)*distance;
    int priority=static_cast<int>(adjusted_distance*0.01333333365619182586669921875f);
    if(priority<=0)return 0;
    if(priority>2)priority=2;
    return priority;
}

short TrackStreamer::GetPredictedZone(StreamingPositionEntry* position_entry)
{
    const float currentSpeed=static_cast<float>(std::sqrt(static_cast<float>(position_entry->Velocity.y)*position_entry->Velocity.y+
                                                    static_cast<float>(position_entry->Velocity.x)*position_entry->Velocity.x));
    int predict_zone_number=0;
    bool predict_position_used=false;
    bVector2 predict_position;
    for(TrackPathZone* zone=TheTrackPathManager.FindZone(&position_entry->Position,static_cast<eTrackPathZoneType>(6),0);
        zone;zone=TheTrackPathManager.FindZone(&position_entry->Position,static_cast<eTrackPathZoneType>(6),zone))
    {
        const float elevation=zone->Elevation;
        if(elevation>0.0f && position_entry->Elevation<elevation)continue;
        if(elevation<0.0f && std::fabs(elevation)<position_entry->Elevation)continue;
        if(currentSpeed>178.8109130859375f)predict_position=position_entry->Position;
        else
        {
            float lookAhead=1.5f;
            if(static_cast<float>(currentSpeed)*1.5f>100.0f)
                lookAhead=static_cast<float>(100.0f/currentSpeed);
            bScaleAdd(&predict_position,&position_entry->Position,&position_entry->Velocity,lookAhead);
        }
        DrivableScenerySection* scenery_section=TheVisibleSectionManager.FindDrivableSection(&predict_position);
        if(scenery_section)
        {
            for(int n=0;n<4 && zone->Data[n];++n)
            {
                if(scenery_section->SectionNumber==zone->Data[n])
                {
                    predict_zone_number=scenery_section->SectionNumber;
                    predict_position_used=true;
                    break;
                }
            }
        }
    }
    if(predict_position_used)
    {
        if(!bEqual(&predict_position,&position_entry->Position,0.001000000047497451305389404296875f))
        {
            for(int barrier_num=0;barrier_num<NumBarriers;++barrier_num)
            {
                TrackStreamingBarrier* barrier=&pBarriers[barrier_num];
                if(DoLinesIntersect(barrier->Points[0],barrier->Points[1],position_entry->Position,predict_position))
                {
                    predict_position_used=false;
                    predict_zone_number=0;
                }
            }
        }
        if(predict_position_used)return static_cast<short>(predict_zone_number);
    }
    DrivableScenerySection* scenery_section=TheVisibleSectionManager.FindDrivableSection(&position_entry->Position);
    if (!(scenery_section)) return static_cast<short>(predict_zone_number);
    return scenery_section->SectionNumber;
}

void TrackStreamer::SwitchZones(short* current_zones)
{
    StartLoadingTime=GetDebugRealTime();
    CurrentZoneNeedsRefreshing=false;
    for(int position_number=0;position_number<2;++position_number)
    {
        const int zone_number=current_zones[position_number];
        StreamingPositionEntry* currentPosition=&StreamingPositionEntries[position_number];
        if(currentPosition->CurrentZone!=zone_number)
        {
            VisibleSectionBoundary* oldBoundary=TheVisibleSectionManager.FindBoundary(currentPosition->CurrentZone);
            VisibleSectionBoundary* newBoundary=TheVisibleSectionManager.FindBoundary(zone_number);
            float minimumDistance=10000.0f;
            if(oldBoundary && newBoundary && oldBoundary->NumPoints>0)
            {
                for(int point=0;point<oldBoundary->NumPoints;++point)
                {
                    const long double boundaryDistance=newBoundary->GetDistanceOutside(&oldBoundary->Points[point],999.0f);
                    if(!(minimumDistance<boundaryDistance))minimumDistance=static_cast<float>(boundaryDistance);
                }
                if(minimumDistance>30.0f)CurrentZoneFarLoad=true;
            }
            else CurrentZoneFarLoad=true;
            currentPosition->CurrentZone=static_cast<short>(zone_number);
            currentPosition->BeginLoadingPosition=currentPosition->Position;
            currentPosition->BeginLoadingTime=GetDebugRealTime();
            currentPosition->NumSectionsToLoad=0;
            currentPosition->NumSectionsLoaded=0;
            currentPosition->AmountToLoad=0;
            currentPosition->AmountLoaded=0;
        }
        if(position_number==0)GetScenerySectionName(CurrentZoneName,zone_number);
        else if(zone_number>0)bSPrintf(CurrentZoneName,"%s - %s",CurrentZoneName,GetScenerySectionName(zone_number));
    }
    DetermineStreamingSections();
    PostLoadFixupDisabled=true;
    int num_sections_unactivated=0;
    for(int n=0;n<NumTrackStreamingSections;++n)
    {
        TrackStreamingSection* section=&pTrackStreamingSections[n];
        if(section->Status==TrackStreamingSection::ACTIVATED && !section->CurrentlyVisible)
        {
            const signed char sectionLetter=static_cast<signed char>(section->SectionNumber/100+64);
            if(sectionLetter!='Y' && sectionLetter!='W' && sectionLetter!='X' && sectionLetter!='U')
            {
                UnactivateSection(section);
                ++num_sections_unactivated;
            }
        }
    }
    PostLoadFixupDisabled=false;
    if(num_sections_unactivated>0)
    {
        PostLoadFixup();
        SkipNextHandleLoad=true;
    }
    FreeSectionMemory();
    SetLoadingPhase(ALLOCATING_TEXTURE_SECTIONS);
    CurrentZoneOutOfMemory=false;
    CurrentZoneAllocatedButIncomplete=false;
    MemorySafetyMargin=0;
    AmountJettisoned=0;
    NumJettisonedSections=0;
    std::memset(JettisonedSections,0,sizeof(JettisonedSections));
    AssignLoadingPriority();
    CalculateLoadingBacklog();
}

void TrackStreamer::HibernateStreamingSections() {}

bool TSMemoryNode::IsFree() { return !Allocated; }
bool TSMemoryNode::IsAllocated() { return Allocated; }
bool TSMemoryNode::Contains(int address)
{
    return address >= Address && address < static_cast<int>(
        static_cast<unsigned int>(Address) + static_cast<unsigned int>(Size));
}
int TSMemoryNode::GetAddress(bool forward,int size)
{
    if (forward) return Address;
    return static_cast<int>(static_cast<unsigned int>(Address) +
                            static_cast<unsigned int>(Size) - static_cast<unsigned int>(size));
}
bool TSMemoryPool::IsUpdated()
{
    bool updated = Updated;
    Updated = false;
    return updated;
}
void TSMemoryPool::EnableTracing(bool enabled) { TracingEnabled = enabled; }
bool TrackStreamingBarrier::Intersects(const bVector2* first,const bVector2* second)
{
    return DoLinesIntersect(Points[0],Points[1],*first,*second);
}
char* TrackStreamer::GetCurrentZoneName() { return CurrentZoneName; }

int gPcTrackJettisonLoopCounter;
TrackStreamingSection* TrackStreamer::ChooseSectionToJettison()
{
    gPcTrackJettisonLoopCounter = RealLoopCounter;
    TrackStreamingSection* best_section = 0;
    int best_discard_priority = 0;
    for (int i = 0; i < NumCurrentStreamingSections; ++i)
    {
        TrackStreamingSection* section = CurrentStreamingSections[i];
        signed char section_letter = static_cast<signed char>(section->SectionNumber / 100 + TRACK_SECTION_LETTER_BASE);
        int discard_priority = 0;
        if (section_letter == 'Y' || section_letter == 'W' ||
            section_letter == 'X' || section_letter == 'U')
        {
            discard_priority = 2;
            if (section->SectionNumber == 2500 || section->SectionNumber == 2300 ||
                section->SectionNumber == 2400)
                discard_priority = 1;
            else if (LoadingPhase == ALLOCATING_TEXTURE_SECTIONS &&
                     static_cast<unsigned char>(PcIsSectionBandWY(section->SectionNumber)) != 0 &&
                     section->Status == TrackStreamingSection::ACTIVATED && !SplitScreen)
                discard_priority = 10000;
            else if (LoadingPhase == ALLOCATING_GEOMETRY_SECTIONS &&
                     static_cast<unsigned char>(PcIsSectionBandUX(section->SectionNumber)) != 0 &&
                     section->Status == TrackStreamingSection::ACTIVATED && !SplitScreen)
                discard_priority = 10000;
            if (section->Status != TrackStreamingSection::LOADED &&
                section->Status != TrackStreamingSection::ACTIVATED)
                ++discard_priority;
        }
        else if (section_letter >= 'A' && section_letter <= 'T')
        {
            int loading_priority = GetLoadingPriority(section,&StreamingPositionEntries[0],true);
            if (SplitScreen)
            {
                int loading_priority2 = GetLoadingPriority(section,&StreamingPositionEntries[1],true);
                if (loading_priority2 < loading_priority) loading_priority = loading_priority2;
            }
            discard_priority = static_cast<int>((static_cast<unsigned int>(loading_priority) * 5u + 50u) * 2u);
            if (discard_priority != 0 && section->Status != TrackStreamingSection::LOADED &&
                section->Status != TrackStreamingSection::ACTIVATED)
                discard_priority = static_cast<int>(static_cast<unsigned int>(discard_priority) + 1u);
        }
        if (discard_priority > best_discard_priority)
        {
            best_section = section;
            best_discard_priority = discard_priority;
        }
    }
    return best_section;
}

void TrackStreamer::HandleLoading()
{
    if (SkipNextHandleLoad)
    {
        SkipNextHandleLoad = false;
        return;
    }
    for (;;)
    {
        if (LoadingPhase == LOADING_IDLE) return;
        if (LoadingPhase == LOADING_TEXTURE_SECTIONS || LoadingPhase == LOADING_GEOMETRY_SECTIONS ||
            LoadingPhase == LOADING_REGULAR_SECTIONS)
        {
            StartLoadingSections();
            if (NumSectionsLoading == 0)
            {
                int phase = LoadingPhase;
                if (CurrentZoneAllocatedButIncomplete) --phase;
                else if (phase == LOADING_REGULAR_SECTIONS)
                {
                    FinishedLoading();
                    return;
                }
                else ++phase;
                SetLoadingPhase(static_cast<eLoadingPhase>(phase));
            }
        }
        if (LoadingPhase != ALLOCATING_TEXTURE_SECTIONS && LoadingPhase != ALLOCATING_GEOMETRY_SECTIONS &&
            LoadingPhase != ALLOCATING_REGULAR_SECTIONS)
            return;
        if (NumSectionsLoading > 0) return;
        int num_sections_unactivated = 0;
        for (int n = 0; n < NumTrackStreamingSections; ++n)
        {
            TrackStreamingSection* section = &pTrackStreamingSections[n];
            if (section->Status == TrackStreamingSection::ACTIVATED && !section->CurrentlyVisible)
            {
                eLoadingPhase phase = LoadingPhase;
                if ((phase == ALLOCATING_GEOMETRY_SECTIONS &&
                     static_cast<unsigned char>(PcIsSectionBandWY(section->SectionNumber)) != 0) ||
                    (phase == ALLOCATING_REGULAR_SECTIONS &&
                     static_cast<unsigned char>(PcIsSectionBandUX(section->SectionNumber)) != 0))
                {
                    UnactivateSection(section);
                    ++num_sections_unactivated;
                }
            }
        }
        if (num_sections_unactivated > 0)
        {
            SkipNextHandleLoad = true;
            return;
        }
        PostLoadFixupDisabled = true;
        bool complete = HandleMemoryAllocation();
        PostLoadFixupDisabled = false;
        if (NumSectionsMoved > 0) PostLoadFixup();
        if (!complete) return;
        SetLoadingPhase(static_cast<eLoadingPhase>(static_cast<int>(LoadingPhase) + 1));
        if (LoadingPhase == LOADING_TEXTURE_SECTIONS || LoadingPhase == LOADING_GEOMETRY_SECTIONS)
            UnJettisonSections();
        if (SkipNextHandleLoad)
        {
            SkipNextHandleLoad = false;
            return;
        }
    }
}

__declspec(noinline) void LoadPermanentFileChunks(bChunk* chunks, int size, const char* filename)
{
    LoadChunks(chunks, size, filename);
}

void TrackStreamer::PcOnPermanentFileLoaded()
{
    LoadPermanentFileChunks(PermFileChunks, PermFileSize, PermFilename);
    PermFileLoading = false;
}

bool gPcTrackLoadingBarRequired;
bool TrackStreamer::PcCheckLoadingBar()
{
    const volatile float projectionTime = 0.2f;
    float closest_distance = 999.0f;
    for (int position_number = 0; position_number < 2; ++position_number)
    {
        StreamingPositionEntry* position_entry = &StreamingPositionEntries[position_number];
        if (!IsLoadingInProgress()) break;
        if (CurrentZoneFarLoad && IsLoadingInProgress()) break;
        if (!position_entry->PositionSet || !position_entry->FollowingCar) break;
        float speed = std::sqrt(position_entry->Velocity.x * position_entry->Velocity.x +
                                      position_entry->Velocity.y * position_entry->Velocity.y);
        if (speed > 178.8109130859375f) break;
        for (int section_index = 0; section_index < NumCurrentStreamingSections; ++section_index)
        {
            TrackStreamingSection* section = CurrentStreamingSections[section_index];
            VisibleSectionBoundary* boundary = section->pBoundary;
            if (!boundary) continue;
            int section_number = section->SectionNumber;
            signed char section_letter = static_cast<signed char>(section_number / 100 + TRACK_SECTION_LETTER_BASE);
            if (section_letter < 'A' || section_letter > 'T') continue;
            int section_index_in_band = section_number % 100;
            if (!(section_index_in_band >= 1 && section_index_in_band < ScenerySectionLODOffset) &&
                static_cast<unsigned char>(PcIsSectionInSecondNumericBand(section_number)) == 0)
                continue;
            if (section->Status == TrackStreamingSection::ACTIVATED) continue;
            float delta_x = static_cast<float>(position_entry->Velocity.x * 0.01f);
            float delta_y = static_cast<float>(position_entry->Velocity.y * 0.01f);
            bVector2 projected_position;
            projected_position.x = static_cast<float>(delta_x + position_entry->Position.x);
            projected_position.y = static_cast<float>(delta_y + position_entry->Position.y);
            float distance = boundary->GetDistanceOutside(&position_entry->Position,999.0f);
            float projected_distance = boundary->GetDistanceOutside(&projected_position,999.0f);
            float distance_estimate = distance -
                (distance - projected_distance) * 100.0f * projectionTime;
            if (distance_estimate < closest_distance)
                closest_distance = static_cast<float>(distance_estimate);
        }
    }
    gPcTrackLoadingBarRequired = closest_distance < 5.0f;
    return gPcTrackLoadingBarRequired;
}

int TrackStreamer::AllocateSectionMemory(int* ptotal_needing_allocation)
{
    int out_of_memory_size=0;
    int total_needing_allocation=0;
    int num_sections_allocated=0;
    if (LoadingPhase==ALLOCATING_REGULAR_SECTIONS) {
        for (DiscBundleSection* disc_bundle=pDiscBundleSections;
             disc_bundle<pLastDiscBundleSection;disc_bundle=disc_bundle->GetMemoryImageNext()) {
            int i=0;
            const int num_members=disc_bundle->NumMembers;
            while (i<num_members) {
                TrackStreamingSection* section=disc_bundle->Members[i].pSection;
                if (!section->CurrentlyVisible || section->Status!=TrackStreamingSection::UNLOADED)
                    break;
                ++i;
            }
            if (i!=num_members) continue;
            const int size=disc_bundle->FileSize;
            if (size>pMemoryPool->GetLargestFreeBlock()) continue;
            void* pmemory=pMemoryPool->Malloc(size,disc_bundle->SectionName,true,false,0);
            pMemoryPool->Free(pmemory);
            for (i=0;i<disc_bundle->NumMembers;++i) {
                TrackStreamingSection* section=disc_bundle->Members[i].pSection;
                section->pDiscBundle=disc_bundle;
                const unsigned int offset=static_cast<unsigned int>(
                    static_cast<int>(disc_bundle->Members[i].FileOffset))<<7;
                const unsigned int address=reinterpret_cast<unsigned int>(pmemory)+offset;
                section->pMemory=reinterpret_cast<void*>(address);
                section->Status=TrackStreamingSection::ALLOCATED;
                pMemoryPool->Malloc(section->Size,disc_bundle->SectionName,false,false,
                                    static_cast<int>(address));
                ++num_sections_allocated;
            }
            total_needing_allocation=static_cast<int>(static_cast<unsigned int>(total_needing_allocation)
                                                     +static_cast<unsigned int>(disc_bundle->FileSize));
        }
    }
    for (int i=0;i<NumCurrentStreamingSections;++i) {
        TrackStreamingSection* section=CurrentStreamingSections[i];
        if (section->Status!=TrackStreamingSection::UNLOADED) continue;
        const short section_number=section->SectionNumber;
        if (section_number!=2500 && section_number!=2400 && section_number!=2300 &&
            section_number!=2100 && section_number!=2600) {
            const eLoadingPhase phase=LoadingPhase;
            if (phase==ALLOCATING_TEXTURE_SECTIONS &&
                static_cast<unsigned char>(PcIsSectionBandWY(section_number))==0) continue;
            if (phase==ALLOCATING_GEOMETRY_SECTIONS &&
                static_cast<unsigned char>(PcIsSectionBandUX(section_number))==0) continue;
        }
        const int size=section->Size;
        total_needing_allocation=static_cast<int>(static_cast<unsigned int>(total_needing_allocation)
                                                +static_cast<unsigned int>(size));
        if (size<=bLargestMalloc(7)) {
            void* pmemory=bMalloc(size,B_MEMORY_POOL7_ALIGN_128_BEST_FIT);
            if (!pmemory) bBreak();
            ++num_sections_allocated;
            section->pMemory=pmemory;
            section->Status=TrackStreamingSection::ALLOCATED;
            if (num_sections_allocated>1) {
                CurrentZoneAllocatedButIncomplete=true;
                return out_of_memory_size;
            }
        } else {
            out_of_memory_size=static_cast<int>(static_cast<unsigned int>(out_of_memory_size)
                                               +static_cast<unsigned int>(size));
            ++NumSectionsOutOfMemory;
        }
    }
    CurrentZoneAllocatedButIncomplete=false;
    *ptotal_needing_allocation=total_needing_allocation;
    return out_of_memory_size;
}

int TrackStreamer::IsSectionVisible(int section)
{
    return CurrentVisibleSectionTable.IsSet(section)!=0;
}

bChunkLoader bChunkLoaderTrackStreamingSection(WORLD_CHUNK_STREAMING_SECTIONS_UINT, LoaderTrackStreamer, UnloaderTrackStreamer);
bChunkLoader bChunkLoaderTrackStreamingDiscBundle(WORLD_CHUNK_DISC_BUNDLE_SECTIONS_UINT, LoaderTrackStreamer, UnloaderTrackStreamer);
bChunkLoader bChunkLoaderTrackStreamingInfo(WORLD_CHUNK_TRACK_STREAMING_INFO_UINT, LoaderTrackStreamer, UnloaderTrackStreamer);
bChunkLoader bChunkLoaderTrackStreamingBarriers(WORLD_CHUNK_STREAMING_BARRIERS_UINT, LoaderTrackStreamer, UnloaderTrackStreamer);

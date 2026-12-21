#include "SndRuntime.hpp"
#include <new>

namespace {
SNDMEMREC ReadHeapRecord(const SNDMEMSTATE& heap,int index)
{
    SNDMEMREC record;
    const unsigned char* address=reinterpret_cast<const unsigned char*>(heap.r)+index*static_cast<std::ptrdiff_t>(sizeof(SNDMEMREC));
    std::memcpy(&record,address,sizeof(record));
    return record;
}
void WriteHeapRecord(SNDMEMSTATE& heap,int index,const SNDMEMREC& record)
{
    unsigned char* address=reinterpret_cast<unsigned char*>(heap.r)+index*static_cast<std::ptrdiff_t>(sizeof(SNDMEMREC));
    std::memcpy(address,&record,sizeof(record));
}
}

namespace SndRuntime {
void ClearMemory(void* destination,int bytes)
{
    if (bytes>0) std::memset(destination,0,static_cast<unsigned int>(bytes));
}
void* CopyBytes(void* destination,const void* source,unsigned int bytes)
{
    unsigned char* output=static_cast<unsigned char*>(destination);
    const unsigned char* input=static_cast<const unsigned char*>(source);
    for (unsigned int words=bytes>>2;words;--words)
    {
        std::uint32_t word;
        std::memcpy(&word,input,sizeof(word));
        std::memcpy(output,&word,sizeof(word));
        input+=sizeof(word);output+=sizeof(word);
    }
    for (unsigned int remainder=bytes&3u;remainder;--remainder) *output++=*input++;
    return destination;
}
}

void SNDMEMI_constrain(unsigned int* offset,int* bytes)
{
    const unsigned int end=SndRuntime::Heap()->endaddr;
    if (*offset+static_cast<unsigned int>(*bytes)>end) *bytes=static_cast<int>(end-*offset);
}

void SNDMEMI_init(void* memory,int bytes)
{
    int allocations;
    std::memcpy(&allocations,static_cast<unsigned char*>(memory)+offsetof(SNDMEMSTATE,nummallocs),sizeof(allocations));
    const std::uintptr_t start=(reinterpret_cast<std::uintptr_t>(memory)+sizeof(SNDMEMSTATE)+15u)&~std::uintptr_t(15u);
    const SNDMEMSTATE initial={
        reinterpret_cast<char*>(start),
        reinterpret_cast<SNDMEMREC*>(static_cast<unsigned char*>(memory)+bytes-sizeof(SNDMEMREC)),
        bytes,static_cast<unsigned int>(bytes)-47u,bytes-15,allocations
    };
    SndRuntime::Heap()=new(memory) SNDMEMSTATE(initial);
}

void* SNDMEMI_allocz(int bytes)
{
    SNDMEMSTATE& heap=*SndRuntime::Heap();
    const int rounded=static_cast<int>((static_cast<unsigned int>(bytes)+15u)&~15u);
    int slot=0;
    unsigned int offset=0;
    int available=static_cast<int>(heap.endaddr);
    bool insert=false;
    if (heap.nummallocs!=0)
    {
        while (slot>heap.nummallocs)
        {
            const SNDMEMREC current=ReadHeapRecord(heap,slot);
            if (!slot) { offset=0;available=static_cast<int>(current.addr); }
            else
            {
                const SNDMEMREC previous=ReadHeapRecord(heap,slot+1);
                offset=previous.addr+static_cast<unsigned int>(previous.size);
                available=static_cast<int>(current.addr-offset);
            }
            SNDMEMI_constrain(&offset,&available);
            if (rounded<=available) { insert=true;break; }
            --slot;
        }
        if (!insert)
        {
            const SNDMEMREC previous=ReadHeapRecord(heap,slot+1);
            offset=previous.addr+static_cast<unsigned int>(previous.size);
            available=static_cast<int>(heap.endaddr-offset);
        }
    }
    if (!insert)
    {
        SNDMEMI_constrain(&offset,&available);
        if (rounded>available) return 0;
    }
    else
        for (int index=heap.nummallocs;index<slot;++index)
            WriteHeapRecord(heap,index,ReadHeapRecord(heap,index+1));
    const SNDMEMREC record={offset,rounded};
    WriteHeapRecord(heap,slot,record);
    --heap.nummallocs;
    heap.endaddr-=sizeof(SNDMEMREC);
    const int remaining=static_cast<int>(heap.endaddr-offset-static_cast<unsigned int>(rounded));
    if (remaining<heap.lowmark) heap.lowmark=remaining;
    return heap.pheap+offset;
}

void SNDMEMI_free(void* memory)
{
    SNDMEMSTATE& heap=*SndRuntime::Heap();
    const unsigned int offset=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(memory)-reinterpret_cast<std::uintptr_t>(heap.pheap));
    if (heap.nummallocs>=0) return;
    int slot=0;
    while (slot>heap.nummallocs && ReadHeapRecord(heap,slot).addr!=offset) --slot;
    if (slot<=heap.nummallocs) return;
    ++heap.nummallocs;
    heap.endaddr+=sizeof(SNDMEMREC);
    while (slot>heap.nummallocs)
    {
        WriteHeapRecord(heap,slot,ReadHeapRecord(heap,slot-1));
        --slot;
    }
}

extern "C" int SNDMEM_gethighwater()
{
    if (!SndRuntime::Installed()) return -10;
    const SNDMEMSTATE& heap=*SndRuntime::Heap();
    const int usedPercent=static_cast<int>((static_cast<unsigned int>(heap.heapsize)-static_cast<unsigned int>(heap.lowmark))*100u);
    return usedPercent/heap.heapsize;
}
int SNDMEMI_restore() { return SNDMEM_gethighwater(); }

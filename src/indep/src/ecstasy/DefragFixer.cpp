#include "DefragFixer.hpp"
#include <cstdint>

// PC009160B0, original DefragFixer.cpp global; zero-initialized data.
DefragFixer gDefragFixer;

// PC004FD580..004FD5D7; PS2 Add__11DefragFixerPvii.
void DefragFixer::Add(void* pmem,int mem_size,int movement_offset)
{
    unsigned int mem_low=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(pmem));
    unsigned int mem_high=mem_low+static_cast<unsigned int>(mem_size);
    Range* range;
    if (!NumRanges) { MemLow=mem_low; MemHigh=mem_high; }
    else
    {
        if (mem_low<MemLow) MemLow=mem_low;
        if (mem_high>MemHigh) MemHigh=mem_high;
        Range* prev_range=&RangeTable[NumRanges-1];
        if (prev_range->MovementOffset==movement_offset)
        {
            prev_range->MemHigh=mem_high;
            return;
        }
    }
    range=&RangeTable[NumRanges++];
    range->MemLow=mem_low;
    range->MovementOffset=movement_offset;
    range->MemHigh=mem_high;
}

// PC004FD5E0..004FD628; PS2 Fix__11DefragFixerPv.
void* DefragFixer::Fix(void* pmem)
{
    unsigned int address=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(pmem));
    if (address<MemLow || address>=MemHigh) return pmem;
    for (int n=0;n<NumRanges;++n)
    {
        Range* range=&RangeTable[n];
        if (address>=range->MemLow && address<range->MemHigh)
            return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address+static_cast<unsigned int>(range->MovementOffset)));
    }
    return pmem;
}

#pragma once
class DefragFixer
{
    struct Range { unsigned int MemLow,MemHigh; int MovementOffset; };
    unsigned int MemLow,MemHigh;
    int NumRanges;
    Range RangeTable[64];
public:

    void Init() { MemLow=0; MemHigh=0; NumRanges=0; }
    void Add(void* pmem,int mem_size,int movement_offset);
    void* Fix(void* pmem);
};
extern DefragFixer gDefragFixer;

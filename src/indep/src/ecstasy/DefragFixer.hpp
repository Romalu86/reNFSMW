#pragma once
class DefragFixer
{
    struct Range { unsigned int MemLow,MemHigh; int MovementOffset; };
    unsigned int MemLow,MemHigh;
    int NumRanges;
    Range RangeTable[64];
public:
    // PC004FB5E0..004FB5EB; original emitted header procedure00D35464.
    void Init() { MemLow=0; MemHigh=0; NumRanges=0; }
    void Add(void*,int,int);
    void* Fix(void*);
};
extern DefragFixer gDefragFixer;

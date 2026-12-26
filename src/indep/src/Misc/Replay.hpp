#pragma once
#include "Timer.hpp"
#include "../../bware/inc/bList.hpp"
#include <cstddef>

struct ReplaySnapshotSectionInfo
{
    const char* Name;
    void* Object;
    unsigned short Number;
    unsigned char NumMoveData,ChecksumErrorDetected;
    int Size;
};
class ReplaySnapshot : public bTNode<ReplaySnapshot>
{
public:
    int IsTakingSnapshot() { return TakingSnapshotFlag; }
    int IsRestoringSnapshot() { return RestoringSnapshotFlag; }
private:
    char Name[32];
    Timer BeginTime,EndTime;
    int BeginLoopTime,EndLoopTime;
    int MemoryImageLoadedFlag;
    char TakingSnapshotFlag,RestoringSnapshotFlag,TakingChecksumFlag,VerifyingChecksumFlag;
    char CurrentSectionDepth,OverflowedFlag;
    short CurrentSectionNumber;
    int MaxSectionSize;
    char* pMaxSectionName;
    int PrintDepth,PrintLoopCounter;
    ReplaySnapshotSectionInfo SectionInfo[16];
    float TotalInterestingValue;
    int DataPosition,SizeofData,MaxDataSize;
    int Data[2048];
    friend struct ReplaySnapshotLayout;
};
struct ReplaySnapshotLayout
{

};

#pragma once
#include "Timer.hpp"
#include "../../bware/inc/bList.hpp"
#include <cstddef>

// Original FDR0 0079DD68/0079DD80; PC QuickSpline657DE0 reads the
// original TakingSnapshotFlag+3C/RestoringSnapshotFlag+3D bytes directly.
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
    static_assert(sizeof(ReplaySnapshotSectionInfo)==16,"Original section schema");
    static_assert(offsetof(ReplaySnapshot,TakingSnapshotFlag)==0x3C,"Native taking flag");
    static_assert(offsetof(ReplaySnapshot,RestoringSnapshotFlag)==0x3D,"Native restore flag");
};
// Full original named schema is retained; no new allocation/constructor/stride
// consumer is introduced by these two inline reads.

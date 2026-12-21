#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include <stddef.h>

class SkidSet;
class eView;
extern SlotPool* ClanSlotPool;

// Original Clan type at PS2 FDR29 01738850. Its PC named fields are
// established by GetClan/constructor and the SkidSet constructor. Declarations
// carry no recovered function credit until the corresponding bodies land.
class Clan : public bTNode<Clan>
{
public:
    static void* operator new(size_t) { return bOMalloc(ClanSlotPool); }
    static void operator delete(void* pointer) { bFree(ClanSlotPool,pointer); }
    Clan(bVector3*,unsigned int);
    ~Clan();
    bVector3* GetPosition();
    bVector3* GetBBoxMin() { return &BBoxMin; }
    bVector3* GetBBoxMax() { return &BBoxMax; }
    unsigned int GetHash() { return Hash; }
    void ExpandBoundingBox(bVector3* minimum,bVector3* maximum)
    {
        bExpandBoundingBox(&BBoxMin,&BBoxMax,minimum,maximum);
    }
    void SetLastUpdateTime(int time) { LastUpdateTime=time; }
    int GetLastUpdateTime() { return LastUpdateTime; }
    bPList<SkidSet> SkidSetList;            // PC +08
private:
    unsigned int Hash;                    // PC +10
    int LastUpdateTime;                    // PC +14
    __declspec(align(16)) bVector3 Position;         // PC +20
    __declspec(align(16)) bVector3 BBoxMin;          // PC +30
    __declspec(align(16)) bVector3 BBoxMax;          // PC +40
};
static_assert(sizeof(Clan)==80,"PC Clan layout");
extern bTList<Clan> ClanList;

Clan* GetClan(bVector3*);
void InitClans();
void FlushClans();
void CloseClans();
void RenderClans(eView*);

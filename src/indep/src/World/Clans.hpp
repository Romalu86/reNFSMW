#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include <stddef.h>

class SkidSet;
class eView;
extern SlotPool* ClanSlotPool;

class Clan : public bTNode<Clan>
{
public:
    static void* operator new(size_t size) { return bOMalloc(ClanSlotPool); }
    static void operator delete(void* pointer) { bFree(ClanSlotPool,pointer); }
    Clan(bVector3* position,unsigned int hash);
    ~Clan();
    bVector3* GetPosition();
    bVector3* GetBBoxMin() { return &BBoxMin; }
    bVector3* GetBBoxMax() { return &BBoxMax; }
    unsigned int GetHash() { return Hash; }
    void ExpandBoundingBox(bVector3* bbox_min,bVector3* bbox_max)
    {
        bExpandBoundingBox(&BBoxMin,&BBoxMax,bbox_min,bbox_max);
    }
    void SetLastUpdateTime(int time) { LastUpdateTime=time; }
    int GetLastUpdateTime() { return LastUpdateTime; }
    bPList<SkidSet> SkidSetList;
private:
    unsigned int Hash;
    int LastUpdateTime;
    __declspec(align(16)) bVector3 Position;
    __declspec(align(16)) bVector3 BBoxMin;
    __declspec(align(16)) bVector3 BBoxMax;
};

extern bTList<Clan> ClanList;

Clan* GetClan(bVector3* position);
void InitClans();
void FlushClans();
void CloseClans();
void RenderClans(eView* view);

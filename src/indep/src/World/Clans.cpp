#include "Clans.hpp"
#include "Skids.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../misc/Timer.hpp"

// Original globals, PS2 FDR29 0173F8A0/0173F8AC; PC 009AA480/009A3A00.
#pragma bss_seg(".bss$524")
SlotPool* ClanSlotPool;
#pragma bss_seg()
bTList<Clan> ClanList;

// PC 007223D0..007223F2. PC Clan allocation is 80 bytes.
void InitClans()
{
    if (!ClanSlotPool) ClanSlotPool=bNewSlotPool(sizeof(Clan),40,"ClanSlotPool",0);
}

// PC 0072ED40..0072ED80.
void FlushClans()
{
    while (ClanList.HeadNode.Next!=&ClanList.HeadNode)
        delete static_cast<Clan*>(ClanList.RemoveHead());
}

// PC 0072ED80..0072EDA7.
void CloseClans()
{
    if (ClanSlotPool)
    {
        FlushClans();
        bDeleteSlotPool(ClanSlotPool);
        ClanSlotPool=0;
    }
}

// PC 0072EDB0..0072EEC1. The original source reuses the head insertion
// after allocation and after an existing clan is moved to the front.
Clan* GetClan(bVector3* position)
{
    unsigned int cx=static_cast<unsigned int>(static_cast<int>(position->x*65536.0f)>>22)&0xffffu;
    unsigned int cy=static_cast<unsigned int>(static_cast<int>(position->y*65536.0f)>>22)<<16;
    unsigned int hash=cy+cx;
    bNode* node=ClanList.HeadNode.Next;
    while (node!=&ClanList.HeadNode && static_cast<Clan*>(node)->GetHash()!=hash)
        node=node->Next;
    Clan* clan;
    if (node!=&ClanList.HeadNode)
    {
        clan=static_cast<Clan*>(node);
        clan->SetLastUpdateTime(WorldTime);
        clan->Remove();
    }
    else
    {
        if (bIsSlotPoolFull(ClanSlotPool))
        {
            Clan* old=static_cast<Clan*>(ClanList.HeadNode.Prev);
            old->Remove();
            delete old;
        }
        clan=new Clan(position,hash);
    }
    bNode* first=ClanList.HeadNode.Next;
    ClanList.HeadNode.Next=clan;
    first->Prev=clan;
    clan->Prev=&ClanList.HeadNode;
    clan->Next=first;
    return clan;
}

// PC 007268C0..0072695D. This PC build contains no ProfileNode operation.
void RenderClans(eView* view)
{
    bNode* node=ClanList.HeadNode.Next;
    while (node!=&ClanList.HeadNode)
    {
        Clan* clan=static_cast<Clan*>(node);
        bNode* next_clan=node->Next;
        if (view->GetPixelSize(clan->GetBBoxMin(),clan->GetBBoxMax())>10
            && view->GetVisibleState(clan->GetBBoxMin(),clan->GetBBoxMax(),0)!=0)
        {
            if (WorldTime-clan->GetLastUpdateTime()>300)
            {
                clan->SetLastUpdateTime(WorldTime);
                clan->Remove();
                bNode* first=ClanList.HeadNode.Next;
                ClanList.HeadNode.Next=clan;
                first->Prev=clan;
                clan->Prev=&ClanList.HeadNode;
                clan->Next=first;
            }
            RenderSkids(view,clan);
        }
        node=next_clan;
    }
}

// PC 0072E7C0..0072E830. LastUpdateTime and vector alignment words are
// deliberately not initialized by the original constructor.
Clan::Clan(bVector3* position,unsigned int hash)
{
    Position.x=position->x;
    Position.y=position->y;
    Position.z=position->z;
    Hash=hash;
    bInitializeBoundingBox(&BBoxMin,&BBoxMax,position);
}

// PC 0072D5A0..0072D66A. The bPList member destructor runs after this body.
Clan::~Clan()
{
    while (SkidSetList.HeadNode.Next!=&SkidSetList.HeadNode)
    {
        bPNode* node=static_cast<bPNode*>(SkidSetList.HeadNode.Next);
        DeleteThisSkid(static_cast<SkidSet*>(node->Object));
    }
}

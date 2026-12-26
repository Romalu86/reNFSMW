#include "Clans.hpp"
#include "Skids.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../misc/Timer.hpp"

#pragma bss_seg(".bss$524")
SlotPool* ClanSlotPool;
#pragma bss_seg()
bTList<Clan> ClanList;

void InitClans()
{
    if (!ClanSlotPool) ClanSlotPool=bNewSlotPool(sizeof(Clan),40,"ClanSlotPool",0);
}

void FlushClans()
{
    while (ClanList.HeadNode.Next!=&ClanList.HeadNode)
        delete static_cast<Clan*>(ClanList.RemoveHead());
}

void CloseClans()
{
    if (ClanSlotPool)
    {
        FlushClans();
        bDeleteSlotPool(ClanSlotPool);
        ClanSlotPool=0;
    }
}

Clan* GetClan(bVector3* position)
{
    unsigned int cx=static_cast<unsigned int>(static_cast<int>(position->x*65536.0f)>>22)&0xffffu;
    unsigned int cy=static_cast<unsigned int>(static_cast<int>(position->y*65536.0f)>>22)<<16;
    unsigned int hash=cy+cx;
    bNode* listNode=ClanList.HeadNode.Next;
    while (listNode!=&ClanList.HeadNode && static_cast<Clan*>(listNode)->GetHash()!=hash)
        listNode=listNode->Next;
    Clan* clan;
    if (listNode!=&ClanList.HeadNode)
    {
        clan=static_cast<Clan*>(listNode);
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

void RenderClans(eView* view)
{
    bNode* listNode=ClanList.HeadNode.Next;
    while (listNode!=&ClanList.HeadNode)
    {
        Clan* clan=static_cast<Clan*>(listNode);
        bNode* next_clan=listNode->Next;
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
        listNode=next_clan;
    }
}

Clan::Clan(bVector3* position,unsigned int hash)
{
    Position.x=position->x;
    Position.y=position->y;
    Position.z=position->z;
    Hash=hash;
    bInitializeBoundingBox(&BBoxMin,&BBoxMax,position);
}

Clan::~Clan()
{
    while (SkidSetList.HeadNode.Next!=&SkidSetList.HeadNode)
    {
        bPNode* node=static_cast<bPNode*>(SkidSetList.HeadNode.Next);
        DeleteThisSkid(static_cast<SkidSet*>(node->Object));
    }
}

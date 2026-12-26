#include "FEEvent.h"
#include "FEngStandard.h"

void FEEventList::operator=(FEEventList& list)
{
    SetCount(list.GetCount());
    FEngMemCpy(pEvent, list.pEvent, Count * sizeof(FEEvent));
}
void FEEventList::SetCount(int NewCount)
{
    if (NewCount == Count) return;
    if (NewCount == 0)
    {
        if (pEvent) delete pEvent;
        pEvent = 0;
        Count = 0;
        return;
    }
    FEEvent* events = new FEEvent[NewCount];
    if (NewCount < Count)
        FEngMemCpy(events, pEvent, NewCount * sizeof(FEEvent));
    else
    {
        FEngMemCpy(events, pEvent, Count * sizeof(FEEvent));
        FEngMemSet(events + Count, 0, (NewCount - Count) * sizeof(FEEvent));
    }
    delete[] pEvent;
    pEvent = events;
    Count = NewCount;
}

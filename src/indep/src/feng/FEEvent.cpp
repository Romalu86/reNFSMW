#include "FEEvent.h"
#include "FEngStandard.h"

void FEEventList::operator=(FEEventList& list)
{
    SetCount(list.GetCount());
    FEngMemCpy(pEvent, list.pEvent, Count * sizeof(FEEvent));
}
void FEEventList::SetCount(int count)
{
    if (count == Count) return;
    if (count == 0)
    {
        if (pEvent) delete pEvent;
        pEvent = 0;
        Count = 0;
        return;
    }
    FEEvent* events = new FEEvent[count];
    if (count < Count)
        FEngMemCpy(events, pEvent, count * sizeof(FEEvent));
    else
    {
        FEngMemCpy(events, pEvent, Count * sizeof(FEEvent));
        FEngMemSet(events + Count, 0, (count - Count) * sizeof(FEEvent));
    }
    delete[] pEvent;
    pEvent = events;
    Count = count;
}

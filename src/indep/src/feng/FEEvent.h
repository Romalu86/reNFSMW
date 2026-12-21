#pragma once
#include <new>

struct FEEvent
{
    unsigned int EventID;
    unsigned int Target;
    unsigned int tTime;
};

// PC event array has an integer count and a pointer.
class FEEventList
{
    int Count;
    FEEvent* pEvent;
    void Insert(int index);
public:
    FEEventList() : Count(0), pEvent(0) {}
    FEEventList(FEEventList& list);
    ~FEEventList() { delete[] pEvent; pEvent=0; }
    FEEvent& operator[](int index) { return pEvent[index]; }
    void operator=(FEEventList& list);
    void SetCount(int count);
    int AddEvent(unsigned int id, unsigned int target, unsigned int time);
    int FindEvent(unsigned int id);
    void Delete(int index);
    unsigned int GetCount() { return Count; }
    void SortEvents();
};

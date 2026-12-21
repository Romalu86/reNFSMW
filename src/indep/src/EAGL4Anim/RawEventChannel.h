#pragma once
#include "AnimMemoryMap.h"
#include "Event.h"
#include "EventTarget.h"
namespace EAGL4Anim {
class RawEventChannel : public AnimMemoryMap {
public:
    int GetNumEvents() const;
    void SetNumEvents(int);
    Event* GetEvents() { return reinterpret_cast<Event*>(this+1); }
    int GetSize() const;
    static int ComputeSize(int);
    void Eval(float,float,int&,float&,EventHandler**,void*);
private:
    int mNumEvents;
};
}

#pragma once
#include "AnimMemoryMap.h"
#include "Event.h"
#include "EventTarget.h"
namespace EAGL4Anim {
class RawEventChannel : public AnimMemoryMap {
public:
    int GetNumEvents() const;
    void SetNumEvents(int numEvents);
    Event* GetEvents() { return reinterpret_cast<Event*>(this+1); }
    int GetSize() const;
    static int ComputeSize(int elementCount);
    void Eval(float previousTime,float currentTime,int& currentIdx,float& cacheCurrentTime,EventHandler** eventHandlers,void* extraData);
private:
    int mNumEvents;
};
}

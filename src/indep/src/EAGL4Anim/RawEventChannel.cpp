#include "../eagl4anim/RawEventChannel.h"
namespace EAGL4Anim {
void RawEventChannel::Eval(float previousTime,float currentTime,int& currentIdx,float& cacheCurrentTime,EventHandler** eventHandlers,void* extraData)
{
    const bool timeWentBack=previousTime<cacheCurrentTime;
    const int numEvents=mNumEvents;
    Event* events=GetEvents();
    int i;
    if(timeWentBack) {
        i=currentIdx;
        while(i>=0 && !(events[i].triggerTime<=previousTime)) --i;
        currentIdx=i+1;
    }
    i=currentIdx;
    while(i<numEvents && !(events[i].triggerTime>previousTime)) ++i;
    currentIdx=i;
    if(previousTime==currentTime) {
        if(currentIdx>=numEvents) currentIdx=numEvents-1;
        i=currentIdx;
        while(i>=0 && !(events[i].triggerTime<currentTime)) --i;
        currentIdx=i+1;
    } else if(currentTime<previousTime) {
        for(i=currentIdx;i<numEvents;++i) {
            EventHandler* eh=eventHandlers[events[i].eventId];
            if(eh) eh->HandleEvent(currentTime,events[i],extraData);
        }
        currentIdx=0;
    }
    i=currentIdx;
    while(i<numEvents && events[i].triggerTime<=currentTime) {
        EventHandler* eh=eventHandlers[events[i].eventId];
        if(eh) eh->HandleEvent(currentTime,events[i],extraData);
        ++i;
    }
    currentIdx=i;
    if(i>=numEvents) currentIdx=numEvents-1;
    cacheCurrentTime=currentTime;
}
}

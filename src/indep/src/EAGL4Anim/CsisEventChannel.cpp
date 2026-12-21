#include "../eagl4anim/CsisEventChannel.h"
namespace EAGL4Anim {
void CsisEventChannel::HandleEvents(float currentTime,EventHandler** eventHandlers,void* extraData,CsisEvent& event)
{
    const unsigned short globalIndex=event.mGlobalIndex;
    CsisDictionary* csisDict=GetCsisDictionary();
    Event newEvent;
    newEvent.eventId=csisDict->GetEventId(globalIndex);
    newEvent.triggerTime=event.triggerTime;
    newEvent.duration=0.0f;
    newEvent.parameter=0.0f;
    const int numParams=csisDict->GetEventNumParams(globalIndex);
    CsisData csisData;
    int eventParams[255];
    csisData.SetInterfaceCRC(csisDict->GetEventInterfaceCRC(globalIndex));
    csisData.SetParams(eventParams);
    csisData.mUserData=extraData;
    csisData.SetNumParameters(numParams);
    unsigned char* eventData=GetCsisData()+GetCsisDataIndex()[event.mLocalIndex];
    unsigned int bitCount=0;
    for (int p=0;p<numParams;++p) {
        int numBits=csisDict->GetEventParamNumBits(globalIndex,static_cast<unsigned short>(p));
        unsigned int paramBitCount=0;
        unsigned int unpackBuffer=0;
        do {
            const int bitLeft=8-static_cast<int>(bitCount);
            int actualBits=numBits;
            if (actualBits>bitLeft) actualBits=bitLeft;
            unsigned int bitChunk=*eventData>>(bitCount&31u);
            const unsigned int mask=(1u<<static_cast<unsigned int>(actualBits))-1u;
            bitCount+=static_cast<unsigned int>(actualBits);
            numBits-=actualBits;
            bitChunk&=mask;
            unpackBuffer|=bitChunk<<(paramBitCount&31u);
            paramBitCount+=static_cast<unsigned int>(actualBits);
            if (bitCount>=8u) { ++eventData; bitCount=0; }
        } while (numBits>0);
        eventParams[p]=static_cast<int>(static_cast<unsigned int>(csisDict->GetEventParamStartValue(globalIndex,static_cast<unsigned short>(p)))+unpackBuffer);
    }
    EventHandler* eh=eventHandlers[newEvent.eventId];
    if (eh) eh->HandleEvent(currentTime,newEvent,&csisData);
}

void CsisEventChannel::Eval(float previousTime,float currentTime,int& currentIdx,float& cacheCurrentTime,EventHandler** eventHandlers,void* extraData)
{
    const bool timeWentBack=previousTime<cacheCurrentTime;
    const int numEvents=GetNumEvents();
    CsisEvent* events=GetEvents();
    int i;
    if (timeWentBack) {
        i=currentIdx;
        while (i>=0 && !(events[i].triggerTime<=previousTime)) --i;
        currentIdx=i+1;
    }
    i=currentIdx;
    while (i<numEvents && !(events[i].triggerTime>previousTime)) ++i;
    currentIdx=i;
    if (previousTime==currentTime) {
        if (currentIdx>=numEvents) currentIdx=numEvents-1;
        i=currentIdx;
        while (i>=0 && !(events[i].triggerTime<currentTime)) --i;
        currentIdx=i+1;
    } else if (currentTime<previousTime) {
        for (i=currentIdx;i<numEvents;++i) HandleEvents(currentTime,eventHandlers,extraData,events[i]);
        currentIdx=0;
    }
    i=currentIdx;
    while (i<numEvents && events[i].triggerTime<=currentTime) {
        HandleEvents(currentTime,eventHandlers,extraData,events[i]);
        ++i;
    }
    currentIdx=i;
    if (i>=numEvents) currentIdx=numEvents-1;
    cacheCurrentTime=currentTime;
}
}

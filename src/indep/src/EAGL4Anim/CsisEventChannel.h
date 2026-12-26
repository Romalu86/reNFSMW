#pragma once
#include "AnimMemoryMap.h"
#include "Csis.h"
#include "EventTarget.h"
namespace EAGL4Anim {
class CsisEventChannel : public AnimMemoryMap {
public:
    int GetNumEvents() const { return mNumEvents; }
    void SetNumEvents(int numEvents);
    CsisEvent* GetEvents() { return reinterpret_cast<CsisEvent*>(this+1); }
    CsisDictionary* GetCsisDictionary() { return mCsisDict; }
    void SetCsisDictionary(CsisDictionary* csisDictionary);
    unsigned short* GetCsisDataIndex() { return mCsisDataIndex; }
    void SetCsisDataIndex(unsigned short* indices);
    unsigned char* GetCsisData() { return mCsisData; }
    void SetCsisData(unsigned char* data);
    int GetSize() const;
    static int ComputeSize(int elementCount);
    void Eval(float previousTime,float currentTime,int& currentIdx,float& cacheCurrentTime,EventHandler** eventHandlers,void* extraData);
private:
    void HandleEvents(float currentTime,EventHandler** eventHandlers,void* extraData,CsisEvent& event);
    int mNumEvents;
    CsisDictionary* mCsisDict;
    unsigned short* mCsisDataIndex;
    unsigned char* mCsisData;
};
}

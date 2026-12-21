#pragma once
#include "AnimMemoryMap.h"
#include "Csis.h"
#include "EventTarget.h"
namespace EAGL4Anim {
class CsisEventChannel : public AnimMemoryMap {
public:
    int GetNumEvents() const { return mNumEvents; }
    void SetNumEvents(int);
    CsisEvent* GetEvents() { return reinterpret_cast<CsisEvent*>(this+1); }
    CsisDictionary* GetCsisDictionary() { return mCsisDict; }
    void SetCsisDictionary(CsisDictionary*);
    unsigned short* GetCsisDataIndex() { return mCsisDataIndex; }
    void SetCsisDataIndex(unsigned short*);
    unsigned char* GetCsisData() { return mCsisData; }
    void SetCsisData(unsigned char*);
    int GetSize() const;
    static int ComputeSize(int);
    void Eval(float,float,int&,float&,EventHandler**,void*);
private:
    void HandleEvents(float,EventHandler**,void*,CsisEvent&);
    int mNumEvents;
    CsisDictionary* mCsisDict;
    unsigned short* mCsisDataIndex;
    unsigned char* mCsisData;
};
}

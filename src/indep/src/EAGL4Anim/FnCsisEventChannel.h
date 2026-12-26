#pragma once
#include "FnAnim.h"
#include "CsisEventChannel.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnCsisEventChannel : public FnAnimMemoryMap {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    FnCsisEventChannel() : mCurrentIdx(0),mCurrentTime(0.0f) { mType=AnimTypeId::ANIM_CSISEVENT; }
    virtual ~FnCsisEventChannel() {}
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim) { mpAnim=anim; mCurrentIdx=0; mCurrentTime=0.0f; }
    CsisEventChannel* GetCsisEventChannel();
    const CsisEventChannel* GetCsisEventChannel() const;
    int GetNumEvents() const;
    virtual bool EvalEvent(float previousTime,float currentTime,EventHandler** eventHandlers,void* extraData)
    {
        static_cast<CsisEventChannel*>(mpAnim)->Eval(previousTime,currentTime,mCurrentIdx,mCurrentTime,eventHandlers,extraData);
        return true;
    }
    virtual void Eval(float previousTime,float currentTime,float* eventHandlers)
    {
        EvalEvent(previousTime,currentTime,reinterpret_cast<EventHandler**>(eventHandlers),0);
    }
private:
    int mCurrentIdx;
    float mCurrentTime;
};
}

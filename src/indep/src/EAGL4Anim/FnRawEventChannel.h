#pragma once
#include "FnAnim.h"
#include "RawEventChannel.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnRawEventChannel : public FnAnimMemoryMap {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    FnRawEventChannel() : mCurrentIdx(0),mCurrentTime(0.0f) { mType=AnimTypeId::ANIM_RAWEVENT; }
    virtual ~FnRawEventChannel() {}
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    RawEventChannel* GetRawEventChannel();
    const RawEventChannel* GetRawEventChannel() const;
    int GetNumEvents() const;
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim)
    {
        mpAnim=anim;
        mCurrentIdx=0;
        mCurrentTime=0.0f;
    }
    virtual bool EvalEvent(float previousTime,float currentTime,EventHandler** eventHandlers,void* extraData)
    {
        static_cast<RawEventChannel*>(mpAnim)->Eval(previousTime,currentTime,mCurrentIdx,mCurrentTime,eventHandlers,extraData);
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

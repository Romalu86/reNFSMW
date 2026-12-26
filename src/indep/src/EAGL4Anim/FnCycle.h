#pragma once
#include "FnAnim.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnCycle : public FnAnim {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    FnCycle() { mType=AnimTypeId::ANIM_CYCLE; }
    virtual ~FnCycle() {}
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    void Set(FnAnim* fnAnim,float startTime,float endTime);
    FnAnim* GetAnim();
    float GetStartTime() const;
    float GetEndTime() const;
    virtual void Eval(float previousTime,float currentTime,float* dofs)
    {
        mpAnim->Eval(GetInRangeTime(previousTime),GetInRangeTime(currentTime),dofs);
    }
    virtual bool EvalEvent(float previousTime,float currentTime,EventHandler** eventHandlers,void* extraData);
    virtual bool EvalSQT(float currentTime,float* sqt,const BoneMask* boneMask);
    virtual bool EvalPhase(float currentTime,PhaseValue& phase);
private:
    float GetInRangeTime(float t) const
    {
        if(t<mStartTime) {
            const float boundaryOffset=static_cast<float>(t)-mStartTime;
            const int n=static_cast<int>(boundaryOffset/mLength);
            return static_cast<float>(static_cast<float>(mEndTime)-(boundaryOffset-static_cast<float>(n)*mLength));
        }
        if(t>mEndTime) {
            const float boundaryOffset=static_cast<float>(t)-mEndTime;
            const int n=static_cast<int>(boundaryOffset/mLength);
            return static_cast<float>((boundaryOffset-static_cast<float>(n)*mLength)+mStartTime);
        }
        return t;
    }
    float mStartTime;
    float mEndTime;
    float mLength;
    FnAnim* mpAnim;
};
}

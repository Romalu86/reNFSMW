#pragma once
#include "FnAnim.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnCycle : public FnAnim {
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    FnCycle() { mType=AnimTypeId::ANIM_CYCLE; }
    virtual ~FnCycle() {}
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    void Set(FnAnim*,float,float);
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
            const float tmp=static_cast<float>(t)-mStartTime;
            const int n=static_cast<int>(tmp/mLength);
            return static_cast<float>(static_cast<float>(mEndTime)-(tmp-static_cast<float>(n)*mLength));
        }
        if(t>mEndTime) {
            const float tmp=static_cast<float>(t)-mEndTime;
            const int n=static_cast<int>(tmp/mLength);
            return static_cast<float>((tmp-static_cast<float>(n)*mLength)+mStartTime);
        }
        return t;
    }
    float mStartTime;
    float mEndTime;
    float mLength;
    FnAnim* mpAnim;
};
}

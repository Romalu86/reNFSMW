#pragma once
#include "FnAnim.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnEventBlender : public FnAnim {
public:
    enum TriggerType { FIRST_ONLY=0,SECOND_ONLY=1,BOTH=2 };
    FnEventBlender() { mType=AnimTypeId::ANIM_EVENTBLENDER; }
    virtual ~FnEventBlender() {}
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    float GetTimeOffset(int) const;
    FnAnim* GetAnim(int);
    void Set(FnAnim*,float,FnAnim*,float,float,float,TriggerType);
    virtual void Eval(float,float,float*);
private:
    FnAnim* mAnim[2];
    float mTimeOffset[2];
    float mStartTransTime;
    float mEndTransTime;
    float mDuration;
    TriggerType mTriggerType;
};
}

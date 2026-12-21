#include "../eagl4anim/FnEventBlender.h"
namespace EAGL4Anim {
void FnEventBlender::Set(FnAnim* anim0,float timeOffset0,FnAnim* anim1,float timeOffset1,
                         float startTransTime,float duration,TriggerType tt)
{
    mAnim[0]=anim0;
    mAnim[1]=anim1;
    mEndTransTime=startTransTime+duration;
    mTimeOffset[0]=timeOffset0;
    mTimeOffset[1]=timeOffset1;
    mStartTransTime=startTransTime;
    mDuration=duration;
    mTriggerType=tt;
}
void FnEventBlender::Eval(float previousTime,float currentTime,float* data)
{
    if(currentTime<=mStartTransTime) {
        const float current=currentTime-mTimeOffset[0];
        const float previous=previousTime-mTimeOffset[0];
        mAnim[0]->Eval(previous,current,data);
        return;
    }
    if(currentTime>=mEndTransTime) {
        const float current=currentTime-mTimeOffset[1];
        const float previous=previousTime-mTimeOffset[1];
        mAnim[1]->Eval(previous,current,data);
        return;
    }
    if(mTriggerType==FIRST_ONLY) {
        const float current=currentTime-mTimeOffset[0];
        const float previous=previousTime-mTimeOffset[0];
        mAnim[0]->Eval(previous,current,data);
    } else if(mTriggerType==SECOND_ONLY) {
        const float current=currentTime-mTimeOffset[1];
        const float previous=previousTime-mTimeOffset[1];
        mAnim[1]->Eval(previous,current,data);
    } else {
        const float current=currentTime-mTimeOffset[0];
        const float previous=previousTime-mTimeOffset[0];
        mAnim[0]->Eval(previous,current,data);
        const float secondCurrent=currentTime-mTimeOffset[1];
        const float secondPrevious=previousTime-mTimeOffset[1];
        mAnim[1]->Eval(secondPrevious,secondCurrent,data);
    }
}
}

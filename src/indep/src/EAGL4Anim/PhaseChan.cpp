#include "../eagl4anim/PhaseChan.h"
namespace EAGL4Anim {
bool PhaseChan::FindMatchTime(const MatchPhaseInput& input,float& time) const
{
    int n=GetNumAngles();
    const int s=GetAngleSampleRate();
    const float a=input.mAngle;
    const float da=input.mDAngle;
    if(input.mSearchLength>0.0f && static_cast<float>(n*s)>input.mSearchLength)
        n=static_cast<int>(static_cast<long double>(input.mSearchLength)/s)+1;
    float angle=static_cast<float>(static_cast<long double>(GetAngles()[0])*1.41176474094390869140625f-180.0f);
    for(int i=1;i<n;++i) {
        const long double na=static_cast<long double>(GetAngles()[i])*1.41176474094390869140625f-180.0f;
        if(angle<=a && a<=na) {
            const long double difference=na-angle;
            const float dAngle=static_cast<float>(difference);
            if(difference*da>=0.0L) {
                if(dAngle!=0.0f) time=static_cast<float>(((static_cast<long double>(a)-angle)/dAngle+(i-1))*s);
                else time=static_cast<float>((static_cast<long double>(i-1)+0.5f)*s);
                return true;
            }
        }
        angle=static_cast<float>(na);
    }
    int minIdx=0;
    long double minAngle=static_cast<long double>(a)-(static_cast<long double>(GetAngles()[0])*1.41176474094390869140625f-180.0f);
    if(minAngle<0.0L) minAngle*=-1.0f;
    for(int i=1;i<n;++i) {
        long double diffAngle=static_cast<long double>(a)-(static_cast<long double>(GetAngles()[i])*1.41176474094390869140625f-180.0f);
        if(diffAngle<0.0L) diffAngle*=-1.0f;
        if(diffAngle<minAngle) {
            minIdx=i;
            minAngle=static_cast<float>(diffAngle);
        }
    }
    time=static_cast<float>(minIdx*s);
    return true;
}
bool FnPhaseChan::GetLength(float& timeLength) const
{
    timeLength=static_cast<float>(static_cast<const PhaseChan*>(mpAnim)->mNumFrames);
    return true;
}
void FnPhaseChan::Eval(float previousTime,float currTime,float* phaseValue)
{
    const PhaseChan* a=static_cast<const PhaseChan*>(mpAnim);
    const int l=static_cast<int>(a->mNumFrames)-1;
    long double f=currTime;
    if(a->IsCycleAnim()) {
        if(f<0.0L) {
            const int cycles=static_cast<int>(f/l);
            f=static_cast<long double>(l)-(f-cycles*l);
        } else if(f>l) {
            f-=l;
            const int cycles=static_cast<int>(f/l);
            f-=cycles*l;
        }
    }
    const int sampleRate=mSampleRate;
    const int n=static_cast<int>(f)/sampleRate;
    const long double w=(f-n*sampleRate)/sampleRate;
    const long double first=static_cast<long double>(a->GetAngles()[n])*1.41176474094390869140625f-180.0f;
    *phaseValue=static_cast<float>(first);
    if(n<l/mSampleRate+1) {
        const long double next=static_cast<long double>(a->GetAngles()[n+1])*1.41176474094390869140625f-180.0f;
        const long double nextWeighted=next*w;
        *phaseValue=static_cast<float>((1.0L-w)*first+nextWeighted);
    } else {
        const long double previous=static_cast<long double>(a->GetAngles()[n-1])*1.41176474094390869140625f-180.0f;
        const long double firstWeighted=(1.0L+w)*first;
        *phaseValue=static_cast<float>(firstWeighted-previous*w);
    }
}
void FnPhaseChan::SetAnimMemoryMap(AnimMemoryMap* anim)
{
    mpAnim=anim;
    mIdx=0;
    mCurrentFrame=static_cast<const PhaseChan*>(anim)->mStartTime;
    mRight=!static_cast<const PhaseChan*>(anim)->StartWithRight();
    mSampleRate=static_cast<unsigned char>(static_cast<const PhaseChan*>(anim)->GetAngleSampleRate());
}
}

#pragma once
namespace AnimationRuntime { struct Bindings; }
#include "FnAnim.h"
#include "Skeleton.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace EAGL4Anim {
class FnTurnBlender : public FnAnim {
    friend struct AnimationRuntime::Bindings;
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    FnTurnBlender();
    virtual ~FnTurnBlender();
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    void SetAnims(Skeleton* s,int numAnims,FnAnim** anims);
    void SetWeight(float w);
    void SetSpeed(float s);
    float GetFrequency() const;
    float GetWeight() const;
    virtual void Eval(float previousTime,float currTime,float* pose);
    virtual bool EvalSQT(float currTime,float* sqtBuffer,const BoneMask* boneMask);
    virtual bool EvalPhase(float currentTime,PhaseValue& phase);
    virtual bool EvalVel2D(float currTime,float* vel);
private:
    float CycleTime(float t,float startTime,float endTime) const;
    int ComputeCycleIdx(float t,float startTime,float endTime) const;
    void ComputeAlignQ(float* sourcePose,float* targetPose,UMath::Vector4& q) const;
    void AlignCycleBeginEnd(int cIdx);
    void AlignRootQ(float* sqt) const;
    void AlignVel(float* vel) const;
    bool BlendVel(float t0,float t1,float* vel) const;
    bool BlendBeginFacing(float* f) const;
    bool BlendEndFacing(float* f) const;
    FnAnim** mAnims;
    FnAnim* mFnAnims[2];
    float mWeight;
    int mNumAnims;
    int mIdx;
    Skeleton* mSkeleton;
    float mCycles[2];
    float mOffsets[2];
    float mFreq;
    float mPrevTime;
    float mOffset;
    int mCycleIdx;
    UMath::Vector4 mAlignQ;
    bool mInit;
};
}

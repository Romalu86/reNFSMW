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
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    FnTurnBlender();
    virtual ~FnTurnBlender();
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    void SetAnims(Skeleton*,int,FnAnim**);
    void SetWeight(float);
    void SetSpeed(float);
    float GetFrequency() const;
    float GetWeight() const;
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
    virtual bool EvalPhase(float,PhaseValue&);
    virtual bool EvalVel2D(float,float*);
private:
    float CycleTime(float,float,float) const;
    int ComputeCycleIdx(float,float,float) const;
    void ComputeAlignQ(float*,float*,UMath::Vector4&) const;
    void AlignCycleBeginEnd(int);
    void AlignRootQ(float*) const;
    void AlignVel(float*) const;
    bool BlendVel(float,float,float*) const;
    bool BlendBeginFacing(float*) const;
    bool BlendEndFacing(float*) const;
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

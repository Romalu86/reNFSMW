#pragma once
namespace AnimationRuntime { struct Bindings; }
#include "FnAnim.h"
#include "Skeleton.h"
#include "PhaseChan.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace EAGL4Anim {
class FnRunBlender : public FnAnim {
    friend struct AnimationRuntime::Bindings;
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    FnRunBlender();
    virtual ~FnRunBlender();
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    void SetAnims(Skeleton*,int,const AnimMemoryMap**,const AnimMemoryMap**,const AnimMemoryMap**);
    void GetAnims(int&,const AnimMemoryMap**&,const PhaseChan**&,const AnimMemoryMap**&) const;
    void SetWeight(float);
    void SetSpeed(float);
    void GetMinMaxSpeed(float&,float&) const;
    float GetFrequency() const;
    float GetWeight() const;
    float GetOffset() const { return mOffset; }
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
    virtual bool EvalPhase(float,PhaseValue&);
    virtual bool EvalVel2D(float,float*);
    void ComputeBeginRootQ(UMath::Vector4&) const;
    void ComputeEndRootQ(UMath::Vector4&) const;
private:
    void ComputeRootQ(float,float,UMath::Vector4&) const;
    float CycleTime(float,float,float) const;
    int ComputeCycleIdx(float,float,float) const;
    void ComputeAlignQ(float*,float*,UMath::Vector4&) const;
    void AlignCycleBeginEnd(int);
    void AlignRootQ(float*) const;
    void AlignVel(float*) const;
    bool BlendVel(float,float,float*) const;
    bool BlendFacing(float,float,float*) const;
    virtual bool FindMatchTime(const MatchPhaseInput&,float&) const;
    const AnimMemoryMap** mAnims;
    const PhaseChan** mPhases;
    const AnimMemoryMap** mVels;
    FnAnim* mFnAnims[2];
    FnAnim* mFnVelAnims[2];
    float mWeight;
    int mNumAnims;
    int mIdx;
    Skeleton* mSkeleton;
    float mAlignFrame[2];
    float mCycles[2];
    float mFreq;
    float mPrevTime;
    float mOffset;
    int mCycleIdx;
    UMath::Vector4 mAlignQ;
    bool mInit;
    UMath::Vector4 mRootQ;
    float* mSpeed;
};
}

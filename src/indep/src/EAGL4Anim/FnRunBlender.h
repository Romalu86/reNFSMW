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
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    FnRunBlender();
    virtual ~FnRunBlender();
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    void SetAnims(Skeleton* s,int numAnims,const AnimMemoryMap** anims,const AnimMemoryMap** phases,const AnimMemoryMap** vels);
    void GetAnims(int& numAnims,const AnimMemoryMap**& anims,const PhaseChan**& phases,const AnimMemoryMap**& vels) const;
    void SetWeight(float w);
    void SetSpeed(float s);
    void GetMinMaxSpeed(float& minSpeed,float& maxSpeed) const;
    float GetFrequency() const;
    float GetWeight() const;
    float GetOffset() const { return mOffset; }
    virtual void Eval(float previousTime,float currTime,float* pose);
    virtual bool EvalSQT(float currTime,float* sqtBuffer,const BoneMask* boneMask);
    virtual bool EvalPhase(float currentTime,PhaseValue& phase);
    virtual bool EvalVel2D(float currTime,float* vel);
    void ComputeBeginRootQ(UMath::Vector4& q) const;
    void ComputeEndRootQ(UMath::Vector4& q) const;
private:
    void ComputeRootQ(float t0,float t1,UMath::Vector4& q) const;
    float CycleTime(float t,float startTime,float endTime) const;
    int ComputeCycleIdx(float t,float startTime,float endTime) const;
    void ComputeAlignQ(float* sourcePose,float* targetPose,UMath::Vector4& q) const;
    void AlignCycleBeginEnd(int cIdx);
    void AlignRootQ(float* sqt) const;
    void AlignVel(float* vel) const;
    bool BlendVel(float t0,float t1,float* vel) const;
    bool BlendFacing(float firstTime,float secondTime,float* facing) const;
    virtual bool FindMatchTime(const MatchPhaseInput& input,float& timeValue) const;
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

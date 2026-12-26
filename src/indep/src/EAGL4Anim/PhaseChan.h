#pragma once
#include "FnAnim.h"
#include "AnimMemoryMap.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
struct MatchPhaseInput { float mAngle; float mDAngle; float mSearchLength; };
struct PhaseValue { float mAngle; };
struct PhaseChan : public AnimMemoryMap {
    PhaseChan();
    bool IsInvalid() const;
    void SetInvalid(bool invalid);
    bool StartWithRight() const { return (mFlag & 1) ? true : false; }
    void SetStartWithRight(bool startWithRight);
    void SetCycleAnim(bool cycleAnim);
    bool IsCycleAnim() const { return static_cast<bool>(mFlag&2); }
    static int ComputeSize(int frameCount,int cycleCount,int angleCount);
    int GetSize() const;
    unsigned char* GetAngles();
    const unsigned char* GetAngles() const
    {
        return mCycles+(mNumCycles>=2?mNumCycles:2);
    }
    void SetAngle(int sampleIndex,float angle);
    float GetAngle(int i) const { return GetAngles()[i]*1.41176474094390869140625f-180.0f; }
    int GetAngleSampleRate() const
    {
        if(mFlag&8) return 1;
        if(mFlag&16) return 2;
        if(mFlag&32) return 4;
        return (mFlag&64)?8:1;
    }
    int GetNumAngles() const { return (static_cast<int>(mNumFrames)-1)/GetAngleSampleRate()+1; }
    bool FindMatchTime(const MatchPhaseInput& input,float& timeValue) const;
    unsigned short mNumFrames;
    unsigned short mStartTime;
    unsigned char mFlag;
    unsigned char mNumCycles;
    unsigned char mCycles[2];
};
class FnPhaseChan : public FnAnimMemoryMap {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    FnPhaseChan() { mIdx=0; mSampleRate=1; mType=AnimTypeId::ANIM_PHASE; }
    virtual ~FnPhaseChan() {}
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    virtual bool GetLength(float& timeLength) const;
    virtual void Eval(float previousTime,float currTime,float* phaseValue);
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim);
    virtual const PhaseChan* GetPhaseChan() { return static_cast<const PhaseChan*>(mpAnim); }
private:
    unsigned short mIdx;
    unsigned short mCurrentFrame;
    bool mRight;
    unsigned char mSampleRate;
};
}

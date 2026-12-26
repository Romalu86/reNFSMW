#pragma once
namespace AnimationRuntime { struct Bindings; }
#include "FnAnim.h"
#include "DeltaQ.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace UMath { struct Vector4; }
namespace EAGL4Anim {
class FnDeltaQ : public FnAnimMemoryMap {
    friend struct AnimationRuntime::Bindings;
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaQ();
    virtual ~FnDeltaQ();
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim);
    virtual bool GetLength(float& timeLength) const;
    virtual void Eval(float prevTime,float currTime,float* evalBuffer);
    virtual bool EvalSQT(float currTime,float* sqt,const BoneMask* boneMask);
protected:
    virtual bool EvalSQTMasked(float currTime,const BoneMask* boneMask,float* sqt);
    void InitBuffersAsRequired();
    DeltaQMinRange* mMinRanges;
    unsigned char* mBins;
    int mBinSize;
    int mPrevKey;
    void* mPrevQBlock;
    UMath::Vector4* mPrevQs;
    unsigned char* mConstBoneIdxs;
    DeltaQPhysical* mConstPhysical;
};
}

#pragma once
namespace AnimationRuntime { struct Bindings; }
#include "FnAnim.h"
#include "DeltaF3.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace UMath { struct Vector4; }
namespace EAGL4Anim {
class FnDeltaF3 : public FnAnimMemoryMap {
    friend struct AnimationRuntime::Bindings;
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaF3();
    virtual ~FnDeltaF3();
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim);
    virtual bool GetLength(float& timeLength) const;
    virtual void Eval(float prevTime,float currTime,float* evalBuffer);
    virtual bool EvalSQT(float currTime,float* sqt,const BoneMask* boneMask);
    virtual bool EvalWeights(float currTime,float* weights);
    virtual bool EvalVel2D(float currTime,float* vel);
protected:
    void InitBuffersAsRequired();
    bool EvalSQTMask(float currTime,float* sqt,const BoneMask* boneMask);
    int mPrevKey;
    void* mPrevVBlock;
    UMath::Vector4* mPrevValues;
    int mNextKey;
    void* mNextVBlock;
    UMath::Vector4* mNextValues;
    const BoneMask* mBoneMask;
    DeltaF3MinRange* mMinRangesf;
};
}

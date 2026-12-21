#pragma once
namespace AnimationRuntime { struct Bindings; }
#include "FnAnim.h"
#include "DeltaF1.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace UMath { struct Vector4; }
namespace EAGL4Anim {
class FnDeltaF1 : public FnAnimMemoryMap {
    friend struct AnimationRuntime::Bindings;
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaF1();
    virtual ~FnDeltaF1();
    virtual void SetAnimMemoryMap(AnimMemoryMap*);
    virtual bool GetLength(float&) const;
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
    virtual bool EvalWeights(float,float*);
    virtual bool EvalVel2D(float,float*);
protected:
    void InitBuffersAsRequired();
    bool EvalSQTMask(float,float*,const BoneMask*);
    int mPrevKey;
    void* mPrevVBlock;
    float* mPrevValues;
    int mNextKey;
    void* mNextVBlock;
    float* mNextValues;
    const BoneMask* mBoneMask;
    DeltaF1MinRange* mMinRangesf;
};
}

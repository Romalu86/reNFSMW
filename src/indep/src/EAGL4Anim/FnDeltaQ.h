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
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaQ();
    virtual ~FnDeltaQ();
    virtual void SetAnimMemoryMap(AnimMemoryMap*);
    virtual bool GetLength(float&) const;
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
protected:
    virtual bool EvalSQTMasked(float,const BoneMask*,float*);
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

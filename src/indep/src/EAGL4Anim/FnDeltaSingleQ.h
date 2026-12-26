#pragma once
#include "FnAnim.h"
#include "DeltaSingleQ.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace UMath { struct Vector4; }
namespace EAGL4Anim {
class FnDeltaSingleQ : public FnAnimMemoryMap {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaSingleQ();
    virtual ~FnDeltaSingleQ();
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim);
    virtual bool GetLength(float& timeLength) const;
    virtual void Eval(float prevTime,float currTime,float* evalBuffer);
    virtual bool EvalSQT(float currTime,float* sqt,const BoneMask* boneMask);
protected:
    virtual bool EvalSQTMasked(float currTime,const BoneMask* boneMask,float* sqt);
    void InitBuffersAsRequired();
    DeltaSingleQMinRange* mMinRanges;
    unsigned char* mBins;
    int mBinSize;
    int mPrevKey;
    void* mPrevQBlock;
    UMath::Vector4* mPrevQs;
    UMath::Vector4* mPreMultQs;
    UMath::Vector4* mPostMultQs;
};
}

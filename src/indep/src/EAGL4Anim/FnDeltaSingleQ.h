#pragma once
#include "FnAnim.h"
#include "DeltaSingleQ.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace UMath { struct Vector4; }
namespace EAGL4Anim {
class FnDeltaSingleQ : public FnAnimMemoryMap {
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaSingleQ();
    virtual ~FnDeltaSingleQ();
    virtual void SetAnimMemoryMap(AnimMemoryMap*);
    virtual bool GetLength(float&) const;
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
protected:
    virtual bool EvalSQTMasked(float,const BoneMask*,float*);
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

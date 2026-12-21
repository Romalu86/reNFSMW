#pragma once
#include "FnAnim.h"
#include "DeltaQFast.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace UMath { struct Vector4; }
namespace EAGL4Anim {
class FnDeltaQFast : public FnAnimMemoryMap {
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaQFast();
    virtual ~FnDeltaQFast();
    virtual void SetAnimMemoryMap(AnimMemoryMap*);
    virtual bool GetLength(float&) const;
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
protected:
    void InitBuffers();
    void AddDelta(DeltaQFastPhysical*,DeltaQFast*,int,int,UMath::Vector4*);
    void SubDelta(DeltaQFastPhysical*,DeltaQFast*,int,int,UMath::Vector4*);
    void UpdateNextQs(DeltaQFast*,int,int,int);
    bool EvalSQTMask(float,float*,const BoneMask*);
    void AddDeltaMask(DeltaQFastPhysical*,DeltaQFast*,int,int,UMath::Vector4*,const BoneMask*);
    void SubDeltaMask(DeltaQFastPhysical*,DeltaQFast*,int,int,UMath::Vector4*,const BoneMask*);
    void UpdateNextQsMask(DeltaQFast*,int,int,int,const BoneMask*);
    DeltaQFastMinRangef* mMinRangesf;
    unsigned char* mBins;
    int mBinSize;
    int mPrevKey;
    void* mPrevQBlock;
    UMath::Vector4* mPrevQs;
    int mNextKey;
    void* mNextQBlock;
    UMath::Vector4* mNextQs;
    unsigned char* mConstBoneIdxs;
    DeltaQFastPhysical* mConstPhysical;
    const BoneMask* mBoneMask;
};
}

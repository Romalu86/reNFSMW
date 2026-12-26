#pragma once
#include "FnAnim.h"
#include "DeltaQFast.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace UMath { struct Vector4; }
namespace EAGL4Anim {
class FnDeltaQFast : public FnAnimMemoryMap {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaQFast();
    virtual ~FnDeltaQFast();
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim);
    virtual bool GetLength(float& timeLength) const;
    virtual void Eval(float prevTime,float currTime,float* evalBuffer);
    virtual bool EvalSQT(float currTime,float* sqt,const BoneMask* boneMask);
protected:
    void InitBuffers();
    void AddDelta(DeltaQFastPhysical* floorPhys,DeltaQFast* deltaQ,int prevDeltaIdx,int floorDeltaIdx,UMath::Vector4* prevQs);
    void SubDelta(DeltaQFastPhysical* floorPhys,DeltaQFast* deltaQ,int prevDeltaIdx,int floorDeltaIdx,UMath::Vector4* prevQs);
    void UpdateNextQs(DeltaQFast* deltaQ,int ceilKey,int floorBinIdx,int floorDeltaIdx);
    bool EvalSQTMask(float currTime,float* sqt,const BoneMask* boneMask);
    void AddDeltaMask(DeltaQFastPhysical* floorPhys,DeltaQFast* deltaQ,int prevDeltaIdx,int floorDeltaIdx,UMath::Vector4* prevQs,const BoneMask* boneMask);
    void SubDeltaMask(DeltaQFastPhysical* floorPhys,DeltaQFast* deltaQ,int prevDeltaIdx,int floorDeltaIdx,UMath::Vector4* prevQs,const BoneMask* boneMask);
    void UpdateNextQsMask(DeltaQFast* deltaQ,int ceilKey,int floorBinIdx,int floorDeltaIdx,const BoneMask* boneMask);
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

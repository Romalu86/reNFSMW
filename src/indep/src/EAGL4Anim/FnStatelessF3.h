#pragma once
#include "FnAnim.h"
#include "AnimMemoryMap.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {

class FnStatelessF3 : public FnAnimMemoryMap {
public:
    FnStatelessF3();
    virtual ~FnStatelessF3();
    static void PatchVtbl(FnStatelessF3* statelessF3);
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim);
    virtual bool GetLength(float& timeLength) const;
    virtual void Eval(float previousTime,float currTime,float* sqt);
    virtual bool EvalSQT(float currTime,float* sqt,const BoneMask* boneMask);
    bool EvalSQTfast(float currTime,float* sqt,const BoneMask* boneMask,bool slerpReqd,int floorKey,float fraction);
    virtual void UseFPS(bool u);
    unsigned char GetFPS() const;
    virtual unsigned short GetTargetCheckSum() const { return mpAnim->GetTargetCheckSum(); }
    virtual const AttributeBlock* GetAttributes() const;
protected:
    bool EvalSQTMask(float currTime,float* sqt,const BoneMask* boneMask,bool slerpReqd,int floorKey,float fraction);
    unsigned short mPrevKey;
    unsigned char mUseFPS;
    unsigned char mFPS;
    const BoneMask* mBoneMask;
};
}

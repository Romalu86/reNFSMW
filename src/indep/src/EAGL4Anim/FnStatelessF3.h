#pragma once
#include "FnAnim.h"
#include "AnimMemoryMap.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
// Original complete named members; compiler overload/vtable ABI still unverified.
class FnStatelessF3 : public FnAnimMemoryMap {
public:
    FnStatelessF3();
    virtual ~FnStatelessF3();
    static void PatchVtbl(FnStatelessF3*);
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    virtual void SetAnimMemoryMap(AnimMemoryMap*);
    virtual bool GetLength(float&) const;
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
    bool EvalSQTfast(float,float*,const BoneMask*,bool,int,float);
    virtual void UseFPS(bool);
    unsigned char GetFPS() const;
    virtual unsigned short GetTargetCheckSum() const { return mpAnim->GetTargetCheckSum(); }
    virtual const AttributeBlock* GetAttributes() const;
protected:
    bool EvalSQTMask(float,float*,const BoneMask*,bool,int,float);
    unsigned short mPrevKey;
    unsigned char mUseFPS;
    unsigned char mFPS;
    const BoneMask* mBoneMask;
};
}

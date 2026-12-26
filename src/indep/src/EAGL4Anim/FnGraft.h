#pragma once
#include "FnAnim.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnGraft : public FnAnim {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    FnGraft() { mType=AnimTypeId::ANIM_GRAFT; }
    virtual ~FnGraft() {}
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    void Set(FnAnim** fnAnim,int animationCount);
    FnAnim** GetAnims();
    virtual void Eval(float previousTime,float currentTime,float* dofs)
    {
        for(int i=0;i<mNumAnims;++i) mppAnim[i]->Eval(previousTime,currentTime,dofs);
    }
private:
    FnAnim** mppAnim;
    int mNumAnims;
};
}

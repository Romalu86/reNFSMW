#pragma once
#include "FnAnim.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnGraft : public FnAnim {
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    FnGraft() { mType=AnimTypeId::ANIM_GRAFT; }
    virtual ~FnGraft() {}
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    void Set(FnAnim**,int);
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

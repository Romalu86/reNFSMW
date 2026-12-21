#include "../eagl4anim/eagl4AnimBank.h"
#include <new>
#include "../eagl4anim/CompoundChannel.h"
#include "../eagl4anim/FnStatelessQ.h"
#include "../eagl4anim/FnStatelessF3.h"
#include "../eagl4anim/FnPoseAnim.h"
#include "../eagl4anim/StatelessQ.h"
#include "../eagl4anim/StatelessF3.h"
#include "../eagl4anim/PoseAnim.h"
#include <cstring>
// PC 004A0842. Allocate by animation type through the manager.
inline void* operator new(std::size_t,EAGL4Anim::AnimTypeId::Type type)
{
    return EAGL4Anim::MemoryPoolManager::NewBlockByIdx(type);
}
namespace EAGL4Anim {
void AnimBank::Constructor(void* ptr,EAGL4::DynamicLoader*,const char*)
{
    AnimBank* bank=static_cast<AnimBank*>(ptr);
    for(int i=bank->GetNumAnims()-1;i>=0;--i) MemoryPoolManager::InitAnimMemoryMap(bank->GetAnim(i));
}
void AnimBank::Destructor(void*) {}
int AnimBank::GetAnimIndex(const char* name)
{
    int s=0;
    int e=GetNumAnims()-1;
    while(s<=e) {
        const int m=(s+e)>>1;
        const int r=std::strcmp(name,mNames[m]);
        if(r>0) s=m+1;
        else if(r<0) e=m-1;
        else return m;
    }
    return -1;
}
const AttributeBlock* AnimBank::GetAnimAttributes(int i) const
{
    AnimMemoryMap* const* anim=&mAnims[i];
    switch((*anim)->GetType().GetType()) {
    case AnimTypeId::ANIM_COMPOUND: return static_cast<CompoundChannel*>(mAnims[i])->GetAttributeBlock();
    case AnimTypeId::ANIM_STATELESSQ: return static_cast<StatelessQ*>(mAnims[i])->GetAttributeBlock();
    case AnimTypeId::ANIM_STATELESSF3: return static_cast<StatelessF3*>(mAnims[i])->GetAttributeBlock();
    default: return 0;
    }
}
FnAnimMemoryMap* AnimBank::NewFnAnim(int i) const { return NewFnAnim(mAnims[i]); }
FnAnimMemoryMap* AnimBank::NewFnAnim(AnimMemoryMap* animMem)
{
    switch(animMem->GetType().GetType()) {
    case AnimTypeId::ANIM_STATELESSQ: {
        FnStatelessQ* fn=static_cast<FnStatelessQ*>(static_cast<StatelessQ*>(animMem)->GetFnLocation());
        fn->SetAnimMemoryMap(animMem);
        return fn;
    }
    case AnimTypeId::ANIM_STATELESSF3: {
        FnStatelessF3* fn=static_cast<FnStatelessF3*>(static_cast<StatelessF3*>(animMem)->GetFnLocation());
        fn->SetAnimMemoryMap(animMem);
        return fn;
    }
    case AnimTypeId::ANIM_POSEANIM: {
        FnPoseAnim* fn=static_cast<FnPoseAnim*>(static_cast<PoseAnim*>(animMem)->GetFnLocation());
        fn->SetAnimMemoryMap(animMem);
        return fn;
    }
    case AnimTypeId::ANIM_COMPOUND: {
        FnCompoundChannel* fnComp=::new(AnimTypeId::ANIM_COMPOUND) FnCompoundChannel();
        fnComp->SetAnimMemoryMap(animMem);
        return fnComp;
    }
    default: return 0;
    }
}
}

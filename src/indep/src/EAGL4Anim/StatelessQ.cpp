#include "../eagl4anim/StatelessQ.h"
#include "../eagl4anim/StatelessF3.h"
#include "../eagl4anim/FnStatelessQ.h"
#include "../eagl4anim/FnStatelessF3.h"
namespace EAGL4Anim {
void StatelessQ::InitAnimMemoryMap(AnimMemoryMap* anim)
{
    StatelessQ* statelessQ=static_cast<StatelessQ*>(anim);
    FnStatelessQ::PatchVtbl(static_cast<FnStatelessQ*>(statelessQ->GetFnLocation()));
    StatelessF3* statelessF3=static_cast<StatelessF3*>(statelessQ->mF3Ptr);
    if(statelessF3) {
        FnStatelessF3* fn=static_cast<FnStatelessF3*>(statelessF3->GetFnLocation());
        FnStatelessF3::PatchVtbl(fn);
        fn->SetAnimMemoryMap(statelessF3);
        statelessQ->mF3Ptr=fn;
    }
}
}

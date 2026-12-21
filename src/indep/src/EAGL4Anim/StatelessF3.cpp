#include "../eagl4anim/StatelessF3.h"
#include "../eagl4anim/FnStatelessF3.h"
namespace EAGL4Anim {
void StatelessF3::InitAnimMemoryMap(AnimMemoryMap* anim)
{
    FnStatelessF3::PatchVtbl(static_cast<FnStatelessF3*>(static_cast<StatelessF3*>(anim)->GetFnLocation()));
}
}

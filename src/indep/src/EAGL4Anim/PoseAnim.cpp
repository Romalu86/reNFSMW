#include "../eagl4anim/PoseAnim.h"
#include "../eagl4anim/FnPoseAnim.h"
namespace EAGL4Anim {
void PoseAnim::InitAnimMemoryMap(AnimMemoryMap* anim)
{
    FnPoseAnim::PatchVtbl(static_cast<FnPoseAnim*>(static_cast<PoseAnim*>(anim)->GetFnLocation()));
}
}

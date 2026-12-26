#include "../eagl4anim/FnRawPoseChannel.h"
namespace EAGL4Anim {
void FnRawPoseChannel::Eval(float previousTime,float currentTime,float* outputPose)
{
    const bool interp=IsInterp();
    GetRawPoseChannel()->Eval(currentTime,outputPose,interp,0);
}
bool FnRawPoseChannel::EvalSQT(float currentTime,float* outputPose,const BoneMask* boneMask)
{
    const bool interp=IsInterp();
    GetRawPoseChannel()->Eval(currentTime,outputPose,interp,boneMask);
    return true;
}
}

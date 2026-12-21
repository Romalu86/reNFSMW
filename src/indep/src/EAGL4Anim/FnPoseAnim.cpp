#include <cstring>
#include "../eagl4anim/FnPoseAnim.h"
#include "../eagl4anim/PoseAnim.h"
namespace EAGL4Anim {
FnPoseAnim::FnPoseAnim() { mType=AnimTypeId::ANIM_POSEANIM; mPrevKey=0; }
void FnPoseAnim::SetAnimMemoryMap(AnimMemoryMap* anim) { mpAnim=anim; }
bool FnPoseAnim::GetLength(float& timeLength) const
{
    timeLength=static_cast<float>(static_cast<const PoseAnim*>(mpAnim)->GetNumFrames());
    return true;
}
}

namespace EAGL4Anim {
// Native resource patch changes only the primary vptr. Obtain the actual
// host vtable from the complete existing typed constructor, retaining all
// resource-backed fields. These temporary constructors have no external effect.
void FnPoseAnim::PatchVtbl(FnPoseAnim* target)
{
    FnPoseAnim prototype;
    std::memcpy(target,&prototype,sizeof(void*));
}
}

#include "PosePalette.h"
#include "AnimUtil.h"
namespace EAGL4Anim {
bool FnPoseAnim::EvalPose(float currTime,const PosePaletteBank* bank,float* output)
{
    const PoseAnim& anim=*static_cast<const PoseAnim*>(mpAnim);
    const int frame=static_cast<int>(currTime);
    float weight=0.0f;
    const unsigned short* times=anim.mTimes;
    bool interpolate=false;
    int key;
    if (times[0]>=currTime) key=0;
    else if (times[anim.mNumKeys-1]<=currTime) key=anim.mNumKeys-1;
    else
    {
        key=mPrevKey>=1 ? mPrevKey : 0;
        if (times[key]<=frame) { while (key<anim.mNumKeys-1 && times[key+1]<=frame) ++key; }
        else while (key>0 && times[key]>frame) --key;
        if (anim.mNumKeys>0)
        {
            float startTime=static_cast<float>(times[key]);
            if (currTime!=startTime)
            {
                weight=(currTime-startTime)/(static_cast<float>(times[key+1])-startTime);
                interpolate=true;
            }
            else interpolate=false;
        }
    }
    mPrevKey=static_cast<unsigned short>(key);
    const unsigned char* poseIndices=anim.mPoseIndices+key;
    const int pose=*poseIndices;
    const PosePalette& palette=*bank->GetPalettes()[anim.mPaletteIndex];
    const int rotations=palette.GetNumQs(),translations=palette.GetNumTs();
    const unsigned short* indices=palette.GetDofIndices();
    const float* poses=palette.GetPoseData();
    if (interpolate)
    {
        const int stride=(rotations+translations)*4;
        int first=(pose+1)*stride-4;
        int second=(poseIndices[1]+1)*stride-4;
        const float blend=(3.0f-weight*2.0f)*weight*weight;
        for (int i=translations-1;i>=0;--i,first-=4,second-=4)
        {
            float* target=output+indices[rotations+i];
            target[0]=(poses[second]-poses[first])*blend+poses[first];
            target[1]=(poses[second+1]-poses[first+1])*blend+poses[first+1];
            target[2]=(poses[second+2]-poses[first+2])*blend+poses[first+2];
        }
        for (int i=rotations-1;i>=0;--i,first-=4,second-=4)
            FastQuatBlendF4(blend,poses+first,poses+second,output+indices[i]);
    }
    else
    {
        int first=(pose+1)*(rotations+translations)*4-4;
        for (int i=translations-1;i>=0;--i,first-=4)
        {
            float* target=output+indices[rotations+i];
            target[0]=poses[first];
            target[1]=poses[first+1];
            target[2]=poses[first+2];
        }
        for (int i=rotations-1;i>=0;--i,first-=4)
        {
            float* target=output+indices[i];
            target[0]=poses[first];
            target[1]=poses[first+1];
            target[2]=poses[first+2];
            target[3]=poses[first+3];
        }
    }
    return true;
}
}

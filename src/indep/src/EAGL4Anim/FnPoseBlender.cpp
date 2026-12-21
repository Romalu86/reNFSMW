#include "../eagl4anim/FnPoseBlender.h"
#include "../eagl4anim/AnimUtil.h"
#include "../eagl4anim/BoneMask.h"
namespace EAGL4Anim {
void FnPoseBlender::Set(FnAnim* anim0,float timeOffset0,FnAnim* anim1,float timeOffset1,EAGL4::Transform& alignMat,int alignRootBoneIdx,float startTransTime,float duration)
{
    long double end=static_cast<long double>(startTransTime)+duration;
    mAlignRootBoneIdx=alignRootBoneIdx;
    mAlignMatrix.m=alignMat.m;
    mEndTransTime=static_cast<float>(end);
    mAnim[0]=anim0; mAnim[1]=anim1;
    mTimeOffset[0]=timeOffset0; mTimeOffset[1]=timeOffset1;
    mStartTransTime=startTransTime; mDuration=duration;
}
void FnPoseBlender::Set(FnAnim* anim0,float timeOffset0,FnAnim* anim1,float timeOffset1,float startTransTime,float duration)
{
    const float end=startTransTime+duration;
    mAnim[0]=anim0; mAnim[1]=anim1;
    mEndTransTime=end;
    mTimeOffset[0]=timeOffset0; mTimeOffset[1]=timeOffset1;
    mAlignRootBoneIdx=-1;
    mStartTransTime=startTransTime; mDuration=duration;
}
}

namespace EAGL4Anim {
void FnPoseBlender::BlendQ(int numBones,float w,const float* d0,const float* d1,float* out,const BoneMask* mask)
{
    for (int i=0;i<numBones;++i) {
        if (!mask || mask->GetBone(i)) {
            FastQuatBlendF4(w,d0+4,d1+4,out+4);
        }
        d0+=12; d1+=12; out+=12;
    }
}
}

namespace EAGL4Anim {
void FnPoseBlender::Blend(int numBones,float w,const float* d0,const float* d1,float* out,const BoneMask* mask)
{
    if (!mask) {
        for (int i=0;i<numBones;++i) {
            FastQuatBlendF4(w,d0+4,d1+4,out+4);
            out[8]=(d1[8]-d0[8])*w+d0[8];
            out[9]=(d1[9]-d0[9])*w+d0[9];
            out[10]=(d1[10]-d0[10])*w+d0[10];
            d0+=12;d1+=12;out+=12;
        }
        return;
    }
    for (int i=0;i<numBones;++i) {
        if (mask->GetBone(i)) {
            FastQuatBlendF4(w,d0+4,d1+4,out+4);
            out[8]=(d1[8]-d0[8])*w+d0[8];
            out[9]=(d1[9]-d0[9])*w+d0[9];
            out[10]=(d1[10]-d0[10])*w+d0[10];
        }
        d0+=12;d1+=12;out+=12;
    }
}
}

namespace EAGL4Anim {
void FnPoseBlender::BlendQ(int firstBone,int lastBone,float w,const float* pose0,const float* pose1,float* result)
{
    int j=firstBone*12;
    for (int i=firstBone;i<=lastBone;++i) {
        j+=4;
        FastQuatBlendF4(w,pose0+j,pose1+j,result+j);
        j+=8;
    }
}
}

namespace EAGL4Anim {
void FnPoseBlender::Blend(int firstBone,int lastBone,float w,const float* pose0,const float* pose1,float* result)
{
    int j=firstBone*12;
    for (int i=firstBone;i<=lastBone;++i) {
        j+=4;
        FastQuatBlendF4(w,pose0+j,pose1+j,result+j);
        j+=4;
        float* out=result+j;
        const float* d1=pose1+j;
        const float* d0=pose0+j;
        out[0]=(d1[0]-d0[0])*w+d0[0];
        out[1]=(d1[1]-d0[1])*w+d0[1];
        out[2]=(d1[2]-d0[2])*w+d0[2];
        j+=4;
    }
}
}

namespace EAGL4Anim {
void FnPoseBlender::BlendAll(int numBones,float w,const float* d0,const float* d1,float* out)
{
    for (int i=0;i<numBones;++i) {
        out[0]=static_cast<float>((static_cast<float>(d1[0])-d0[0])*w+d0[0]);
        out[1]=static_cast<float>((static_cast<float>(d1[1])-d0[1])*w+d0[1]);
        out[2]=static_cast<float>((static_cast<float>(d1[2])-d0[2])*w+d0[2]);
        FastQuatBlendF4(w,d0+4,d1+4,out+4);
        out[8]=static_cast<float>((static_cast<float>(d1[8])-d0[8])*w+d0[8]);
        out[9]=static_cast<float>((static_cast<float>(d1[9])-d0[9])*w+d0[9]);
        out[10]=static_cast<float>((static_cast<float>(d1[10])-d0[10])*w+d0[10]);
        d0+=12; d1+=12; out+=12;
    }
}
}

namespace EAGL4Anim {
void FnPoseBlender::BlendQ(int numBones,float w,const float* d0,const BoneMask& mask0,const float* d1,const BoneMask& mask1,float* out)
{
    for (int i=0;i<numBones;++i) {
        const bool present0=mask0.GetBone(i);
        if (present0 && mask1.GetBone(i)) {
            FastQuatBlendF4(w,d0+4,d1+4,out+4);
        } else if (present0) {
            out[4]=d0[4];
            out[5]=d0[5];
            out[6]=d0[6];
            out[7]=d0[7];
        } else if (mask1.GetBone(i)) {
            out[4]=d1[4];
            out[5]=d1[5];
            out[6]=d1[6];
            out[7]=d1[7];
        }
        d0+=12; d1+=12; out+=12;
    }
}
}

namespace EAGL4Anim {
void FnPoseBlender::Blend(int numBones,float w,const float* d0,const BoneMask& mask0,const float* d1,const BoneMask& mask1,float* out)
{
    for (int i=0;i<numBones;++i) {
        const bool present0=mask0.GetBone(i);
        if (present0 && mask1.GetBone(i)) {
            FastQuatBlendF4(w,d0+4,d1+4,out+4);
            out[8]=static_cast<float>((static_cast<long double>(d1[8])-d0[8])*w+d0[8]);
            out[9]=static_cast<float>((static_cast<long double>(d1[9])-d0[9])*w+d0[9]);
            out[10]=static_cast<float>((static_cast<long double>(d1[10])-d0[10])*w+d0[10]);
        } else if (present0) {
            out[4]=d0[4];
            out[5]=d0[5];
            out[6]=d0[6];
            out[7]=d0[7];
            out[8]=d0[8];
            out[9]=d0[9];
            out[10]=d0[10];
        } else if (mask1.GetBone(i)) {
            out[4]=d1[4];
            out[5]=d1[5];
            out[6]=d1[6];
            out[7]=d1[7];
            out[8]=d1[8];
            out[9]=d1[9];
            out[10]=d1[10];
        }
        d0+=12; d1+=12; out+=12;
    }
}
}

namespace EAGL4Anim {
void FnPoseBlender::Set(FnAnim* anim0,float timeOffset0,FnAnim* anim1,float timeOffset1,int alignRootBoneIdx,float previousTime,float startTransTime,float duration)
{
    anim0->Eval(static_cast<float>(static_cast<long double>(previousTime)-timeOffset0),static_cast<float>(static_cast<long double>(startTransTime)-timeOffset0),mPose[0]);
    anim1->Eval(static_cast<float>(static_cast<long double>(previousTime)-timeOffset1),static_cast<float>(static_cast<long double>(startTransTime)-timeOffset1),mPose[1]);
    const int idx=alignRootBoneIdx*12;
    float* p0=mPose[0]+idx;
    float* p1=mPose[1]+idx;
    __declspec(align(16)) EAGL4::Transform fromMat,toMat;
    fromMat.BuildSQT(p0[0],p0[1],p0[2],p0[4],p0[5],p0[6],p0[7],p0[8],p0[9],p0[10]);
    toMat.BuildSQT(p1[0],p1[1],p1[2],p1[4],p1[5],p1[6],p1[7],p1[8],p1[9],p1[10]);
    XZProjectAlign(fromMat,toMat,mAlignMatrix);
    mEndTransTime=static_cast<float>(static_cast<long double>(startTransTime)+duration);
    mAlignRootBoneIdx=alignRootBoneIdx;
    mAnim[1]=anim1;
    mTimeOffset[0]=timeOffset0;
    mAnim[0]=anim0;
    mTimeOffset[1]=timeOffset1;
    mStartTransTime=startTransTime;
    mDuration=duration;
}
}

// Complete native animation evaluation providers
#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;

#include "../../bware/inc/bMath.hpp"
namespace EAGL4Anim {
void FnPoseBlender::XZProjectAlign(const EAGL4::Transform& first,const EAGL4::Transform& second,EAGL4::Transform& output)
{
    UMath::Vector4 axis0,axis1;int which;
    GetMaxXZProjectAxis(first,axis0,which);XZProjectAxis(second,axis1,which);
    const bVector3 firstAxis(axis0.x, axis0.y, axis0.z, 0.0f),secondAxis(axis1.x, axis1.y, axis1.z, 0.0f);
    const float angle=static_cast<float>(static_cast<double>(PcAngleBetweenVector3(&secondAxis,&firstAxis))*57.2957763671875f);
    output.BuildRotate(angle,0,1,0);
    output.m.v3.x=first.m.v3.x-second.m.v3.x;output.m.v3.y=0;output.m.v3.z=first.m.v3.z-second.m.v3.z;
}
}

namespace {
void AlignAnimationPose(float* pose,const EAGL4::Transform& alignment)
{
    EAGL4::Transform transform;
    transform.BuildSQT(pose[0],pose[1],pose[2],pose[4],pose[5],pose[6],pose[7],pose[8],pose[9],pose[10]);
    transform.PostMult(alignment);
    UMath::Matrix3 rotation;
    rotation.v0.x=transform.m.v0.x;rotation.v0.y=transform.m.v0.y;rotation.v0.z=transform.m.v0.z;
    rotation.v1.x=transform.m.v1.x;rotation.v1.y=transform.m.v1.y;rotation.v1.z=transform.m.v1.z;
    rotation.v2.x=transform.m.v2.x;rotation.v2.y=transform.m.v2.y;rotation.v2.z=transform.m.v2.z;
    bQuaternion quaternion;PcQuaternionFromMatrix3(&rotation,&quaternion);
    pose[4]=quaternion.x;pose[5]=quaternion.y;pose[6]=quaternion.z;pose[7]=quaternion.w;
    pose[8]=transform.m.v3.x;pose[9]=transform.m.v3.y;pose[10]=transform.m.v3.z;
}
void BlendAnimationTranslation(float weight,const float* first,const float* second,float* output)
{
    for (int component=0;component<3;++component)
        output[component]=static_cast<float>((static_cast<double>(second[component])-first[component])*weight+first[component]);
}
}
namespace EAGL4Anim {
bool FnPoseBlender::EvalSQT(float current,float* output,const BoneMask* mask)
{
    if (current<=mStartTransTime) return mAnim[0]->EvalSQT(static_cast<float>(static_cast<double>(current)-mTimeOffset[0]),output,mask);
    if (current>=mEndTransTime)
    {
        if (!mAnim[1]->EvalSQT(static_cast<float>(static_cast<double>(current)-mTimeOffset[1]),output,mask)) return false;
        if (mAlignRootBoneIdx>=0 && (!mask || mask->GetBone(mAlignRootBoneIdx))) AlignAnimationPose(output+mAlignRootBoneIdx*12,mAlignMatrix);
        return true;
    }
    const float weight=static_cast<float>((static_cast<double>(current)-mStartTransTime)/mDuration);
    if (mResetBuffers[0]) mpSkel->GetStillPose(mPose[0],mask);
    if (mResetBuffers[1]) mpSkel->GetStillPose(mPose[1],mask);
    if (!mAnim[0]->EvalSQT(static_cast<float>(static_cast<double>(current)-mTimeOffset[0]),mPose[0],mask)) return false;
    if (!mAnim[1]->EvalSQT(static_cast<float>(static_cast<double>(current)-mTimeOffset[1]),mPose[1],mask)) return false;
    for (int bone=mpSkel->GetNumBones()-1;bone>=0;--bone)
    {
        if (mask && !mask->GetBone(bone)) continue;
        if (bone==mAlignRootBoneIdx)
        {
            AlignAnimationPose(mPose[1]+bone*12,mAlignMatrix);
            const int translation=mAlignRootBoneIdx+8;
            BlendAnimationTranslation(weight,mPose[0]+translation,mPose[1]+translation,output+translation);
        }
        FastQuatBlendF4(weight,mPose[0]+bone*12+4,mPose[1]+bone*12+4,output+bone*12+4);
    }
    if (mAlignRootBoneIdx<0 && (!mask || mask->GetBone(0))) BlendAnimationTranslation(weight,mPose[0]+8,mPose[1]+8,output+8);
    return true;
}
void FnPoseBlender::Eval(float previous,float current,float* output)
{
    if (current<=mStartTransTime)
    {
        mAnim[0]->Eval(static_cast<float>(static_cast<double>(previous)-mTimeOffset[0]),static_cast<float>(static_cast<double>(current)-mTimeOffset[0]),output);return;
    }
    if (current>=mEndTransTime)
    {
        mAnim[1]->Eval(static_cast<float>(static_cast<double>(previous)-mTimeOffset[1]),static_cast<float>(static_cast<double>(current)-mTimeOffset[1]),output);
        if (mAlignRootBoneIdx>=0) AlignAnimationPose(output+mAlignRootBoneIdx*12,mAlignMatrix);
        return;
    }
    const float weight=static_cast<float>((static_cast<double>(current)-mStartTransTime)/mDuration);
    if (mResetBuffers[0]) mpSkel->GetStillPose(mPose[0],0);
    if (mResetBuffers[1]) mpSkel->GetStillPose(mPose[1],0);
    mAnim[0]->Eval(static_cast<float>(static_cast<double>(previous)-mTimeOffset[0]),static_cast<float>(static_cast<double>(current)-mTimeOffset[0]),mPose[0]);
    mAnim[1]->Eval(static_cast<float>(static_cast<double>(previous)-mTimeOffset[1]),static_cast<float>(static_cast<double>(current)-mTimeOffset[1]),mPose[1]);
    for (int bone=mpSkel->GetNumBones()-1;bone>=0;--bone)
    {
        if (bone==mAlignRootBoneIdx)
        {
            AlignAnimationPose(mPose[1]+bone*12,mAlignMatrix);
            const int translation=mAlignRootBoneIdx+8;
            BlendAnimationTranslation(weight,mPose[0]+translation,mPose[1]+translation,output+translation);
        }
        FastQuatBlendF4(weight,mPose[0]+bone*12+4,mPose[1]+bone*12+4,output+bone*12+4);
    }
    if (mAlignRootBoneIdx<0) BlendAnimationTranslation(weight,mPose[0]+8,mPose[1]+8,output+8);
}
}

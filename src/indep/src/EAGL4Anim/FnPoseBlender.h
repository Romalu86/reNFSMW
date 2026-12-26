#pragma once
namespace AnimationRuntime { struct Bindings; }
#include "FnAnim.h"
#include "Skeleton.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace EAGL4Anim {
class FnPoseBlender : public FnAnim {
    friend struct AnimationRuntime::Bindings;
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    FnPoseBlender();
    virtual ~FnPoseBlender();
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    void Init(Skeleton* skel,float* poseBuffer0,float* poseBuffer1);
    float GetTimeOffset(int i) const;
    FnAnim* GetAnim(int i);
    float GetStartTransTime() const;
    float GetTransDuration() const;
    float GetEndTransTime() const;
    void SetResetBuffers(int i,bool state);
    bool GetResetBuffers(int i) const;
    static void BlendQ(int numBones,float w,const float* d0,const float* d1,float* out,const BoneMask* mask);
    static void BlendQ(int firstBone,int lastBone,float w,const float* pose0,const float* pose1,float* result);
    static void Blend(int numBones,float w,const float* d0,const float* d1,float* out,const BoneMask* mask);
    static void Blend(int firstBone,int lastBone,float w,const float* pose0,const float* pose1,float* result);
    static void BlendAll(int numBones,float w,const float* pose0,const float* pose1,float* result);
    static void BlendQ(int numBones,float w,const float* pose0,const BoneMask& mask0,const float* pose1,const BoneMask& mask1,float* result);
    static void Blend(int numBones,float w,const float* pose0,const BoneMask& mask0,const float* pose1,const BoneMask& mask1,float* result);
    void Set(FnAnim* anim0,float timeOffset0,FnAnim* anim1,float timeOffset1,int alignRootBoneIdx,float previousTime,float startTransTime,float duration);
    void Set(FnAnim* anim0,float timeOffset0,FnAnim* anim1,float timeOffset1,EAGL4::Transform& alignMat,int alignRootBoneIdx,float startTransTime,float duration);
    void Set(FnAnim* anim0,float timeOffset0,FnAnim* anim1,float timeOffset1,float startTransTime,float duration);
    virtual bool EvalSQT(float currentTime,float* sqtBuffer,const BoneMask* boneMask);
    virtual void Eval(float previousTime,float currentTime,float* outputPose);
    static void XZProjectAlign(const EAGL4::Transform& from,const EAGL4::Transform& second,EAGL4::Transform& alignMat);
private:
    static void GetMaxXZProjectAxis(const EAGL4::Transform& mat,UMath::Vector4& axis,int& whichAxis);
    static void XZProjectAxis(const EAGL4::Transform& mat,UMath::Vector4& axis,int whichAxis);
    void LinearBlendF3(float w,bool anim0,float* pose0,bool anim1,float* pose1,float* out);
    void QuatBlendF4(float w,bool anim0,float* pose0,bool anim1,float* pose1,float* out);
    Skeleton* mpSkel;
    float* mPose[2];
    FnAnim* mAnim[2];
    float mTimeOffset[2];
    int mAlignRootBoneIdx;
    __declspec(align(16)) EAGL4::Transform mAlignMatrix;
    float mStartTransTime;
    float mDuration;
    float mEndTransTime;
    bool mResetBuffers[2];
};
}

namespace EAGL4Anim {
inline FnPoseBlender::FnPoseBlender() : mpSkel(0),mAlignRootBoneIdx(-1)
{
    mPose[1]=0; mPose[0]=0;
    mResetBuffers[1]=false; mResetBuffers[0]=false;
    mType=AnimTypeId::ANIM_POSEBLENDER;
}
inline FnPoseBlender::~FnPoseBlender() {}
inline void FnPoseBlender::GetMaxXZProjectAxis(const EAGL4::Transform& mat,UMath::Vector4& axis,int& whichAxis)
{
    UMath::Vector4 xAxis={mat.m.v0.x,0.0f,mat.m.v0.z,1.0f};
    UMath::Vector4 yAxis={mat.m.v1.x,0.0f,mat.m.v1.z,1.0f};
    UMath::Vector4 zAxis={mat.m.v2.x,0.0f,mat.m.v2.z,1.0f};
    float x2=xAxis.x*xAxis.x+xAxis.z*xAxis.z;
    float y2=yAxis.x*yAxis.x+yAxis.z*yAxis.z;
    float z2=zAxis.x*zAxis.x+zAxis.z*zAxis.z;
    if(x2>=y2 && x2>=z2) {
        whichAxis=0;
        axis.x=xAxis.x; axis.y=0.0f; axis.z=xAxis.z; axis.w=1.0f;
    } else if(y2>=x2 && y2>=z2) {
        whichAxis=1;
        axis.x=yAxis.x; axis.z=yAxis.z; axis.y=0.0f; axis.w=1.0f;
    } else {
        whichAxis=2;
        axis.x=zAxis.x; axis.z=zAxis.z; axis.y=0.0f; axis.w=1.0f;
    }
}
inline void FnPoseBlender::XZProjectAxis(const EAGL4::Transform& mat,UMath::Vector4& axis,int whichAxis)
{
    switch(whichAxis) {
    case 0: axis.x=mat.m.v0.x; axis.y=0.0f; axis.z=mat.m.v0.z; axis.w=1.0f; break;
    case 1: axis.x=mat.m.v1.x; axis.y=0.0f; axis.z=mat.m.v1.z; axis.w=1.0f; break;
    case 2: axis.x=mat.m.v2.x; axis.y=0.0f; axis.z=mat.m.v2.z; axis.w=1.0f; break;
    }
}
}

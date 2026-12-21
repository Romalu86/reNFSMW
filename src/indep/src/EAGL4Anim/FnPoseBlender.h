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
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    FnPoseBlender();
    virtual ~FnPoseBlender();
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    void Init(Skeleton*,float*,float*);
    float GetTimeOffset(int) const;
    FnAnim* GetAnim(int);
    float GetStartTransTime() const;
    float GetTransDuration() const;
    float GetEndTransTime() const;
    void SetResetBuffers(int,bool);
    bool GetResetBuffers(int) const;
    static void BlendQ(int,float,const float*,const float*,float*,const BoneMask*);
    static void BlendQ(int,int,float,const float*,const float*,float*);
    static void Blend(int,float,const float*,const float*,float*,const BoneMask*);
    static void Blend(int,int,float,const float*,const float*,float*);
    static void BlendAll(int,float,const float*,const float*,float*);
    static void BlendQ(int,float,const float*,const BoneMask&,const float*,const BoneMask&,float*);
    static void Blend(int,float,const float*,const BoneMask&,const float*,const BoneMask&,float*);
    void Set(FnAnim*,float,FnAnim*,float,int,float,float,float);
    void Set(FnAnim*,float,FnAnim*,float,EAGL4::Transform&,int,float,float);
    void Set(FnAnim*,float,FnAnim*,float,float,float);
    virtual bool EvalSQT(float,float*,const BoneMask*);
    virtual void Eval(float,float,float*);
    static void XZProjectAlign(const EAGL4::Transform&,const EAGL4::Transform&,EAGL4::Transform&);
private:
    static void GetMaxXZProjectAxis(const EAGL4::Transform&,UMath::Vector4&,int&);
    static void XZProjectAxis(const EAGL4::Transform&,UMath::Vector4&,int);
    void LinearBlendF3(float,bool,float*,bool,float*,float*);
    void QuatBlendF4(float,bool,float*,bool,float*,float*);
    Skeleton* mpSkel;
    float* mPose[2];
    FnAnim* mAnim[2];
    float mTimeOffset[2];
    int mAlignRootBoneIdx;
    __declspec(align(16)) EAGL4::Transform mAlignMatrix; // Native+30, no fabricated padding field.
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

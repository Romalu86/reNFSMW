#include <cstring>
#include "../eagl4anim/FnStatelessF3.h"
#include "../eagl4anim/StatelessF3.h"
namespace EAGL4Anim {
FnStatelessF3::FnStatelessF3() { mType=AnimTypeId::ANIM_STATELESSF3; }
FnStatelessF3::~FnStatelessF3() {}
void FnStatelessF3::SetAnimMemoryMap(AnimMemoryMap* anim) { mpAnim=anim; }
bool FnStatelessF3::GetLength(float& timeLength) const
{
    const StatelessF3* statelessF3=static_cast<const StatelessF3*>(mpAnim);
    timeLength=static_cast<float>(statelessF3->GetNumFrames());
    return true;
}
void FnStatelessF3::Eval(float,float currTime,float* sqt) { EvalSQT(currTime,sqt,0); }
void FnStatelessF3::UseFPS(bool u)
{
    mUseFPS=u;
    if(!mFPS && u) GetAttribute(AttributeId::ID_FPS,mFPS);
}
unsigned char FnStatelessF3::GetFPS() const
{
    if(!mFPS) GetAttribute(AttributeId::ID_FPS,const_cast<unsigned char&>(mFPS));
    return mFPS;
}
const AttributeBlock* FnStatelessF3::GetAttributes() const
{
    return static_cast<const StatelessF3*>(mpAnim)->GetAttributeBlock();
}
}

namespace EAGL4Anim {
// Native resource patch changes only the primary vptr. Obtain the actual
// host vtable from the complete existing typed constructor, retaining all
// resource-backed fields. These temporary constructors have no external effect.
void FnStatelessF3::PatchVtbl(FnStatelessF3* target)
{
    FnStatelessF3 prototype;
    std::memcpy(target,&prototype,sizeof(void*));
}
}

// Complete native animation evaluation providers
#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;


#include "BoneMask.h"
namespace EAGL4Anim {
bool FnStatelessF3::EvalSQT(float current,float* output,const BoneMask* mask)
{
    if(mUseFPS) current=static_cast<float>(static_cast<double>(current)*mFPS);
    StatelessF3* animation=static_cast<StatelessF3*>(mpAnim);
    const AnimationKeyInterval interval=FindStatelessKeyInterval(current,animation->mNumKeys,animation->mTimes,mPrevKey);
    return EvalSQTfast(current,output,mask,interval.interpolate,interval.key,interval.fraction);
}
bool FnStatelessF3::EvalSQTfast(float current,float* output,const BoneMask* mask,bool interpolate,int key,float fraction)
{
    mPrevKey=static_cast<unsigned short>(key);
    if(!mask)
    {
    StatelessF3* animation=static_cast<StatelessF3*>(mpAnim);
    const unsigned short* dofIndices=animation->mDofIdxs;
    const int numBones=animation->mNumBones;
    const StatelessF3::DofInfo* info=animation->GetDofInfo();
    short* data=animation->GetData();
    const short* first=animation->GetFrameData(data,key);
    if(interpolate)
    {
        const short* second=animation->GetFrameData(data,key+1);
        for(int bone=0;bone<numBones;++bone)
        {
            UMath::Vector3 a,b;
            animation->UnQuantize(info[bone],first,a);
            animation->UnQuantize(info[bone],second,b);
            first+=3;
            second+=3;
            const int dof=dofIndices[bone];
            output[dof]=(b.x-a.x)*fraction+a.x;
            output[dof+1]=(b.y-a.y)*fraction+a.y;
            output[dof+2]=(b.z-a.z)*fraction+a.z;
        }
    }
    else
    {
        for(int bone=0;bone<numBones;++bone)
        {
            const int dof=dofIndices[bone];
            animation->UnQuantize(info[bone],first,*reinterpret_cast<UMath::Vector3*>(output+dof));
            first+=3;
        }
    }
    if(animation->mNumConstBones>0)
    {
        const float* constants=animation->GetConstData(data);
        const unsigned short* indices=animation->GetConstBoneIdx();
        for(int bone=0;bone<animation->mNumConstBones;++bone)
        {
            const unsigned int dof=indices[bone];
            output[dof]=constants[bone*3];
            output[dof+1]=constants[bone*3+1];
            output[dof+2]=constants[bone*3+2];
        }
    }
    return true;
    }
    else return EvalSQTMask(current,output,mask,interpolate,key,fraction);
}
bool FnStatelessF3::EvalSQTMask(float,float* output,const BoneMask* mask,bool interpolate,int key,float fraction)
{
    if(mask!=mBoneMask) mBoneMask=mask;
    StatelessF3* animation=static_cast<StatelessF3*>(mpAnim);
    const unsigned short* dofIndices=animation->mDofIdxs;
    const int numBones=animation->mNumBones;
    const StatelessF3::DofInfo* info=animation->GetDofInfo();
    short* data=animation->GetData();
    const short* first=animation->GetFrameData(data,key);
    unsigned char boneIndices[120];
    for(int bone=0;bone<animation->mNumBones;++bone)
        boneIndices[bone]=static_cast<unsigned char>(static_cast<unsigned int>(dofIndices[bone])/12u);
    if(interpolate)
    {
        const short* second=animation->GetFrameData(data,key+1);
        for(int bone=0;bone<numBones;++bone)
        {
            if(mask->GetBone(boneIndices[bone]))
            {
                UMath::Vector3 a,b;
                animation->UnQuantize(info[bone],first,a);
                animation->UnQuantize(info[bone],second,b);
                first+=3;
                second+=3;
                const int dof=dofIndices[bone];
                output[dof]=(b.x-a.x)*fraction+a.x;
                output[dof+1]=(b.y-a.y)*fraction+a.y;
                output[dof+2]=(b.z-a.z)*fraction+a.z;
            }
        }
    }
    else
    {
        for(int bone=0;bone<numBones;++bone)
        {
            if(mask->GetBone(boneIndices[bone]))
            {
                const int dof=dofIndices[bone];
                animation->UnQuantize(info[bone],first,*reinterpret_cast<UMath::Vector3*>(output+dof));
                first+=3;
            }
        }
    }
    if(animation->mNumConstBones>0)
    {
        const float* constants=animation->GetConstData(data);
        const unsigned short* indices=animation->GetConstBoneIdx();
        for(int bone=0;bone<animation->mNumConstBones;++bone)
        {
            if(mask->GetBone(boneIndices[bone]))
            {
                const unsigned int dof=indices[bone];
                output[dof]=constants[bone*3];
                output[dof+1]=constants[bone*3+1];
                output[dof+2]=constants[bone*3+2];
            }
        }
    }
    return true;
}
}

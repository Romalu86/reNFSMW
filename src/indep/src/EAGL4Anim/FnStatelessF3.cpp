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
void FnStatelessF3::Eval(float previousTime,float currTime,float* sqt) { EvalSQT(currTime,sqt,0); }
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

void FnStatelessF3::PatchVtbl(FnStatelessF3* target)
{
    FnStatelessF3 prototype;
    std::memcpy(target,&prototype,sizeof(void*));
}
}

#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;

#include "BoneMask.h"
namespace EAGL4Anim {
bool FnStatelessF3::EvalSQT(float currTime,float* sqt,const BoneMask* boneMask)
{
    if(mUseFPS) currTime=static_cast<float>(static_cast<double>(currTime)*mFPS);
    StatelessF3* animation=static_cast<StatelessF3*>(mpAnim);
    const AnimationKeyInterval interval=FindStatelessKeyInterval(currTime,animation->mNumKeys,animation->mTimes,mPrevKey);
    return EvalSQTfast(currTime,sqt,boneMask,interval.interpolate,interval.key,interval.fraction);
}
bool FnStatelessF3::EvalSQTfast(float currTime,float* sqt,const BoneMask* boneMask,bool slerpReqd,int floorKey,float fraction)
{
    mPrevKey=static_cast<unsigned short>(floorKey);
    if(!boneMask)
    {
    StatelessF3* animation=static_cast<StatelessF3*>(mpAnim);
    const unsigned short* dofIndices=animation->mDofIdxs;
    const int numBones=animation->mNumBones;
    const StatelessF3::DofInfo* info=animation->GetDofInfo();
    short* data=animation->GetData();
    const short* first=animation->GetFrameData(data,floorKey);
    if(slerpReqd)
    {
        const short* second=animation->GetFrameData(data,floorKey+1);
        for(int bone=0;bone<numBones;++bone)
        {
            UMath::Vector3 a,b;
            animation->UnQuantize(info[bone],first,a);
            animation->UnQuantize(info[bone],second,b);
            first+=3;
            second+=3;
            const int dof=dofIndices[bone];
            sqt[dof]=(b.x-a.x)*fraction+a.x;
            sqt[dof+1]=(b.y-a.y)*fraction+a.y;
            sqt[dof+2]=(b.z-a.z)*fraction+a.z;
        }
    }
    else
    {
        for(int bone=0;bone<numBones;++bone)
        {
            const int dof=dofIndices[bone];
            animation->UnQuantize(info[bone],first,*reinterpret_cast<UMath::Vector3*>(sqt+dof));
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
            sqt[dof]=constants[bone*3];
            sqt[dof+1]=constants[bone*3+1];
            sqt[dof+2]=constants[bone*3+2];
        }
    }
    return true;
    }
    else return EvalSQTMask(currTime,sqt,boneMask,slerpReqd,floorKey,fraction);
}
bool FnStatelessF3::EvalSQTMask(float currTime,float* sqt,const BoneMask* boneMask,bool slerpReqd,int floorKey,float fraction)
{
    if(boneMask!=mBoneMask) mBoneMask=boneMask;
    StatelessF3* animation=static_cast<StatelessF3*>(mpAnim);
    const unsigned short* dofIndices=animation->mDofIdxs;
    const int numBones=animation->mNumBones;
    const StatelessF3::DofInfo* info=animation->GetDofInfo();
    short* data=animation->GetData();
    const short* first=animation->GetFrameData(data,floorKey);
    unsigned char boneIndices[120];
    for(int bone=0;bone<animation->mNumBones;++bone)
        boneIndices[bone]=static_cast<unsigned char>(static_cast<unsigned int>(dofIndices[bone])/12u);
    if(slerpReqd)
    {
        const short* second=animation->GetFrameData(data,floorKey+1);
        for(int bone=0;bone<numBones;++bone)
        {
            if(boneMask->GetBone(boneIndices[bone]))
            {
                UMath::Vector3 a,b;
                animation->UnQuantize(info[bone],first,a);
                animation->UnQuantize(info[bone],second,b);
                first+=3;
                second+=3;
                const int dof=dofIndices[bone];
                sqt[dof]=(b.x-a.x)*fraction+a.x;
                sqt[dof+1]=(b.y-a.y)*fraction+a.y;
                sqt[dof+2]=(b.z-a.z)*fraction+a.z;
            }
        }
    }
    else
    {
        for(int bone=0;bone<numBones;++bone)
        {
            if(boneMask->GetBone(boneIndices[bone]))
            {
                const int dof=dofIndices[bone];
                animation->UnQuantize(info[bone],first,*reinterpret_cast<UMath::Vector3*>(sqt+dof));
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
            if(boneMask->GetBone(boneIndices[bone]))
            {
                const unsigned int dof=indices[bone];
                sqt[dof]=constants[bone*3];
                sqt[dof+1]=constants[bone*3+1];
                sqt[dof+2]=constants[bone*3+2];
            }
        }
    }
    return true;
}
}

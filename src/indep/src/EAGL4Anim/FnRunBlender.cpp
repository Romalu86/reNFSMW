#include "../eagl4anim/FnRunBlender.h"
#include "../eagl4anim/AnimUtil.h"
#include "../eagl4anim/MemoryPoolManager.h"
#include "../eagl4anim/ScratchBuffer.h"
#include <cmath>
#include <cstring>
namespace EAGL4Anim {
FnRunBlender::FnRunBlender() : mAnims(0),mPhases(0),mVels(0),mWeight(0.0f),mNumAnims(0),mIdx(-100),mFreq(1.0f),mPrevTime(0.0f),mOffset(0.0f),mCycleIdx(-100),mInit(false),mSpeed(0)
{
    mFnAnims[0]=0; mFnAnims[1]=0;
    mFnVelAnims[0]=0; mFnVelAnims[1]=0;
    mType=AnimTypeId::ANIM_RUNBLENDER;
}
FnRunBlender::~FnRunBlender()
{
    if(mFnAnims[0]) MemoryPoolManager::DeleteFnAnim(mFnAnims[0]);
    if(mFnAnims[1]) MemoryPoolManager::DeleteFnAnim(mFnAnims[1]);
    if(mFnVelAnims[0]) MemoryPoolManager::DeleteFnAnim(mFnVelAnims[0]);
    if(mFnVelAnims[1]) MemoryPoolManager::DeleteFnAnim(mFnVelAnims[1]);
    if(mNumAnims) ScratchBuffer::GetScratchBuffer(0).FreeBuffer();
    if(mAnims) MemoryPoolManager::DeleteBlock(mAnims);
    if(mPhases) MemoryPoolManager::DeleteBlock(mPhases);
    if(mVels) MemoryPoolManager::DeleteBlock(mVels);
    if(mSpeed) MemoryPoolManager::DeleteBlock(mSpeed);
}
void FnRunBlender::Eval(float previousTime ,float currTime,float* pose) { EvalSQT(currTime,pose,0); }
bool FnRunBlender::EvalPhase(float,PhaseValue&) { return false; }
float FnRunBlender::GetFrequency() const { return mFreq; }
float FnRunBlender::CycleTime(float t,float startTime,float endTime) const
{
    float len=static_cast<float>(endTime)-startTime;
    if(t<startTime) {
        float tmp=static_cast<float>(startTime)-t;
        int n=static_cast<int>(tmp/len);
        return static_cast<float>(endTime-(tmp-n*len));
    }
    if(t>=endTime) {
        float tmp=static_cast<float>(t)-endTime;
        int n=static_cast<int>(tmp/len);
        return static_cast<float>((tmp-n*len)+startTime);
    }
    return t;
}
int FnRunBlender::ComputeCycleIdx(float t,float startTime,float endTime) const
{
    long double len=static_cast<long double>(endTime)-startTime;
    if(t<startTime) return static_cast<int>((static_cast<long double>(startTime)-t)/len);
    if(t>=endTime) return static_cast<int>((static_cast<long double>(t)-endTime)/len)+1;
    return 0;
}
void FnRunBlender::ComputeAlignQ(float* v1,float* v2,UMath::Vector4& q) const
{
    float vx=v1[0], vy=v1[1], ux=v2[0], uy=v2[1];
    float dot=static_cast<float>(vy)*uy+static_cast<float>(vx)*ux;
    q.x=0.0f; q.z=0.0f;
    float l0=std::sqrt(static_cast<float>(vx)*vx+static_cast<float>(vy)*vy);
    float l1=std::sqrt(static_cast<float>(ux)*ux+static_cast<float>(uy)*uy);
    float c2=(dot/(l0*l1)+1.0f)*0.5f;
    float c=static_cast<float>(std::sqrt(1.0f-c2));
    q.y=c;
    q.w=static_cast<float>(std::sqrt(c2));
    if(static_cast<float>(v1[0])*v2[1]-static_cast<float>(v1[1])*v2[0]>0.0f) q.y=c*-1.0f;
}
bool FnRunBlender::BlendVel(float t0,float t1,float* vel) const
{
    float v0[2],v1[2];
    if(!mFnVelAnims[0]->EvalVel2D(t0,v0)) return false;
    if(mWeight!=0.0f) {
        if(!mFnVelAnims[1]->EvalVel2D(t1,v1)) return false;
        const float w=1.0f-mWeight;
        vel[0]=v1[0]*mWeight+v0[0]*w;
        vel[1]=v1[1]*mWeight+v0[1]*w;
        float len=std::sqrt(vel[0]*vel[0]+vel[1]*vel[1]);
        if(len!=0.0f) {
            len=(std::sqrt(v0[1]*v0[1]+v0[0]*v0[0])*w
                +std::sqrt(v1[1]*v1[1]+v1[0]*v1[0])*mWeight)/len;
            vel[0]*=len;
            vel[1]*=len;
        }
    } else {
        vel[0]=v0[0];vel[1]=v0[1];
    }
    return true;
}
void FnRunBlender::SetAnims(Skeleton* s,int numAnims,const AnimMemoryMap** anims,const AnimMemoryMap** phases,const AnimMemoryMap** vels)
{
    mSkeleton=s;
    ScratchBuffer::GetScratchBuffer(0).AllocateBuffer(static_cast<unsigned int>(s->GetNumBones())*48u);
    mNumAnims=numAnims;
    unsigned int bytes=static_cast<unsigned int>(numAnims)*4u;
    mAnims=static_cast<const AnimMemoryMap**>(MemoryPoolManager::NewBlock(bytes));
    mPhases=static_cast<const PhaseChan**>(MemoryPoolManager::NewBlock(bytes));
    for(int i=0;i<mNumAnims;++i) {
        mAnims[i]=anims[i];
        FnAnim* fnA=MemoryPoolManager::NewFnAnim(const_cast<AnimMemoryMap*>(phases[i]));
        mPhases[i]=fnA->GetPhaseChan();
        MemoryPoolManager::DeleteFnAnim(fnA);
    }
    if(vels) {
        mVels=static_cast<const AnimMemoryMap**>(MemoryPoolManager::NewBlock(bytes));
        std::memcpy(mVels,vels,bytes);
        mSpeed=static_cast<float*>(MemoryPoolManager::NewBlock(bytes));
        for(int i=0;i<mNumAnims;++i) {
            FnAnim* fnAnim=MemoryPoolManager::NewFnAnim(const_cast<AnimMemoryMap*>(vels[i]));
            float v[2];
            fnAnim->EvalVel2D(0.0f,v);
            mSpeed[i]=static_cast<float>(std::sqrt(static_cast<long double>(v[1])*v[1]+static_cast<long double>(v[0])*v[0]));
            MemoryPoolManager::DeleteFnAnim(fnAnim);
        }
    }
}
void FnRunBlender::SetSpeed(float s)
{
    if(s<=mSpeed[0]) { SetWeight(0.0f); return; }
    if(s>=mSpeed[mNumAnims-1]) { SetWeight(static_cast<float>(mNumAnims-1)); return; }
    int idx=0;
    for(int i=0;i<mNumAnims;++i) if(s<=mSpeed[i]) { idx=i; break; }
    long double w=(static_cast<float>(s)-mSpeed[idx-1])/(static_cast<float>(mSpeed[idx])-mSpeed[idx-1])+(idx-1);
    SetWeight(static_cast<float>(w));
}
void FnRunBlender::GetMinMaxSpeed(float& min,float& max) const
{
    min=9999999.0f; max=-9999999.0f;
    for(int i=0;i<mNumAnims;++i) {
        if(mSpeed[i]<min) min=mSpeed[i];
        if(mSpeed[i]>max) max=mSpeed[i];
    }
}
void FnRunBlender::ComputeBeginRootQ(UMath::Vector4& q) const { ComputeRootQ(0.0f,0.0f,q); }
void FnRunBlender::ComputeEndRootQ(UMath::Vector4& q) const
{
    float t1=static_cast<float>(static_cast<int>(mPhases[mIdx+1]->mNumFrames)-1);
    float t0=static_cast<float>(static_cast<int>(mPhases[mIdx]->mNumFrames)-1);
    ComputeRootQ(t0,t1,q);
}
}

namespace EAGL4Anim {
void FnRunBlender::ComputeRootQ(float t0,float t1,UMath::Vector4& q) const
{
    float* pose=static_cast<float*>(ScratchBuffer::GetScratchBuffer(0).GetBuffer());
    if (!mFnAnims[0]->EvalSQT(t0,pose,0)) return;
    UMath::Vector4 q0;
    std::memcpy(&q0,pose+4,sizeof q0);
    if (mWeight==0.0f) { q=q0; return; }
    mSkeleton->GetStillPose(pose,0);
    if (!mFnAnims[1]->EvalSQT(t1,pose,0)) return;
    UMath::Vector4 q1;
    std::memcpy(&q1,pose+4,sizeof q1);
    FastQuatBlendF4(mWeight,&q0.x,&q1.x,&q.x);
}
}
namespace EAGL4Anim {
// PC 0049A8E0..0049AAA3; own const definition and installed +1C EvalPhase.
bool FnRunBlender::FindMatchTime(const MatchPhaseInput& input,float& time) const
{
    PhaseValue phase;
    int n=static_cast<int>(static_cast<long long>(
        ((static_cast<float>(mCycles[1])-mCycles[0])*mWeight+mCycles[0])*2.0f));
    float a=input.mAngle;
    float da=input.mDAngle;
    if(input.mSearchLength>0.0f && static_cast<float>(n)>input.mSearchLength)
        n=static_cast<int>(static_cast<long long>(input.mSearchLength))+1;
    const_cast<FnRunBlender*>(this)->EvalPhase(0.0f,phase);
    float na=phase.mAngle;
    float diffAngle=static_cast<float>(a)-phase.mAngle;
    float minAngle=static_cast<float>(diffAngle);
    if(diffAngle<0.0f) minAngle=-minAngle;
    int minIdx=0;
    for(int i=1;i<n;++i) {
        const_cast<FnRunBlender*>(this)->EvalPhase(static_cast<float>(i),phase);
        if(na<=a && a<=phase.mAngle) {
            float dAngle=static_cast<float>(phase.mAngle)-na;
            if(dAngle*da>=0.0f) {
                time=dAngle==0.0f ? static_cast<float>((i-1)+0.5f)
                    : static_cast<float>((static_cast<float>(a)-na)/dAngle+(i-1));
                return true;
            }
        }
        diffAngle=static_cast<float>(a)-phase.mAngle;
        if(diffAngle<0.0f) diffAngle=-diffAngle;
        if(diffAngle<minAngle) { minAngle=static_cast<float>(diffAngle); minIdx=i; }
        na=phase.mAngle;
    }
    time=static_cast<float>(minIdx);
    return true;
}

// PC 0049A540..0049A7EC. Existing original MemoryPoolManager definitions
// also bind the out-of-line DeleteFnAnim instance at00445300 (zero new credit).
void FnRunBlender::SetWeight(float w)
{
    int i=static_cast<int>(static_cast<long long>(w));
    if(i<0) i=0;
    if(i>=mNumAnims-1) i=mNumAnims-2;
    w=static_cast<float>(static_cast<float>(w)-i);
    mWeight=w;
    if(i!=mIdx) {
        if(i==mIdx+1) {
            MemoryPoolManager::DeleteFnAnim(mFnAnims[0]);
            mFnAnims[0]=mFnAnims[1];
            mFnAnims[1]=MemoryPoolManager::NewFnAnim(const_cast<AnimMemoryMap*>(mAnims[i+1]));
        } else if(i==mIdx-1) {
            MemoryPoolManager::DeleteFnAnim(mFnAnims[1]);
            mFnAnims[1]=mFnAnims[0];
            mFnAnims[0]=MemoryPoolManager::NewFnAnim(const_cast<AnimMemoryMap*>(mAnims[i]));
        } else {
            if(mFnAnims[0]) MemoryPoolManager::DeleteFnAnim(mFnAnims[0]);
            if(mFnAnims[1]) MemoryPoolManager::DeleteFnAnim(mFnAnims[1]);
            mFnAnims[0]=MemoryPoolManager::NewFnAnim(const_cast<AnimMemoryMap*>(mAnims[i]));
            mFnAnims[1]=MemoryPoolManager::NewFnAnim(const_cast<AnimMemoryMap*>(mAnims[i+1]));
        }
        if(mVels) {
            if(i==mIdx+1) {
                MemoryPoolManager::DeleteFnAnim(mFnVelAnims[0]);
                mFnVelAnims[0]=mFnVelAnims[1];
                mFnVelAnims[1]=MemoryPoolManager::NewFnAnim(const_cast<AnimMemoryMap*>(mVels[i+1]));
            } else if(i==mIdx-1) {
                MemoryPoolManager::DeleteFnAnim(mFnVelAnims[1]);
                mFnVelAnims[1]=mFnVelAnims[0];
                mFnVelAnims[0]=MemoryPoolManager::NewFnAnim(const_cast<AnimMemoryMap*>(mVels[i]));
            } else {
                if(mFnVelAnims[0]) MemoryPoolManager::DeleteFnAnim(mFnVelAnims[0]);
                if(mFnVelAnims[1]) MemoryPoolManager::DeleteFnAnim(mFnVelAnims[1]);
                mFnVelAnims[0]=MemoryPoolManager::NewFnAnim(const_cast<AnimMemoryMap*>(mVels[i]));
                mFnVelAnims[1]=MemoryPoolManager::NewFnAnim(const_cast<AnimMemoryMap*>(mVels[i+1]));
            }
        }
        mAlignFrame[0]=static_cast<float>(mPhases[i]->mStartTime+
            (mPhases[i]->StartWithRight()?0:static_cast<int>(mPhases[i]->mCycles[0])));
        mAlignFrame[1]=static_cast<float>(mPhases[i+1]->mStartTime);
        if(!mPhases[i+1]->StartWithRight())
            mAlignFrame[1]=static_cast<float>(static_cast<float>(mAlignFrame[1])+mPhases[i+1]->mCycles[0]);
        mIdx=i;
        mCycles[0]=static_cast<float>((mPhases[i]->mCycles[0]+mPhases[i]->mCycles[1])*0.5f);
        mCycles[1]=static_cast<float>((mPhases[i+1]->mCycles[0]+mPhases[i+1]->mCycles[1])*0.5f);
    }
    float prevFreq=mFreq;
    float f=(1.0f-mWeight)/mCycles[0]+static_cast<float>(mWeight)/mCycles[1];
    mFreq=static_cast<float>(f);
    mOffset=static_cast<float>((static_cast<float>(mPrevTime)+mOffset)/f*prevFreq-mPrevTime);
}

// PC004AA310..004AA417. AlignCycleBeginEnd/AlignVel remain their independently
// bound original declarations: their unresolved math implementations earn0.
bool FnRunBlender::EvalVel2D(float currTime,float* vel)
{
    mPrevTime=currTime;
    if (mVels) {
        if(!mFnVelAnims[0]) SetWeight(0.0f);
        currTime=static_cast<float>(static_cast<float>(currTime)+mOffset);
        float t0=static_cast<float>(static_cast<float>(mCycles[0])*mFreq*currTime+mAlignFrame[0]);
        int cIdx=ComputeCycleIdx(t0,0.0f,static_cast<float>(static_cast<int>(mPhases[mIdx]->mNumFrames)-1));
        t0=CycleTime(t0,0.0f,static_cast<float>(static_cast<int>(mPhases[mIdx]->mNumFrames)-1));
        float t1=CycleTime(static_cast<float>(static_cast<float>(mCycles[1])*mFreq*currTime+mAlignFrame[1]),
            0.0f,static_cast<float>(static_cast<int>(mPhases[mIdx+1]->mNumFrames)-1));
        if(!BlendVel(t0,t1,vel)) return false;
        AlignCycleBeginEnd(cIdx);
        AlignVel(vel);
        return true;
    }
    return false;
}
}

// Complete native animation evaluation providers
#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;


#include "FnPoseBlender.h"
#include "../../bware/inc/bMath.hpp"
namespace EAGL4Anim {
bool FnRunBlender::BlendFacing(float firstTime,float secondTime,float* facing) const
{
    float* pose=static_cast<float*>(ScratchBuffer::GetScratchBuffer(0).GetBuffer());
    if(!mFnAnims[0]->EvalSQT(firstTime,pose,0)) return false;
    UMath::Vector4 rotation={pose[4],pose[5],pose[6],pose[7]};
    if(mWeight!=0.0f) {
        mSkeleton->GetStillPose(pose,0);
        if(!mFnAnims[1]->EvalSQT(secondTime,pose,0)) return false;
        const UMath::Vector4 second={pose[4],pose[5],pose[6],pose[7]};
        FastQuatBlendF4(mWeight,&rotation.x,&second.x,&rotation.x);
    }
    const bQuaternion quaternion={rotation.x,rotation.y,rotation.z,rotation.w};
    const bVector4 axis={0,1,0,1};bVector4 direction;
    PcRotatePoint4ByQuaternion(&quaternion,&axis,&direction);
    facing[0]=direction.x;facing[1]=direction.z;return true;
}
void FnRunBlender::AlignVel(float* velocity) const
{
    const bQuaternion quaternion={mAlignQ.x,mAlignQ.y,mAlignQ.z,mAlignQ.w};
    const bVector4 source={velocity[0],0,velocity[1],1};bVector4 target;
    PcRotatePoint4ByQuaternion(&quaternion,&source,&target);
    velocity[0]=target.x;velocity[1]=target.z;
}
void FnRunBlender::AlignCycleBeginEnd(int cycle)
{
    if(!mInit) {mCycleIdx=-1;mAlignQ.x=0.0f;mAlignQ.y=0.0f;mAlignQ.z=0.0f;mAlignQ.w=1.0f;mInit=true;return;}
    if(mCycleIdx==cycle) return;
    float begin[2],end[2];
    if(!BlendFacing(0,0,begin)) return;
    if(!BlendFacing(static_cast<float>(mPhases[mIdx]->mNumFrames-1),static_cast<float>(mPhases[mIdx+1]->mNumFrames-1),end)) return;
    UMath::Vector4 delta,combined;ComputeAlignQ(begin,end,delta);
    if(mCycleIdx-1==cycle) delta.w=-delta.w;
    PcMultiplyUMathQuaternionsReversedSequential(mAlignQ,delta,combined);
    mAlignQ=combined;mCycleIdx=cycle;
}
bool FnRunBlender::EvalSQT(float current,float* output,const BoneMask*)
{
    mPrevTime=current;
    if(!mFnAnims[0]) SetWeight(0.0f);
    current=static_cast<float>(static_cast<double>(current)+mOffset);
    const float end0=static_cast<float>(mPhases[mIdx]->mNumFrames-1),end1=static_cast<float>(mPhases[mIdx+1]->mNumFrames-1);
    const float unwrapped=static_cast<float>(static_cast<double>(mCycles[0])*mFreq*current+mAlignFrame[0]);
    const int cycle=ComputeCycleIdx(unwrapped,0,end0);
    const float first=CycleTime(unwrapped,0,end0);
    const float second=CycleTime(static_cast<float>(static_cast<double>(mCycles[1])*mFreq*current+mAlignFrame[1]),0,end1);
    mSkeleton->GetStillPose(output,0);
    if(!mFnAnims[0]->EvalSQT(first,output,0)) return false;
    if(mWeight!=0.0f) {
        float* scratch=static_cast<float*>(ScratchBuffer::GetScratchBuffer(0).GetBuffer());
        mSkeleton->GetStillPose(scratch,0);
        if(!mFnAnims[1]->EvalSQT(second,scratch,0)) return false;
        FnPoseBlender::Blend(mSkeleton->GetNumBones(),mWeight,output,scratch,output,0);
    }
    AlignCycleBeginEnd(cycle);
    const UMath::Vector4 root={output[4],output[5],output[6],output[7]};UMath::Vector4 aligned;
    PcMultiplyUMathQuaternionsReversedSequential(root,mAlignQ,aligned);
    output[4]=aligned.x;output[5]=aligned.y;output[6]=aligned.z;output[7]=aligned.w;
    return true;
}
}

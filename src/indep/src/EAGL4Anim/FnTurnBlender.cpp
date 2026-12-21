#include "../eagl4anim/FnTurnBlender.h"
#include "../eagl4anim/MemoryPoolManager.h"
#include "../eagl4anim/ScratchBuffer.h"
#include "../eagl4anim/FnRunBlender.h"
#include <cmath>
#include <cstring>
namespace EAGL4Anim {
FnTurnBlender::FnTurnBlender() : mAnims(0),mWeight(0.0f),mNumAnims(0),mIdx(-100),mFreq(1.0f),mPrevTime(0.0f),mOffset(0.0f),mCycleIdx(-100),mInit(false)
{
    mFnAnims[0]=0; mFnAnims[1]=0;
    mType=AnimTypeId::ANIM_TURNBLENDER;
}
FnTurnBlender::~FnTurnBlender()
{
    if(mNumAnims) ScratchBuffer::GetScratchBuffer(1).FreeBuffer();
    if(mAnims) MemoryPoolManager::DeleteBlock(mAnims);
}
void FnTurnBlender::Eval(float previousTime ,float currTime,float* pose) { EvalSQT(currTime,pose,0); }
bool FnTurnBlender::EvalPhase(float,PhaseValue&) { return false; }
float FnTurnBlender::GetFrequency() const { return mFreq; }
float FnTurnBlender::CycleTime(float t,float startTime,float endTime) const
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
int FnTurnBlender::ComputeCycleIdx(float t,float startTime,float endTime) const
{
    long double len=static_cast<long double>(endTime)-startTime;
    if(t<startTime) return static_cast<int>((static_cast<long double>(startTime)-t)/len);
    if(t>=endTime) return static_cast<int>((static_cast<long double>(t)-endTime)/len)+1;
    return 0;
}
void FnTurnBlender::ComputeAlignQ(float* v1,float* v2,UMath::Vector4& q) const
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
bool FnTurnBlender::BlendVel(float t0,float t1,float* vel) const
{
    float v0[2],v1[2];
    if(!mFnAnims[0]->EvalVel2D(t0,v0)) return false;
    if(mWeight!=0.0f) {
        if(!mFnAnims[1]->EvalVel2D(t1,v1)) return false;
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
void FnTurnBlender::SetAnims(Skeleton* s,int numAnims,FnAnim** anims)
{
    mSkeleton=s;
    ScratchBuffer::GetScratchBuffer(1).AllocateBuffer(static_cast<unsigned int>(s->GetNumBones())*48u);
    mNumAnims=numAnims;
    mAnims=static_cast<FnAnim**>(MemoryPoolManager::NewBlock(static_cast<unsigned int>(numAnims)*4u));
    for(int i=0;i<mNumAnims;++i) mAnims[i]=anims[i];
}
void FnTurnBlender::SetWeight(float w)
{
    int i=static_cast<int>(w);
    if(i<0) i=0;
    if(i>=mNumAnims-1) i=mNumAnims-2;
    w=static_cast<float>(static_cast<float>(w)-i);
    mWeight=w;
    if(i!=mIdx) {
        FnAnim** anims=mAnims+i;
        if(i==mIdx+1) { mFnAnims[0]=mFnAnims[1]; mFnAnims[1]=anims[1]; }
        else if(i==mIdx-1) { mFnAnims[1]=mFnAnims[0]; mFnAnims[0]=anims[0]; }
        else { mFnAnims[0]=anims[0]; mFnAnims[1]=anims[1]; }
        mIdx=i;
        FnRunBlender* fnA=static_cast<FnRunBlender*>(anims[0]);
        mCycles[0]=static_cast<float>(1.0f/fnA->GetFrequency());
        mOffsets[0]=fnA->GetOffset();
        fnA=static_cast<FnRunBlender*>(anims[1]);
        mCycles[1]=static_cast<float>(1.0f/fnA->GetFrequency());
        mOffsets[1]=fnA->GetOffset();
    }
    float prevFreq=mFreq;
    float f=(1.0f-w)/mCycles[0]+static_cast<float>(w)/mCycles[1];
    mFreq=static_cast<float>(f);
    mOffset=static_cast<float>((static_cast<float>(mPrevTime)+mOffset)/f*prevFreq-mPrevTime);
}
void FnTurnBlender::SetSpeed(float s)
{
    FnRunBlender* fnA=static_cast<FnRunBlender*>(mFnAnims[0]);
    fnA->SetWeight(s);
    mCycles[0]=static_cast<float>(1.0L/fnA->GetFrequency());
    mOffsets[0]=fnA->GetOffset();
    fnA=static_cast<FnRunBlender*>(mFnAnims[1]);
    fnA->SetWeight(s);
    mCycles[1]=static_cast<float>(1.0L/fnA->GetFrequency());
    long double prevFreq=mFreq;
    mOffsets[1]=fnA->GetOffset();
    long double f=(1.0L-mWeight)/mCycles[0]+static_cast<float>(mWeight)/mCycles[1];
    mFreq=static_cast<float>(f);
    mOffset=static_cast<float>((static_cast<float>(mPrevTime)+mOffset)/f*prevFreq-mPrevTime);
}
}

#include <cstdio>
namespace EAGL4Anim {
// PC004AA580..004AA6D0. Native diagnostic prints and their rounding retained.
bool FnTurnBlender::EvalVel2D(float currTime,float* vel)
{
    mPrevTime=currTime;
    if(!mFnAnims[0]) SetWeight(0.0f);
    currTime=static_cast<float>(static_cast<float>(currTime)+mOffset);
    float pc_cycle_period=1.0f/mFreq;
    int cIdx=ComputeCycleIdx(currTime,0.0f,static_cast<float>(pc_cycle_period*2.0f));
    std::printf("currTime: %g  offset: %g   cycle: %g\n",static_cast<double>(currTime),
        static_cast<double>(mOffset),static_cast<double>(static_cast<float>(pc_cycle_period)));
    std::printf("offset0: %g  offset1: %g\n",static_cast<double>(mOffsets[0]),static_cast<double>(mOffsets[1]));
    std::printf("cycle0: %g  cycle1: %g\n",static_cast<double>(mCycles[0]),static_cast<double>(mCycles[1]));
    float t0=static_cast<float>(static_cast<float>(mCycles[0])*mFreq*currTime);
    float pc_turn_t1_extended=static_cast<float>(mCycles[1])*mFreq*currTime;
    float t1=static_cast<float>(pc_turn_t1_extended);
    std::printf("before offset t0: %g  t1: %g\n",static_cast<double>(t0),static_cast<double>(pc_turn_t1_extended));
    t0=static_cast<float>(static_cast<float>(CycleTime(t0,0.0f,static_cast<float>(mCycles[0]*2.0f)))-mOffsets[0]);
    t1=static_cast<float>(static_cast<float>(CycleTime(t1,0.0f,static_cast<float>(mCycles[1]*2.0f)))-mOffsets[1]);
    if(!BlendVel(t0,t1,vel)) return false;
    AlignCycleBeginEnd(cIdx);
    AlignVel(vel);
    return true;
}
}

namespace EAGL4Anim { int TurnBlendAlignmentCount=0; }

// Complete native animation evaluation providers
#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;


#include "FnPoseBlender.h"
#include "AnimUtil.h"
#include "../../bware/inc/bMath.hpp"
namespace EAGL4Anim {
bool FnTurnBlender::BlendBeginFacing(float* facing) const
{
    UMath::Vector4 first={0,0,0,1},second={0,0,0,1},rotation;
    static_cast<FnRunBlender*>(mFnAnims[0])->ComputeBeginRootQ(first);
    static_cast<FnRunBlender*>(mFnAnims[1])->ComputeBeginRootQ(second);
    FastQuatBlendF4(mWeight,&first.x,&second.x,&rotation.x);
    const bQuaternion quaternion={rotation.x,rotation.y,rotation.z,rotation.w};
    const bVector4 axis={0,1,0,1};bVector4 direction;
    PcRotatePoint4ByQuaternion(&quaternion,&axis,&direction);
    facing[0]=direction.x;facing[1]=direction.z;
    std::printf("Facing: %g %g\n",static_cast<double>(rotation.x),static_cast<double>(direction.z));
    return true;
}
bool FnTurnBlender::BlendEndFacing(float* facing) const
{
    UMath::Vector4 first={0,0,0,1},second={0,0,0,1},rotation;
    static_cast<FnRunBlender*>(mFnAnims[0])->ComputeEndRootQ(first);
    static_cast<FnRunBlender*>(mFnAnims[1])->ComputeEndRootQ(second);
    FastQuatBlendF4(mWeight,&first.x,&second.x,&rotation.x);
    const bQuaternion quaternion={rotation.x,rotation.y,rotation.z,rotation.w};
    const bVector4 axis={0,1,0,1};bVector4 direction;
    PcRotatePoint4ByQuaternion(&quaternion,&axis,&direction);
    facing[0]=direction.x;facing[1]=direction.z;
    std::printf("Facing: %g %g\n",static_cast<double>(rotation.x),static_cast<double>(direction.z));
    return true;
}
void FnTurnBlender::AlignVel(float* velocity) const
{
    const bQuaternion quaternion={mAlignQ.x,mAlignQ.y,mAlignQ.z,mAlignQ.w};
    const bVector4 source={velocity[0],0,velocity[1],1};bVector4 target;
    PcRotatePoint4ByQuaternion(&quaternion,&source,&target);
    velocity[0]=target.x;velocity[1]=target.z;
}
void FnTurnBlender::AlignCycleBeginEnd(int cycle)
{
    if(!mInit) {mCycleIdx=-1;mAlignQ.x=0.0f;mAlignQ.y=0.0f;mAlignQ.z=0.0f;mAlignQ.w=1.0f;mInit=true;return;}
    if(mCycleIdx==cycle) return;
    float begin[2],end[2];BlendBeginFacing(begin);BlendEndFacing(end);
    UMath::Vector4 delta,combined;ComputeAlignQ(begin,end,delta);
    if(mCycleIdx-1==cycle) delta.w=-delta.w;
    PcMultiplyUMathQuaternionsReversedSequential(mAlignQ,delta,combined);
    mAlignQ=combined;mCycleIdx=cycle;
    std::printf("turn align[%d] Q: %g %g %g %g\n\n",TurnBlendAlignmentCount++,static_cast<double>(mAlignQ.x),static_cast<double>(mAlignQ.y),static_cast<double>(mAlignQ.z),static_cast<double>(mAlignQ.w));
}
bool FnTurnBlender::EvalSQT(float current,float* output,const BoneMask*)
{
    mPrevTime=current;
    if(!mFnAnims[0]) SetWeight(0.0f);
    current=static_cast<float>(static_cast<double>(current)+mOffset);
    const int cycle=ComputeCycleIdx(current,0,static_cast<float>(2.0/mFreq));
    const float first=static_cast<float>(static_cast<double>(CycleTime(static_cast<float>(static_cast<double>(current)*mFreq*mCycles[0]),0,mCycles[0]*2.0f))-mOffsets[0]);
    const float second=static_cast<float>(static_cast<double>(CycleTime(static_cast<float>(static_cast<double>(current)*mFreq*mCycles[1]),0,mCycles[1]*2.0f))-mOffsets[1]);
    mSkeleton->GetStillPose(output,0);
    if(!mFnAnims[0]->EvalSQT(first,output,0)) return false;
    if(mWeight!=0.0f) {
        float* scratch=static_cast<float*>(ScratchBuffer::GetScratchBuffer(1).GetBuffer());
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

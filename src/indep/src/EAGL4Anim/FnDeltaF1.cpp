#include "../eagl4anim/FnDeltaF1.h"
#include "../eagl4anim/MemoryPoolManager.h"
namespace EAGL4Anim {
FnDeltaF1::FnDeltaF1() : mPrevKey(-1),mPrevVBlock(0),mPrevValues(0),mNextKey(-1),mNextVBlock(0),mNextValues(0) { mType=AnimTypeId::ANIM_DELTAF1; }
FnDeltaF1::~FnDeltaF1() { if(mPrevValues) { MemoryPoolManager::DeleteBlock(mPrevVBlock); MemoryPoolManager::DeleteBlock(mNextVBlock); MemoryPoolManager::DeleteBlock(mMinRangesf); } }
void FnDeltaF1::SetAnimMemoryMap(AnimMemoryMap* anim) { mpAnim=anim; mPrevKey=-1; mNextKey=-1; }
bool FnDeltaF1::GetLength(float& timeLength) const
{
    DeltaF1* deltaF=static_cast<DeltaF1*>(mpAnim);
    timeLength=static_cast<float>(!deltaF->mTimes ? deltaF->mNumFrames : static_cast<unsigned short>(deltaF->mTimes[deltaF->mNumFrames-2]+1));
    return true;
}
void FnDeltaF1::Eval(float prevTime ,float currTime,float* evalBuffer) { EvalSQT(currTime,evalBuffer,0); }
bool FnDeltaF1::EvalWeights(float currTime,float* weights) { Eval(currTime,currTime,weights); return true; }
bool FnDeltaF1::EvalVel2D(float currTime,float* vel) { Eval(currTime,currTime,vel); return true; }
}

namespace EAGL4Anim {
void FnDeltaF1::InitBuffersAsRequired()
{
    DeltaF1* deltaF=static_cast<DeltaF1*>(mpAnim);
    if(deltaF->mNumBones>0) {
        mPrevValues=static_cast<float*>(MemoryPoolManager::NewBlock(deltaF->mNumBones*sizeof(*mPrevValues)));
        mPrevVBlock=mPrevValues;
        mNextValues=static_cast<float*>(MemoryPoolManager::NewBlock(deltaF->mNumBones*sizeof(*mNextValues)));
        mNextVBlock=mNextValues;
        mMinRangesf=static_cast<DeltaF1MinRange*>(MemoryPoolManager::NewBlock(deltaF->mNumBones*sizeof(*mMinRangesf)));
        DeltaF1::DofInfo* dofInfo=deltaF->GetDofInfo();
        for(int ibone=0;ibone<deltaF->mNumBones;++ibone) {
            mMinRangesf[ibone].mPhysMin=dofInfo[ibone].mPhysMin;
            mMinRangesf[ibone].mPhysRange=dofInfo[ibone].mPhysRange;
            mMinRangesf[ibone].mPhysRange*=1.5259021893143654e-05f;
            mMinRangesf[ibone].mDeltaMin=static_cast<float>(dofInfo[ibone].mQuantMin*dofInfo[ibone].mPhysRange*3.051804378628731e-05f-dofInfo[ibone].mPhysRange);
            mMinRangesf[ibone].mDeltaRange=static_cast<float>(dofInfo[ibone].mQuantRange*dofInfo[ibone].mPhysRange*3.051804378628731e-05f);
            mMinRangesf[ibone].mDeltaRange*=0.003921568859368563f;
        }
    }
}
}

#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;

#include "BoneMask.h"
#include <utility>
namespace { float& LinearDeltaComponent(float& value,int component) { return value; } }
namespace EAGL4Anim {
bool FnDeltaF1::EvalSQT(float currTime,float* sqt,const BoneMask* boneMask)
{
    if(!mPrevValues) InitBuffersAsRequired();
    return EvalSQTMask(currTime,sqt,boneMask);
}
bool FnDeltaF1::EvalSQTMask(float currTime,float* sqt,const BoneMask* boneMask)
{
    DeltaF1* animation=static_cast<DeltaF1*>(mpAnim);
    if(mPrevKey<0) {mBoneMask=boneMask;mNextKey=-1;}
    else if(mBoneMask!=boneMask) {mPrevKey=-1;mNextKey=-1;mBoneMask=boneMask;}
    const AnimationKeyInterval interval=FindStatelessKeyInterval(currTime,animation->mNumFrames,animation->mTimes,static_cast<unsigned short>(mPrevKey<0?0:mPrevKey));
    const int key=interval.key,power=animation->GetBinLengthPower(),length=static_cast<int>(animation->GetBinLength());
    const int binIndex=key>>power,offset=key&(length-1);
    unsigned char* bin=animation->GetBin(binIndex);
    if(key==mNextKey) {
        std::swap(mPrevValues,mNextValues);mPrevKey=key;mNextKey=-1;
    } else {
        int previousOffset=0;
        const bool sameBin=mPrevKey>=0 && (mPrevKey>>power)==binIndex;
        if(sameBin && offset && (key>=mPrevKey || FnAnim::IsReverseDeltaSumEnabled())) previousOffset=mPrevKey&(length-1);
        else {
            const unsigned short* source=reinterpret_cast<const unsigned short*>(bin);
            for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mDofIdxs[bone]/12)))
                for(int component=0;component<1;++component)
                    LinearDeltaComponent(mPrevValues[bone],component)=static_cast<float>(static_cast<double>(source[bone*1+component])*mMinRangesf[bone].mPhysRange+mMinRangesf[bone].mPhysMin);
        }
        if(previousOffset<offset) for(int frame=previousOffset;frame<offset;++frame) {
            const unsigned char* delta=animation->GetDelta(bin,frame);
            for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mDofIdxs[bone]/12)))
                for(int component=0;component<1;++component) {
                    const double amount=static_cast<double>(delta[bone*1+component])*mMinRangesf[bone].mDeltaRange+mMinRangesf[bone].mDeltaMin;
                    float& value=LinearDeltaComponent(mPrevValues[bone],component);
                    value=static_cast<float>(static_cast<double>(value)+amount);
                }
        }
        else for(int frame=previousOffset-1;frame>=offset;--frame) {
            const unsigned char* delta=animation->GetDelta(bin,frame);
            for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mDofIdxs[bone]/12)))
                for(int component=0;component<1;++component) {
                    const double amount=static_cast<double>(delta[bone*1+component])*mMinRangesf[bone].mDeltaRange+mMinRangesf[bone].mDeltaMin;
                    float& value=LinearDeltaComponent(mPrevValues[bone],component);
                    value=static_cast<float>(static_cast<double>(value)-amount);
                }
        }
        mPrevKey=key;
    }
    if(interval.interpolate) {
        const int next=key+1;
        if(mNextKey!=next) {
            if((next>>power)!=binIndex) {
                const unsigned short* source=reinterpret_cast<const unsigned short*>(animation->GetBin(next>>power));
                for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mDofIdxs[bone]/12)))
                    for(int component=0;component<1;++component)
                        LinearDeltaComponent(mNextValues[bone],component)=static_cast<float>(static_cast<double>(source[bone*1+component])*mMinRangesf[bone].mPhysRange+mMinRangesf[bone].mPhysMin);
            }
            else {
                const unsigned char* delta=animation->GetDelta(bin,offset);
                for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mDofIdxs[bone]/12)))
                    for(int component=0;component<1;++component)
                        LinearDeltaComponent(mNextValues[bone],component)=static_cast<float>(static_cast<double>(delta[bone*1+component])*mMinRangesf[bone].mDeltaRange+mMinRangesf[bone].mDeltaMin+LinearDeltaComponent(mPrevValues[bone],component));
            }
            mNextKey=next;
        }
        for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mDofIdxs[bone]/12)))
            for(int component=0;component<1;++component) {
                const float a=LinearDeltaComponent(mPrevValues[bone],component),b=LinearDeltaComponent(mNextValues[bone],component);
                sqt[animation->mDofIdxs[bone]+component]=static_cast<float>((static_cast<double>(b)-a)*interval.fraction+a);
            }
    } else {
        for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mDofIdxs[bone]/12)))
            for(int component=0;component<1;++component)
                sqt[animation->mDofIdxs[bone]+component]=LinearDeltaComponent(mPrevValues[bone],component);
    }
    const unsigned short* indices=animation->GetConstBoneIdx();
    const float* values=animation->GetConstPhysical();
    for(int bone=0;bone<animation->mNumConstBones;++bone) {
        const int dof=indices[bone];
        if(boneMask && !boneMask->GetBone(dof/12)) continue;
        for(int component=0;component<1;++component) sqt[dof+component]=values[bone*1+component];
    }
    return true;
}
}

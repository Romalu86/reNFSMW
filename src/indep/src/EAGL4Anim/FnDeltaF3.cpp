#include "../eagl4anim/FnDeltaF3.h"
#include "../eagl4anim/MemoryPoolManager.h"
#include "../../libs/support/utility/UMath.h"
namespace EAGL4Anim {
FnDeltaF3::FnDeltaF3() : mPrevKey(-1),mPrevVBlock(0),mPrevValues(0),mNextKey(-1),mNextVBlock(0),mNextValues(0) { mType=AnimTypeId::ANIM_DELTAF3; }
FnDeltaF3::~FnDeltaF3() { if(mPrevValues) { MemoryPoolManager::DeleteBlock(mPrevVBlock); MemoryPoolManager::DeleteBlock(mNextVBlock); MemoryPoolManager::DeleteBlock(mMinRangesf); } }
void FnDeltaF3::SetAnimMemoryMap(AnimMemoryMap* anim) { mpAnim=anim; mPrevKey=-1; mNextKey=-1; }
bool FnDeltaF3::GetLength(float& timeLength) const
{
    DeltaF3* deltaF=static_cast<DeltaF3*>(mpAnim);
    timeLength=static_cast<float>(!deltaF->mTimes ? deltaF->mNumFrames : static_cast<unsigned short>(deltaF->mTimes[deltaF->mNumFrames-2]+1));
    return true;
}
void FnDeltaF3::Eval(float prevTime ,float currTime,float* evalBuffer) { EvalSQT(currTime,evalBuffer,0); }
bool FnDeltaF3::EvalWeights(float currTime,float* weights) { Eval(currTime,currTime,weights); return true; }
bool FnDeltaF3::EvalVel2D(float currTime,float* vel) { Eval(currTime,currTime,vel); return true; }
}

namespace EAGL4Anim {
void FnDeltaF3::InitBuffersAsRequired()
{
    DeltaF3* deltaF=static_cast<DeltaF3*>(mpAnim);
    if(deltaF->GetNumBones()>0) {
        mPrevValues=static_cast<UMath::Vector4*>(MemoryPoolManager::NewBlock(deltaF->GetNumBones()*sizeof(*mPrevValues)));
        mPrevVBlock=mPrevValues;
        mNextValues=static_cast<UMath::Vector4*>(MemoryPoolManager::NewBlock(deltaF->GetNumBones()*sizeof(*mNextValues)));
        mNextVBlock=mNextValues;
        mMinRangesf=static_cast<DeltaF3MinRange*>(MemoryPoolManager::NewBlock(deltaF->GetNumBones()*sizeof(*mMinRangesf)));
        DeltaF3::DofInfo* dofInfo=deltaF->GetDofInfo();
        for(int ibone=0;ibone<deltaF->GetNumBones();++dofInfo,++ibone) {
            for(int component=0;component<3;++component) {
                mMinRangesf[ibone].mPhysMin[component]=dofInfo[0].mPhysMin[component];
                mMinRangesf[ibone].mPhysRange[component]=dofInfo[0].mPhysRange[component];
                mMinRangesf[ibone].mPhysRange[component]*=1.5259021893143654e-05f;
                mMinRangesf[ibone].mDeltaMin[component]=((dofInfo[0].mQuantMin[component]))*dofInfo[0].mPhysRange[component]*3.051804378628731e-05f-dofInfo[0].mPhysRange[component];
                mMinRangesf[ibone].mDeltaRange[component]=((dofInfo[0].mQuantRange[component]))*dofInfo[0].mPhysRange[component]*3.051804378628731e-05f;
                mMinRangesf[ibone].mDeltaRange[component]*=0.003921568859368563f;
            }
        }
    }
}
}

// Complete native animation evaluation providers
#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;


#include "BoneMask.h"
#include <utility>
namespace EAGL4Anim {
bool FnDeltaF3::EvalSQT(float current,float* output,const BoneMask* mask)
{
    if(!mPrevValues) InitBuffersAsRequired();
    if(mask) return EvalSQTMask(current,output,mask);

    DeltaF3* animation=static_cast<DeltaF3*>(mpAnim);
    if(mBoneMask) {mPrevKey=-1;mNextKey=-1;mBoneMask=0;}
    const AnimationKeyInterval interval=FindStatelessKeyInterval(current,animation->mNumFrames,animation->mTimes,static_cast<unsigned short>(mPrevKey<0?0:mPrevKey));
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
            for(int bone=0;bone<animation->mNumBones;++bone)
                animation->UnQuantizePhysical(mMinRangesf[bone],source+bone*3,*reinterpret_cast<UMath::Vector3*>(&mPrevValues[bone]));
        }
        if(previousOffset<offset) for(int frame=previousOffset;frame<offset;++frame) {
            const unsigned char* delta=animation->GetDelta(bin,frame);
            for(int bone=0;bone<animation->mNumBones;++bone) {
                UMath::Vector3 amount;
                animation->UnQuantizeDelta(mMinRangesf[bone],delta,bone,amount);
                mPrevValues[bone].x+=amount.x;
                mPrevValues[bone].y+=amount.y;
                mPrevValues[bone].z+=amount.z;
            }
        }
        else for(int frame=previousOffset-1;frame>=offset;--frame) {
            const unsigned char* delta=animation->GetDelta(bin,frame);
            for(int bone=0;bone<animation->mNumBones;++bone) {
                UMath::Vector3 amount;
                animation->UnQuantizeDelta(mMinRangesf[bone],delta,bone,amount);
                mPrevValues[bone].x-=amount.x;
                mPrevValues[bone].y-=amount.y;
                mPrevValues[bone].z-=amount.z;
            }
        }
        mPrevKey=key;
    }
    if(interval.interpolate) {
        const int next=key+1;
        if(mNextKey==next) {
            for(int bone=0;bone<animation->mNumBones;++bone) {
                const int dof=animation->mDofIdxs[bone];
                output[dof+0]=(mNextValues[bone].x-mPrevValues[bone].x)*interval.fraction+mPrevValues[bone].x;
                output[dof+1]=(mNextValues[bone].y-mPrevValues[bone].y)*interval.fraction+mPrevValues[bone].y;
                output[dof+2]=(mNextValues[bone].z-mPrevValues[bone].z)*interval.fraction+mPrevValues[bone].z;
            }
        } else if((next>>power)!=binIndex) {
            const unsigned short* source=reinterpret_cast<const unsigned short*>(animation->GetBin(next>>power));
            for(int bone=0;bone<animation->mNumBones;++bone) {
                animation->UnQuantizePhysical(mMinRangesf[bone],source+bone*3,*reinterpret_cast<UMath::Vector3*>(&mNextValues[bone]));
                const int dof=animation->mDofIdxs[bone];
                output[dof+0]=(mNextValues[bone].x-mPrevValues[bone].x)*interval.fraction+mPrevValues[bone].x;
                output[dof+1]=(mNextValues[bone].y-mPrevValues[bone].y)*interval.fraction+mPrevValues[bone].y;
                output[dof+2]=(mNextValues[bone].z-mPrevValues[bone].z)*interval.fraction+mPrevValues[bone].z;
            }
            mNextKey=next;
        } else {
            const unsigned char* delta=animation->GetDelta(bin,offset);
            for(int bone=0;bone<animation->mNumBones;++bone) {
                UMath::Vector3 amount;
                animation->UnQuantizeDelta(mMinRangesf[bone],delta,bone,amount);
                mNextValues[bone].x=mPrevValues[bone].x+amount.x;
                mNextValues[bone].y=mPrevValues[bone].y+amount.y;
                mNextValues[bone].z=mPrevValues[bone].z+amount.z;
                const int dof=animation->mDofIdxs[bone];
                output[dof+0]=(mNextValues[bone].x-mPrevValues[bone].x)*interval.fraction+mPrevValues[bone].x;
                output[dof+1]=(mNextValues[bone].y-mPrevValues[bone].y)*interval.fraction+mPrevValues[bone].y;
                output[dof+2]=(mNextValues[bone].z-mPrevValues[bone].z)*interval.fraction+mPrevValues[bone].z;
            }
            mNextKey=next;
        }
    } else {
        for(int bone=0;bone<animation->mNumBones;++bone) {
            const int dof=animation->mDofIdxs[bone];
            output[dof+0]=mPrevValues[bone].x;
            output[dof+1]=mPrevValues[bone].y;
            output[dof+2]=mPrevValues[bone].z;
        }
    }
    const unsigned short* indices=animation->GetConstBoneIdx();
    const float* values=animation->GetConstPhysical();
    for(int bone=0;bone<animation->mNumConstBones;++bone) {
        const int dof=indices[bone];
        for(int component=0;component<3;++component) output[dof+component]=values[bone*3+component];
    }
    return true;
}
bool FnDeltaF3::EvalSQTMask(float current,float* output,const BoneMask* mask)
{
    DeltaF3* animation=static_cast<DeltaF3*>(mpAnim);
    if(mBoneMask!=mask) {mPrevKey=-1;mNextKey=-1;mBoneMask=mask;}
    const AnimationKeyInterval interval=FindStatelessKeyInterval(current,animation->mNumFrames,animation->mTimes,static_cast<unsigned short>(mPrevKey<0?0:mPrevKey));
    const int key=interval.key,power=animation->GetBinLengthPower(),length=static_cast<int>(animation->GetBinLength());
    const int binIndex=key>>power,offset=key&(length-1);
    unsigned char* bin=animation->GetBin(binIndex);
    if(key==mNextKey) {
        std::swap(mPrevValues,mNextValues);mPrevKey=key;mNextKey=-1;
    } else {
        int previousOffset=0;
        const bool sameBin=mPrevKey>=0 && (mPrevKey>>power)==binIndex;
        if(sameBin && (key>=mPrevKey || FnAnim::IsReverseDeltaSumEnabled())) previousOffset=mPrevKey&(length-1);
        else {
            const unsigned short* source=reinterpret_cast<const unsigned short*>(bin);
            for(int bone=0;bone<animation->mNumBones;++bone) if((mask->GetBone(static_cast<unsigned char>(static_cast<unsigned int>(animation->mDofIdxs[bone])/12u))))
                animation->UnQuantizePhysical(mMinRangesf[bone],source+bone*3,*reinterpret_cast<UMath::Vector3*>(&mPrevValues[bone]));
        }
        if(previousOffset<offset) for(int frame=previousOffset;frame<offset;++frame) {
            const unsigned char* delta=animation->GetDelta(bin,frame);
            for(int bone=0;bone<animation->mNumBones;++bone) if((mask->GetBone(static_cast<unsigned char>(static_cast<unsigned int>(animation->mDofIdxs[bone])/12u)))) {
                UMath::Vector3 amount;
                animation->UnQuantizeDelta(mMinRangesf[bone],delta,bone,amount);
                mPrevValues[bone].x+=amount.x;
                mPrevValues[bone].y+=amount.y;
                mPrevValues[bone].z+=amount.z;
            }
        }
        else for(int frame=previousOffset-1;frame>=offset;--frame) {
            const unsigned char* delta=animation->GetDelta(bin,frame);
            for(int bone=0;bone<animation->mNumBones;++bone) if((mask->GetBone(static_cast<unsigned char>(static_cast<unsigned int>(animation->mDofIdxs[bone])/12u)))) {
                UMath::Vector3 amount;
                animation->UnQuantizeDelta(mMinRangesf[bone],delta,bone,amount);
                mPrevValues[bone].x-=amount.x;
                mPrevValues[bone].y-=amount.y;
                mPrevValues[bone].z-=amount.z;
            }
        }
        mPrevKey=key;
    }
    if(interval.interpolate) {
        const int next=key+1;
        if(mNextKey==next) {
            for(int bone=0;bone<animation->mNumBones;++bone) if(mask->GetBone(static_cast<unsigned char>(static_cast<unsigned int>(animation->mDofIdxs[bone])/12u))) {
                const int dof=animation->mDofIdxs[bone];
                output[dof+0]=(mNextValues[bone].x-mPrevValues[bone].x)*interval.fraction+mPrevValues[bone].x;
                output[dof+1]=(mNextValues[bone].y-mPrevValues[bone].y)*interval.fraction+mPrevValues[bone].y;
                output[dof+2]=(mNextValues[bone].z-mPrevValues[bone].z)*interval.fraction+mPrevValues[bone].z;
            }
        } else if((next>>power)!=binIndex) {
            const unsigned short* source=reinterpret_cast<const unsigned short*>(animation->GetBin(next>>power));
            for(int bone=0;bone<animation->mNumBones;++bone) if(mask->GetBone(static_cast<unsigned char>(static_cast<unsigned int>(animation->mDofIdxs[bone])/12u))) {
                animation->UnQuantizePhysical(mMinRangesf[bone],source+bone*3,*reinterpret_cast<UMath::Vector3*>(&mNextValues[bone]));
                mNextKey=next;
                const int dof=animation->mDofIdxs[bone];
                output[dof+0]=(mNextValues[bone].x-mPrevValues[bone].x)*interval.fraction+mPrevValues[bone].x;
                output[dof+1]=(mNextValues[bone].y-mPrevValues[bone].y)*interval.fraction+mPrevValues[bone].y;
                output[dof+2]=(mNextValues[bone].z-mPrevValues[bone].z)*interval.fraction+mPrevValues[bone].z;
            }
        } else {
            const unsigned char* delta=animation->GetDelta(bin,offset);
            for(int bone=0;bone<animation->mNumBones;++bone) if(mask->GetBone(static_cast<unsigned char>(static_cast<unsigned int>(animation->mDofIdxs[bone])/12u))) {
                UMath::Vector3 amount;
                animation->UnQuantizeDelta(mMinRangesf[bone],delta,bone,amount);
                mNextValues[bone].x=mPrevValues[bone].x+amount.x;
                mNextValues[bone].y=mPrevValues[bone].y+amount.y;
                mNextValues[bone].z=mPrevValues[bone].z+amount.z;
                mNextKey=next;
                const int dof=animation->mDofIdxs[bone];
                output[dof+0]=amount.x*interval.fraction+mPrevValues[bone].x;
                output[dof+1]=amount.y*interval.fraction+mPrevValues[bone].y;
                output[dof+2]=amount.z*interval.fraction+mPrevValues[bone].z;
            }
        }
    } else {
        for(int bone=0;bone<animation->mNumBones;++bone) if(mask->GetBone(static_cast<unsigned char>(static_cast<unsigned int>(animation->mDofIdxs[bone])/12u))) {
            const int dof=animation->mDofIdxs[bone];
            output[dof+0]=mPrevValues[bone].x;
            output[dof+1]=mPrevValues[bone].y;
            output[dof+2]=mPrevValues[bone].z;
        }
    }
    const unsigned short* indices=animation->GetConstBoneIdx();
    const float* values=animation->GetConstPhysical();
    for(int bone=0;bone<animation->mNumConstBones;++bone) {
        const int dof=indices[bone];
        if(!mask->GetBone(dof/12)) continue;
        for(int component=0;component<3;++component) output[dof+component]=values[bone*3+component];
    }
    return true;
}
}

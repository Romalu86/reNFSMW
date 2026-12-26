#include "../eagl4anim/FnDeltaQ.h"
#include "../eagl4anim/MemoryPoolManager.h"
namespace EAGL4Anim {
FnDeltaQ::FnDeltaQ() : mMinRanges(0),mBins(0),mBinSize(-1),mPrevKey(-1),mPrevQBlock(0),mPrevQs(0),mConstBoneIdxs(0),mConstPhysical(0) { mType=AnimTypeId::ANIM_DELTAQ; }
FnDeltaQ::~FnDeltaQ() { if(mPrevQBlock) { MemoryPoolManager::DeleteBlock(mPrevQBlock); } }
void FnDeltaQ::SetAnimMemoryMap(AnimMemoryMap* anim) { mpAnim=anim; }
bool FnDeltaQ::GetLength(float& timeLength) const
{
    DeltaQ* deltaQ=static_cast<DeltaQ*>(mpAnim);
    int numFrames=!deltaQ->mTimes ? deltaQ->mNumKeys : deltaQ->mTimes[deltaQ->mNumKeys-2]+1;
    timeLength=static_cast<float>(numFrames);
    return true;
}
void FnDeltaQ::Eval(float prevTime ,float currTime,float* evalBuffer) { EvalSQTMasked(currTime,0,evalBuffer); }
}

namespace EAGL4Anim {
void FnDeltaQ::InitBuffersAsRequired()
{
    if(!mBins) {
        DeltaQ* deltaQ=static_cast<DeltaQ*>(mpAnim);
        DeltaQMinRange* minRanges;
        deltaQ->GetArrays(minRanges,mBins,mConstBoneIdxs,mConstPhysical);
        mBinSize=deltaQ->GetBinSize();
        if(deltaQ->mNumBones>0) {
            void* block=MemoryPoolManager::NewBlock(deltaQ->mNumBones*sizeof(UMath::Vector4));
            mPrevQBlock=block;
            mPrevQs=static_cast<UMath::Vector4*>(block);
            mMinRanges=minRanges;
        }
    }
}
}

#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;

#include "BoneMask.h"
#include "../../bware/inc/bMath.hpp"
namespace {
void RestoreDeltaQuaternionHemisphere(UMath::Vector4& value,int negative)
{
    bQuaternion quaternion={value.x,value.y,value.z,0};PcRestoreQuaternionW(negative,&quaternion);
    { const UMath::Vector4 decoded = {quaternion.x,quaternion.y,quaternion.z,quaternion.w}; value = decoded; }
}
}
namespace EAGL4Anim {
bool FnDeltaQ::EvalSQT(float currTime,float* sqt,const BoneMask* boneMask)
{
    return EvalSQTMasked(currTime,boneMask,sqt);
}
bool FnDeltaQ::EvalSQTMasked(float currTime,const BoneMask* boneMask,float* sqt)
{
    InitBuffersAsRequired();
    DeltaQ* animation=static_cast<DeltaQ*>(mpAnim);
    if(animation->mNumBones) {
        const AnimationKeyInterval interval=FindStatelessKeyInterval(currTime,animation->mNumKeys,animation->mTimes,static_cast<unsigned short>(mPrevKey<0?0:mPrevKey));
        const int key=interval.key,power=animation->GetBinLengthPower(),length=static_cast<int>(animation->GetBinLength());
        const int binIndex=key>>power,offset=key&(length-1);
        unsigned char* bin=mBins+binIndex*mBinSize;
        int previousOffset=0;
        const bool sameBin=mPrevKey>=0 && (mPrevKey>>power)==binIndex;
        if(sameBin && offset && (key>=mPrevKey || FnAnim::IsReverseDeltaSumEnabled())) previousOffset=mPrevKey&(length-1);
        else for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mBoneIdxs[bone]))) reinterpret_cast<DeltaQPhysical*>(bin)[bone].UnQuantize(mPrevQs[bone]);
        if(previousOffset<offset) {
            for(int frame=previousOffset;frame<offset;++frame) {
                for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mBoneIdxs[bone]))) {
                    DeltaQMinRangef range;mMinRanges[bone].UnQuantize(range);
                    UMath::Vector4 change;(reinterpret_cast<DeltaQDelta*>(bin)+((frame)+2)*animation->mNumBones+bone)->UnQuantize(range,change);
                    UMath::Vector4& value=mPrevQs[bone];
                    value.x+=change.x;value.y+=change.y;value.z+=change.z;
                }
            }
            for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mBoneIdxs[bone]))) RestoreDeltaQuaternionHemisphere(mPrevQs[bone],(reinterpret_cast<DeltaQDelta*>(bin)+((offset-1)+2)*animation->mNumBones+bone)->mW);
        } else if(previousOffset>offset) {
            for(int frame=previousOffset-1;frame>=offset;--frame) {
                for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mBoneIdxs[bone]))) {
                    DeltaQMinRangef range;mMinRanges[bone].UnQuantize(range);
                    UMath::Vector4 change;(reinterpret_cast<DeltaQDelta*>(bin)+((frame)+2)*animation->mNumBones+bone)->UnQuantize(range,change);
                    UMath::Vector4& value=mPrevQs[bone];
                    value.x-=change.x;value.y-=change.y;value.z-=change.z;
                }
            }
            for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mBoneIdxs[bone]))) {
                const int negative=offset?(reinterpret_cast<DeltaQDelta*>(bin)+((offset-1)+2)*animation->mNumBones+bone)->mW:reinterpret_cast<DeltaQPhysical*>(bin)[bone].mW;
                RestoreDeltaQuaternionHemisphere(mPrevQs[bone],negative);
            }
        }
        mPrevKey=key;
        for(int bone=0;bone<animation->mNumBones;++bone) if((!boneMask || boneMask->GetBone(animation->mBoneIdxs[bone]))) {
            const UMath::Vector4& value=mPrevQs[bone];bQuaternion result={value.x,value.y,value.z,value.w};
            if(interval.interpolate) {
                UMath::Vector4 next;
                if(((key+1)>>power)!=binIndex) reinterpret_cast<DeltaQPhysical*>(mBins+((key+1)>>power)*mBinSize)[bone].UnQuantize(next);
                else {
                    DeltaQMinRangef range;mMinRanges[bone].UnQuantize(range);
                    UMath::Vector4 change;DeltaQDelta* delta=(reinterpret_cast<DeltaQDelta*>(bin)+((offset)+2)*animation->mNumBones+bone);delta->UnQuantize(range,change);
                    { const UMath::Vector4 decoded = {value.x+change.x,value.y+change.y,value.z+change.z,0}; next = decoded; }RestoreDeltaQuaternionHemisphere(next,delta->mW);
                }
                const bQuaternion first=result,second={next.x,next.y,next.z,next.w};
                PcInterpolateNormalizedQuaternion(&first,&second,&result,interval.fraction);
            }
            float* target=sqt+animation->mBoneIdxs[bone]*12+4;
            target[0]=result.x;target[1]=result.y;target[2]=result.z;target[3]=result.w;
        }
    }
    for(int bone=0;bone<animation->mNumConstBones;++bone) {
        const int index=mConstBoneIdxs[bone];if(boneMask && !boneMask->GetBone(index)) continue;
        UMath::Vector4 value;mConstPhysical[bone].UnQuantize(value);
        float* target=sqt+index*12+4;target[0]=value.x;target[1]=value.y;target[2]=value.z;target[3]=value.w;
    }
    if(boneMask) mPrevKey=-1;
    return true;
}
}

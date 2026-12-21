#include "../eagl4anim/FnDeltaSingleQ.h"
#include "../eagl4anim/MemoryPoolManager.h"
namespace EAGL4Anim {
FnDeltaSingleQ::FnDeltaSingleQ() : mMinRanges(0),mBins(0),mBinSize(-1),mPrevKey(-1),mPrevQBlock(0),mPrevQs(0),mPreMultQs(0),mPostMultQs(0) { mType=AnimTypeId::ANIM_DELTASINGLEQ; }
FnDeltaSingleQ::~FnDeltaSingleQ() { if(mPrevQBlock) { MemoryPoolManager::DeleteBlock(mPrevQBlock); MemoryPoolManager::DeleteBlock(mPreMultQs); MemoryPoolManager::DeleteBlock(mPostMultQs); } }
void FnDeltaSingleQ::SetAnimMemoryMap(AnimMemoryMap* anim) { mpAnim=anim; }
bool FnDeltaSingleQ::GetLength(float& timeLength) const
{
    DeltaSingleQ* deltaQ=static_cast<DeltaSingleQ*>(mpAnim);
    int numFrames=!deltaQ->mTimes ? deltaQ->mNumKeys : deltaQ->mTimes[deltaQ->mNumKeys-2]+1;
    timeLength=static_cast<float>(numFrames);
    return true;
}
void FnDeltaSingleQ::Eval(float prevTime ,float currTime,float* evalBuffer) { EvalSQTMasked(currTime,0,evalBuffer); }
}

// Complete native animation evaluation providers
#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;


#include "BoneMask.h"
#include "../../bware/inc/bMath.hpp"
namespace EAGL4Anim {
void FnDeltaSingleQ::InitBuffersAsRequired()
{
    if(mPrevQs) return;
    DeltaSingleQ* animation=static_cast<DeltaSingleQ*>(mpAnim);
    animation->GetArrays(mMinRanges,mBins);mBinSize=animation->GetBinSize();
    const unsigned int bytes=animation->mNumBones*sizeof(UMath::Vector4);
    mPrevQBlock=MemoryPoolManager::NewBlock(bytes);mPrevQs=static_cast<UMath::Vector4*>(mPrevQBlock);
    mPreMultQs=static_cast<UMath::Vector4*>(MemoryPoolManager::NewBlock(bytes));
    mPostMultQs=static_cast<UMath::Vector4*>(MemoryPoolManager::NewBlock(bytes));
    for(int bone=0;bone<animation->mNumBones;++bone) {
        DeltaSingleQMinRangef range;mMinRanges[bone].UnQuantize(range);
        bQuaternion pre={0,0,0,1},post={0,0,0,1};
        if(range.mIndex==0) {
            const bVector3 angles(0, range.mConst0, range.mConst1, 0.0f);PcQuaternionFromEulerRadians(&angles,&post);
        } else if(range.mIndex==1) {
            const bVector3 first(range.mConst0, 0, 0, 0.0f),second(0, 0, range.mConst1, 0.0f);
            PcQuaternionFromEulerRadians(&first,&pre);PcQuaternionFromEulerRadians(&second,&post);
        } else {
            const bVector3 angles(range.mConst0, range.mConst1, 0, 0.0f);PcQuaternionFromEulerRadians(&angles,&pre);
        }
        { const UMath::Vector4 decoded = {pre.x,pre.y,pre.z,pre.w}; mPreMultQs[bone] = decoded; }{ const UMath::Vector4 decoded = {post.x,post.y,post.z,post.w}; mPostMultQs[bone] = decoded; }
    }
}
bool FnDeltaSingleQ::EvalSQT(float current,float* output,const BoneMask* mask)
{
    return EvalSQTMasked(current,mask,output);
}
bool FnDeltaSingleQ::EvalSQTMasked(float current,const BoneMask* mask,float* output)
{
    InitBuffersAsRequired();
    DeltaSingleQ* animation=static_cast<DeltaSingleQ*>(mpAnim);
    const AnimationKeyInterval interval=FindStatelessKeyInterval(current,animation->mNumKeys,animation->mTimes,static_cast<unsigned short>(mPrevKey<0?0:mPrevKey));
    const int key=interval.key,power=animation->GetBinLengthPower(),length=static_cast<int>(animation->GetBinLength());
    const int binIndex=key>>power,offset=key&(length-1);
    unsigned char* bin=mBins+binIndex*mBinSize;
    int previousOffset=0;
    if(mPrevKey>=0 && (mPrevKey>>power)==binIndex && key>=mPrevKey) previousOffset=mPrevKey&(length-1);
    else {
        const DeltaSingleQPhysical* physical=reinterpret_cast<const DeltaSingleQPhysical*>(bin);
        for(int bone=0;bone<animation->mNumBones;++bone) physical[bone].UnQuantize(mMinRanges[bone].mIndex,mPrevQs[bone]);
    }
    for(int frame=previousOffset;frame<offset;++frame) {
        DeltaSingleQDelta* delta=reinterpret_cast<DeltaSingleQDelta*>(bin)+(frame+2)*animation->mNumBones;
        for(int bone=0;bone<animation->mNumBones;++bone) {
            DeltaSingleQMinRangef range;mMinRanges[bone].UnQuantize(range);
            UMath::Vector4 change;delta[bone].UnQuantize(range,change);
            UMath::Vector4& value=mPrevQs[bone];value.x+=change.x;value.y+=change.y;value.z+=change.z;value.w+=change.w;
        }
    }
    mPrevKey=key;
    for(int bone=0;bone<animation->mNumBones;++bone) {
        const int index=animation->mBoneIdxs[bone];if(mask && !mask->GetBone(index)) continue;
        const UMath::Vector4& value=mPrevQs[bone];bQuaternion rotation={value.x,value.y,value.z,value.w};
        if(interval.interpolate) {
            UMath::Vector4 next;
            if(((key+1)>>power)!=binIndex) {
                const DeltaSingleQPhysical* physical=reinterpret_cast<const DeltaSingleQPhysical*>(mBins+((key+1)>>power)*mBinSize);
                physical[bone].UnQuantize(mMinRanges[bone].mIndex,next);
            } else {
                DeltaSingleQMinRangef range;mMinRanges[bone].UnQuantize(range);
                DeltaSingleQDelta* delta=reinterpret_cast<DeltaSingleQDelta*>(bin)+(offset+2)*animation->mNumBones;
                UMath::Vector4 change;delta[bone].UnQuantize(range,change);
                { const UMath::Vector4 decoded = {value.x+change.x,value.y+change.y,value.z+change.z,value.w+change.w}; next = decoded; }
            }
            const bQuaternion first=rotation,second={next.x,next.y,next.z,next.w};
            PcInterpolateNormalizedQuaternion(&first,&second,&rotation,interval.fraction);
        }
        const UMath::Vector4& pre=mPreMultQs[bone];const UMath::Vector4& post=mPostMultQs[bone];
        const bQuaternion preRotation={pre.x,pre.y,pre.z,pre.w},postRotation={post.x,post.y,post.z,post.w};bQuaternion result;
        if(mMinRanges[bone].mIndex==0) PcMultiplyQuaternionXRotation(&rotation,&postRotation,&result);
        else if(mMinRanges[bone].mIndex==1) PcComposeQuaternionAxisRotations(&preRotation,&rotation,&postRotation,&result);
        else PcMultiplyQuaternionZRotation(&preRotation,&rotation,&result);
        float* target=output+index*12+4;target[0]=result.x;target[1]=result.y;target[2]=result.z;target[3]=result.w;
    }
    return true;
}
}

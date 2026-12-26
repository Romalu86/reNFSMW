#include "../eagl4anim/FnDeltaQFast.h"
#include "../eagl4anim/MemoryPoolManager.h"
namespace EAGL4Anim {
FnDeltaQFast::FnDeltaQFast() : mMinRangesf(0),mBins(0),mBinSize(-1),mPrevKey(-1),mPrevQBlock(0),mPrevQs(0),mNextKey(-1),mNextQBlock(0),mNextQs(0),mConstBoneIdxs(0),mConstPhysical(0),mBoneMask(0) { mType=AnimTypeId::ANIM_DELTAQFAST; }
FnDeltaQFast::~FnDeltaQFast() { if(mMinRangesf) MemoryPoolManager::DeleteBlock(mMinRangesf); }
bool FnDeltaQFast::GetLength(float& timeLength) const
{
    DeltaQFast* deltaQ=static_cast<DeltaQFast*>(mpAnim);
    int numFrames=!deltaQ->mTimes ? deltaQ->mNumKeys : deltaQ->mTimes[deltaQ->mNumKeys-2]+1;
    timeLength=static_cast<float>(numFrames);
    return true;
}
void FnDeltaQFast::Eval(float prevTime ,float currTime,float* evalBuffer) { EvalSQT(currTime,evalBuffer,0); }
}

namespace EAGL4Anim {
void FnDeltaQFast::InitBuffers()
{
    DeltaQFast* deltaQ=static_cast<DeltaQFast*>(mpAnim);
    DeltaQFastMinRange* minRanges;
    deltaQ->GetArrays(minRanges,mBins,mConstBoneIdxs,mConstPhysical);
    mBinSize=deltaQ->GetBinSize();
    if(deltaQ->mNumBones>0) {
        unsigned int numBones=deltaQ->mNumBones;
        unsigned int blockSize=numBones*sizeof(UMath::Vector4);
        unsigned int size=numBones*sizeof(DeltaQFastMinRangef);
        mMinRangesf=static_cast<DeltaQFastMinRangef*>(MemoryPoolManager::NewBlock(size+blockSize*2u));
        UMath::Vector4* prev=reinterpret_cast<UMath::Vector4*>(reinterpret_cast<unsigned char*>(mMinRangesf)+size);
        UMath::Vector4* next=reinterpret_cast<UMath::Vector4*>(reinterpret_cast<unsigned char*>(prev)+blockSize);
        mNextQBlock=next;
        mNextQs=next;
        mPrevQBlock=prev;
        mPrevQs=prev;
        for(int ibone=0;ibone<deltaQ->mNumBones;++ibone) minRanges[ibone].UnQuantize(mMinRangesf[ibone]);
    }
}
void FnDeltaQFast::SetAnimMemoryMap(AnimMemoryMap* anim)
{
    mpAnim=anim;
    InitBuffers();
}
}

#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;

#include "BoneMask.h"
#include "../../bware/inc/bMath.hpp"
#include <utility>
static void InterpolateDeltaQFast(float t,const UMath::Vector4& q0,const UMath::Vector4& q1,UMath::Vector4& result)
{
    UMath::Vector4 interpolatedRotation;
    interpolatedRotation.x=(q1.x-q0.x)*t+q0.x;
    interpolatedRotation.y=(q1.y-q0.y)*t+q0.y;
    interpolatedRotation.z=(q1.z-q0.z)*t+q0.z;
    interpolatedRotation.w=(q1.w-q0.w)*t+q0.w;
    const float inverse=1.0f/std::sqrt(((interpolatedRotation.w*interpolatedRotation.w+interpolatedRotation.z*interpolatedRotation.z)+interpolatedRotation.y*interpolatedRotation.y)+interpolatedRotation.x*interpolatedRotation.x);
    interpolatedRotation.x*=inverse;interpolatedRotation.y*=inverse;interpolatedRotation.z*=inverse;interpolatedRotation.w*=inverse;
    result=interpolatedRotation;
}
namespace EAGL4Anim {
bool FnDeltaQFast::EvalSQT(float currTime,float* sqt,const BoneMask* boneMask)
{
    if(!boneMask) {
    if(mBoneMask) {mPrevKey=-1;mNextKey=-1;mBoneMask=0;}
    DeltaQFast* deltaQ=static_cast<DeltaQFast*>(mpAnim);
    float* q=sqt+4;
    unsigned char* boneIdxs=deltaQ->mBoneIdxs;
    if(deltaQ->mNumBones>0) {
        int floorKey;
        int frame=static_cast<int>(currTime);
        if(!deltaQ->mTimes) {
            if(frame<0) floorKey=0;
            else if(frame>=deltaQ->mNumKeys) floorKey=deltaQ->mNumKeys-1;
            else floorKey=frame;
        } else if(frame<deltaQ->mTimes[0]) floorKey=0;
        else {
            int timeIndex=mPrevKey<1?0:mPrevKey-1;
            if(deltaQ->mTimes[timeIndex]<=frame) {
                while(timeIndex<deltaQ->mNumKeys-2 && deltaQ->mTimes[timeIndex+1]<=frame) ++timeIndex;
            } else {
                while(timeIndex>0 && deltaQ->mTimes[timeIndex]>frame) --timeIndex;
            }
            floorKey=timeIndex+1;
        }
        unsigned int binLenModMask=deltaQ->GetBinLengthModMask();
        int floorBinIdx=floorKey>>deltaQ->GetBinLengthPower();
        int floorDeltaIdx=floorKey&binLenModMask;
        int prevBinIdx=mPrevKey>>deltaQ->GetBinLengthPower();
        int prevDeltaIdx;
        int ceilKey=floorKey+1;
        if(mNextKey==floorKey) {
            UMath::Vector4* nextQuaternionBuffer=mNextQs;mNextQs=mPrevQs;mPrevQs=nextQuaternionBuffer;
            mNextKey=mPrevKey;
        } else {
            if(mPrevKey==ceilKey) {
                for(int ibone=0;ibone<deltaQ->mNumBones;++ibone) mNextQs[ibone]=mPrevQs[ibone];
                mNextKey=mPrevKey;
            }
            DeltaQFastPhysical* floorPhys=reinterpret_cast<DeltaQFastPhysical*>(mBins+floorBinIdx*mBinSize);
            bool preventReverse=floorKey<mPrevKey && !FnAnim::IsReverseDeltaSumEnabled();
            if(mPrevKey!=-1 && floorBinIdx==prevBinIdx && floorDeltaIdx!=0 && !preventReverse) prevDeltaIdx=mPrevKey&binLenModMask;
            else {
                for(int ibone=0;ibone<deltaQ->mNumBones;++ibone) {
                    floorPhys[ibone].UnQuantize(mPrevQs[ibone]);
                }
                prevDeltaIdx=0;
            }
            if(prevDeltaIdx<floorDeltaIdx) AddDelta(floorPhys,deltaQ,prevDeltaIdx,floorDeltaIdx,mPrevQs);
            else if(prevDeltaIdx>floorDeltaIdx) SubDelta(floorPhys,deltaQ,prevDeltaIdx,floorDeltaIdx,mPrevQs);
        }
        mPrevKey=floorKey;
        float scale;
        bool slerpReqd=false;
        if(!deltaQ->mTimes) {
            if(currTime!=static_cast<float>(frame)) {scale=currTime-static_cast<float>(frame);slerpReqd=true;}
        } else if(floorKey==0) {
            if(currTime!=0.0f) {
                float ceilKeyTime=static_cast<float>(deltaQ->mTimes[0]);
                scale=currTime/ceilKeyTime;slerpReqd=true;
            }
        } else {
            float floorKeyTime=static_cast<float>(deltaQ->mTimes[floorKey-1]);
            if(currTime!=floorKeyTime) {
                float ceilKeyTime=static_cast<float>(deltaQ->mTimes[floorKey]);
                scale=(currTime-floorKeyTime)/(ceilKeyTime-floorKeyTime);slerpReqd=true;
            }
        }
        if(slerpReqd && floorKey<deltaQ->mNumKeys-1) {
            UpdateNextQs(deltaQ,ceilKey,floorBinIdx,floorDeltaIdx);
            for(int ibone=0;ibone<deltaQ->mNumBones;++ibone) {
                InterpolateDeltaQFast(scale,mPrevQs[ibone],mNextQs[ibone],*reinterpret_cast<UMath::Vector4*>(q+boneIdxs[ibone]*12));
            }
        } else {
            for(int ibone=0;ibone<deltaQ->mNumBones;++ibone) {
                *reinterpret_cast<UMath::Vector4*>(q+boneIdxs[ibone]*12)=mPrevQs[ibone];
            }
        }
    }
    if(deltaQ->mNumConstBones>0) {
        for(int ibone=0;ibone<deltaQ->mNumConstBones;++ibone) {
            mConstPhysical[ibone].UnQuantize(*reinterpret_cast<UMath::Vector4*>(q+mConstBoneIdxs[ibone]*12));
        }
    }
    return true;
    }
    return EvalSQTMask(currTime,sqt,boneMask);
}
bool FnDeltaQFast::EvalSQTMask(float currTime,float* sqt,const BoneMask* boneMask)
{
    if(boneMask!=mBoneMask) {mPrevKey=-1;mNextKey=-1;mBoneMask=boneMask;}
    DeltaQFast* deltaQ=static_cast<DeltaQFast*>(mpAnim);
    float* q=sqt+4;
    unsigned char* boneIdxs=deltaQ->mBoneIdxs;
    if(deltaQ->mNumBones>0) {
        int floorKey;
        int frame=static_cast<int>(currTime);
        if(!deltaQ->mTimes) {
            if(frame<0) floorKey=0;
            else if(frame>=deltaQ->mNumKeys) floorKey=deltaQ->mNumKeys-1;
            else floorKey=frame;
        } else if(frame<deltaQ->mTimes[0]) floorKey=0;
        else {
            int timeIndex=mPrevKey<1?0:mPrevKey-1;
            if(deltaQ->mTimes[timeIndex]<=frame) {
                while(timeIndex<deltaQ->mNumKeys-2 && deltaQ->mTimes[timeIndex+1]<=frame) ++timeIndex;
            } else {
                while(timeIndex>0 && deltaQ->mTimes[timeIndex]>frame) --timeIndex;
            }
            floorKey=timeIndex+1;
        }
        unsigned int binLenModMask=deltaQ->GetBinLengthModMask();
        int floorBinIdx=floorKey>>deltaQ->GetBinLengthPower();
        int floorDeltaIdx=floorKey&deltaQ->GetBinLengthModMask();
        int prevBinIdx=mPrevKey>>deltaQ->GetBinLengthPower();
        int prevDeltaIdx;
        int ceilKey=floorKey+1;
        if(mNextKey==floorKey) {
            UMath::Vector4* nextQuaternionBuffer=mNextQs;mNextQs=mPrevQs;mPrevQs=nextQuaternionBuffer;
            mNextKey=mPrevKey;
        } else {
            if(mPrevKey==ceilKey) {
                for(int ibone=0;ibone<deltaQ->mNumBones;++ibone) mNextQs[ibone]=mPrevQs[ibone];
                mNextKey=mPrevKey;
            }
            DeltaQFastPhysical* floorPhys=reinterpret_cast<DeltaQFastPhysical*>(mBins+floorBinIdx*mBinSize);
            bool preventReverse=floorKey<mPrevKey && !FnAnim::IsReverseDeltaSumEnabled();
            if(mPrevKey!=-1 && floorBinIdx==prevBinIdx && !preventReverse) prevDeltaIdx=mPrevKey&binLenModMask;
            else {
                for(int ibone=0;ibone<deltaQ->mNumBones;++ibone) {
                    if(boneMask->GetBone(boneIdxs[ibone])) {
                    floorPhys[ibone].UnQuantize(mPrevQs[ibone]);
                    }
                }
                prevDeltaIdx=0;
            }
            if(prevDeltaIdx<floorDeltaIdx) AddDeltaMask(floorPhys,deltaQ,prevDeltaIdx,floorDeltaIdx,mPrevQs,boneMask);
            else if(prevDeltaIdx>floorDeltaIdx) SubDeltaMask(floorPhys,deltaQ,prevDeltaIdx,floorDeltaIdx,mPrevQs,boneMask);
        }
        mPrevKey=floorKey;
        float scale;
        bool slerpReqd=false;
        if(!deltaQ->mTimes) {
            if(currTime!=static_cast<float>(frame)) {scale=currTime-static_cast<float>(frame);slerpReqd=true;}
        } else if(floorKey==0) {
            if(currTime!=0.0f) {
                float ceilKeyTime=static_cast<float>(deltaQ->mTimes[0]);
                scale=currTime/ceilKeyTime;slerpReqd=true;
            }
        } else {
            float floorKeyTime=static_cast<float>(deltaQ->mTimes[floorKey-1]);
            if(currTime!=floorKeyTime) {
                float ceilKeyTime=static_cast<float>(deltaQ->mTimes[floorKey]);
                scale=(currTime-floorKeyTime)/(ceilKeyTime-floorKeyTime);slerpReqd=true;
            }
        }
        if(slerpReqd && floorKey<deltaQ->mNumKeys-1) {
            UpdateNextQsMask(deltaQ,ceilKey,floorBinIdx,floorDeltaIdx,boneMask);
            for(int ibone=0;ibone<deltaQ->mNumBones;++ibone) {
                    if(boneMask->GetBone(boneIdxs[ibone])) {
                InterpolateDeltaQFast(scale,mPrevQs[ibone],mNextQs[ibone],*reinterpret_cast<UMath::Vector4*>(q+boneIdxs[ibone]*12));
                    }
            }
        } else {
            for(int ibone=0;ibone<deltaQ->mNumBones;++ibone) {
                    if(boneMask->GetBone(boneIdxs[ibone])) {
                *reinterpret_cast<UMath::Vector4*>(q+boneIdxs[ibone]*12)=mPrevQs[ibone];
                    }
            }
        }
    }
    if(deltaQ->mNumConstBones>0) {
        for(int ibone=0;ibone<deltaQ->mNumConstBones;++ibone) {
            if(boneMask->GetBone(mConstBoneIdxs[ibone])) {
            mConstPhysical[ibone].UnQuantize(*reinterpret_cast<UMath::Vector4*>(q+mConstBoneIdxs[ibone]*12));
            }
        }
    }
    return true;
}
}

namespace EAGL4Anim {
void FnDeltaQFast::AddDelta(DeltaQFastPhysical* floorPhys,DeltaQFast* animation,int prevDeltaIdx,int floorDeltaIdx,UMath::Vector4* prevQs)
{
    DeltaQFastDelta* delta=reinterpret_cast<DeltaQFastDelta*>(reinterpret_cast<unsigned char*>(floorPhys)+animation->mNumBones*6+prevDeltaIdx*animation->mNumBones*3);
    for(int frame=prevDeltaIdx;frame<floorDeltaIdx;++frame) {
        for(int bone=0;bone<animation->mNumBones;++bone) {
            UMath::Vector4 change;
            delta->UnQuantize(mMinRangesf[bone],change);
            prevQs[bone].x += change.x;
            prevQs[bone].y += change.y;
            prevQs[bone].z += change.z;
            prevQs[bone].w += change.w;
            ++delta;
        }
    }
}
void FnDeltaQFast::AddDeltaMask(DeltaQFastPhysical* floorPhys,DeltaQFast* animation,int prevDeltaIdx,int floorDeltaIdx,UMath::Vector4* prevQs,const BoneMask* boneMask)
{
    const unsigned char* boneIndices=animation->mBoneIdxs;
    DeltaQFastDelta* delta=reinterpret_cast<DeltaQFastDelta*>(reinterpret_cast<unsigned char*>(floorPhys)+animation->mNumBones*6+prevDeltaIdx*animation->mNumBones*3);
    for(int frame=prevDeltaIdx;frame<floorDeltaIdx;++frame) {
        for(int bone=0;bone<animation->mNumBones;++bone) {
            if(boneMask->GetBone(boneIndices[bone])) {
            UMath::Vector4 change;
            delta->UnQuantize(mMinRangesf[bone],change);
            prevQs[bone].x += change.x;
            prevQs[bone].y += change.y;
            prevQs[bone].z += change.z;
            prevQs[bone].w += change.w;
            }
            ++delta;
        }
    }
}
void FnDeltaQFast::SubDelta(DeltaQFastPhysical* floorPhys,DeltaQFast* animation,int prevDeltaIdx,int floorDeltaIdx,UMath::Vector4* prevQs)
{
    DeltaQFastDelta* delta=reinterpret_cast<DeltaQFastDelta*>(floorPhys)+(prevDeltaIdx+2)*animation->mNumBones-1;
    for(int frame=prevDeltaIdx-1;frame>=floorDeltaIdx;--frame) {
        for(int bone=animation->mNumBones-1;bone>=0;--bone) {
            UMath::Vector4 change;
            delta->UnQuantize(mMinRangesf[bone],change);
            prevQs[bone].x -= change.x;
            prevQs[bone].y -= change.y;
            prevQs[bone].z -= change.z;
            prevQs[bone].w -= change.w;
            --delta;
        }
    }
}
void FnDeltaQFast::SubDeltaMask(DeltaQFastPhysical* floorPhys,DeltaQFast* animation,int prevDeltaIdx,int floorDeltaIdx,UMath::Vector4* prevQs,const BoneMask* boneMask)
{
    const unsigned char* boneIndices=animation->mBoneIdxs;
    DeltaQFastDelta* delta=reinterpret_cast<DeltaQFastDelta*>(floorPhys)+(prevDeltaIdx+2)*animation->mNumBones-1;
    for(int frame=prevDeltaIdx-1;frame>=floorDeltaIdx;--frame) {
        for(int bone=animation->mNumBones-1;bone>=0;--bone) {
            if(boneMask->GetBone(boneIndices[bone])) {
            UMath::Vector4 change;
            delta->UnQuantize(mMinRangesf[bone],change);
            prevQs[bone].x -= change.x;
            prevQs[bone].y -= change.y;
            prevQs[bone].z -= change.z;
            prevQs[bone].w -= change.w;
            }
            --delta;
        }
    }
}
}

namespace EAGL4Anim {
void FnDeltaQFast::UpdateNextQs(DeltaQFast* animation,int ceilKey,int floorBinIdx,int floorDeltaIdx)
{
    if(ceilKey==mNextKey) return;
    const int nextBin=ceilKey>>animation->mBinLengthPower;
    DeltaQFastPhysical* physical=reinterpret_cast<DeltaQFastPhysical*>(mBins+nextBin*mBinSize);
    if(nextBin!=floorBinIdx) {
        for(int bone=0;bone<animation->mNumBones;++bone) {
            physical[bone].UnQuantize(mNextQs[bone]);

        }
    } else {
        DeltaQFastDelta* delta=reinterpret_cast<DeltaQFastDelta*>(reinterpret_cast<unsigned char*>(physical)+animation->mNumBones*6+floorDeltaIdx*animation->mNumBones*3);
        for(int bone=0;bone<animation->mNumBones;++bone) {
            UMath::Vector4 change;
            delta->UnQuantize(mMinRangesf[bone],change);
            mNextQs[bone].x=change.x+mPrevQs[bone].x;
            mNextQs[bone].y=change.y+mPrevQs[bone].y;
            mNextQs[bone].z=change.z+mPrevQs[bone].z;
            mNextQs[bone].w=change.w+mPrevQs[bone].w;
            ++delta;
        }
    }
    mNextKey=ceilKey;
}
void FnDeltaQFast::UpdateNextQsMask(DeltaQFast* animation,int ceilKey,int floorBinIdx,int floorDeltaIdx,const BoneMask* boneMask)
{
    if(ceilKey==mNextKey) return;
    const unsigned char* boneIndices=animation->mBoneIdxs;
    const int nextBin=ceilKey>>animation->mBinLengthPower;
    DeltaQFastPhysical* physical=reinterpret_cast<DeltaQFastPhysical*>(mBins+nextBin*mBinSize);
    if(nextBin!=floorBinIdx) {
        for(int bone=0;bone<animation->mNumBones;++bone) {
            if(boneMask->GetBone(boneIndices[bone])) {
            physical[bone].UnQuantize(mNextQs[bone]);
            }

        }
    } else {
        DeltaQFastDelta* delta=reinterpret_cast<DeltaQFastDelta*>(reinterpret_cast<unsigned char*>(physical)+animation->mNumBones*6+floorDeltaIdx*animation->mNumBones*3);
        for(int bone=0;bone<animation->mNumBones;++bone) {
            if(boneMask->GetBone(boneIndices[bone])) {
            UMath::Vector4 change;
            delta->UnQuantize(mMinRangesf[bone],change);
            mNextQs[bone].x=change.x+mPrevQs[bone].x;
            mNextQs[bone].y=change.y+mPrevQs[bone].y;
            mNextQs[bone].z=change.z+mPrevQs[bone].z;
            mNextQs[bone].w=change.w+mPrevQs[bone].w;
            }
            ++delta;
        }
    }
    mNextKey=ceilKey;
}
}

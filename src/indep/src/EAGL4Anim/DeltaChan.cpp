#include "../eagl4anim/DeltaChan.h"
#include "../eagl4anim/AnimUtil.h"
#include "../eagl4anim/MemoryPoolManager.h"
#include "../eagl4anim/BoneMask.h"
#include "../../libs/support/utility/UMath.h"
namespace EAGL4Anim {
FnDeltaChan::~FnDeltaChan()
{
    if(mPrevValues) MemoryPoolManager::DeleteBlock(mPrevValues);
    if(mDofMask) MemoryPoolManager::DeleteBlock(mDofMask);
}
void FnDeltaChan::SetAnimMemoryMap(AnimMemoryMap* anim)
{
    if(mPrevValues) {
        if(static_cast<DeltaChan*>(anim)->GetNumDofs()>=static_cast<DeltaChan*>(mpAnim)->GetNumDofs()) {
            MemoryPoolManager::DeleteBlock(mPrevValues);
            mPrevValues=static_cast<float*>(MemoryPoolManager::NewBlock(static_cast<DeltaChan*>(anim)->GetNumDofs()*sizeof(float)));
        }
    } else mPrevValues=static_cast<float*>(MemoryPoolManager::NewBlock(static_cast<DeltaChan*>(anim)->GetNumDofs()*sizeof(float)));
    mpAnim=anim;
    mPrevFrame=-1;
    }
FnKeyDeltaChan::~FnKeyDeltaChan()
{
    if(mPrevValues) MemoryPoolManager::DeleteBlock(mPrevValues);
    if(mDofMask) MemoryPoolManager::DeleteBlock(mDofMask);
}
void FnKeyDeltaChan::SetAnimMemoryMap(AnimMemoryMap* anim)
{
    if(mPrevValues) {
        if(reinterpret_cast<DeltaChan*>(anim)->GetNumDofs()>=reinterpret_cast<DeltaChan*>(mpAnim)->GetNumDofs()) {
            MemoryPoolManager::DeleteBlock(mPrevValues);
            mPrevValues=static_cast<float*>(MemoryPoolManager::NewBlock(reinterpret_cast<DeltaChan*>(anim)->GetNumDofs()*sizeof(float)));
        }
    } else mPrevValues=static_cast<float*>(MemoryPoolManager::NewBlock(reinterpret_cast<DeltaChan*>(anim)->GetNumDofs()*sizeof(float)));
    mpAnim=anim;
    mPrevKey=-1;
    }
bool FnKeyDeltaChan::GetLength(float& timeLength) const
{
    KeyDeltaChan* keyChan=static_cast<KeyDeltaChan*>(mpAnim);
    int numKeys=keyChan->GetNumKeys();
    timeLength=static_cast<float>(keyChan->GetKeyTimes()[numKeys-2]+1);
    return true;
}
int FnKeyDeltaChan::FindLowerKey(float currTime)
{
    int result=static_cast<int>(currTime);
    KeyDeltaChan* keyChan=static_cast<KeyDeltaChan*>(mpAnim);
    unsigned short* keyTimes=keyChan->GetKeyTimes();
    int numKeys=keyChan->GetNumKeys();
    if(static_cast<float>(keyTimes[0])>currTime) return 0;
    int lowerKey=mPrevKey<1?0:mPrevKey-1;
    if(keyTimes[lowerKey]<=result) {
        while(lowerKey<numKeys-2 && keyTimes[lowerKey+1]<=result) ++lowerKey;
    } else {
        while(lowerKey>0 && keyTimes[lowerKey]>result) --lowerKey;
    }
    return lowerKey+1;
}
void FnKeyLerpChan::Eval(float prevTime ,float currTime,float* evalBuffer) { EvalSQT(currTime,evalBuffer,0); }
void FnKeyQuatChan::Eval(float prevTime ,float currTime,float* evalBuffer) { EvalSQT(currTime,evalBuffer,0); }
bool FnDeltaLerpChan::EvalWeights(float currTime,float* weights) { Eval(currTime,currTime,weights); return true; }
bool FnDeltaLerpChan::EvalVel2D(float currTime,float* vel) { Eval(currTime,currTime,vel); return true; }
}

namespace EAGL4Anim {
// PC 004A1400; full operation audit in R22 evidence.
void FnDeltaChan::EvalToPrevValues(int frame) {
    DeltaChan *deltaChan = reinterpret_cast<DeltaChan *>(mpAnim);
    DeltaCompressedData *deltaData = deltaChan->GetDeltaData();
    const int numFrames = deltaChan->GetNumFrames();

    if (frame >= numFrames) {
        frame = numFrames - 1;
    } else if (frame < 0) {
        frame = 0;
    }

    unsigned short numDofs = deltaData->GetNumDofs();
    deltaData->DecompressValues(0, numDofs, mPrevFrame, frame, mPrevValues, mPrevValues);
    mPrevFrame = frame;
}
}

namespace EAGL4Anim {
// PC 004A1440; full operation audit in R22 evidence.
void FnDeltaChan::EvalToPrevValues(int frame, int numDofPerBone, int, const unsigned short *) {
    DeltaChan *deltaChan = reinterpret_cast<DeltaChan *>(mpAnim);
    DeltaCompressedData *deltaData = deltaChan->GetDeltaData();
    const int numFrames = deltaChan->GetNumFrames();

    if (frame >= numFrames) {
        frame = numFrames - 1;
    } else if (frame < 0) {
        frame = 0;
    }

    deltaData->DecompressValues(numDofPerBone, mPrevFrame, frame, mPrevValues, mPrevValues, mNumDofs, mDofMask);
    mPrevFrame = frame;
}
}

namespace EAGL4Anim {
// PC 004A1A30; full operation audit in R22 evidence.
void FnKeyDeltaChan::EvalToPrevValues(int key) {
    KeyDeltaChan *keyChan = reinterpret_cast<KeyDeltaChan *>(mpAnim);
    DeltaCompressedData *deltaData = keyChan->GetDeltaData();
    unsigned short numDofs = deltaData->GetNumDofs();

    deltaData->DecompressValues(0, numDofs, mPrevKey, key, mPrevValues, mPrevValues);
    mPrevKey = key;
}
}

namespace EAGL4Anim {
// PC 004A1A60; full operation audit in R22 evidence.
void FnKeyDeltaChan::EvalToPrevValues(int key, int numDofPerBone, int, const unsigned short *) {
    KeyDeltaChan *keyChan = reinterpret_cast<KeyDeltaChan *>(mpAnim);
    DeltaCompressedData *deltaData = keyChan->GetDeltaData();

    deltaData->DecompressValues(numDofPerBone, mPrevKey, key, mPrevValues, mPrevValues, mNumDofs, mDofMask);
    mPrevKey = key;
}
}

namespace EAGL4Anim {
// PC 004A1490; full operation audit in R22 evidence.
void FnDeltaLerpChan::Eval(float prevTime , float currTime, float *evalBuffer) {
    int floorFrame = static_cast<int>(currTime);
    int ceilFrame = floorFrame + 1;
    EvalToPrevValues(floorFrame);

    DeltaChan *deltaChan = reinterpret_cast<DeltaChan *>(mpAnim);
    int numFrames = deltaChan->GetNumFrames();
    DeltaCompressedData *deltaData = deltaChan->GetDeltaData();
    unsigned short numDofs = deltaData->GetNumDofs();
    unsigned short *dofIndices = deltaChan->GetDofIndices();

    if (currTime == static_cast<float>(floorFrame) || ceilFrame >= numFrames) {
        for (int idof = 0; idof < numDofs; idof++) {
            evalBuffer[dofIndices[idof]] = mPrevValues[idof];
        }
    } else {
        float t = currTime - static_cast<float>(floorFrame);
        deltaData->DecompressValuesIndexed(0, numDofs, floorFrame, ceilFrame, mPrevValues, evalBuffer, 1, dofIndices, t);
    }
}
}

namespace EAGL4Anim {
// PC 004A88E0; full operation audit in R22 evidence.
bool FnDeltaLerpChan::EvalSQT(float currTime, float *sqt, const BoneMask *boneMask) {
    if (!boneMask) {
        if (mBoneMask) {
            mPrevFrame = -1;
            mBoneMask = 0;
        }
        int floorFrame = static_cast<int>(currTime);
        int ceilFrame = floorFrame + 1;
        EvalToPrevValues(floorFrame);

        DeltaChan *deltaChan = reinterpret_cast<DeltaChan *>(mpAnim);
        int numFrames = deltaChan->GetNumFrames();
        DeltaCompressedData *deltaData = deltaChan->GetDeltaData();
        unsigned short numDofs = deltaData->GetNumDofs();
        unsigned short *dofIndices = deltaChan->GetDofIndices();

        if (currTime == static_cast<float>(floorFrame) || ceilFrame >= numFrames) {
            for (int idof = 0; idof < numDofs; idof++) {
                sqt[dofIndices[idof]] = mPrevValues[idof];
            }
        } else {
            float t = currTime - static_cast<float>(floorFrame);
            deltaData->DecompressValuesIndexed(0, numDofs, floorFrame, ceilFrame, mPrevValues, sqt, 1, dofIndices, t);
        }
    } else {
        return EvalSQTMask(currTime, sqt, boneMask);
    }
    return true;
}
}

namespace EAGL4Anim {
// PC 004A15C0; full operation audit in R22 evidence.
bool FnDeltaLerpChan::EvalSQTMask(float currTime, float *sqt, const BoneMask *boneMask) {
    if (boneMask != mBoneMask) {
        mPrevFrame = -1;
        mBoneMask = boneMask;
    }

    DeltaChan *deltaChan = reinterpret_cast<DeltaChan *>(mpAnim);
    int numFrames = deltaChan->GetNumFrames();
    DeltaCompressedData *deltaData = deltaChan->GetDeltaData();
    unsigned short numDofs = deltaData->GetNumDofs();
    unsigned short *dofIndices = deltaChan->GetDofIndices();

    int idof;
    int boneIdx;
    if (mDofMask == 0 && numDofs != 0) {
        mDofMask = reinterpret_cast<unsigned short *>(MemoryPoolManager::NewBlock(numDofs * sizeof(*mDofMask)));
        for (idof = 0; idof < numDofs; idof++) {
            boneIdx = (dofIndices[idof] / 0xCu) & 0xFF;
            if (boneMask->GetBone(boneIdx)) {
                mDofMask[mNumDofs++] = static_cast<unsigned short>(idof);
            }
        }
    }

    int floorFrame = static_cast<int>(currTime);
    int ceilFrame = floorFrame + 1;

    EvalToPrevValues(floorFrame, 1, mNumDofs, mDofMask);

    if (currTime == static_cast<float>(floorFrame) || ceilFrame >= numFrames) {
        for (idof = 0; idof < mNumDofs; idof++) {
            sqt[dofIndices[mDofMask[idof]]] = mPrevValues[mDofMask[idof]];
        }
    } else {
        float t = currTime - static_cast<float>(floorFrame);
        deltaData->DecompressValuesIndexed(floorFrame, ceilFrame, mPrevValues, sqt, 1, dofIndices, t, mNumDofs, mDofMask);
    }
    return true;
}
}

namespace EAGL4Anim {
// PC 004A1740; full operation audit in R22 evidence.
void FnDeltaQuatChan::Eval(float prevTime , float currTime, float *evalBuffer) {
    int floorFrame = static_cast<int>(currTime);
    int ceilFrame = floorFrame + 1;
    EvalToPrevValues(floorFrame);

    DeltaChan *deltaChan = reinterpret_cast<DeltaChan *>(mpAnim);
    int numFrames = deltaChan->GetNumFrames();
    DeltaCompressedData *deltaData = deltaChan->GetDeltaData();
    unsigned short numDofs = deltaData->GetNumDofs();
    unsigned short *dofIndices = deltaChan->GetDofIndices();

    int idof;
    int iquat;

    if (currTime == static_cast<float>(floorFrame) || ceilFrame >= numFrames) {
        for (iquat = 0, idof = 0; iquat < numDofs; iquat += 4, idof++) {
            *reinterpret_cast<UMath::Vector4 *>(&evalBuffer[dofIndices[idof]]) = *reinterpret_cast<UMath::Vector4 *>(&mPrevValues[iquat]);
        }
    } else {
        float t = currTime - static_cast<float>(floorFrame);
        deltaData->DecompressValuesIndexed(0, numDofs, floorFrame, ceilFrame, mPrevValues, evalBuffer, 4, dofIndices, t);
    }
}
}

namespace EAGL4Anim {
// PC 004A8A50; full operation audit in R22 evidence.
bool FnDeltaQuatChan::EvalSQT(float currTime, float *sqt, const BoneMask *boneMask) {
    if (!boneMask) {
        if (mBoneMask) {
            mPrevFrame = -1;
            mBoneMask = 0;
        }

        DeltaChan *deltaChan = reinterpret_cast<DeltaChan *>(mpAnim);
        int numFrames = deltaChan->GetNumFrames();
        DeltaCompressedData *deltaData = deltaChan->GetDeltaData();
        unsigned short numDofs = deltaData->GetNumDofs();
        unsigned short *dofIndices = deltaChan->GetDofIndices();

        int idof;
        int iquat;

        int floorFrame = static_cast<int>(currTime);
        int ceilFrame = floorFrame + 1;
        EvalToPrevValues(floorFrame);

        if (currTime == static_cast<float>(floorFrame) || ceilFrame >= numFrames) {
            for (iquat = 0, idof = 0; iquat < numDofs; iquat += 4, idof++) {
                *reinterpret_cast<UMath::Vector4 *>(&sqt[dofIndices[idof]]) = *reinterpret_cast<UMath::Vector4 *>(&mPrevValues[iquat]);
            }
        } else {
            float t = currTime - static_cast<float>(floorFrame);
            deltaData->DecompressValuesIndexed(0, numDofs, floorFrame, ceilFrame, mPrevValues, sqt, 4, dofIndices, t);
        }
    } else {
        return EvalSQTMask(currTime, sqt, boneMask);
    }
    return true;
}
}

namespace EAGL4Anim {
// PC 004A1830; full operation audit in R22 evidence.
bool FnDeltaQuatChan::EvalSQTMask(float currTime, float *sqt, const BoneMask *boneMask) {
    if (boneMask != mBoneMask) {
        mPrevFrame = -1;
        mBoneMask = boneMask;
    }

    DeltaChan *deltaChan = reinterpret_cast<DeltaChan *>(mpAnim);
    int numFrames = deltaChan->GetNumFrames();
    DeltaCompressedData *deltaData = deltaChan->GetDeltaData();
    unsigned short numDofs = deltaData->GetNumDofs();
    unsigned short *dofIndices = deltaChan->GetDofIndices();

    int idof;
    int iquat;

    int boneIdx;
    if (mDofMask == 0 && numDofs != 0) {
        mDofMask = reinterpret_cast<unsigned short *>(MemoryPoolManager::NewBlock(numDofs * sizeof(*mDofMask)));
        for (iquat = 0, idof = 0; iquat < numDofs; iquat += 4, idof++) {
            boneIdx = (dofIndices[idof] / 0xCu) & 0xFF;
            if (boneMask->GetBone(boneIdx)) {
                mDofMask[mNumDofs++] = static_cast<unsigned short>(idof);
            }
        }
    }

    int floorFrame = static_cast<int>(currTime);
    int ceilFrame = floorFrame + 1;
    EvalToPrevValues(floorFrame, 4, mNumDofs, mDofMask);

    if (currTime == static_cast<float>(floorFrame) || ceilFrame >= numFrames) {
        for (idof = 0; idof < mNumDofs; idof++) {
            *reinterpret_cast<UMath::Vector4 *>(&sqt[dofIndices[mDofMask[idof]]]) =
                *reinterpret_cast<UMath::Vector4 *>(&mPrevValues[mDofMask[idof] * 4]);
        }
    } else {
        float t = currTime - static_cast<float>(floorFrame);
        deltaData->DecompressValuesIndexed(floorFrame, ceilFrame, mPrevValues, sqt, 4, dofIndices, t, mNumDofs, mDofMask);
    }
    return true;
}
}

namespace EAGL4Anim {
// PC 004A8BA0; full operation audit in R22 evidence.
bool FnKeyLerpChan::EvalSQT(float currTime, float *sqt, const BoneMask *boneMask) {
    if (!boneMask) {
        if (mBoneMask) {
            mPrevKey = -1;
            mBoneMask = 0;
        }
        int lowKey = FindLowerKey(currTime);
        EvalToPrevValues(lowKey);

        KeyLerpChan *keyChan = reinterpret_cast<KeyLerpChan *>(mpAnim);
        int numKeys = keyChan->GetNumKeys();
        DeltaCompressedData *deltaData = keyChan->GetDeltaData();
        unsigned short numDofs = deltaData->GetNumDofs();
        unsigned short *keyTimes = keyChan->GetKeyTimes();
        unsigned short *dofIndices = keyChan->GetDofIndices();

        int lowKeyTime;
        if (lowKey == 0) {
            lowKeyTime = 0;
        } else {
            lowKeyTime = keyTimes[lowKey - 1];
        };

        if (lowKeyTime == currTime || (lowKey == numKeys - 1 && currTime > keyTimes[numKeys - 2]) || (lowKey == 0 && currTime < 0.0f)) {
            for (int idof = 0; idof < numDofs; idof++) {
                sqt[dofIndices[idof]] = mPrevValues[idof];
            }
        } else {
            float t = static_cast<float>((currTime - lowKeyTime) / (keyTimes[lowKey] - lowKeyTime));
            deltaData->DecompressValuesIndexed(0, numDofs, lowKey, lowKey + 1, mPrevValues, sqt, 1, dofIndices, t);
        }
    } else {
        return EvalSQTMask(currTime, sqt, boneMask);
    }
    return true;
}
}

namespace EAGL4Anim {
// PC 004A1AA0; full operation audit in R22 evidence.
bool FnKeyLerpChan::EvalSQTMask(float currTime, float *sqt, const BoneMask *boneMask) {
    if (boneMask != mBoneMask) {
        mPrevKey = -1;
        mBoneMask = boneMask;
    }

    KeyLerpChan *keyChan = reinterpret_cast<KeyLerpChan *>(mpAnim);
    int numKeys = keyChan->GetNumKeys();
    DeltaCompressedData *deltaData = keyChan->GetDeltaData();
    unsigned short numDofs = deltaData->GetNumDofs();
    unsigned short *keyTimes = keyChan->GetKeyTimes();
    unsigned short *dofIndices = keyChan->GetDofIndices();

    int idof;
    int boneIdx;
    if (mDofMask == 0 && numDofs != 0) {
        mDofMask = reinterpret_cast<unsigned short *>(MemoryPoolManager::NewBlock(numDofs * sizeof(*mDofMask)));
        for (idof = 0; idof < numDofs; idof++) {
            boneIdx = (dofIndices[idof] / 0xCu) & 0xFF;
            if (boneMask->GetBone(boneIdx)) {
                mDofMask[mNumDofs++] = static_cast<unsigned short>(idof);
            }
        }
    }

    int lowKey = FindLowerKey(currTime);
    EvalToPrevValues(lowKey, 1, mNumDofs, mDofMask);
    int lowKeyTime;
    if (lowKey == 0) {
        lowKeyTime = 0;
    } else {
        lowKeyTime = keyTimes[lowKey - 1];
    };

    if (lowKeyTime == currTime || (lowKey == numKeys - 1 && currTime > keyTimes[numKeys - 2]) || (lowKey == 0 && currTime < 0.0f)) {
        for (idof = 0; idof < mNumDofs; idof++) {
            sqt[dofIndices[mDofMask[idof]]] = mPrevValues[mDofMask[idof]];
        }
    } else {
        float t = static_cast<float>((currTime - lowKeyTime) / (keyTimes[lowKey] - lowKeyTime));
        deltaData->DecompressValuesIndexed(lowKey, lowKey + 1, mPrevValues, sqt, 1, dofIndices, t, mNumDofs, mDofMask);
    }
    return true;
}
}

namespace EAGL4Anim {
bool FnKeyQuatChan::EvalSQT(float currTime,float* sqt,const BoneMask* boneMask)
{
    if (boneMask) return EvalSQTMask(currTime,sqt,boneMask);
    if (mBoneMask) { mPrevKey=-1; mBoneMask=0; }
    KeyQuatChan* keyChan=static_cast<KeyQuatChan*>(mpAnim);
    const int numKeys=keyChan->GetNumKeys();
    unsigned short* keyTimes=keyChan->GetKeyTimes();
    DeltaCompressedData* deltaData=keyChan->GetDeltaData();
    const unsigned short numDofs=static_cast<unsigned short>(deltaData->GetNumDofs());
    unsigned short* dofIndices=keyChan->GetDofIndices();
    const int lowKey=FindLowerKey(currTime);
    EvalToPrevValues(lowKey);
    const int lowKeyTime=lowKey==0?0:keyTimes[lowKey-1];
    const float lowTime=static_cast<float>(lowKeyTime);
    if (currTime==lowTime || (lowKey==numKeys-1 && currTime>keyTimes[numKeys-2]) || (lowKey==0 && currTime<0.0f)) {
        for (int iquat=0,idof=0;iquat<numDofs;iquat+=4,++idof) {
            float* blendValue=sqt+dofIndices[idof];
            const float* previous=mPrevValues+iquat;
            blendValue[0]=previous[0]; blendValue[1]=previous[1];
            blendValue[2]=previous[2]; blendValue[3]=previous[3];
        }
    } else {
        const float t=static_cast<float>((static_cast<float>(currTime)-lowTime)/(static_cast<int>(keyTimes[lowKey])-lowKeyTime));
        float ceilQuat[4];
        for (int iquat=0,idof=0;iquat<numDofs;iquat+=4,++idof) {
            deltaData->DecompressValues(iquat,4,lowKey,lowKey+1,mPrevValues+iquat,ceilQuat);
            float* blendValue=sqt+dofIndices[idof];
            FastQuatBlendF4(t,mPrevValues+iquat,ceilQuat,blendValue);
        }
    }
    return true;
}
bool FnKeyQuatChan::EvalSQTMask(float currTime,float* sqt,const BoneMask* boneMask)
{
    if (boneMask!=mBoneMask) { mPrevKey=-1; mBoneMask=boneMask; }
    KeyQuatChan* keyChan=static_cast<KeyQuatChan*>(mpAnim);
    const int numKeys=keyChan->GetNumKeys();
    unsigned short* keyTimes=keyChan->GetKeyTimes();
    DeltaCompressedData* deltaData=keyChan->GetDeltaData();
    const unsigned short numDofs=static_cast<unsigned short>(deltaData->GetNumDofs());
    unsigned short* dofIndices=keyChan->GetDofIndices();
    if (!mDofMask && numDofs) {
        mDofMask=static_cast<unsigned short*>(MemoryPoolManager::NewBlock(static_cast<std::size_t>(numDofs)*2));
        for (int iquat=0,idof=0;iquat<numDofs;iquat+=4,++idof) {
            const unsigned char boneIdx=static_cast<unsigned char>(dofIndices[idof]/12u);
            if (boneMask->GetBone(boneIdx)) mDofMask[mNumDofs++]=static_cast<unsigned short>(idof);
        }
    }
    const int lowKey=FindLowerKey(currTime);
    EvalToPrevValues(lowKey,4,mNumDofs,mDofMask);
    const int lowKeyTime=lowKey==0?0:keyTimes[lowKey-1];
    const float lowTime=static_cast<float>(lowKeyTime);
    if (currTime==lowTime || (lowKey==numKeys-1 && currTime>keyTimes[numKeys-2]) || (lowKey==0 && currTime<0.0f)) {
        for (int idof=0;idof<mNumDofs;++idof) {
            const unsigned short iquat=mDofMask[idof];
            const float* previous=mPrevValues+iquat*4;
            float* blendValue=sqt+dofIndices[iquat];
            blendValue[0]=previous[0]; blendValue[1]=previous[1];
            blendValue[2]=previous[2]; blendValue[3]=previous[3];
        }
    } else {
        const float t=static_cast<float>((static_cast<long double>(currTime)-lowTime)/(static_cast<int>(keyTimes[lowKey])-lowKeyTime));
        float ceilQuat[4];
        for (int idof=0;idof<mNumDofs;++idof) {
            const unsigned short iquat=mDofMask[idof];
            deltaData->DecompressValues(iquat*4,4,lowKey,lowKey+1,mPrevValues+iquat*4,ceilQuat);
            const unsigned short selected=mDofMask[idof];
            float* blendValue=sqt+dofIndices[selected];
            FastQuatBlendF4(t,mPrevValues+selected*4,ceilQuat,blendValue);
        }
    }
    return true;
}
}

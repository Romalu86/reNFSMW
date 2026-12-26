#pragma once
#include "../Identifiers/AnimationValues.hpp"
#include "AnimMemoryMap.h"
#include <cstdint>
#include "../../libs/support/utility/UMath.h"
namespace EAGL4Anim {
struct DeltaF3MinRange {
    float mPhysMin[3];
    float mPhysRange[3];
    float mDeltaMin[3];
    float mDeltaRange[3];
};
class DeltaF3 : public AnimMemoryMap {
public:
    struct DofInfo {
        float mPhysMin[3];
        float mPhysRange[3];
        unsigned short mQuantMin[3];
        unsigned short mQuantRange[3];
    };
    DeltaF3();
    ~DeltaF3();
    unsigned short GetNumFrames() const { return mTimes?static_cast<unsigned short>(mTimes[mNumFrames-2]+1):mNumFrames; }
    void SetNumFrames(unsigned short numFrames);
    unsigned short GetNumBones() const { return mNumBones; }
    void SetNumBones(unsigned short numBones);
    unsigned char GetNumConstBones() const;
    void SetNumConstBones(int numConstBones);
    unsigned int GetBinLength() const { return 1u << mBinLengthPower; }
    unsigned char GetBinLengthPower() const { return mBinLengthPower; }
    unsigned int GetBinLengthModMask() const { return EAGL_BIN_LENGTH_VALUE_MASK >> (31u - mBinLengthPower); }
    void SetBinLengthPower(int binLengthPower);
    unsigned short* GetDofIndices() { return mDofIdxs; }
    int GetFrameDeltaSize() const { return mNumBones*3; }
    int GetBinSize() const { return static_cast<int>(((GetBinLength()+1u)*mNumBones*3u+1u)&~1u); }
    void GetArrays(DofInfo*& dofInfo,unsigned char*& channelData);
    DofInfo* GetDofInfo() { return reinterpret_cast<DofInfo*>(this+1); }
    unsigned char* GetBin(int binIdx)
    {
        return reinterpret_cast<unsigned char*>(reinterpret_cast<std::uintptr_t>(this)+sizeof(DeltaF3)+mNumBones*sizeof(DofInfo)+static_cast<unsigned int>(binIdx)*static_cast<unsigned int>(GetBinSize()));
    }
    unsigned short* GetPhysical(unsigned char* binData);
    unsigned char* GetDelta(unsigned char* binData,int frameIdx)
    {
        return reinterpret_cast<unsigned char*>(reinterpret_cast<std::uintptr_t>(binData)+(static_cast<unsigned int>(frameIdx)+2u)*mNumBones*3u);
    }
    unsigned short* GetConstBoneIdx()
    {
        unsigned int binSize=GetBinSize();
        unsigned int numBins=mNumFrames >> GetBinLengthPower();
        std::uintptr_t s=reinterpret_cast<std::uintptr_t>(GetBin(0))+binSize*numBins;
        int r=static_cast<int>(mNumFrames&GetBinLengthModMask());
        if(r>0) s=(s+(r+1u)*mNumBones*3u+1u)&~std::uintptr_t(1);
        if(mNumBones==0) s=(s+1u)&~std::uintptr_t(1);
        return reinterpret_cast<unsigned short*>(s);
    }
    float* GetConstPhysical()
    {
        return reinterpret_cast<float*>((reinterpret_cast<std::uintptr_t>(GetConstBoneIdx())+mNumConstBones*2u+3u)&~std::uintptr_t(3));
    }
    static int ComputeSize(int frameCount,int boneCount,int constantBoneCount,int binLengthPower,bool includeAttributes);
    void UnQuantizePhysical(const DeltaF3MinRange& dofInfo,const unsigned short* physFrame,UMath::Vector3& result) const
    {
        result.x=physFrame[0]*dofInfo.mPhysRange[0]+dofInfo.mPhysMin[0];
        result.y=physFrame[1]*dofInfo.mPhysRange[1]+dofInfo.mPhysMin[1];
        result.z=physFrame[2]*dofInfo.mPhysRange[2]+dofInfo.mPhysMin[2];
    }
    void UnQuantizeDelta(const DeltaF3MinRange& dofInfo,const unsigned char* deltaFrame,int boneIdx,UMath::Vector3& result) const
    {
        deltaFrame+=boneIdx*3;
        result.x=static_cast<float>(static_cast<long double>(deltaFrame[0])*dofInfo.mDeltaRange[0]+dofInfo.mDeltaMin[0]);
        result.y=static_cast<float>(static_cast<long double>(deltaFrame[1])*dofInfo.mDeltaRange[1]+dofInfo.mDeltaMin[1]);
        result.z=static_cast<float>(static_cast<long double>(deltaFrame[2])*dofInfo.mDeltaRange[2]+dofInfo.mDeltaMin[2]);
    }
    unsigned short* mDofIdxs;
    unsigned short* mTimes;
    unsigned short mNumFrames;
    unsigned short mNumBones;
    unsigned char mBinLengthPower;
    unsigned char mNumConstBones;
    unsigned char mPadding[2];
};
}

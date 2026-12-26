#pragma once
#include "../Identifiers/AnimationValues.hpp"
#include "AnimMemoryMap.h"
#include <cstdint>
namespace EAGL4Anim {
struct DeltaF1MinRange {
    float mPhysMin;
    float mPhysRange;
    float mDeltaMin;
    float mDeltaRange;
};
class DeltaF1 : public AnimMemoryMap {
public:
    struct DofInfo {
        float mPhysMin;
        float mPhysRange;
        unsigned short mQuantMin;
        unsigned short mQuantRange;
    };
    DeltaF1();
    ~DeltaF1();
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
    int GetFrameDeltaSize() const { return mNumBones*1; }
    int GetBinSize() const { return static_cast<int>(((GetBinLength()+1u)*mNumBones*1u+1u)&~1u); }
    void GetArrays(DofInfo*& dofInfo,unsigned char*& channelData);
    int GetFrameStride() const;
    DofInfo* GetDofInfo() { return reinterpret_cast<DofInfo*>(this+1); }
    unsigned char* GetBin(int binIdx)
    {
        return reinterpret_cast<unsigned char*>(reinterpret_cast<std::uintptr_t>(this)+sizeof(DeltaF1)+mNumBones*sizeof(DofInfo)+static_cast<unsigned int>(binIdx)*static_cast<unsigned int>(GetBinSize()));
    }
    unsigned short* GetPhysical(unsigned char* binData);
    unsigned char* GetDelta(unsigned char* binData,int frameIdx)
    {
        return reinterpret_cast<unsigned char*>(reinterpret_cast<std::uintptr_t>(binData)+(static_cast<unsigned int>(frameIdx)+2u)*mNumBones*1u);
    }
    unsigned short* GetConstBoneIdx()
    {
        unsigned int binSize=GetBinSize();
        unsigned int numBins=mNumFrames >> GetBinLengthPower();
        std::uintptr_t s=reinterpret_cast<std::uintptr_t>(GetBin(0))+binSize*numBins;
        int r=static_cast<int>(mNumFrames&GetBinLengthModMask());
        if(r>0) s=(s+(r+1u)*mNumBones*1u+1u)&~std::uintptr_t(1);
        if(mNumBones==0) s=(s+1u)&~std::uintptr_t(1);
        return reinterpret_cast<unsigned short*>(s);
    }
    float* GetConstPhysical()
    {
        return reinterpret_cast<float*>((reinterpret_cast<std::uintptr_t>(GetConstBoneIdx())+mNumConstBones*2u+3u)&~std::uintptr_t(3));
    }
    static int ComputeSize(int frameCount,int boneCount,int constantBoneCount,int binLengthPower,bool includeAttributes);
    float UnQuantizePhysical(const DeltaF1MinRange& dofInfo,unsigned short physFrame) const
    { return physFrame * dofInfo.mPhysRange + dofInfo.mPhysMin; }
    float UnQuantizeDelta(const DeltaF1MinRange& dofInfo,unsigned char deltaFrame) const
    { return deltaFrame * dofInfo.mDeltaRange + dofInfo.mDeltaMin; }
    unsigned short* mDofIdxs;
    unsigned short* mTimes;
    unsigned short mNumFrames;
    unsigned short mNumBones;
    unsigned char mBinLengthPower;
    unsigned char mNumConstBones;
    unsigned char mPadding[2];
};
}

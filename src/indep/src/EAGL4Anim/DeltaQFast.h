#pragma once
#include "../Identifiers/AnimationValues.hpp"
#include "AnimMemoryMap.h"
#include "../../libs/support/utility/UMath.h"
#include <cstdint>
namespace EAGL4Anim {
struct DeltaQFastMinRangef { UMath::Vector4 mMin; UMath::Vector4 mRange; };
struct DeltaQFastMinRange {
    unsigned short mMin[4];
    unsigned short mRange[4];
    void UnQuantize(DeltaQFastMinRangef& minRangef) const
    {
        minRangef.mMin.x=static_cast<float>(static_cast<float>(mMin[0])*3.051804378628731e-05f-1.0f);
        minRangef.mMin.y=static_cast<float>(static_cast<float>(mMin[1])*3.051804378628731e-05f-1.0f);
        minRangef.mMin.z=static_cast<float>(static_cast<float>(mMin[2])*3.051804378628731e-05f-1.0f);
        minRangef.mMin.w=static_cast<float>(static_cast<float>(mMin[3])*3.051804378628731e-05f-1.0f);
        minRangef.mRange.x=static_cast<float>(static_cast<float>(mRange[0])*3.051804378628731e-05f);
        minRangef.mRange.y=static_cast<float>(static_cast<float>(mRange[1])*3.051804378628731e-05f);
        minRangef.mRange.z=static_cast<float>(static_cast<float>(mRange[2])*3.051804378628731e-05f);
        minRangef.mRange.w=static_cast<float>(static_cast<float>(mRange[3])*3.051804378628731e-05f);
    }
};
struct DeltaQFastPhysical {
    unsigned short mW0:4; unsigned short mX:12;
    unsigned short mW1:4; unsigned short mY:12;
    unsigned short mW2:4; unsigned short mZ:12;
    void UnQuantize(UMath::Vector4& q) const
    {
        q.x=static_cast<float>(static_cast<float>(mX)*0.0004884005174972117f-1.0f);
        q.y=static_cast<float>(static_cast<float>(mY)*0.0004884005174972117f-1.0f);
        q.z=static_cast<float>(static_cast<float>(mZ)*0.0004884005174972117f-1.0f);
        q.w=static_cast<float>(static_cast<float>(static_cast<unsigned short>((mW0*16+mW1)*16+mW2))*0.0004884005174972117f-1.0f);
    }
};
struct DeltaQFastDelta {
    unsigned char mW0:2; unsigned char mX:6;
    unsigned char mW1:2; unsigned char mY:6;
    unsigned char mW2:2; unsigned char mZ:6;
    void UnQuantize(const DeltaQFastMinRangef& minRangef,UMath::Vector4& q) const
    {
        q.x=static_cast<float>(static_cast<float>(mX)*minRangef.mRange.x*0.01587301678955555f+minRangef.mMin.x);
        q.y=static_cast<float>(static_cast<float>(mY)*minRangef.mRange.y*0.01587301678955555f+minRangef.mMin.y);
        q.z=static_cast<float>(static_cast<float>(mZ)*minRangef.mRange.z*0.01587301678955555f+minRangef.mMin.z);
        q.w=static_cast<float>(static_cast<float>(static_cast<unsigned char>((mW0*4+mW1)*4+mW2))*minRangef.mRange.w*0.01587301678955555f+minRangef.mMin.w);
    }
};
class DeltaQFast : public AnimMemoryMap {
public:
    DeltaQFast();
    ~DeltaQFast();
    unsigned int GetBinLength() const { return 1u << mBinLengthPower; }
    unsigned int GetBinLengthPower() const { return mBinLengthPower; }
    unsigned int GetBinLengthModMask() const { return EAGL_BIN_LENGTH_VALUE_MASK >> (31u - mBinLengthPower); }
    void GetArrays(DeltaQFastMinRange*& minRanges,unsigned char*& bins,unsigned char*& constBoneIdxs,DeltaQFastPhysical*& constPhysical)
    {
        minRanges=GetMinRange();
        bins=reinterpret_cast<unsigned char*>(minRanges+mNumBones);
        constBoneIdxs=GetConstBoneIdx();
        constPhysical=GetConstPhysical();
    }
    int GetBinSize() const { return static_cast<int>(((GetBinLength()+1u)*mNumBones*3u+1u)&~1u); }
    int GetNumFrames() const
    {
        if (!mTimes) return mNumKeys;
        return static_cast<int>(mTimes[mNumKeys-2])+1;
    }
    DeltaQFastMinRange* GetMinRange() { return reinterpret_cast<DeltaQFastMinRange*>(mPadding+1); }
    unsigned char* GetBoneIdx();
    unsigned char* GetBin(int binIdx)
    {
        return reinterpret_cast<unsigned char*>(reinterpret_cast<std::uintptr_t>(GetMinRange())+mNumBones*sizeof(DeltaQFastMinRange)+static_cast<unsigned int>(binIdx)*static_cast<unsigned int>(GetBinSize()));
    }
    DeltaQFastPhysical* GetPhysical(unsigned char* binData);
    DeltaQFastDelta* GetDelta(unsigned char* binData,int frameIdx);
    unsigned char* GetConstBoneIdx()
    {
        unsigned int binLength=GetBinLength();
        unsigned int numBins=mNumKeys/binLength;
        int r=static_cast<int>(mNumKeys%binLength);
        std::uintptr_t s=reinterpret_cast<std::uintptr_t>(GetBin(0))+static_cast<unsigned int>(GetBinSize())*numBins;
        if(r>0) s+=(r+1u)*mNumBones*3u;
        return reinterpret_cast<unsigned char*>(s);
    }
    DeltaQFastPhysical* GetConstPhysical()
    {
        return reinterpret_cast<DeltaQFastPhysical*>((reinterpret_cast<std::uintptr_t>(GetConstBoneIdx())+mNumConstBones+1u)&~std::uintptr_t(1));
    }
    static int ComputeSize(int frameCount,int boneCount,int constantBoneCount,int binLengthPower,bool includeAttributes);
    unsigned short mNumKeys;
    unsigned char mNumBones;
    unsigned char mNumConstBones;
    unsigned short* mTimes;
    unsigned char* mBoneIdxs;
    unsigned char mBinLengthPower;
    unsigned char mPadding[1];
};
}

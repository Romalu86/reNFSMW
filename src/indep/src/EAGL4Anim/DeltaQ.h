#pragma once
#include "../Identifiers/AnimationValues.hpp"
#include "AnimMemoryMap.h"
#include "../../libs/support/utility/UMath.h"
#include <cstdint>
namespace EAGL4Anim {
struct DeltaQMinRangef { UMath::Vector3 mMin; UMath::Vector3 mRange; };
struct DeltaQMinRange {
    unsigned short mMin[3];
    unsigned short mRange[3];
    void UnQuantize(DeltaQMinRangef& minRangef)
    {
        minRangef.mMin.x=static_cast<float>(static_cast<float>(mMin[0])*3.051804378628731e-05f-1.0f);
        minRangef.mMin.y=static_cast<float>(static_cast<float>(mMin[1])*3.051804378628731e-05f-1.0f);
        minRangef.mMin.z=static_cast<float>(static_cast<float>(mMin[2])*3.051804378628731e-05f-1.0f);
        minRangef.mRange.x=static_cast<float>(static_cast<float>(mRange[0])*3.051804378628731e-05f);
        minRangef.mRange.y=static_cast<float>(static_cast<float>(mRange[1])*3.051804378628731e-05f);
        minRangef.mRange.z=static_cast<float>(static_cast<float>(mRange[2])*3.051804378628731e-05f);
    }
};
struct DeltaQPhysical {
    unsigned short mW:1; unsigned short mX:15;
    unsigned short mY; unsigned short mZ;
    void UnQuantize(UMath::Vector4& value);
};
struct DeltaQDelta {
    unsigned char mW:1; unsigned char mX:7;
    unsigned char mY; unsigned char mZ;
    void UnQuantize(const DeltaQMinRangef& minRangef,UMath::Vector4& q)
    {
        q.x=static_cast<float>(static_cast<float>(mX)*minRangef.mRange.x*0.007874015718698502f+minRangef.mMin.x);
        q.y=static_cast<float>(static_cast<float>(mY)*minRangef.mRange.y*0.003921568859368563f+minRangef.mMin.y);
        q.z=static_cast<float>(static_cast<float>(mZ)*minRangef.mRange.z*0.003921568859368563f+minRangef.mMin.z);

    }
};
class DeltaQ : public AnimMemoryMap {
public:
    DeltaQ();
    ~DeltaQ();
    unsigned int GetBinLength() const { return 1u << mBinLengthPower; }
    unsigned int GetBinLengthPower() const { return mBinLengthPower; }
    unsigned int GetBinLengthModMask() const { return EAGL_BIN_LENGTH_VALUE_MASK >> (31u - mBinLengthPower); }
    void GetArrays(DeltaQMinRange*& minRanges,unsigned char*& bins,unsigned char*& constBoneIdxs,DeltaQPhysical*& constPhysical)
    {
        minRanges=GetMinRange();
        bins=reinterpret_cast<unsigned char*>(minRanges+mNumBones);
        constBoneIdxs=GetConstBoneIdx();
        constPhysical=GetConstPhysical();
    }
    int GetBinSize() const { return static_cast<int>(((GetBinLength()+1u)*mNumBones*3u+1u)&~1u); }
    int GetNumFrames() const { if (!mTimes) return mNumKeys; return static_cast<int>(mTimes[mNumKeys-2])+1; }
    DeltaQMinRange* GetMinRange() { return reinterpret_cast<DeltaQMinRange*>(mPadding+1); }
    unsigned char* GetBoneIdx();
    unsigned char* GetBin(int binIdx)
    {
        return reinterpret_cast<unsigned char*>(reinterpret_cast<std::uintptr_t>(GetMinRange())+mNumBones*sizeof(DeltaQMinRange)+static_cast<unsigned int>(binIdx)*static_cast<unsigned int>(GetBinSize()));
    }
    DeltaQPhysical* GetPhysical(unsigned char* binData);
    DeltaQDelta* GetDelta(unsigned char* binData,int frameIdx);
    unsigned char* GetConstBoneIdx()
    {
        unsigned int binLength=GetBinLength();
        unsigned int numBins=mNumKeys/binLength;
        int r=static_cast<int>(mNumKeys%binLength);
        std::uintptr_t s=reinterpret_cast<std::uintptr_t>(GetBin(0))+static_cast<unsigned int>(GetBinSize())*numBins;
        if(r>0) s+=(r+1u)*mNumBones*3u;
        return reinterpret_cast<unsigned char*>(s);
    }
    DeltaQPhysical* GetConstPhysical()
    {
        return reinterpret_cast<DeltaQPhysical*>((reinterpret_cast<std::uintptr_t>(GetConstBoneIdx())+mNumConstBones+1u)&~std::uintptr_t(1));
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

#include "../../bware/inc/bMath.hpp"
namespace EAGL4Anim {
inline void DeltaQPhysical::UnQuantize(UMath::Vector4& value)
{
    bQuaternion quaternion;
    quaternion.x=static_cast<float>(static_cast<double>(mX)*0.00006103701889514923f-1.0f);
    quaternion.y=static_cast<float>(static_cast<double>(mY)*0.00003051804378628731f-1.0f);
    quaternion.z=static_cast<float>(static_cast<double>(mZ)*0.00003051804378628731f-1.0f);
    quaternion.w=0.0f;PcRestoreQuaternionW(mW,&quaternion);
    { const UMath::Vector4 decoded = {quaternion.x,quaternion.y,quaternion.z,quaternion.w}; value = decoded; }
}
}

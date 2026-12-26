#pragma once
#include "../Identifiers/AnimationValues.hpp"
#include "AnimMemoryMap.h"
#include "../../libs/support/utility/UMath.h"
#include <cstdint>
namespace EAGL4Anim {

extern float DeltaSingleQAnglePeriod;
struct DeltaSingleQMinRangef {
    float mConst0;
    float mConst1;
    float mMin[2];
    float mRange[2];
    unsigned char mIndex;
};
struct DeltaSingleQMinRange {
    unsigned short mConst0;
    unsigned short mConst1;
    unsigned short mMin[2];
    unsigned short mRange[2];
    unsigned short mIndex;
    void GetAlignment(float& c0,float& c1)
    {
        c0=static_cast<float>(static_cast<float>(mConst0)*DeltaSingleQAnglePeriod*1.5259021893143654e-05f-3.1415927410125732f);
        c1=static_cast<float>(static_cast<float>(mConst1)*DeltaSingleQAnglePeriod*1.5259021893143654e-05f-3.1415927410125732f);
    }
    void UnQuantize(DeltaSingleQMinRangef& minRangef)
    {
        minRangef.mMin[0]=static_cast<float>(static_cast<float>(mMin[0])*3.051804378628731e-05f-1.0f);
        minRangef.mMin[1]=static_cast<float>(static_cast<float>(mMin[1])*3.051804378628731e-05f-1.0f);
        minRangef.mRange[0]=static_cast<float>(static_cast<float>(mRange[0])*3.051804378628731e-05f);
        minRangef.mRange[1]=static_cast<float>(static_cast<float>(mRange[1])*3.051804378628731e-05f);
        minRangef.mIndex=static_cast<unsigned char>(mIndex);
        GetAlignment(minRangef.mConst0,minRangef.mConst1);
    }
};
struct DeltaSingleQPhysical {
    unsigned char mV;
    unsigned char mW;
    void UnQuantize(int index,UMath::Vector4& q) const
    {
        q.z=0.0f; q.y=0.0f; q.x=0.0f;
        if(index==0) q.x=static_cast<float>(static_cast<float>(mV)*0.007843137718737125f-1.0f);
        else if(index==1) q.y=static_cast<float>(static_cast<float>(mV)*0.007843137718737125f-1.0f);
        else q.z=static_cast<float>(static_cast<float>(mV)*0.007843137718737125f-1.0f);
        q.w=static_cast<float>(static_cast<float>(mW)*0.007843137718737125f-1.0f);
    }
};
struct DeltaSingleQDelta {
    unsigned char mW:4;
    unsigned char mV:4;
    void UnQuantize(const DeltaSingleQMinRangef& minRangef,UMath::Vector4& q)
    {
        q.z=0.0f; q.y=0.0f; q.x=0.0f;
        if(minRangef.mIndex==0) q.x=static_cast<float>(static_cast<float>(mV)*minRangef.mRange[0]*0.06666667014360428f+minRangef.mMin[0]);
        else if(minRangef.mIndex==1) q.y=static_cast<float>(static_cast<float>(mV)*minRangef.mRange[0]*0.06666667014360428f+minRangef.mMin[0]);
        else q.z=static_cast<float>(static_cast<float>(mV)*minRangef.mRange[0]*0.06666667014360428f+minRangef.mMin[0]);
        q.w=static_cast<float>(static_cast<float>(mW)*minRangef.mRange[1]*0.06666667014360428f+minRangef.mMin[1]);
    }
};
class DeltaSingleQ : public AnimMemoryMap {
public:
    DeltaSingleQ();
    ~DeltaSingleQ();
    unsigned int GetBinLength() const { return 1u << mBinLengthPower; }
    unsigned int GetBinLengthPower() const { return mBinLengthPower; }
    unsigned int GetBinLengthModMask() const { return EAGL_BIN_LENGTH_VALUE_MASK >> (31u - mBinLengthPower); }
    void GetArrays(DeltaSingleQMinRange*& minRanges,unsigned char*& bins)
    {
        minRanges=reinterpret_cast<DeltaSingleQMinRange*>(this+1);
        bins=reinterpret_cast<unsigned char*>(minRanges+mNumBones);
    }
    int GetBinSize() const { return static_cast<int>(((GetBinLength()+1u)*mNumBones+1u)&~1u); }
    int GetNumFrames() const { if (!mTimes) return mNumKeys; return static_cast<int>(mTimes[mNumKeys-2])+1; }
    DeltaSingleQMinRange* GetMinRange();
    unsigned char* GetBoneIdx();
    unsigned char* GetBin(int binIdx);
    DeltaSingleQPhysical* GetPhysical(unsigned char* binData);
    DeltaSingleQDelta* GetDelta(unsigned char* binData,int frameIdx);
    static int ComputeSize(int keyCount,int boneCount,int constantBoneCount,bool includeAttributes);
    unsigned short mNumKeys;
    unsigned char mNumBones;
    unsigned char mBinLengthPower;
    unsigned short* mTimes;
    unsigned char* mBoneIdxs;
};
}

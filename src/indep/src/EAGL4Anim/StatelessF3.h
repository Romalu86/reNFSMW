#pragma once
#include "AnimMemoryMap.h"
#include "../../libs/support/utility/UMath.h"
#include <cstdint>
namespace EAGL4Anim {
struct StatelessF3 : public AnimMemoryMap {
    struct DofInfo { float mMin[4]; float mRange[4]; };
    const AttributeBlock* GetAttributeBlock() const { return mAttributeBlock; }
    static int ComputeSize(int keyCount,int boneCount,int constantBoneCount,bool includeAttributes);
    unsigned short GetNumFrames() const
    {
        if(!mTimes) return mNumKeys;
        return static_cast<unsigned short>(mTimes[mNumKeys-2]+1);
    }
    void GetArrays(DofInfo*& dofInfo,short*& channelData);
    DofInfo* GetDofInfo() { return reinterpret_cast<DofInfo*>(this+1); }
    short* GetData() { return reinterpret_cast<short*>(GetDofInfo()+mNumBones); }
    short* GetFrameData(short* dataBuf,int frameIdx) { return dataBuf+frameIdx*mNumBones*3; }
    float* GetConstData(short* dataBuf)
    {
        return reinterpret_cast<float*>((reinterpret_cast<std::uintptr_t>(dataBuf+mNumKeys*mNumBones*3)+3)&~std::uintptr_t(3));
    }
    unsigned short* GetConstBoneIdx() { return mDofIdxs+mNumBones; }
    void UnQuantize(const DofInfo& dofInfo,const short* frameBuf,UMath::Vector3& result) const
    {
        result.x=frameBuf[0]*dofInfo.mRange[0];
        result.y=frameBuf[1]*dofInfo.mRange[1];
        result.z=frameBuf[2]*dofInfo.mRange[2];
    }
    static int GetFnOffset() { return 24; }
    void* GetFnLocation() { return reinterpret_cast<char*>(this)-GetFnOffset(); }
    static void InitAnimMemoryMap(AnimMemoryMap* anim);
    AttributeBlock* mAttributeBlock;
    unsigned short* mTimes;
    unsigned short* mDofIdxs;
    unsigned short mNumKeys;
    unsigned char mNumBones;
    unsigned char mNumConstBones;
    unsigned char mPadding[4];
};
}

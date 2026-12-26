#pragma once
#include "AnimMemoryMap.h"
namespace EAGL4Anim {
struct StatelessQ : public AnimMemoryMap {
    const AttributeBlock* GetAttributeBlock() const { return mAttributeBlock; }
    int GetNumFrames() const
    {
        if(!mTimes) return mNumKeys;
        return mTimes[mNumKeys-2]+1;
    }
    unsigned short* GetData() { return reinterpret_cast<unsigned short*>(this+1); }
    unsigned short* GetFrameData(unsigned short* dataBuf,int frameIdx) { return dataBuf+frameIdx*mNumBones*4; }
    unsigned short* GetConstData(unsigned short* dataBuf) { return dataBuf+mNumKeys*mNumBones*4; }
    unsigned char* GetConstBoneIdx() { return mBoneIdxs+mNumBones; }
    static int ComputeSize(int keyCount,int boneCount,int constantBoneCount,bool includeAttributes);
    static unsigned short Compress2UShort(float value);
    static float Uncompress2Float(unsigned short packedValue);
    static int GetFnOffset() { return 24; }
    void* GetFnLocation() { return reinterpret_cast<char*>(this)-GetFnOffset(); }
    static void InitAnimMemoryMap(AnimMemoryMap* anim);
    AttributeBlock* mAttributeBlock;
    unsigned short* mTimes;
    unsigned char* mBoneIdxs;
    void* mF3Ptr;
    unsigned short mNumKeys;
    unsigned char mNumBones;
    unsigned char mNumConstBones;
};
}

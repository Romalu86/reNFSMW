#pragma once
#include "eagl4runtimetransform.h"
namespace EAGL4Anim {
class AnimMemoryMap;
class FnAnim;
class AnimationTarget {
public:
    AnimationTarget();
    unsigned short GetCheckSum() const;
    void SetCheckSum(unsigned short checkSum);
    unsigned short GetNumDofs() const;
    void SetNumDofs(unsigned short numDofs);
protected:
    unsigned short mCheckSum;
    unsigned short mNumDofs;
};
struct BoneData {
    UMath::Vector3 mS;
    int mParentIdx;
    UMath::Vector4 mQ;
    UMath::Vector3 mT;
    int mLeftRightIdx;
    UMath::Matrix4 mInvBaseMatrix;
};
class SkeletonData : public AnimationTarget {
public:
    SkeletonData();
    unsigned short GetCoreSkelCheckSum() const;
    bool IsAnimCompatible(const AnimMemoryMap* animMemoryMap);
    bool IsAnimCompatible(const FnAnim* fnAnim);
    void SetCoreSkelCheckSum(unsigned short coreSkelCheckSum);
    int GetNumBones() const { return mNumBones; }
    int GetSize() const;
    static int ComputeSize(int elementCount);
    void SetNumBones(int numBones);
    BoneData* GetBoneData() { return reinterpret_cast<BoneData*>(this+1); }

    const BoneData* GetBoneData() const { return reinterpret_cast<const BoneData*>(this+1); }
    BoneData& GetBoneData(int i) { return reinterpret_cast<BoneData*>(this+1)[i]; }
    const BoneData& GetBoneData(int i) const { return reinterpret_cast<const BoneData*>(this+1)[i]; }
    const BoneData* GetParentBoneData(const BoneData* boneData) const;
    BoneData* GetParentBoneData(const BoneData* boneData);
    int GetBoneIdx(const BoneData* boneData);
    void SetInvBoneScales(float* p) { mInvBoneScales=p; }
    const float* GetInvBoneScales() const { return mInvBoneScales; }
    float* GetInvBoneScales() { return mInvBoneScales; }
    unsigned short GetFlags() const;
    void SetFlags(unsigned short flags);
private:
    unsigned short mCoreSkelCheckSum;
    unsigned short mFlags;
    int mNumBones;
    float* mInvBoneScales;
};
}

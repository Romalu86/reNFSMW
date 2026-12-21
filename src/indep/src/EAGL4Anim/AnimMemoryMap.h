#pragma once
#include "AnimTypeId.h"
namespace EAGL4Anim {
class AttributeBlock;
// Original four-byte resource header; raw FDR8 record00A19BA0.
class AnimMemoryMap {
public:
    AnimMemoryMap();
    ~AnimMemoryMap();
    AnimTypeId GetType() const { return mAnimTypeId; }
    void SetType(AnimTypeId);
    unsigned short GetTargetCheckSum() const { return mTargetCheckSum; }
    void SetTargetCheckSum(unsigned short);
    const AttributeBlock* GetAttributes() const;
    static void InitAnimMemoryMap(AnimMemoryMap*);
protected:
    AnimTypeId mAnimTypeId;
    unsigned short mTargetCheckSum;
};
}

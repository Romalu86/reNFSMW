#pragma once
#include "AnimTypeId.h"
namespace EAGL4Anim {
class AttributeBlock;

class AnimMemoryMap {
public:
    AnimMemoryMap();
    ~AnimMemoryMap();
    AnimTypeId GetType() const { return mAnimTypeId; }
    void SetType(AnimTypeId animTypeId);
    unsigned short GetTargetCheckSum() const { return mTargetCheckSum; }
    void SetTargetCheckSum(unsigned short targetCheckSum);
    const AttributeBlock* GetAttributes() const;
    static void InitAnimMemoryMap(AnimMemoryMap* anim);
protected:
    AnimTypeId mAnimTypeId;
    unsigned short mTargetCheckSum;
};
}

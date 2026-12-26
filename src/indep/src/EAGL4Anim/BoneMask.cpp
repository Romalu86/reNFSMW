#include "../Identifiers/AnimationValues.hpp"
#include "../eagl4anim/BoneMask.h"
#include <cstring>
namespace EAGL4Anim {
BoneMask::BoneMask(bool allOn) { if(allOn)std::memset(mMask,BONE_MASK_ALL_ENABLED_BYTE,sizeof(mMask));else std::memset(mMask,0,sizeof(mMask)); }
BoneMask::BoneMask(const BoneMask& bm)
{
    std::memcpy(mMask, bm.mMask, sizeof(mMask));
}
void BoneMask::SetAll(bool on)
{
    if(on)std::memset(mMask,BONE_MASK_ALL_ENABLED_BYTE,sizeof(mMask));
    else std::memset(mMask,0,sizeof(mMask));
}
void BoneMask::SetBone(int boneIdx,bool on)
{
    if(on)mMask[boneIdx>>5]|=1u<<(boneIdx&31);
    else mMask[boneIdx>>5]&=~(1u<<(boneIdx&31));
}
const BoneMask& BoneMask::operator&=(const BoneMask& m) { for(int i=0;i<8;++i)mMask[i]&=m.mMask[i];return *this; }
BoneMask BoneMask::operator&(const BoneMask& m) const { BoneMask r(*this);r&=m;return r; }
const BoneMask& BoneMask::operator|=(const BoneMask& m) { for(int i=0;i<8;++i)mMask[i]|=m.mMask[i];return *this; }
BoneMask BoneMask::operator|(const BoneMask& m) const { BoneMask r(*this);r|=m;return r; }
const BoneMask& BoneMask::operator^=(const BoneMask& m) { for(int i=0;i<8;++i)mMask[i]^=m.mMask[i];return *this; }
BoneMask BoneMask::operator^(const BoneMask& m) const { BoneMask r(*this);r^=m;return r; }
BoneMask BoneMask::operator~() const
{
    BoneMask r(false);
    for(int i=0;i<8;++i)r.mMask[i]=~mMask[i];
    return r;
}
bool BoneMask::operator==(const BoneMask& m) const
{
    for(int i=0;i<8;++i)if(mMask[i]!=m.mMask[i])return false;
    return true;
}
}

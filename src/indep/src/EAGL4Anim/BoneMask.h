#pragma once
namespace EAGL4Anim {
class BoneMask {
public:
    BoneMask(bool allOn);
    BoneMask(const BoneMask& bm);
    void SetAll(bool on);
    void SetBone(int boneIdx,bool on);
    bool GetBone(int boneIdx) const { return static_cast<bool>((mMask[boneIdx>>5]&(1u<<(boneIdx&31)))!=0); }
    const BoneMask& operator&=(const BoneMask& m);
    const BoneMask& operator|=(const BoneMask& m);
    const BoneMask& operator^=(const BoneMask& m);
    BoneMask operator&(const BoneMask& m) const;
    BoneMask operator|(const BoneMask& m) const;
    BoneMask operator^(const BoneMask& m) const;
    BoneMask operator~() const;
    bool operator==(const BoneMask& m) const;
private:
    unsigned int mMask[8];
};
}

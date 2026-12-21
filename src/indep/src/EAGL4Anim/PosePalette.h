#pragma once
#include <cstddef>
namespace EAGL4Anim {
class PosePalette {
public:
    int GetNumPoses() const { return mNumPoses; }
    int GetNumQs() const { return mNumQs; }
    int GetNumTs() const { return mNumTs; }
    float* GetPoseData() const { return mPoseData; }
    unsigned short* GetDofIndices() const { return mDofIndices; }
private:
    float* mPoseData;
    unsigned short* mDofIndices;
    unsigned char mNumPoses,mNumQs,mNumTs,mPadding;
};
class PosePaletteBank {
public:
    unsigned short GetSkelCheckSum() const { return mSkelCheckSum; }
    unsigned short GetCheckSum() const { return mCheckSum; }
    int GetNumPalettes() const { return mNumPalettes; }
    PosePalette* const* GetPalettes() const { return reinterpret_cast<PosePalette* const*>(this+1); }
private:
    unsigned short mSkelCheckSum,mCheckSum,mNumPalettes;
    unsigned char mPadding[2];
};
#if defined(_M_IX86)
static_assert(sizeof(PosePalette)==12 && sizeof(PosePaletteBank)==8,"Pose palette resource headers");
#endif
}

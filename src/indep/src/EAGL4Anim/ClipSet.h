#pragma once
namespace EAGL4Anim {
struct IndexValuePair { int mIndex; float mValue; };
class Clip {
public:
    Clip();
    int GetNumPairs() const { return mNumPairs; }
    IndexValuePair* GetPairs() const { return reinterpret_cast<IndexValuePair*>(const_cast<Clip*>(this)+1); }
    int mNumPairs;
};
class ClipSet {
public:
    ClipSet();
    int GetNumClips() const;
    Clip** GetClips() const;
    Clip* GetClip(int index) const { return reinterpret_cast<Clip* const*>(this+1)[index]; }
    void GetClipSQT(int index,float* sqtBuffer);
    void GetWeightedSQT(const float* weights,float* sqtBuffer);
    int mNumClips,mMaxSqtIndex;
};
}

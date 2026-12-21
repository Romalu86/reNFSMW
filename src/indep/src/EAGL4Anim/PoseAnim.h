#pragma once
#include "AnimMemoryMap.h"
namespace EAGL4Anim {
struct PoseAnim : public AnimMemoryMap {
    static int ComputeSize(int);
    int GetNumFrames() const { return 0; }
    static int GetFnOffset() { return 16; }
    void* GetFnLocation() { return reinterpret_cast<char*>(this)-GetFnOffset(); }
    static void InitAnimMemoryMap(AnimMemoryMap*);
    unsigned short mNumKeys;
    unsigned char mPaletteIndex;
    unsigned char mPadding[1];
    unsigned char* mPoseIndices;
    unsigned short* mTimes;
};
}

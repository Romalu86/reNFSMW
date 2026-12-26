#pragma once
#include "FnAnim.h"
#include "AnimMemoryMap.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnPoseAnim : public FnAnimMemoryMap {
public:
    FnPoseAnim();
    virtual ~FnPoseAnim() {}
    static void PatchVtbl(FnPoseAnim* poseAnim);
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim);
    virtual bool GetLength(float& timeLength) const;
    virtual bool EvalPose(float currTime,const PosePaletteBank* paletteBank,float* sqt);
    virtual unsigned short GetTargetCheckSum() const { return mpAnim->GetTargetCheckSum(); }
protected:
    unsigned short mPrevKey;
};
}

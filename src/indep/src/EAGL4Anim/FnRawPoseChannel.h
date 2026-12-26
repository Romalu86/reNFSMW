#pragma once
#include "FnAnim.h"
#include "RawPoseChannel.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnRawPoseChannel : public FnAnimMemoryMap {
public:
    FnRawPoseChannel() : mInterp(true) { mType=AnimTypeId::ANIM_RAWPOSE; }
    virtual ~FnRawPoseChannel() {}
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    RawPoseChannel* GetRawPoseChannel() { return static_cast<RawPoseChannel*>(mpAnim); }
    const RawPoseChannel* GetRawPoseChannel() const { return static_cast<const RawPoseChannel*>(mpAnim); }
    void SetInterp(bool state);
    bool IsInterp() const { return mInterp; }
    virtual void Eval(float previousTime,float currentTime,float* outputPose);
    virtual bool EvalSQT(float currentTime,float* outputPose,const BoneMask* boneMask);
    virtual bool GetLength(float& l) const
    {
        l=static_cast<float>(GetRawPoseChannel()->GetNumFrames());
        return true;
    }
    int GetNumFrames() const { return GetRawPoseChannel()->GetNumFrames(); }
    int GetNumBones() const;
private:
    bool mInterp;
};
}

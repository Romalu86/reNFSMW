#pragma once
#include "FnAnim.h"
#include "Skeleton.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnPoseMirror : public FnAnim {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    FnPoseMirror() : mpAnim(0),mpSkeleton(0),mMirrorLocal(false),mMirror(true) { mType=AnimTypeId::ANIM_POSEMIRROR; }
    virtual ~FnPoseMirror() {}
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    void Init(Skeleton* skeleton,float* pose,bool mirrorEnabled);
    void Set(FnAnim* fnAnim,bool mirrorEnabled);
    void SetMirror(bool mirror);
    bool IsMirror() const;
    FnAnim* GetAnim();
    const FnAnim* GetAnim() const;
    virtual void Eval(float previousTime,float currentTime,float* outputPose)
    {
        if (mMirror) {
            mpAnim->Eval(previousTime,currentTime,mpPoseBuffer);
            mpSkeleton->MirrorPose(mpPoseBuffer,outputPose,mMirrorLocal,0);
        } else mpAnim->Eval(previousTime,currentTime,outputPose);
    }
    virtual bool EvalSQT(float currentTime,float* sqt,const BoneMask* boneMask)
    {
        if (mMirror) {
            const bool ret=mpAnim->EvalSQT(currentTime,mpPoseBuffer,boneMask);
            if (ret) mpSkeleton->MirrorPose(mpPoseBuffer,sqt,mMirrorLocal,boneMask);
            return ret;
        } else return mpAnim->EvalSQT(currentTime,sqt,boneMask);
    }
private:
    FnAnim* mpAnim;
    Skeleton* mpSkeleton;
    float* mpPoseBuffer;
    bool mMirrorLocal;
    bool mMirror;
};
}

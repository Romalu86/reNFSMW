#pragma once
#include "FnAnim.h"
#include "Skeleton.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnPoseMirror : public FnAnim {
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    FnPoseMirror() : mpAnim(0),mpSkeleton(0),mMirrorLocal(false),mMirror(true) { mType=AnimTypeId::ANIM_POSEMIRROR; }
    virtual ~FnPoseMirror() {}
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    void Init(Skeleton*,float*,bool);
    void Set(FnAnim*,bool);
    void SetMirror(bool);
    bool IsMirror() const;
    FnAnim* GetAnim();
    const FnAnim* GetAnim() const;
    virtual void Eval(float previousTime,float currentTime,float* buffer)
    {
        if (mMirror) {
            mpAnim->Eval(previousTime,currentTime,mpPoseBuffer);
            mpSkeleton->MirrorPose(mpPoseBuffer,buffer,mMirrorLocal,0);
        } else mpAnim->Eval(previousTime,currentTime,buffer);
    }
    virtual bool EvalSQT(float currentTime,float* buffer,const BoneMask* boneMask)
    {
        if (mMirror) {
            const bool ret=mpAnim->EvalSQT(currentTime,mpPoseBuffer,boneMask);
            if (ret) mpSkeleton->MirrorPose(mpPoseBuffer,buffer,mMirrorLocal,boneMask);
            return ret;
        } else return mpAnim->EvalSQT(currentTime,buffer,boneMask);
    }
private:
    FnAnim* mpAnim;
    Skeleton* mpSkeleton;
    float* mpPoseBuffer;
    bool mMirrorLocal;
    bool mMirror;
};
}

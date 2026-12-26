#pragma once
#include "FnAnim.h"
#include "RawLinearChannel.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class FnRawLinearChannel : public FnAnimMemoryMap {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size);
    FnRawLinearChannel() : mInterp(true) { mType=AnimTypeId::ANIM_RAWLINEAR; }
    virtual ~FnRawLinearChannel() {}
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    RawLinearChannel* GetRawLinearChannel() { return static_cast<RawLinearChannel*>(mpAnim); }
    const RawLinearChannel* GetRawLinearChannel() const { return static_cast<const RawLinearChannel*>(mpAnim); }
    void SetInterp(bool interp);
    bool IsInterp() const;
    virtual void Eval(float previousTime,float currentTime,float* output)
    {
        const bool interp=mInterp;
        GetRawLinearChannel()->Eval(currentTime,output,interp);
    }
    virtual bool GetLength(float& l) const
    {
        l=static_cast<float>(GetRawLinearChannel()->GetNumFrames());
        return true;
    }
    int GetNumFrames() const;
    int GetNumDOFs() const;
private:
    bool mInterp;
};
}

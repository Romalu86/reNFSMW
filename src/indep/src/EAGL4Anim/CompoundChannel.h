#pragma once
#include "AnimMemoryMap.h"
#include "FnAnim.h"
#include "MemoryPoolManager.h"
namespace EAGL4Anim {
struct CompoundChannel : public AnimMemoryMap {
    void SetNumFrames(unsigned short);
    unsigned short GetNumFrames() const;
    void SetNumChannels(unsigned short);
    unsigned short GetNumChannels() const { return mNumChannels; }
    AnimMemoryMap** GetChannels() { return mChannels; }
    const AnimMemoryMap* const* GetChannels() const;
    int GetSize() const;
    static int ComputeSize(int);
    const AttributeBlock* GetAttributeBlock() const { return mAttributeBlock; }
    static void InitAnimMemoryMap(AnimMemoryMap*);
    AttributeBlock* mAttributeBlock;
    unsigned short mNumChannels;
    unsigned short mNumFrames;
    AnimMemoryMap* mChannels[1];
};
class FnCompoundChannel : public FnAnimMemoryMap {
public:
    FnCompoundChannel() : mChannels(0),mUseFPS(false),mFPS(0) { mType=AnimTypeId::ANIM_COMPOUND; }
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    virtual ~FnCompoundChannel();
    virtual void SetAnimMemoryMap(AnimMemoryMap*);
    virtual unsigned short GetTargetCheckSum() const { return mpAnim->GetTargetCheckSum(); }
    virtual void UseFPS(bool);
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
    virtual bool EvalPose(float,const PosePaletteBank*,float*);
    virtual bool EvalPhase(float,PhaseValue&);
    virtual bool EvalEvent(float,float,EventHandler**,void*);
    virtual bool EvalWeights(float,float*);
    virtual bool EvalVel2D(float,float*);
    virtual bool EvalState(float,State*);
    virtual bool FindTime(const StateTest&,float,float&);
    virtual const PhaseChan* GetPhaseChan();
    CompoundChannel* GetCompoundChannel() { return static_cast<CompoundChannel*>(mpAnim); }
    const CompoundChannel* GetCompoundChannel() const { return static_cast<const CompoundChannel*>(mpAnim); }
    virtual bool GetLength(float& timeLength) const
    {
        const int frames=GetCompoundChannel()->mNumFrames;
        timeLength=static_cast<float>(frames);
        if(mUseFPS) timeLength=static_cast<float>(frames)/mFPS;
        return true;
    }
    unsigned char GetFPS() const;
    virtual const AttributeBlock* GetAttributes() const;
protected:
    void InitSubChannels();
private:
    FnAnim** mChannels;
    bool mUseFPS;
    unsigned char mFPS;
};
}

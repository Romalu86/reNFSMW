#pragma once
#include "AnimMemoryMap.h"
#include "FnAnim.h"
#include "MemoryPoolManager.h"
namespace EAGL4Anim {
struct CompoundChannel : public AnimMemoryMap {
    void SetNumFrames(unsigned short numFrames);
    unsigned short GetNumFrames() const;
    void SetNumChannels(unsigned short numChannels);
    unsigned short GetNumChannels() const { return mNumChannels; }
    AnimMemoryMap** GetChannels() { return mChannels; }
    const AnimMemoryMap* const* GetChannels() const;
    int GetSize() const;
    static int ComputeSize(int elementCount);
    const AttributeBlock* GetAttributeBlock() const { return mAttributeBlock; }
    static void InitAnimMemoryMap(AnimMemoryMap* anim);
    AttributeBlock* mAttributeBlock;
    unsigned short mNumChannels;
    unsigned short mNumFrames;
    AnimMemoryMap* mChannels[1];
};
class FnCompoundChannel : public FnAnimMemoryMap {
public:
    FnCompoundChannel() : mChannels(0),mUseFPS(false),mFPS(0) { mType=AnimTypeId::ANIM_COMPOUND; }
    static void* operator new(std::size_t size);
    static void* operator new(std::size_t size,const char* allocationName);
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    virtual ~FnCompoundChannel();
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim);
    virtual unsigned short GetTargetCheckSum() const { return mpAnim->GetTargetCheckSum(); }
    virtual void UseFPS(bool u);
    virtual void Eval(float previousTime,float currentTime,float* dofs);
    virtual bool EvalSQT(float currentTime,float* sqt,const BoneMask* boneMask);
    virtual bool EvalPose(float currentTime,const PosePaletteBank* paletteBank,float* sqt);
    virtual bool EvalPhase(float currentTime,PhaseValue& phase);
    virtual bool EvalEvent(float previousTime,float currentTime,EventHandler** eventHandlers,void* extraData);
    virtual bool EvalWeights(float currentTime,float* weights);
    virtual bool EvalVel2D(float currentTime,float* vel);
    virtual bool EvalState(float currentTime,State* state);
    virtual bool FindTime(const StateTest& test,float startTime,float& resultTime);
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

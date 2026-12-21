#include "../eagl4anim/CompoundChannel.h"
#include "../eagl4anim/StatelessQ.h"
#include "../eagl4anim/StatelessF3.h"
#include "../eagl4anim/AttributeId.h"
namespace EAGL4Anim {
const AttributeBlock* AnimMemoryMap::GetAttributes() const
{
    if(mAnimTypeId.GetType()==AnimTypeId::ANIM_COMPOUND) return static_cast<const CompoundChannel*>(this)->GetAttributeBlock();
    else if(mAnimTypeId.GetType()==AnimTypeId::ANIM_STATELESSQ) return static_cast<const StatelessQ*>(this)->GetAttributeBlock();
    else if(mAnimTypeId.GetType()==AnimTypeId::ANIM_STATELESSF3) return static_cast<const StatelessF3*>(this)->GetAttributeBlock();
    else return 0;
}
FnCompoundChannel::~FnCompoundChannel()
{
    if(mChannels) {
        CompoundChannel* prevCompoundChannel=static_cast<CompoundChannel*>(mpAnim);
        for(int i=prevCompoundChannel->GetNumChannels()-1;i>=0;--i)
            MemoryPoolManager::DeleteFnAnim(mChannels[i]);
        MemoryPoolManager::DeleteBlock(mChannels);
    }
}
void FnCompoundChannel::SetAnimMemoryMap(AnimMemoryMap* anim)
{
    mpAnim=anim;
    if(mChannels) {
        CompoundChannel* prevCompoundChannel=static_cast<CompoundChannel*>(mpAnim);
        for(int i=prevCompoundChannel->GetNumChannels()-1;i>=0;--i)
            MemoryPoolManager::DeleteFnAnim(mChannels[i]);
        MemoryPoolManager::DeleteBlock(mChannels);
    }
    mChannels=0;
}
void FnCompoundChannel::InitSubChannels()
{
    CompoundChannel* cchannel=static_cast<CompoundChannel*>(mpAnim);
    mChannels=static_cast<FnAnim**>(MemoryPoolManager::NewBlock(cchannel->GetNumChannels()*sizeof(*mChannels)));
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i)
        mChannels[i]=MemoryPoolManager::NewFnAnim(cchannel->GetChannels()[i]);
}
void FnCompoundChannel::Eval(float previousTime,float currentTime,float* dofs)
{
    const CompoundChannel* cchannel=GetCompoundChannel();
    if(!mChannels) InitSubChannels();
    if(mUseFPS) { previousTime*=mFPS; currentTime*=mFPS; }
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i)
        mChannels[i]->Eval(previousTime,currentTime,dofs);
}
bool FnCompoundChannel::EvalEvent(float previousTime,float currentTime,EventHandler** eventHandlers,void* extraData)
{
    bool handled=false;
    CompoundChannel* cchannel=GetCompoundChannel();
    if(!mChannels) InitSubChannels();
    if(mUseFPS) { previousTime*=mFPS; currentTime*=mFPS; }
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i)
        handled|=mChannels[i]->EvalEvent(previousTime,currentTime,eventHandlers,extraData);
    return handled;
}
bool FnCompoundChannel::EvalSQT(float currentTime,float* sqt,const BoneMask* boneMask)
{
    bool handled=false;
    CompoundChannel* cchannel=GetCompoundChannel();
    if(!mChannels) InitSubChannels();
    if(mUseFPS) { currentTime*=mFPS; }
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i)
        handled|=mChannels[i]->EvalSQT(currentTime,sqt,boneMask);
    return handled;
}
bool FnCompoundChannel::EvalPose(float currentTime,const PosePaletteBank* paletteBank,float* sqt)
{
    bool handled=false;
    CompoundChannel* cchannel=GetCompoundChannel();
    if(!mChannels) InitSubChannels();
    if(mUseFPS) { currentTime*=mFPS; }
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i)
        handled|=mChannels[i]->EvalPose(currentTime,paletteBank,sqt);
    return handled;
}
bool FnCompoundChannel::EvalWeights(float currentTime,float* weights)
{
    bool handled=false;
    CompoundChannel* cchannel=GetCompoundChannel();
    if(!mChannels) InitSubChannels();
    if(mUseFPS) { currentTime*=mFPS; }
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i)
        handled|=mChannels[i]->EvalWeights(currentTime,weights);
    return handled;
}
bool FnCompoundChannel::EvalVel2D(float currentTime,float* vel)
{
    bool handled=false;
    CompoundChannel* cchannel=GetCompoundChannel();
    if(!mChannels) InitSubChannels();
    if(mUseFPS) { currentTime*=mFPS; }
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i)
        handled|=mChannels[i]->EvalVel2D(currentTime,vel);
    return handled;
}
bool FnCompoundChannel::EvalState(float currentTime,State* state)
{
    bool handled=false;
    CompoundChannel* cchannel=GetCompoundChannel();
    if(!mChannels) InitSubChannels();
    if(mUseFPS) { currentTime*=mFPS; }
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i)
        handled|=mChannels[i]->EvalState(currentTime,state);
    return handled;
}
bool FnCompoundChannel::EvalPhase(float currentTime,PhaseValue& phase)
{
    bool handled=false;
    CompoundChannel* cchannel=GetCompoundChannel();
    if(mUseFPS) { currentTime*=mFPS; }
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i)
        handled|=mChannels[i]->EvalPhase(currentTime,phase);
    return handled;
}
bool FnCompoundChannel::FindTime(const StateTest& test,float startTime,float& resultTime)
{
    CompoundChannel* cchannel=GetCompoundChannel();
    if(mUseFPS) startTime*=mFPS;
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i) {
        if(mChannels[i]->FindTime(test,startTime,resultTime)) {
            if(mUseFPS) resultTime/=mFPS;
            return true;
        }
    }
    return false;
}
void CompoundChannel::InitAnimMemoryMap(AnimMemoryMap* anim)
{
    CompoundChannel* cchannel=static_cast<CompoundChannel*>(anim);
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i)
        MemoryPoolManager::InitAnimMemoryMap(cchannel->mChannels[i]);
}
const PhaseChan* FnCompoundChannel::GetPhaseChan()
{
    CompoundChannel* cchannel=GetCompoundChannel();
    if(!mChannels) InitSubChannels();
    const PhaseChan* phaseChan;
    for(int i=cchannel->GetNumChannels()-1;i>=0;--i) {
        phaseChan=mChannels[i]->GetPhaseChan();
        if(phaseChan) return phaseChan;
    }
    return 0;
}
void FnCompoundChannel::UseFPS(bool u)
{
    mUseFPS=u;
    if(mFPS==0 && u) GetAttribute(AttributeId(AttributeId::ID_FPS),mFPS);
}
unsigned char FnCompoundChannel::GetFPS() const
{
    if(mFPS==0) GetAttribute(AttributeId(AttributeId::ID_FPS),const_cast<unsigned char&>(mFPS));
    return mFPS;
}
const AttributeBlock* FnCompoundChannel::GetAttributes() const
{
    const CompoundChannel* cchannel=GetCompoundChannel();
    return cchannel->GetAttributeBlock();
}
}

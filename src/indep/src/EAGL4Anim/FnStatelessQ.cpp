#include "../Identifiers/AnimationValues.hpp"
#include <cstring>
#include "../eagl4anim/FnStatelessQ.h"
#include "../eagl4anim/StatelessQ.h"
namespace EAGL4Anim {
FnStatelessQ::FnStatelessQ() { mType=AnimTypeId::ANIM_STATELESSQ; mPrevKey=0; }
FnStatelessQ::~FnStatelessQ() {}
void FnStatelessQ::SetAnimMemoryMap(AnimMemoryMap* anim) { mpAnim=anim; }
bool FnStatelessQ::GetLength(float& timeLength) const
{
    const StatelessQ* statelessQ=static_cast<const StatelessQ*>(mpAnim);
    timeLength=static_cast<float>(statelessQ->GetNumFrames());
    return true;
}
void FnStatelessQ::Eval(float previousTime,float currTime,float* sqt) { EvalSQT(currTime,sqt,0); }
void FnStatelessQ::UseFPS(bool u)
{
    mUseFPS=u;
    if(!mFPS && u) GetAttribute(AttributeId::ID_FPS,mFPS);
}
unsigned char FnStatelessQ::GetFPS() const
{
    if(!mFPS) GetAttribute(AttributeId::ID_FPS,const_cast<unsigned char&>(mFPS));
    return mFPS;
}
const AttributeBlock* FnStatelessQ::GetAttributes() const
{
    return static_cast<const StatelessQ*>(mpAnim)->GetAttributeBlock();
}
}

namespace EAGL4Anim {

void FnStatelessQ::PatchVtbl(FnStatelessQ* target)
{
    FnStatelessQ prototype;
    std::memcpy(target,&prototype,sizeof(void*));
}
}

#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;

#include "BoneMask.h"
#include "FnStatelessF3.h"
#include <cstdint>
namespace {
float ExpandStatelessQuaternionComponent(unsigned short encoded)
{
    const std::uint32_t bits=(static_cast<std::uint32_t>(encoded&EAGL_Q_COMPONENT_SIGN_BIT)<<16)|(static_cast<std::uint32_t>(encoded&EAGL_Q_COMPONENT_MAGNITUDE_MASK)<<15);
    float result;std::memcpy(&result,&bits,sizeof result);return result;
}
}
namespace EAGL4Anim {
bool FnStatelessQ::EvalSQT(float currTime,float* sqt,const BoneMask* boneMask)
{
    if(mUseFPS) currTime=static_cast<float>(static_cast<double>(currTime)*mFPS);
    StatelessQ* animation=static_cast<StatelessQ*>(mpAnim);
    const AnimationKeyInterval interval=FindStatelessKeyInterval(currTime,animation->mNumKeys,animation->mTimes,mPrevKey);
    mPrevKey=static_cast<unsigned short>(interval.key);
    EvalSQTMask(currTime,sqt,boneMask,interval.interpolate,interval.key,interval.fraction);
    if(animation->mF3Ptr) static_cast<FnStatelessF3*>(animation->mF3Ptr)->EvalSQTfast(currTime,sqt,boneMask,interval.interpolate,interval.key,interval.fraction);
    return true;
}
bool FnStatelessQ::EvalSQTMask(float currTime,float* output,const BoneMask* mask,bool interpolate,int key,float fraction)
{
    mBoneMask=mask;
    StatelessQ* animation=static_cast<StatelessQ*>(mpAnim);
    unsigned short* data=animation->GetData();
    const unsigned short* first=animation->GetFrameData(data,key);
    const unsigned short* second=interpolate?animation->GetFrameData(data,key+1):0;
    for(int bone=0;bone<animation->mNumBones;++bone) {
        const int index=animation->mBoneIdxs[bone];
        if(mask && !mask->GetBone(index)) continue;
        for(int component=0;component<4;++component) {
            const float a=ExpandStatelessQuaternionComponent(first[bone*4+component]);
            if(interpolate) {
                const float b=ExpandStatelessQuaternionComponent(second[bone*4+component]);
                output[index*12+4+component]=static_cast<float>((static_cast<double>(b)-a)*fraction+a);
            } else output[index*12+4+component]=a;
        }
    }
    const unsigned short* constants=animation->GetConstData(data);
    const unsigned char* indices=animation->GetConstBoneIdx();
    for(int bone=0;bone<animation->mNumConstBones;++bone) {
        const int index=indices[bone];
        if(mask && !mask->GetBone(index)) continue;
        for(int component=0;component<4;++component) output[index*12+4+component]=ExpandStatelessQuaternionComponent(constants[bone*4+component]);
    }
    return true;
}
}

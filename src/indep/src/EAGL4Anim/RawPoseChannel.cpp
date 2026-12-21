#include "../eagl4anim/RawPoseChannel.h"
#include "../eagl4anim/BoneMask.h"
#include <cstdint>
#include <cstdio>
namespace EAGL4Anim {
float qt0[7];
void RawPoseChannel::InitAnimMemoryMap(AnimMemoryMap* anim)
{
    RawPoseChannel* rawChan=static_cast<RawPoseChannel*>(anim);
    const int sigSize=rawChan->GetSigSize();
    int* sig=rawChan->GetNonInterpSig();
    for(int i=0;i<sigSize;) {
        const int count=*sig++;
        ++i;
        if(count>0) {
            i+=count;
            for(int j=count;j>0;--j) {
                switch(*sig) {
                case QUAT: *sig=static_cast<int>(reinterpret_cast<std::uintptr_t>(&QuatF4)); break;
                case EUL: *sig=static_cast<int>(reinterpret_cast<std::uintptr_t>(&EulF3)); break;
                case TRAN: *sig=static_cast<int>(reinterpret_cast<std::uintptr_t>(&TranF3)); break;
                default: std::printf("Bad signature channel type\n"); break;
                }
                ++sig;
            }
        }
    }
    sig=rawChan->GetInterpSig();
    for(int i=0;i<sigSize;) {
        const int count=*sig++;
        ++i;
        if(count>0) {
            i+=count;
            for(int j=count;j>0;--j) {
                switch(*sig) {
                case QUAT: *sig=static_cast<int>(reinterpret_cast<std::uintptr_t>(&QuatF4Interp)); break;
                case EUL: *sig=static_cast<int>(reinterpret_cast<std::uintptr_t>(&EulF3Interp)); break;
                case TRAN: *sig=static_cast<int>(reinterpret_cast<std::uintptr_t>(&TranF3Interp)); break;
                default: std::printf("Bad signature channel type\n"); break;
                }
                ++sig;
            }
        }
    }
}
void RawPoseChannel::UnInit()
{
    const int sigSize=GetSigSize();
    int* sig=GetNonInterpSig();
    for(int i=0;i<sigSize;) {
        const int count=*sig++;
        ++i;
        if(count>0) {
            i+=count;
            for(int j=count;j>0;--j) {
                const NonInterpFn t=reinterpret_cast<NonInterpFn>(static_cast<std::uintptr_t>(static_cast<unsigned int>(*sig)));
                if(t==&EulF3) *sig=EUL;
                else if(t==&QuatF4) *sig=QUAT;
                else if(t==&TranF3) *sig=TRAN;
                else std::printf("Bad signature channel type\n");
                ++sig;
            }
        }
    }
    sig=GetInterpSig();
    for(int i=0;i<sigSize;) {
        const int count=*sig++;
        ++i;
        if(count>0) {
            i+=count;
            for(int j=count;j>0;--j) {
                const InterpFn t=reinterpret_cast<InterpFn>(static_cast<std::uintptr_t>(static_cast<unsigned int>(*sig)));
                if(t==&EulF3Interp) *sig=EUL;
                else if(t==&QuatF4Interp) *sig=QUAT;
                else if(t==&TranF3Interp) *sig=TRAN;
                else std::printf("Bad signature channel type\n");
                ++sig;
            }
        }
    }
}
void RawPoseChannel::Eval(float frameTime,float* outputPose,bool interp,const BoneMask* boneMask)
{
    const int f=static_cast<int>(frameTime);
    if(f<0) EvalFrame(0,outputPose,boneMask);
    else {
        const int last=GetNumFrames()-1;
        if(f>=last) EvalFrame(last,outputPose,boneMask);
        else {
            const float t=static_cast<float>(static_cast<float>(frameTime)-f);
            if(t!=0.0f && interp) EvalInterpFrame(t,f,f+1,outputPose,boneMask);
            else EvalFrame(f,outputPose,boneMask);
        }
    }
}
void RawPoseChannel::EvalFrame(int frame,float* outputPose,const BoneMask* boneMask)
{
    float* d=GetFrame(frame);
    int* s=GetNonInterpSig();
    int* const end=s+GetSigSize();
    float* out=outputPose+4;
    if(!boneMask) {
        while(s<end) {
            const int count=*s++;
            for(int j=count;j>0;--j) {
                NonInterpFn func=reinterpret_cast<NonInterpFn>(static_cast<std::uintptr_t>(static_cast<unsigned int>(*s++)));
                func(d,out);
            }
            out+=12;
        }
    } else {
        for(int i=0;s<end;++i) {
            const int count=*s++;
            if(boneMask->GetBone(i)) {
                for(int j=count;j>0;--j) {
                    NonInterpFn func=reinterpret_cast<NonInterpFn>(static_cast<std::uintptr_t>(static_cast<unsigned int>(*s++)));
                    func(d,out);
                }
            } else {
                for(int j=count;j>0;--j) {
                    NonInterpFn func=reinterpret_cast<NonInterpFn>(static_cast<std::uintptr_t>(static_cast<unsigned int>(*s++)));
                    if(func==&EulF3 || func==&TranF3) d+=3;
                    else if(func==&QuatF4) d+=4;
                }
            }
            out+=12;
        }
    }
}
void RawPoseChannel::EvalInterpFrame(float t,int frame0,int frame1,float* outputPose,const BoneMask* boneMask)
{
    float* d1=GetFrame(frame1);
    float* d0=GetFrame(frame0);
    int* s=GetInterpSig();
    int* const end=s+GetSigSize();
    float* out=outputPose+4;
    if(!boneMask) {
        while(s<end) {
            const int count=*s++;
            for(int j=count;j>0;--j) {
                InterpFn func=reinterpret_cast<InterpFn>(static_cast<std::uintptr_t>(static_cast<unsigned int>(*s++)));
                func(t,d0,d1,out);
            }
            out+=12;
        }
    } else {
        for(int i=0;s<end;++i) {
            const int count=*s++;
            if(boneMask->GetBone(i)) {
                for(int j=count;j>0;--j) {
                    InterpFn func=reinterpret_cast<InterpFn>(static_cast<std::uintptr_t>(static_cast<unsigned int>(*s++)));
                    func(t,d0,d1,out);
                }
            } else {
                for(int j=count;j>0;--j) {
                    InterpFn func=reinterpret_cast<InterpFn>(static_cast<std::uintptr_t>(static_cast<unsigned int>(*s++)));
                    if(func==&EulF3Interp || func==&TranF3Interp) { d0+=3; d1+=3; }
                    else if(func==&QuatF4Interp) { d0+=4; d1+=4; }
                }
            }
            out+=12;
        }
    }
}
}

// Complete native animation evaluation providers
#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;

#include "../../bware/inc/bMath.hpp"
namespace EAGL4Anim {
void EulF3(float*& data,float* output)
{
    const float radians=0.01745329238474369f;
    bVector3 angles;
    angles.x=static_cast<float>(static_cast<double>(*data++)*radians);
    angles.y=static_cast<float>(static_cast<double>(*data++)*radians);
    angles.z=static_cast<float>(static_cast<double>(*data++)*radians);
    bQuaternion value;PcQuaternionFromEulerRadians(&angles,&value);
    output[0]=value.x;output[1]=value.y;output[2]=value.z;output[3]=value.w;
}
void EulF3Interp(float weight,float*& first,float*& second,float* output)
{
    EulF3(first,qt0);EulF3(second,output);FastQuatBlendF4(weight,qt0,output,output);
}
}

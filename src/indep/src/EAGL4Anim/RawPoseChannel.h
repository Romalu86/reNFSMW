#pragma once
#include "AnimMemoryMap.h"
#include "AnimUtil.h"
#include <cstring>
namespace EAGL4Anim {
class BoneMask;
typedef void (*NonInterpFn)(float*&,float*);
typedef void (*InterpFn)(float,float*&,float*&,float*);
extern float qt0[7];
void EulF3(float*&,float*);
void EulF3Interp(float,float*&,float*&,float*);
void QuatF4Interp(float,float*&,float*&,float*);
inline void QuatF4(float*& data,float* output)
{
    std::memcpy(output,data,4); ++data;
    std::memcpy(output+1,data,4); ++data;
    std::memcpy(output+2,data,4); ++data;
    std::memcpy(output+3,data,4); ++data;
}
inline void TranF3(float*& data,float* output)
{
    std::memcpy(output+4,data,4); ++data;
    std::memcpy(output+5,data,4); ++data;
    std::memcpy(output+6,data,4); ++data;
}
inline void TranF3Interp(float w,float*& data0,float*& data1,float* output)
{
    std::memcpy(qt0+4,data0,4); ++data0;
    std::memcpy(qt0+5,data0,4); ++data0;
    std::memcpy(qt0+6,data0,4); ++data0;
    std::memcpy(output+4,data1,4); ++data1;
    std::memcpy(output+5,data1,4); ++data1;
    std::memcpy(output+6,data1,4); ++data1;
    output[4]=static_cast<float>((static_cast<long double>(output[4])-qt0[4])*w+qt0[4]);
    output[5]=static_cast<float>((static_cast<long double>(output[5])-qt0[5])*w+qt0[5]);
    output[6]=static_cast<float>((static_cast<long double>(output[6])-qt0[6])*w+qt0[6]);
}
class RawPoseChannel : public AnimMemoryMap {
public:
    enum ChannelType { QUAT=0,EUL=1,TRAN=2 };
    static void InitAnimMemoryMap(AnimMemoryMap*);
    void UnInit();
    void Eval(float,float*,bool,const BoneMask*);
    int GetSigSize() const { return mSigSize; }
    void SetSigSize(int);
    int GetFrameSize() const { return mFrameSize; }
    void SetFrameSize(int);
    int GetNumFrames() const { return mNumFrames; }
    void SetNumFrames(int);
    int* GetNonInterpSig() { return reinterpret_cast<int*>(this+1); }
    const int* GetNonInterpSig() const;
    int* GetInterpSig() { return GetNonInterpSig()+GetSigSize(); }
    const int* GetInterpSig() const;
    float* GetAnimData() { return reinterpret_cast<float*>(GetInterpSig()+GetSigSize()); }
    const float* GetAnimData() const;
    float* GetFrame(int i) { return GetAnimData()+GetFrameSize()*i; }
    const float* GetFrame(int) const;
    int GetSize() const;
    static int ComputeSize(int,int,int);
    int GetNumBones() const;
    void EvalInterpFrame(float,int,int,float*,const BoneMask*);
private:
    void EvalFrame(int,float*,const BoneMask*);
    int mSigSize;
    int mFrameSize;
    int mNumFrames;
};
}

namespace EAGL4Anim {
inline void QuatF4Interp(float w,float*& data0,float*& data1,float* output)
{
    QuatF4(data0,qt0);
    QuatF4(data1,output);
    FastQuatBlendF4(w,qt0,output,output);
}
}

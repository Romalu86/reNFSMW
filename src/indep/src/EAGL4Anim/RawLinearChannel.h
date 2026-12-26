#pragma once
#include "AnimMemoryMap.h"
#include <cstring>
namespace EAGL4Anim {
class RawLinearChannel : public AnimMemoryMap {
public:
    void SetNumDOFs(int numDOFs);
    int GetNumDOFs() const;
    int GetNumFrames() const { return mNumFrames; }
    void SetNumFrames(int numFrames);
    unsigned short* GetDOFIndex() { return reinterpret_cast<unsigned short*>(this+1); }
    const unsigned short* GetDOFIndex() const;
    int GetDOFIndexSize() const;
    float* GetAnimData()
    {
        return reinterpret_cast<float*>(GetDOFIndex()+((mNumDOFs+1)&~1));
    }
    const float* GetAnimData() const;
    float* GetFrame(int i) { return GetAnimData()+mNumDOFs*i; }
    const float* GetFrame(int i) const;
    int GetSize() const;
    static int ComputeSize(int frameCount,int dofCount);
    void EvalInterpFrame(float t,int frame0,int frame1,float* output)
    {
        float* frameData0=GetFrame(frame0);
        float* frameData1=GetFrame(frame1);
        unsigned short* dofIdx=GetDOFIndex();
        for(int i=0;i<mNumDOFs;++i)
            output[dofIdx[i]]=static_cast<float>((static_cast<float>(frameData1[i])-frameData0[i])*t+frameData0[i]);
    }
    void Eval(float frameTime,float* output,bool interp)
    {
        const int frame=static_cast<int>(frameTime);
        if(frame<0) EvalFrame(0,output);
        else {
            const int last=GetNumFrames()-1;
            if(frame>=last) EvalFrame(last,output);
            else {
                const float t=static_cast<float>(static_cast<float>(frameTime)-frame);
                if(t!=0.0f && interp) EvalInterpFrame(t,frame,frame+1,output);
                else EvalFrame(frame,output);
            }
        }
    }
private:
    void EvalFrame(int frame,float* output)
    {
        float* frameData=GetFrame(frame);
        unsigned short* dofIdx=GetDOFIndex();
        for(int i=0;i<mNumDOFs;++i)
            output[dofIdx[i]]=frameData[i];
    }
    unsigned short mNumDOFs;
    unsigned short mNumFrames;
};
}

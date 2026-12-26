#pragma once
#include "AnimMemoryMap.h"
#include "FnAnim.h"
#include "eagl4supportdef.h"
namespace EAGL4Anim {
class RawStateChan : public AnimMemoryMap {
public:
    void SetNumFrames(unsigned short numFrames);
    unsigned short GetNumFrames() const { return mNumFrames; }
    void SetNumKeys(unsigned short numKeys);
    unsigned short GetNumKeys() const { return mNumKeys; }
    void SetKeySize(unsigned char keySize);
    unsigned char GetKeySize() const { return mKeySize; }
    void SetNumFields(unsigned char numFields);
    unsigned char GetNumFields() const { return mNumFields; }
    const unsigned short* GetDecodeData() const;
    unsigned short* GetDecodeData();
    int GetSize() const;
    static int ComputeSize(int keyCount,int fieldCount,int keySize);
    const unsigned char* GetKeyData(int keyIdx) const;
    unsigned char* GetKeyData(int keyIdx)
    {
        if (mNumFields & 1) return reinterpret_cast<unsigned char*>(this)+mKeySize*keyIdx+mNumFields*2+10;
        return reinterpret_cast<unsigned char*>(this)+mKeySize*keyIdx+mNumFields*2+12;
    }
    void GetDecodeData(int idx,unsigned char& storedNumBitsInPowersOf2,
                       unsigned char& destNumBytes,unsigned char& destByteOffset) const
    {
        const unsigned short data=mDecodeData[idx];
        storedNumBitsInPowersOf2=static_cast<unsigned char>(data>>13);
        destNumBytes=static_cast<unsigned char>(((data>>11)&3)+1);
        destByteOffset=static_cast<unsigned char>(data);
    }
    void SetDecodeData(int fieldIndex,unsigned char bitCountPower,unsigned char byteCount,unsigned char byteOffset);
private:
    unsigned short mNumFrames;
    unsigned short mNumKeys;
    unsigned char mNumFields;
    unsigned char mKeySize;
    unsigned short mDecodeData[1];
};
class FnRawStateChan : public FnAnimMemoryMap {
public:
    static void* operator new(std::size_t size,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnRawStateChan() : mKeyIdx(0) { mType=AnimTypeId::ANIM_RAWSTATE; }
    virtual ~FnRawStateChan() {}
    virtual bool GetLength(float& timeLength) const
    {
        timeLength=static_cast<const RawStateChan*>(mpAnim)->GetNumFrames();
        return true;
    }
    virtual void Eval(float previousTime,float time,float* dofs) { EvalState(time,reinterpret_cast<State*>(dofs)); }
    virtual bool EvalState(float currentTime,State* s);
    virtual bool FindTime(const StateTest& test,float startTime,float& resultTime);
private:
    void Decode(unsigned char* src,unsigned char* dest) const;
    int mKeyIdx;
};
}

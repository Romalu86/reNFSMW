#pragma once
#include "FnAnim.h"
#include "AnimMemoryMap.h"
#include "DeltaCompressedData.h"
#include "eagl4supportdef.h"
#include <cstddef>
namespace EAGL4Anim {
class DeltaChan : public AnimMemoryMap {
public:
    DeltaChan();
    ~DeltaChan();
    unsigned short GetNumFrames() const { return mNumFrames; }
    void SetNumFrames(unsigned short);
    int GetNumDofs() const { return mData->GetNumDofs(); }
    unsigned short* GetDofIndices() { return &mNumFrames+1; }
    const unsigned short* GetDofIndices() const;
    DeltaCompressedData* GetDeltaData() const { return mData; }
    void SetDeltaData(DeltaCompressedData*);
private:
    DeltaCompressedData* mData;
    unsigned short mNumFrames;
};
class FnDeltaChan : public FnAnimMemoryMap {
public:
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaChan() : mPrevFrame(-1),mPrevValues(0),mNumDofs(0),mDofMask(0),mBoneMask(0) {}
    virtual ~FnDeltaChan();
    virtual void SetAnimMemoryMap(AnimMemoryMap*);
    virtual bool GetLength(float& timeLength) const { timeLength=static_cast<float>(static_cast<DeltaChan*>(mpAnim)->GetNumFrames()); return true; }
protected:
    void EvalToPrevValues(int);
    void EvalToPrevValues(int,int,int,const unsigned short*);
    int mPrevFrame;
    float* mPrevValues;
    int mNumDofs;
    unsigned short* mDofMask;
    const BoneMask* mBoneMask;
};
class FnDeltaLerpChan : public FnDeltaChan {
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaLerpChan() { mType=AnimTypeId::ANIM_DELTALERP; }
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
    virtual bool EvalWeights(float,float*);
    virtual bool EvalVel2D(float,float*);
protected:
    bool EvalSQTMask(float,float*,const BoneMask*);
};
class FnDeltaQuatChan : public FnDeltaChan {
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnDeltaQuatChan() { mType=AnimTypeId::ANIM_DELTAQUAT; }
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
protected:
    bool EvalSQTMask(float,float*,const BoneMask*);
};
class KeyDeltaChan : public AnimMemoryMap {
public:
    KeyDeltaChan();
    ~KeyDeltaChan();
    unsigned short GetNumKeys() const { return mNumKeys; }
    void SetNumKeys(unsigned short);
    int GetNumDofs() const;
    unsigned short* GetDofIndices() { return &mNumKeys+1; }
    const unsigned short* GetDofIndices() const;
    DeltaCompressedData* GetDeltaData() const { return mData; }
    void SetDeltaData(DeltaCompressedData*);
    unsigned short* GetKeyTimes() const { return mKeyTimes; }
    void SetKeyTimes(unsigned short*);
private:
    DeltaCompressedData* mData;
    unsigned short* mKeyTimes;
    unsigned short mNumKeys;
};
// Original resource type, FDR8; no constructor/destructor body credit.
class KeyLerpChan : public KeyDeltaChan {
public:
    KeyLerpChan();
    ~KeyLerpChan();
};
class KeyQuatChan : public KeyDeltaChan {
public:
    KeyQuatChan();
    ~KeyQuatChan();
};
class FnKeyDeltaChan : public FnAnimMemoryMap {
public:
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnKeyDeltaChan() : mPrevKey(-1),mPrevValues(0),mNumDofs(0),mDofMask(0),mBoneMask(0) {}
    virtual ~FnKeyDeltaChan();
    virtual void SetAnimMemoryMap(AnimMemoryMap*);
    virtual bool GetLength(float&) const;
protected:
    int FindLowerKey(float);
    void EvalToPrevValues(int);
    void EvalToPrevValues(int,int,int,const unsigned short*);
    int mPrevKey;
    float* mPrevValues;
    int mNumDofs;
    unsigned short* mDofMask;
    const BoneMask* mBoneMask;
};
class FnKeyLerpChan : public FnKeyDeltaChan {
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnKeyLerpChan() { mType=AnimTypeId::ANIM_KEYLERP; }
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
protected:
    bool EvalSQTMask(float,float*,const BoneMask*);
};
class FnKeyQuatChan : public FnKeyDeltaChan {
public:
    static void* operator new(std::size_t,const char*);
    static void* operator new(std::size_t);
    static void* operator new(std::size_t,void* ptr) { return ptr; }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    FnKeyQuatChan() { mType=AnimTypeId::ANIM_KEYQUAT; }
    virtual void Eval(float,float,float*);
    virtual bool EvalSQT(float,float*,const BoneMask*);
protected:
    bool EvalSQTMask(float,float*,const BoneMask*);
};
}

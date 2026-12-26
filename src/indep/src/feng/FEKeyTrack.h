#pragma once
#include <cstddef>
#include "FEGenericVal.h"
#include "FERefList.h"
template<class T,int N> class ObjectPool;
struct FEKeyData { int tTime; FEGenericVal Val; };
class FEKeyNode : public FEMinNode
{
    static ObjectPool<FEKeyNode,256> NodePool;
    void Init();
public:
    FEKeyNode() {}
    virtual ~FEKeyNode() {}
    static void* operator new(std::size_t size);
    static void operator delete(void* pointer);
    int tTime;
    FEGenericVal Val;
    FEKeyData* GetKeyData() { return reinterpret_cast<FEKeyData*>(&tTime); }
    FEKeyNode* GetNext() { return static_cast<FEKeyNode*>(FEMinNode::GetNext()); }
    FEKeyNode* GetPrev() { return static_cast<FEKeyNode*>(FEMinNode::GetPrev()); }
};
class FEKeyTrack
{
public:
    unsigned char ParamType,ParamSize,InterpType,InterpAction;
    int Length:24;
    int LongOffset:8;
    FEKeyNode BaseKey;
    FERefList DeltaKeys;
    FEKeyTrack() : ParamType(0),ParamSize(0),InterpType(0),InterpAction(0),Length(0),LongOffset(0) {}
    ~FEKeyTrack() {}
    void operator=(FEKeyTrack& source);
    unsigned int ComputeSize();
    FEKeyNode* GetBaseKey() { return &BaseKey; }
    FEKeyNode* GetFirstDeltaKey() { return static_cast<FEKeyNode*>(DeltaKeys.GetHead()); }
    FEKeyNode* GetKeyNumber(unsigned int f_param);
    FEKeyNode* GetKeyAt(int tTime);
    FEKeyNode* GetDeltaKeyAt(int tTime);
    bool CanDeleteKeyAt(int tTime);
    void InsertKey(FEKeyNode* pNewKey);
    FEKeyNode* CreateKeyAt(int tTime);
    bool GenerateNewKeyAt(int tTime);

    bool IsReference() const { return DeltaKeys.IsReference(); }
    void BreakReference();
    bool SetKeyValueAt(int time,int& value);
    bool SetKeyValueAt(int time,FEVector3& value);
    bool SetKeyValueAt(int time,FEVector2& value);
    bool SetKeyValueAt(int time,FEColor& value);
    bool SetKeyValueAt(int time,FEQuaternion& value);
    void SetBaseValueAt(int tTime, int& Val);
    void SetBaseValueAt(int tTime, FEVector3& Val);
    void SetBaseValueAt(int tTime, FEVector2& Val);
    void SetBaseValueAt(int tTime, FEColor& Val);
    void SetBaseValueAt(int tTime, FEQuaternion& Val);
};

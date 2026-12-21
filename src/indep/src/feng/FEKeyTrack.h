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
    static void* operator new(std::size_t);
    static void operator delete(void*);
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
    FEKeyNode* GetKeyNumber(unsigned int);
    FEKeyNode* GetKeyAt(int time);
    FEKeyNode* GetDeltaKeyAt(int time);
    bool CanDeleteKeyAt(int time);
    void InsertKey(FEKeyNode* key);
    FEKeyNode* CreateKeyAt(int time);
    bool GenerateNewKeyAt(int time);
    // PC005C08B4..005C08BB, typed BreakReference guard.
    bool IsReference() const { return DeltaKeys.IsReference(); }
    void BreakReference();
    bool SetKeyValueAt(int time,int& value);
    bool SetKeyValueAt(int time,FEVector3& value);
    bool SetKeyValueAt(int time,FEVector2& value);
    bool SetKeyValueAt(int time,FEColor& value);
    bool SetKeyValueAt(int time,FEQuaternion& value);
    void SetBaseValueAt(int, int&);
    void SetBaseValueAt(int, FEVector3&);
    void SetBaseValueAt(int, FEVector2&);
    void SetBaseValueAt(int, FEColor&);
    void SetBaseValueAt(int, FEQuaternion&);
};

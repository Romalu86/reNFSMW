#pragma once
#include <new>
class FEObject;
class FEMsgTargetList
{
    unsigned int MsgID;
    unsigned int Alloc;
    unsigned int Count;
    FEObject** pTargets;
public:
    FEMsgTargetList() : MsgID(0), Alloc(0), Count(0), pTargets(0) {}
    FEMsgTargetList(unsigned int messageHash);
    ~FEMsgTargetList() { delete[] pTargets; }
    void SetMsgID(unsigned int value) { MsgID = value; }
    unsigned int GetMsgID() const { return MsgID; }
    void Allocate(unsigned int NewAlloc);
    unsigned int GetCount() const { return Count; }
    void AppendTarget(FEObject* object);
    FEObject* GetTarget(unsigned int index) { return pTargets[index]; }
    const FEObject* GetTarget(unsigned int index) const;
};

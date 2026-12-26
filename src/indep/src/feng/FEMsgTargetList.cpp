#include "FEMsgTargetList.h"
#include "FEPackage.h"
#include <cstring>

void FEMsgTargetList::Allocate(unsigned int NewAlloc)
{
    if (NewAlloc == 0) {
        delete[] pTargets;
        Alloc = 0;
        pTargets = 0;
        Count = 0;
    } else if (NewAlloc != Alloc) {
        FEObject** targets = new FEObject*[NewAlloc];
        if (NewAlloc < Alloc)
            std::memcpy(targets, pTargets, NewAlloc * sizeof(FEObject*));
        else
            std::memcpy(targets, pTargets, Alloc * sizeof(FEObject*));
        delete[] pTargets;
        pTargets = targets;
    }
    Alloc = NewAlloc;
}

void FEMsgTargetList::AppendTarget(FEObject* object)
{
    if (Count == Alloc)
        Allocate(Alloc + 1);
    pTargets[Count++] = object;
}

FEMsgTargetList* FEPackage::GetMessageTargets(unsigned int MsgID)
{
    for (unsigned int i = 0; i < NumMsgTargets; ++i)
        if (pMsgTargets[i].GetMsgID() == MsgID)
            return &pMsgTargets[i];
    return 0;
}

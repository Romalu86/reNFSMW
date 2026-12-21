#include "FEMsgTargetList.h"
#include "FEPackage.h"
#include <cstring>

void FEMsgTargetList::Allocate(unsigned int count)
{
    if (count == 0) {
        delete[] pTargets;
        Alloc = 0;
        pTargets = 0;
        Count = 0;
    } else if (count != Alloc) {
        FEObject** targets = new FEObject*[count];
        if (count < Alloc)
            std::memcpy(targets, pTargets, count * sizeof(FEObject*));
        else
            std::memcpy(targets, pTargets, Alloc * sizeof(FEObject*));
        delete[] pTargets;
        pTargets = targets;
    }
    Alloc = count;
}

void FEMsgTargetList::AppendTarget(FEObject* object)
{
    if (Count == Alloc)
        Allocate(Alloc + 1);
    pTargets[Count++] = object;
}

FEMsgTargetList* FEPackage::GetMessageTargets(unsigned int id)
{
    for (unsigned int i = 0; i < NumMsgTargets; ++i)
        if (pMsgTargets[i].GetMsgID() == id)
            return &pMsgTargets[i];
    return 0;
}

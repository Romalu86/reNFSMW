#pragma once
#include "FEList.h"
class FEObject;
class FEPackage;
class FEMessageNode : public FEMinNode
{
public:
    FEObject* pMsgFrom;
    FEObject* pMsgTarget;
    FEPackage* pFromPackage;
    unsigned int MsgID;
    unsigned int ControlMask;
};

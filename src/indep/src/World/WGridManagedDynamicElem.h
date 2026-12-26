#pragma once
#include "common/WGridNode.h"
#include "../../libs/support/miscellaneous/CARP.h"
class WGridManagedDynamicElem
{
public:
    WGridManagedDynamicElem();
    WGridManagedDynamicElem(UMath::Vector4* destination,const UMath::Vector4* source,const WGridNodeElem& element);
    WGridManagedDynamicElem(CARP::CollisionInstance* dst,const WGridNodeElem& elem);
    WGridManagedDynamicElem(CARP::Trigger* destination,const UMath::Vector4& offset,const WGridNodeElem& element);
    void Update();void Print();
    static void UpdateElems();
    static void AddElem(const UMath::Vector4* oldPosRad,const UMath::Vector4* newPosRad,WGridNode_ElemType type,unsigned int dataInd);
    static UTL::Std::list<WGridManagedDynamicElem>& DynamicElemList() { return fgManagedDynamicElemList; }
    static void Init();static void Shutdown();
private:
    unsigned int fType;
    const UMath::Vector4* fPosRad;
    UMath::Vector4 fOffsetVec,fLastPosRad;
    WGridNodeElem fElem;
    const UMath::Vector4* fSrcPosRad;
    UMath::Vector4* fDstPosRad;
    CARP::CollisionInstance* fDstCInst;
    CARP::Trigger* fDstTrigger;
    static UTL::Std::list<WGridManagedDynamicElem> fgManagedDynamicElemList;
};

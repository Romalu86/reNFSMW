#pragma once
#include "common/WGridNode.h"
#include "../../libs/support/miscellaneous/CARP.h"
class WGridManagedDynamicElem
{
public:
    WGridManagedDynamicElem();
    WGridManagedDynamicElem(UMath::Vector4*,const UMath::Vector4*,const WGridNodeElem&);
    WGridManagedDynamicElem(CARP::CollisionInstance*,const WGridNodeElem&);
    WGridManagedDynamicElem(CARP::Trigger*,const UMath::Vector4&,const WGridNodeElem&);
    void Update();void Print();
    static void UpdateElems();
    static void AddElem(const UMath::Vector4*,const UMath::Vector4*,WGridNode_ElemType,unsigned int);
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

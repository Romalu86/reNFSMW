#include "../WGridManagedDynamicElem.h"
#include "WGrid.h"
#include "../../../libs/support/utility/UTLFastVector.h"
UTL::Std::list<WGridManagedDynamicElem> WGridManagedDynamicElem::fgManagedDynamicElemList;
// Native771120 clears the existing12-byte list and frees each72-byte node.
// Init and Shutdown both retain this same list and sentinel allocation.
void WGridManagedDynamicElem::Init() { fgManagedDynamicElemList.clear(); }
void WGridManagedDynamicElem::Shutdown() { fgManagedDynamicElemList.clear(); }
WGridManagedDynamicElem::WGridManagedDynamicElem()
    : fType(0),fPosRad(0),fLastPosRad(UMath::Vector4::kIdentity),fElem(),fSrcPosRad(0),fDstPosRad(0),fDstCInst(0),fDstTrigger(0)
{
}
WGridManagedDynamicElem::WGridManagedDynamicElem(UMath::Vector4* destination,const UMath::Vector4* source,const WGridNodeElem& element)
    : fType(1),fLastPosRad(UMath::Vector4::kIdentity),fElem(element),fSrcPosRad(source),fDstPosRad(destination),fDstCInst(0),fDstTrigger(0)
{
    fPosRad=source;
}
WGridManagedDynamicElem::WGridManagedDynamicElem(CARP::CollisionInstance* destination,const WGridNodeElem& element)
    : fType(2),fPosRad(destination ? &destination->fInvPosRadius : 0),fLastPosRad(UMath::Vector4::kIdentity),fElem(element),fSrcPosRad(0),fDstPosRad(0),fDstCInst(destination),fDstTrigger(0)
{
}
WGridManagedDynamicElem::WGridManagedDynamicElem(CARP::Trigger* destination,const UMath::Vector4& offset,const WGridNodeElem& element)
    : fType(3),fPosRad(destination ? &destination->fPosRadius : 0),fOffsetVec(offset),fLastPosRad(UMath::Vector4::kIdentity),fElem(element),fSrcPosRad(0),fDstPosRad(0),fDstCInst(0),fDstTrigger(destination)
{
}
void WGridManagedDynamicElem::UpdateElems()
{
    for(UTL::Std::list<WGridManagedDynamicElem>::iterator it=fgManagedDynamicElemList.begin();it!=fgManagedDynamicElemList.end();++it)
        it->Update();
}
void WGridManagedDynamicElem::AddElem(const UMath::Vector4* oldPosition,const UMath::Vector4* newPosition,WGridNode_ElemType type,unsigned int index)
{
    if(oldPosition)
    {
        UTL::FastVector<unsigned int,16> nodes;
        UMath::Vector3 position;
        position.x=oldPosition->x;position.z=oldPosition->z;
        WGrid::Get().FindNodes(position,oldPosition->w,nodes);
        for(int i=0;i<static_cast<int>(nodes.size());++i)
        {
            WGridNode* node=WGrid::Get().GetNode(nodes.at(i));
            if(node)node->RemoveDynamic(index,type);
        }
    }
    if(newPosition)
    {
        UTL::FastVector<unsigned int,16> nodes;
        UMath::Vector3 position;
        position.x=newPosition->x;position.z=newPosition->z;
        WGrid::Get().FindNodes(position,newPosition->w,nodes);
        for(int i=0;i<static_cast<int>(nodes.size());++i)
        {
            WGridNode* node=WGrid::Get().GetNode(nodes.at(i));
            if(node)
            {
                const unsigned int* indices=node->GetElemTypePtr(type);
                const int count=static_cast<int>(node->GetElemTypeCount(type));
                int j=0;
                for(;j<count;++j)if(indices[j]==index)break;
                if(j==count)node->AddDynamic(index,type);
            }
        }
    }
}

#include "../WCollider.h"
extern "C" void v3add(int,const UMath::Vector3*,const UMath::Vector3*,UMath::Vector3*);

// No separate transform is supplied for the two in-place constructors.
// Retain the owner's world transform across successive grid updates.
#pragma optimize("y", off)
void WGridManagedDynamicElem::Update()
{
    if(fType==3)
    {
        const UMath::Vector4 offsetPosRad=*fPosRad;
        const UMath::Vector4 tempPosRad={
            offsetPosRad.x-fOffsetVec.x,offsetPosRad.y-fOffsetVec.y,
            offsetPosRad.z-fOffsetVec.z,offsetPosRad.w
        };
        long double x=static_cast<float>(tempPosRad.x)-fLastPosRad.x;
        if(x<0.0f) x=-x;
        if(!(x>0.01f))
        {
            long double z=static_cast<float>(tempPosRad.z)-fLastPosRad.z;
            if(z<0.0f) z=-z;
            if(!(z>0.01f)) return;
        }
        UMath::Vector4 offsetLastPosRad=fLastPosRad;
        v3add(1,reinterpret_cast<const UMath::Vector3*>(&fLastPosRad),reinterpret_cast<const UMath::Vector3*>(&fOffsetVec),reinterpret_cast<UMath::Vector3*>(&offsetLastPosRad));
        AddElem(&offsetLastPosRad,&offsetPosRad,fElem.fType,fElem.fInd);
        fLastPosRad=tempPosRad;
    }
    else if(fType==2)
    {
        UMath::Matrix4 m=UMath::Matrix4::kIdentity;
        m.v0=fDstCInst->fInvMatRow0Width;
        m.v2=fDstCInst->fInvMatRow2Length;
        m.v3=fDstCInst->fInvPosRadius;
        m.v0.w=m.v2.w=0.0f;
        m.v3.w=1.0f;
        m.v1.x=m.v2.y*m.v0.z-m.v2.z*m.v0.y;
        m.v1.y=m.v2.z*m.v0.x-m.v2.x*m.v0.z;
        m.v1.z=m.v2.x*m.v0.y-m.v2.y*m.v0.x;
        ::OrthoInverse(m);
        const UMath::Vector4 tempPosRad={m.v3.x,m.v3.y,m.v3.z,fPosRad->w};
        long double x=static_cast<float>(tempPosRad.x)-fLastPosRad.x;
        if(x<0.0f) x=-x;
        if(!(x>0.01f))
        {
            long double z=static_cast<float>(tempPosRad.z)-fLastPosRad.z;
            if(z<0.0f) z=-z;
            if(!(z>0.01f)) return;
        }
        AddElem(&fLastPosRad,&tempPosRad,fElem.fType,fElem.fInd);
        WCollider::InvalidateIntersectingColliders(tempPosRad);
        fLastPosRad=tempPosRad;
    }
    else if(fType==1)
    {
        fDstPosRad->x=fSrcPosRad->x;fDstPosRad->y=fSrcPosRad->y;fDstPosRad->z=fSrcPosRad->z;
        long double x=static_cast<float>(fPosRad->x)-fLastPosRad.x;
        if(x<0.0f) x=-x;
        if(!(x>0.01f))
        {
            long double z=static_cast<float>(fPosRad->z)-fLastPosRad.z;
            if(z<0.0f) z=-z;
            if(!(z>0.01f)) return;
        }
        const UMath::Vector4 tempPosRad=PcVector4FromVector3AndW(*reinterpret_cast<const UMath::Vector3*>(fSrcPosRad),fDstPosRad->w);
        AddElem(&fLastPosRad,&tempPosRad,fElem.fType,fElem.fInd);
        WCollider::InvalidateIntersectingColliders(tempPosRad);
        fLastPosRad=tempPosRad;
    }
}
#pragma optimize("", on)

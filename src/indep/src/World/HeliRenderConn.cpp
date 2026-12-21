#include "HeliRenderConn.h"
#include "CarRenderInfo.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../camera/CameraMover.hpp"
#include "../ecstasy/eMath.hpp"

// PC00739420..007394D9; own PS2 Update01849538.
void HeliRenderConn::Update(const RenderConn::Pkt_Heli_Service& data,float dT)
{
    if(!CanUpdate()||!GetRenderInfo()) return;
    mShadowScale=data.mShadowScale;
    const bVector4 modelOffset=GetModelOffset();
    PcCopyMatrix4(&mGeomMatrix,GetBodyMatrix());
    bVector4 worldOffset;
    eMulVector(&worldOffset,GetBodyMatrix(),&modelOffset);
    mGeomMatrix.v3.x-=worldOffset.x;
    mGeomMatrix.v3.y-=worldOffset.y;
    mGeomMatrix.v3.z-=worldOffset.z;
    VehicleRenderConn::Update(dT);
}

// PC007511E0..00751395; own PS2 OnRender01849EBC.
#pragma inline_depth(0)
void HeliRenderConn::OnRender(eView* view,int reflection)
{
    if(mLastRenderFrame!=eFrameCounter) mDistanceToView=999999.0f;
    mLastRenderFrame=eFrameCounter;
    if(!CanRender()) return;
    CameraMover* mover=view->GetCameraMover();
    if(mover) {
        if(!mover->OutsidePOV()) {
            CameraAnchor* anchor=mover->GetAnchor();
            if(anchor && anchor->GetWorldID()==GetWorldID()) return;
        }
        if(view->ID==1 || view->ID==2 || view->ID==3) {
            const long double distance=mover->GetDistanceTo(reinterpret_cast<const bVector3*>(&mGeomMatrix.v3));
            mDistanceToView=static_cast<float>(mDistanceToView<distance ? mDistanceToView : distance);
        }
    }
    CarRenderInfo* info=GetRenderInfo();
    if(!info) return;
    const EVIEWMODE mode=eGetCurrentViewMode();
    if(reflection && (view->ID!=4 || mode>=3)) return;
    __declspec(align(16)) bMatrix4 matrix;
    PcCopyMatrix4(&matrix,&mGeomMatrix);
    unsigned int flags=0;
    if(reflection) {
        flags=0x401;
        matrix.v2.x=-matrix.v2.x;
        matrix.v2.y=-matrix.v2.y;
        matrix.v2.z=-matrix.v2.z;
    }
    bVector3 position;
    position.x=matrix.v3.x;position.y=matrix.v3.y;position.z=matrix.v3.z;
    matrix.v3.x=matrix.v3.y=matrix.v3.z=0.0f;
    const CARPART_LOD lod=info->GetMinLodLevel();
    if(info->Render(view,&position,&matrix,mMatrices,mMatrices,mMatrices,
        flags,0,reflection,mShadowScale,lod,lod) && view->ID<=3)
        mLastVisibleFrame=eFrameCounter;
}
#pragma inline_depth()

Sim::Connection::Prototype _HeliRenderConn(UCrc32("HeliRenderConn"),&HeliRenderConn::Construct);

Sim::Connection* HeliRenderConn::Construct(const Sim::ConnectionData& data)
{
    RenderConn::Pkt_Heli_Open* packet=static_cast<RenderConn::Pkt_Heli_Open*>(data.pkt);
    CarType type=CarPartDB.GetCarType(packet->mModelHash);
    if(type==static_cast<CarType>(-1) || type>=static_cast<CarType>(84)) return 0;
    return new HeliRenderConn(data,type,packet);
}

HeliRenderConn::HeliRenderConn(const Sim::ConnectionData& data,CarType type,RenderConn::Pkt_Heli_Open* packet)
    : VehicleRenderConn(data,type),mLastRenderFrame(0),mLastVisibleFrame(0),
      mDistanceToView(0.0f),mShadowScale(1.0f)
{
    // PC has all64 scalar identity stores inline here; no unnamed call is expanded.
    for(int i=0;i<4;++i)
    {
        mMatrices[i].v0.x=1.0f;
        mMatrices[i].v0.y=0.0f;
        mMatrices[i].v0.z=0.0f;
        mMatrices[i].v0.w=0.0f;
        mMatrices[i].v1.x=0.0f;
        mMatrices[i].v1.y=1.0f;
        mMatrices[i].v1.z=0.0f;
        mMatrices[i].v1.w=0.0f;
        mMatrices[i].v2.x=0.0f;
        mMatrices[i].v2.y=0.0f;
        mMatrices[i].v2.z=1.0f;
        mMatrices[i].v2.w=0.0f;
        mMatrices[i].v3.x=0.0f;
        mMatrices[i].v3.y=0.0f;
        mMatrices[i].v3.z=0.0f;
        mMatrices[i].v3.w=1.0f;
    }
    Load(packet->mWorldID,static_cast<CarRenderUsage>(5),!packet->mSpoolLoad,0);
}

void HeliRenderConn::OnFetch(float dT)
{
    bool wasdrawn=mLastVisibleFrame>=mLastRenderFrame && mLastRenderFrame!=0;
    RenderConn::Pkt_Heli_Service data(wasdrawn,mDistanceToView);
    if(Service(&data)) Update(data,dT);
    else Hide();
}

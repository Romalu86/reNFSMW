#pragma once
#include "VehicleRenderConn.h"
#include "../Render/RenderConn.h"

class HeliRenderConn : public VehicleRenderConn
{
public:
    static Sim::Connection* Construct(const Sim::ConnectionData& data);
    HeliRenderConn(const Sim::ConnectionData& data,CarType type,RenderConn::Pkt_Heli_Open* packet);
    virtual void OnRender(eView* view,int reflection);
    virtual void OnFetch(float dT);
private:
    virtual ~HeliRenderConn() {}
    void Update(const RenderConn::Pkt_Heli_Service& data,float dT);
    bMatrix4 mMatrices[4];
    bMatrix4 mGeomMatrix;
    unsigned int mLastRenderFrame,mLastVisibleFrame;
    float mDistanceToView,mShadowScale;
};

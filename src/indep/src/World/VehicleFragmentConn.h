#pragma once
#include "../Sim/SimServer.h"
#include "../World/WorldConn.h"
#include "WorldModel.hpp"
#include "../Render/RenderConn.h"

enum CAR_PART_ID;

// Complete original named storage; historical Sim::Connection base ABI is pending.
class VehicleFragmentConn : public Sim::Connection,public bTNode<VehicleFragmentConn>
{
public:
    VehicleFragmentConn(const Sim::ConnectionData& data);
    virtual ~VehicleFragmentConn();
    virtual void OnClose() { delete this; }
    virtual Sim::ConnStatus OnStatusCheck() { return Sim::CONNSTATUS_READY; }
    static Sim::Connection* Construct(const Sim::ConnectionData& data)
    { return new VehicleFragmentConn(data); }
    static void FetchData(float dT);
private:
    void Update(float dT);
    void UpdateModel();
    WorldConn::Reference mTarget;
    unsigned int mVehicleWorldID;
    CAR_PART_ID mPartSlot;
    UCrc32 mColName;
    int mModelHash;
    WorldModel* mModel;
    __declspec(align(16)) bMatrix4 mModelOffset;
    bMatrix4 mRenderMatrix;
    eReplacementTextureTable* mReplacementTextureTable;
    eLightMaterial* mLightMaterial;
};

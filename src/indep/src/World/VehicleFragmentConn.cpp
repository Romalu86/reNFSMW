#include "../Identifiers/Vehicles.hpp"
#include "VehicleFragmentConn.h"
#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/eMath.hpp"
#include "../Physics/Bounds.h"
#include "VehicleRenderConn.h"
#include "CarRenderInfo.hpp"
#include <algorithm>

Sim::Connection::Prototype _VehicleFragmentConn(UCrc32("VehicleFragmentConn"),&VehicleFragmentConn::Construct);

int GetCarPartIDFromCrc(UCrc32 crc);
typedef bTList<VehicleFragmentConn> VehcileFrags;
VehcileFrags TheVehcileFrags;

VehicleFragmentConn::VehicleFragmentConn(const Sim::ConnectionData& data)
    : Sim::Connection(data),mTarget(0),mColName(),mModelHash(0),mModel(0),
      mReplacementTextureTable(0),mLightMaterial(0)
{
    TheVehcileFrags.AddTail(this);
    RenderConn::Pkt_VehicleFragment_Open* packet=static_cast<RenderConn::Pkt_VehicleFragment_Open*>(data.pkt);
    mTarget.Set(packet->mWorldID);
    mVehicleWorldID=packet->mVehicleWorldID;
    mPartSlot=static_cast<CAR_PART_ID>(GetCarPartIDFromCrc(packet->mPartName));
    mColName=packet->mColName;
    mModelOffset.v0.x=1.0f;
    mModelOffset.v0.y=0.0f;
    mModelOffset.v0.z=0.0f;
    mModelOffset.v0.w=0.0f;
    mModelOffset.v1.x=0.0f;
    mModelOffset.v1.y=1.0f;
    mModelOffset.v1.z=0.0f;
    mModelOffset.v1.w=0.0f;
    mModelOffset.v2.x=0.0f;
    mModelOffset.v2.y=0.0f;
    mModelOffset.v2.z=1.0f;
    mModelOffset.v2.w=0.0f;
    mModelOffset.v3.x=0.0f;
    mModelOffset.v3.y=0.0f;
    mModelOffset.v3.z=0.0f;
    mModelOffset.v3.w=1.0f;
}

VehicleFragmentConn::~VehicleFragmentConn()
{
    Remove();
    if(mPartSlot!=static_cast<CAR_PART_ID>(-1)) mPartSlot=static_cast<CAR_PART_ID>(-1);
    if(mReplacementTextureTable) delete[] mReplacementTextureTable;
    if(mModel)
    {
        delete mModel;
        mModel=0;
    }
}

void VehicleFragmentConn::UpdateModel()
{
    if (mPartSlot==static_cast<CAR_PART_ID>(-1) || !mTarget.GetMatrix() || !mVehicleWorldID) return;
    if (!mModelHash) {
        VehicleRenderConn* vehicle=VehicleRenderConn::Find(mVehicleWorldID);
        if (!vehicle || vehicle->GetState()<VehicleRenderConn::S_Loaded) return;
        CarRenderInfo* carRenderInfo=vehicle->GetRenderInfo();
        if (!mReplacementTextureTable) {
            mReplacementTextureTable=new eReplacementTextureTable[73];
            std::copy(carRenderInfo->MasterReplacementTextureTable,carRenderInfo->MasterReplacementTextureTable+73,mReplacementTextureTable);
        }
        if (!mLightMaterial) mLightMaterial=carRenderInfo->LightMaterial_CarSkin;
        mModelHash=vehicle->FindPart(mPartSlot);
        const CollisionGeometry::Collection* collection=CollisionGeometry::Lookup(
            UCrc32(CarTypeInfoArray[static_cast<int>(vehicle->GetCarType())].CarTypeName));
        if (collection) {
            const CollisionGeometry::Bounds* bounds=collection->GetBounds(mColName);
            if (bounds) {
                UMath::Quaternion orientation;
                UMath::Vector3 position;
                bounds->GetOrientation(orientation);
                bounds->GetPivot(position);
                UMath::Matrix4 offset;
                UMath::QuaternionToMatrix4(orientation,offset);
                offset.v3=PcVector4FromVector3AndW(position,1.0f);
                UMath::OrthoInverse(offset);
                bConvertFromBond(mModelOffset,reinterpret_cast<const bMatrix4&>(offset));
            }
        }
        if (!mModelHash) { mPartSlot=static_cast<CAR_PART_ID>(-1);return; }
    }
    bMatrix4* world=const_cast<bMatrix4*>(mTarget.GetMatrix());
    PcCopyMatrix4(&mRenderMatrix,world);
    bMatrix4 render;
    eMulMatrix(&render,&mModelOffset,&mRenderMatrix);
    if (!mModel) {
        mModel=new WorldModel(static_cast<unsigned int>(mModelHash),&render,true);
        if (mReplacementTextureTable) mModel->AttachReplacementTextureTable(mReplacementTextureTable,73);
        if (mLightMaterial) mModel->AttachLightMaterial(mLightMaterial,CAR_PART_KEY_CAR_SKIN_LIGHT_MATERIAL);
    }
    else {
        mModel->SetEnabledFlag(true);
        mModel->SetMatrix(&render);
    }
}

void VehicleFragmentConn::Update(float dT)
{
    bool inview=false;
    if(mModel && mModel->GetLastVisibleFrame()>=mModel->GetLastRenderFrame()
       && mModel->GetLastRenderFrame()!=0) inview=true;
    float distance=mModel?mModel->DistanceToGameView():0.0f;
    RenderConn::Pkt_VehicleFragment_Service packet(inview,distance);
    if(Service(&packet)) UpdateModel();
    else if(mModel) mModel->SetEnabledFlag(false);
}

void VehicleFragmentConn::FetchData(float dT)
{
    for(VehicleFragmentConn* connection=TheVehcileFrags.GetHead();
        connection!=TheVehcileFrags.EndOfList();connection=connection->GetNext())
        connection->Update(dT);
}

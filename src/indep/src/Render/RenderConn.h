#pragma once
#include "../Sim/SimConn.h"
#include "../Physics/PhysicsTypes.h"
#include "../world/CarInfo.hpp"
#include "../world/Damagezones.h"
#include "../../libs/support/utility/UBitArray.h"
#include "../../bware/inc/bware.hpp"

class CarRenderConn;
class HeliRenderConn;
class VehicleFragmentConn;
class SmackableRenderConn;
struct ModelHeirarchy;
class FECustomizationRecord;
namespace CollisionGeometry { struct Bounds; }
namespace VehicleFX { enum ID; }
// Original alias/type in a consumer; declaring-header placement remains pending.
typedef UTL::Collections::BitArray<unsigned int,76> PartState;

namespace RenderConn {
enum eTireIdx { TIRE_FL=0,TIRE_FR=1,TIRE_MAX_FRONT=2,TIRE_RR=2,TIRE_RL=3,TIRE_MAX=4 };

class Pkt_Car_Open : public Sim::Packet
{
    friend class ::CarRenderConn;
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("CarRenderConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Car_Open); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Car_Open");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Car_Open() {}
    Pkt_Car_Open(const char* modelname,unsigned int worldid,CarRenderUsage usage,
                 const FECustomizationRecord* customizations,unsigned int physicskey,bool spoolload)
        : mModelHash(bStringHash(modelname)),mWorldID(worldid),mUsage(usage),
          mCustomizations(customizations),mPhysicsKey(physicskey),mSpoolLoad(spoolload) {}
private:
    unsigned int mModelHash,mWorldID;
    CarRenderUsage mUsage;
    const FECustomizationRecord* mCustomizations;
    unsigned int mPhysicsKey;
    bool mSpoolLoad;
};

class Pkt_Car_Service : public Sim::Packet
{
    friend class ::CarRenderConn;
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("CarRenderConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Car_Service); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Car_Service");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Car_Service() {}
    void SetNOS(bool value) { mNos=value; }
    void SetEngineBlown(bool value) { mEngineBlown=value; }
    void SetGear(GearID value) { mGear=value; }
    void SetShiftStatus(ShiftStatus value) { mShift=value; }
    void SetSteering(eTireIdx tire,float angle) { mSteering[tire]=-angle; }
    void SetWheelCompression(eTireIdx tire,float value) { mCompressions[tire]=value; }
    void SetWheelSpeed(eTireIdx tire,float value) { mWheelSpeed[tire]=value; }
    void SetWheelSlip(eTireIdx tire,float value) { mTireSlip[tire]=value; }
    void SetWheelSkid(eTireIdx tire,float value) { mTireSkid[tire]=value; }
    void SetWheelOnGround(eTireIdx tire,bool value)
    {
        if(value) mGroundState|=1u<<tire;
        else mGroundState&=~(1u<<tire);
    }
    void SetDamage(const DamageZone::Info& value) { mDamageInfo=value; }
    void SetHealth(float value) { mHealth=value; }
    void HidePart(const UCrc32&);
    void SetLightState(VehicleFX::ID light,bool value)
    {
        if(value) mLights|=static_cast<unsigned int>(light);
        else mLights&=~static_cast<unsigned int>(light);
    }
    void SetBrokenLightState(VehicleFX::ID light,bool value)
    {
        if(value) mBrokenLights|=static_cast<unsigned int>(light);
        else mBrokenLights&=~static_cast<unsigned int>(light);
    }
    void SetFlashing(bool value) { mFlashing=value; }
    void SetTireBlowOut(eTireIdx tire) { mBlowOuts|=1u<<tire; }
    void SetEnginePower(float value) { mEnginePower=value; }
    void SetEngineSpeed(float value) { mEngineSpeed=value; }
    void SetExtraBodyRoll(float value) { mExtraBodyRoll=value; }
    void SetExtraBodyPitch(float value) { mExtraBodyPitch=value; }
    void SetAnimatedRoll(float value) { mAnimatedCarRoll=value; }
    void SetAnimatedPitch(float value) { mAnimatedCarPitch=value; }
    void SetAnimatedShake(float value) { mAnimatedCarShake=value; }
    bool InView() const { return mInView; }
    float DistanceToView() const { return mDistanceToView; }
private:
    Pkt_Car_Service(bool inview,float distancetoview) : mFlashing(false)
    {
        for(unsigned int i=0;i<4;++i) mCompressions[i]=0.0f;
        for(unsigned int i=0;i<2;++i) mSteering[i]=0.0f;
        for(unsigned int i=0;i<4;++i) mWheelSpeed[i]=0.0f;
        for(unsigned int i=0;i<4;++i) mTireSkid[i]=0.0f;
        for(unsigned int i=0;i<4;++i) mTireSlip[i]=0.0f;
        mInView=inview;
        mDistanceToView=distancetoview;
        mGroundState=0;
        mLights=0;
        mBrokenLights=0;
        mNos=false;
        mEngineBlown=false;
        mGear=G_NEUTRAL;
        mShift=SHIFT_STATUS_NORMAL;
        mEnginePower=0.0f;
        mExtraBodyRoll=0.0f;
        mExtraBodyPitch=0.0f;
        mEngineSpeed=0.0f;
        mHealth=1.0f;
        mBlowOuts=0;
        mAnimatedCarPitch=0.0f;
        mAnimatedCarRoll=0.0f;
        mAnimatedCarShake=0.0f;
    }
    float mCompressions[4],mWheelSpeed[4],mTireSkid[4],mTireSlip[4],mSteering[2];
    int mGroundState;
    DamageZone::Info mDamageInfo;
    PartState mPartState;
    unsigned int mLights,mBrokenLights;
    bool mInView;
    float mDistanceToView;
    bool mFlashing,mNos,mEngineBlown;
    ShiftStatus mShift;
    GearID mGear;
    float mEnginePower,mEngineSpeed,mExtraBodyRoll,mExtraBodyPitch;
    int mBlowOuts;
    float mHealth,mAnimatedCarPitch,mAnimatedCarRoll,mAnimatedCarShake;
};

class Pkt_Heli_Open : public Sim::Packet
{
    friend class ::HeliRenderConn;
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("HeliRenderConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Heli_Open); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Heli_Open");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Heli_Open() {}
    Pkt_Heli_Open(const char* modelname,unsigned int worldid,bool spoolload)
        : mModelHash(bStringHash(modelname)),mWorldID(worldid),mSpoolLoad(spoolload) {}
private:
    unsigned int mModelHash,mWorldID;
    bool mSpoolLoad;
};

class Pkt_Heli_Service : public Sim::Packet
{
    friend class ::HeliRenderConn;
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("HeliRenderConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Heli_Service); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Heli_Service");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Heli_Service() {}
    bool InView() const { return mInView; }
    float DistanceToView() const { return mDistanceToView; }
    void SetShadowScale(float value) { mShadowScale=value; }
    void SetDustStormIntensity(float value) { mDustStorm=value; }
private:
    Pkt_Heli_Service(bool inview,float distancetoview)
        : mInView(inview),mDistanceToView(distancetoview) {}
    bool mInView;
    float mDistanceToView,mShadowScale,mDustStorm;
};

class Pkt_VehicleFragment_Open : public Sim::Packet
{
    friend class ::VehicleFragmentConn;
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("VehicleFragmentConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_VehicleFragment_Open); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_VehicleFragment_Open");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_VehicleFragment_Open() {}
    Pkt_VehicleFragment_Open(unsigned int worldid_part,unsigned int worldid_vehicle,
                             UCrc32 partname,UCrc32 collision_node)
        : mVehicleWorldID(worldid_vehicle),mWorldID(worldid_part),
          mPartName(partname),mColName(collision_node) {}
private:
    unsigned int mVehicleWorldID,mWorldID;
    UCrc32 mPartName,mColName;
};

class Pkt_VehicleFragment_Service : public Sim::Packet
{
    friend class ::VehicleFragmentConn;
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("VehicleFragmentConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_VehicleFragment_Service); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_VehicleFragment_Service");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_VehicleFragment_Service() {}
    bool InView() const { return mInView; }
    float DistanceToView() const { return mDistanceToView; }
private:
    Pkt_VehicleFragment_Service(bool inview,float distancetoview)
        : mInView(inview),mDistanceToView(distancetoview) {}
    bool mInView;
    float mDistanceToView;
};

class Pkt_Smackable_Open : public Sim::Packet
{
    friend class ::SmackableRenderConn;
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("SmackableRenderConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Smackable_Open); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Smackable_Open");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Smackable_Open() {}
    Pkt_Smackable_Open(bHash32 modelhash,unsigned int worldid,const CollisionGeometry::Bounds* collisionnode,
                       const ModelHeirarchy* heirarchy,unsigned int rendernode)
        : mModelHash(modelhash),mObjectWUID(worldid),mCollisionNode(collisionnode),
          mHeirarchy(heirarchy),mRenderNode(rendernode) {}
private:
    bHash32 mModelHash;
    unsigned int mObjectWUID;
    const CollisionGeometry::Bounds* mCollisionNode;
    const ModelHeirarchy* mHeirarchy;
    unsigned int mRenderNode;
};

class Pkt_Smackable_Service : public Sim::Packet
{
    friend class ::SmackableRenderConn;
public:
    virtual UCrc32 ConnectionClass()
    {
        static UCrc32 hash("SmackableRenderConn");
        return hash;
    }
    virtual unsigned int Size() { return sizeof(Pkt_Smackable_Service); }
    static unsigned int SType()
    {
        static UCrc32 hash("Pkt_Smackable_Service");
        return hash.GetValue();
    }
    virtual unsigned int Type() { return SType(); }
    virtual ~Pkt_Smackable_Service() {}
    void SetChildVisibility(unsigned int value) { mChildVisibility=value; }
    bool IsVisible() const { return mVisible; }
    float DistanceToView() const { return mDistanceToView; }
private:
    Pkt_Smackable_Service(bool visible,float distancetoview)
        : mVisible(visible),mDistanceToView(distancetoview),mChildVisibility(0xFFFFFF) {}
    bool mVisible;
    float mDistanceToView;
    unsigned int mChildVisibility;
};

void UpdateServices(float);
void UpdateLoading();
void InitServices();
void RestoreServices();
}

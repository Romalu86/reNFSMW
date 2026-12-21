#pragma once
#include "VehicleRenderConn.h"
#include "../Render/RenderConn.h"
#include "../generated/attribsys/classes/pvehicle.h"
#include "../generated/attribsys/classes/tires.h"

// Original declaration repeated in this proven consumer, as in PVehicle.cpp.
#include "../Main/AEClient.h"
struct TireState;
struct RoadNoiseRecord;
// Raw FDR30 017EF37C names both bases and every field below. PC omits the
// PS2-only mDoContrailEffect; mUsage is native+3F4 and mFlags+3F8. Inherited
// compiler/container ABI remains partial; native allocation size is 0x400.
class CarRenderConn : public VehicleRenderConn, public IAttributeable {
public:
    enum eFlag { CF_HIDDEN=1,CF_MISSSHIFT=2,CF_ISPLAYER=4,CF_ISRAINING=8,CF_BLOWOFF=16 };
    typedef bTList<VehicleRenderConn::Effect> PipeEffects;
    typedef bTList<VehicleRenderConn::Effect> EngineEffects;
    static Sim::Connection* Construct(const Sim::ConnectionData& data);
    CarRenderConn(const Sim::ConnectionData& data,CarType ct,RenderConn::Pkt_Car_Open* oc);
    virtual ~CarRenderConn();
    virtual void OnAttributeChange(const Attrib::Collection* collection,unsigned int attribkey);
    virtual void OnEvent(EventID id);
    virtual void OnRender(eView* view,int reflection);
    virtual void OnFetch(float dT);
    virtual void OnLoaded(CarRenderInfo* info);
    virtual void GetRenderMatrix(bMatrix4* matrix);
private:
    bool TestVisibility(float distance);
    void Hide(bool b);
    void UpdateSteering(float dT,const RenderConn::Pkt_Car_Service& data);
    void UpdateParts(float dT,const RenderConn::Pkt_Car_Service& data);
    void AddRoadNoise(float speed,unsigned int tires,const RoadNoiseRecord& noise);
    // Shared expression body of the original record consumer. This descriptive
    // extraction is not an additional original author definition or class field.
    void AddRoadNoiseValues(float,unsigned int,float,float,float,float);
    void UpdateRoadNoise(float dT,float carspeed,const RenderConn::Pkt_Car_Service& data);
    void UpdateEngineAnimation(float dT,const RenderConn::Pkt_Car_Service& data);
    void UpdateBodyAnimation(float dT,const RenderConn::Pkt_Car_Service& data);
    void UpdateContrails(const RenderConn::Pkt_Car_Service& data,float dT);
    void UpdateTires(float dT,float carspeed,const RenderConn::Pkt_Car_Service& data);
    void UpdateEffects(const RenderConn::Pkt_Car_Service& data,float dT);
    void Update(const RenderConn::Pkt_Car_Service& data,float dT);
    void BuildRenderMatrix(float dT);
    void UpdateRenderMatrix(float dT);
    bool GetFlag(eFlag flag) { return (mFlags&flag)!=0; }
    void SetFlag(eFlag flag,bool on) { if(on) mFlags|=flag; else mFlags&=~static_cast<unsigned int>(flag); }
    TireState* mTireState[4];
    __declspec(align(16)) bVector4 mTirePositions[4];
    float mTireRadius[4],mPhysicsRadius[4];
    Attrib::Gen::ecar mAttributes;
    Attrib::Gen::pvehicle mPhysics;
    Attrib::Gen::tires mTirePhysics;
    __declspec(align(16)) bMatrix4 mTireMatrices[4];
    bMatrix4 mBrakeMatrices[4],mRenderMatrix;
    UMath::Vector2 mExtraBodyAngle;
    UMath::Vector3 mFlatTireAngle,mWheelHop,mRoadNoise;
    float mEnginePower,mAnimTime,mShiftPitchAngle,mEngineTorqueAngle,mEngineVibrationAngle,mEnginePitchAngle;
    float mPerfectLaunchTimer,mMaxWheelRenderDeltaAngle;
    PartState mPartState;
    unsigned int mLastRenderFrame,mLastVisibleFrame;
    float mDistanceToView,mFlashTime,mShifting,mSteering[2];
    PipeEffects mPipeEffects;
    EngineEffects mEngineEffects;
    int mUsage;
    unsigned int mFlags;
};

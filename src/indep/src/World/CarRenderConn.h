#pragma once
#include "VehicleRenderConn.h"
#include "../Render/RenderConn.h"
#include "../generated/attribsys/classes/pvehicle.h"
#include "../generated/attribsys/classes/tires.h"

#include "../Main/AEClient.h"
struct TireState;
struct RoadNoiseRecord;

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
    virtual void OnLoaded(CarRenderInfo* carrender_info);
    virtual void GetRenderMatrix(bMatrix4* matrix);
private:
    bool TestVisibility(float distance);
    void Hide(bool b);
    void UpdateSteering(float dT,const RenderConn::Pkt_Car_Service& data);
    void UpdateParts(float dT,const RenderConn::Pkt_Car_Service& data);
    void AddRoadNoise(float speed,unsigned int tires,const RoadNoiseRecord& noise);

    void AddRoadNoiseValues(float speed,unsigned int tires,float frequency,float amplitude,float minimum,float maximum);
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

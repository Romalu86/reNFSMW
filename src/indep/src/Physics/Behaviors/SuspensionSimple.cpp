#include "Chassis.h"
#include "../PhysicsObject.h"
#include "../../Sim/SimTypes.h"
#include "../../../bware/inc/bMath.hpp"
#include <cmath>
#include <new>
#include "../../physics/PhysicsInfo.hpp"
#include "../../Sim/Simulation.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/ICheater.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../Wheel.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simables/INISCarControl.h"
#include "../../generated/attribsys/classes/tires.h"
#include "../../generated/attribsys/classes/brakes.h"
#include "../../generated/attribsys/classes/transmission.h"
#include "../../physics/PhysicsTunings.h"
#include "../../Debug/Debugable.h"
#include "../../Misc/Table.hpp"
struct SuspensionParams; class IHumanAI; class ICheater; class IDynamicsEntity; class IDamageable;
#include "../../Main/AEClient.h"
// Original named members and native factory, contact and simulation chain.
class SuspensionSimple : public Chassis, public Sim::Collision::IListener, public IAttributeable, private Debugable {
public:
    class Tire : public Wheel {
public:
    float GetTraction() const; float GetRadius() const; float GetAngularVelocity() const; void SetAngularVelocity(float);
    float GetLoad() const; float GetCurrentSlip() const; float GetLateralSpeed() const;
    float GetSlipAngle() const;
    float GetToleratedSlip() const;
    Tire(float,int,const Attrib::Gen::tires*,const Attrib::Gen::brakes*);
    ~Tire();
    void BeginFrame(float,float,float); void UpdateFree(float); void Reset(); void MatchSpeed(float);
    void EndFrame(float);
    float UpdateLoaded(float,float,float,float,float,float);
private:
    float mRadius,mBrake,mEBrake,mAV,mLoad,mLateralForce,mLongitudeForce,mAppliedTorque,mTractionBoost,mSlip,mLateralSpeed;
    int mWheelIndex; float mRoadSpeed; const Attrib::Gen::tires* mSpecs; const Attrib::Gen::brakes* mBrakes;
    float mSlipAngle; int mAxleIndex; float mTraction; bool mBrakeLocked,mAllowSlip; float mLastTorque,mAngularAcc,mMaxSlip,mGripBoost;
public:
    void SetBrake(float brake);
public:
    void SetEBrake(float ebrake);
public:
    void SetTractionBoost(float boost);
public:
    void ScaleTractionBoost(float scale);
public:
    void Stop();
public:
    void AllowSlip(bool b);
public:
    void ApplyTorque(float torque);
public:
    float GetLongitudeForce() const;
    };
    SuspensionSimple(const BehaviorParams&,const SuspensionParams&); ~SuspensionSimple() ;
    static Behavior* Construct(const BehaviorParams&);
    void MatchSpeed(float) ;
    float GetWheelTraction(unsigned int) const ;
    float GetWheelAngularVelocity(int) const ;
    float GetWheelRadius(unsigned int) const ;
    float GetWheelSlip(unsigned int) const ;
    float GetToleratedSlip(unsigned int) const ;
    float GetWheelSkid(unsigned int) const ;
    float GetWheelLoad(unsigned int) const ;
    void SetWheelAngularVelocity(int,float) ;
    unsigned int GetNumWheels() const ;
    const UMath::Vector3& GetWheelPos(unsigned int) const ;
    const UMath::Vector3& GetWheelLocalPos(unsigned int) const ;
    UMath::Vector3 GetWheelCenterPos(unsigned int) const ;
    void ApplyVehicleEntryForces(bool,const UMath::Vector3&,bool) ;
    float GetWheelRoadHeight(unsigned int) const ;
    float GetCompression(unsigned int) const ;
    const UMath::Vector4& GetWheelRoadNormal(unsigned int) const ;
    bool IsWheelOnGround(unsigned int) const ;
    const SimSurface& GetWheelRoadSurface(unsigned int) const ;
    const UMath::Vector3& GetWheelVelocity(unsigned int) const ;
    int GetNumWheelsOnGround() const ;
    float GetWheelSteer(unsigned int) const ;
    float GetMaxSteering() const ;
    float GetWheelSlipAngle(unsigned int) const ;
    void OnTaskSimulate(float) ; void Reset() ;
    void OnCollision(const Sim::Collision::Info&) ;
    void OnAttributeChange(const Attrib::Collection*,unsigned int) ;
    void OnDebugDraw();
protected:
    void DoDriveForces(State&);
    void OnBehaviorChange(const UCrc32&) ;
    Tire& GetWheel(unsigned int); const Tire& GetWheel(unsigned int) const;
private:
    void CreateTires();
    void DoAerobatics(State&);
    void DoSteering(State&,UMath::Vector3&,UMath::Vector3&);
    void DoWallSteer(State&);
    void DoWheelForces(State&);
    BehaviorSpecsPtr<Attrib::Gen::brakes> mBrakeInfo;
    BehaviorSpecsPtr<Attrib::Gen::tires> mTireInfo;
    BehaviorSpecsPtr<Attrib::Gen::chassis> mSuspensionInfo;
    BehaviorSpecsPtr<Attrib::Gen::transmission> mDrivetrainInfo;
    IRigidBody* mRB; ICollisionBody* mRBComplex; IInput* mInput; ITransmission* mTrany; ICheater* mCheater;
    float mFrictionBoost,mDraft; bool mPowerSliding; float mWheelSteer[2]; float mYawControlMultiplier;
    unsigned int mNumWheelsOnGround; float mAgainstWall,mMaxSteering,mTimeInAir,mSleepTime; bool mDriftPhysics;
    Tire* mTires[4];
};


float SuspensionSimple::GetWheelTraction(unsigned int index) const
{
    return mTires[index]->GetTraction();
}


inline float SuspensionSimple::Tire::GetTraction() const
{
    return mTraction;
}


float SuspensionSimple::GetWheelAngularVelocity(int index) const
{
    return mTires[index]->GetAngularVelocity();
}


inline float SuspensionSimple::Tire::GetAngularVelocity() const
{
    return mAV;
}


float SuspensionSimple::GetWheelRadius(unsigned int index) const
{
    return mTires[index]->GetRadius();
}


inline float SuspensionSimple::Tire::GetRadius() const
{
    return mRadius;
}


float SuspensionSimple::GetWheelSlip(unsigned int index) const
{
    return mTires[index]->GetCurrentSlip();
}


inline float SuspensionSimple::Tire::GetCurrentSlip() const
{
    return mSlip;
}


float SuspensionSimple::GetToleratedSlip(unsigned int index) const
{
    return mTires[index]->GetToleratedSlip();
}


inline float SuspensionSimple::Tire::GetToleratedSlip() const
{
    return mMaxSlip;
}


float SuspensionSimple::GetWheelSkid(unsigned int index) const
{
    return mTires[index]->GetLateralSpeed();
}


inline float SuspensionSimple::Tire::GetLateralSpeed() const
{
    return mLateralSpeed;
}


float SuspensionSimple::GetWheelLoad(unsigned int index) const
{
    return mTires[index]->GetLoad();
}


inline float SuspensionSimple::Tire::GetLoad() const
{
    return mLoad;
}


float SuspensionSimple::GetWheelSlipAngle(unsigned int index) const
{
    return mTires[index]->GetSlipAngle();
}


inline float SuspensionSimple::Tire::GetSlipAngle() const
{
    return mSlipAngle;
}


const UMath::Vector3& SuspensionSimple::GetWheelPos(unsigned int index) const
{
    return mTires[index]->GetPosition();
}


const UMath::Vector3& SuspensionSimple::GetWheelLocalPos(unsigned int index) const
{
    return mTires[index]->GetLocalArm();
}


float SuspensionSimple::GetCompression(unsigned int index) const
{
    return mTires[index]->GetCompression();
}


const UMath::Vector4& SuspensionSimple::GetWheelRoadNormal(unsigned int index) const
{
    return mTires[index]->GetNormal();
}


const SimSurface& SuspensionSimple::GetWheelRoadSurface(unsigned int index) const
{
    return mTires[index]->GetSurface();
}


const UMath::Vector3& SuspensionSimple::GetWheelVelocity(unsigned int index) const
{
    return mTires[index]->GetVelocity();
}


bool SuspensionSimple::IsWheelOnGround(unsigned int i) const
{
    return mTires[i]->IsOnGround();
}


float SuspensionSimple::GetWheelRoadHeight(unsigned int index) const
{
    return mTires[index]->GetNormal().w;
}


unsigned int SuspensionSimple::GetNumWheels() const
{
    return 4;
}


int SuspensionSimple::GetNumWheelsOnGround() const
{
    return static_cast<int>(mNumWheelsOnGround);
}


void SuspensionSimple::ApplyVehicleEntryForces(bool,const UMath::Vector3&,bool)
{

}


void SuspensionSimple::SetWheelAngularVelocity(int index,float velocity)
{
    mTires[index]->SetAngularVelocity(velocity);
}


inline void SuspensionSimple::Tire::SetAngularVelocity(float velocity)
{
    mAV=velocity;
}


float SuspensionSimple::GetWheelSteer(unsigned int wheel) const
{
    return wheel<2?mWheelSteer[wheel]*0.15915493667125702f:0.0f;
}


float SuspensionSimple::GetMaxSteering() const
{
    return mMaxSteering*0.0027777778450399637f;
}


UMath::Vector3 SuspensionSimple::GetWheelCenterPos(unsigned int i) const
{
    UMath::Vector3 pos=mTires[i]->GetPosition();
    if(!mRBComplex) return pos;
    const float radius=GetWheelRadius(i);
    const UMath::Vector3& up=mRBComplex->GetUpVector();
    pos.x=radius*up.x+pos.x;
    pos.y=radius*up.y+pos.y;
    const float offsetZ=radius*up.z;
    pos.z=offsetZ+pos.z;
    return pos;
}


SuspensionSimple::Tire::Tire(float radius,int index,const Attrib::Gen::tires* specs,const Attrib::Gen::brakes* brakes)
: Wheel(1),mRadius(radius>0.100000001490116119384765625f?radius:0.100000001490116119384765625f),mBrake(0),mEBrake(0),mAV(0),mLoad(0),mLateralForce(0),mLongitudeForce(0),mAppliedTorque(0),mTractionBoost(1),mSlip(0),mLateralSpeed(0),mWheelIndex(index),mRoadSpeed(0),mSpecs(specs),mBrakes(brakes),mSlipAngle(0),mAxleIndex(index>>1),mBrakeLocked(false),mAllowSlip(false),mLastTorque(0),mAngularAcc(0),mMaxSlip(0.5f),mGripBoost(1)
{}


void SuspensionSimple::Tire::BeginFrame(float max_slip,float grip_scale,float traction_boost)
{
    mMaxSlip=max_slip;
    mAppliedTorque=0.0f;
    mForce=UMath::Vector3::kZero;
    mTractionBoost=traction_boost;
    mLateralForce=0.0f;
    mLongitudeForce=0.0f;
    mGripBoost=grip_scale;
    mAllowSlip=false;
}


extern float WheelMomentOfInertia;
void SuspensionSimple::Tire::UpdateFree(float dT)
{
    mTraction=0.0f;mLoad=0.0f;mSlip=0.0f;mSlipAngle=0.0f;
    mBrakeLocked=mEBrake>0.0f && mAxleIndex==1;
    if(mBrakeLocked)mAV=0.0f;
    else mAV=static_cast<float>(((mAppliedTorque)/WheelMomentOfInertia)*dT+mAV);
    mLateralForce=0.0f;mLongitudeForce=0.0f;mLastTorque=0.0f;mAngularAcc=0.0f;
}


void SuspensionSimple::Tire::SetBrake(float brake)
{mBrake=brake;}


void SuspensionSimple::Tire::SetEBrake(float ebrake)
{mEBrake=ebrake;}


void SuspensionSimple::Tire::SetTractionBoost(float boost)
{mTractionBoost=boost;}


void SuspensionSimple::Tire::ScaleTractionBoost(float scale)
{mTractionBoost=static_cast<float>(static_cast<long double>(scale)*mTractionBoost);}


void SuspensionSimple::Tire::Stop()
{mAV=0.0f;mSlip=0.0f;mRoadSpeed=0.0f;mSlipAngle=0.0f;}


void SuspensionSimple::Tire::AllowSlip(bool b)
{mAllowSlip=b;}


void SuspensionSimple::Tire::ApplyTorque(float torque)
{if(!mBrakeLocked)mAppliedTorque=static_cast<float>(static_cast<long double>(torque)+mAppliedTorque);}


float SuspensionSimple::Tire::GetLongitudeForce() const
{return mLongitudeForce;}


void SuspensionSimple::Tire::Reset()
{Wheel::Reset();mLoad=0.0f;mBrake=0.0f;mEBrake=0.0f;mAV=0.0f;mLateralForce=0.0f;mLongitudeForce=0.0f;mAppliedTorque=0.0f;mTractionBoost=1.0f;mSlip=0.0f;mLateralSpeed=0.0f;mRoadSpeed=0.0f;mTraction=1.0f;mBrakeLocked=false;mAllowSlip=false;mLastTorque=0.0f;mAngularAcc=0.0f;mMaxSlip=0.5f;}


void SuspensionSimple::Tire::MatchSpeed(float speed)
{const long double angularVelocity=static_cast<long double>(speed)/mRadius;mRoadSpeed=speed;mTraction=1.0f;mBrakeLocked=false;mSlip=0.0f;mAngularAcc=0.0f;mLastTorque=0.0f;mBrake=0.0f;mEBrake=0.0f;mAV=static_cast<float>(angularVelocity);}

namespace Sim { namespace Collision { void RemoveListener(IListener*); } }

// Complete original authored destructor; compiler deleting wrapper adds no source body.
SuspensionSimple::~SuspensionSimple()
{
    for(int i=0;i<4;++i) delete mTires[i];
    Sim::Collision::RemoveListener(this);
}

void SuspensionSimple::DoDriveForces(State& state)
{
    if(!mTrany) return;
    float drive_torque=mTrany->GetDriveTorque();
    if((drive_torque<0.0f?-drive_torque:drive_torque)<=0.0000009999999974752427f) return;
    float split=mDrivetrainInfo->TORQUE_SPLIT();
    float front_drive=split*drive_torque;
    bool is_staging=(state.flags&State::IS_STAGING)!=0;
    bool slip_tires=is_staging || (state.gear<=3 && state.gas_input>0.5f);
    float traction_boost=state.shift_boost*state.nos_boost;
    if(is_staging) traction_boost*=0.25f;
    if(front_drive!=0.0f) {
        for(unsigned int i=0;i<2;++i) {
            Tire* tire=mTires[i];
            if(tire->IsOnGround()) {
                tire->ApplyTorque(front_drive*0.5f);
                tire->AllowSlip(slip_tires);
                tire->ScaleTractionBoost(traction_boost);
            }
        }
    }
    float rear_drive=(1.0f-split)*drive_torque;
    if(rear_drive!=0.0f) {
        for(unsigned int i=2;i<4;++i) {
            Tire* tire=mTires[i];
            if(tire->IsOnGround()) {
                tire->ApplyTorque(rear_drive*0.5f);
                tire->AllowSlip(slip_tires);
                tire->ScaleTractionBoost(traction_boost);
            }
        }
    }
}

void SuspensionSimple::CreateTires()
{
    static_assert(sizeof(Wheel)==0xC4,"PC Wheel geometry");
    static_assert(sizeof(Tire)==0x120,"PC SuspensionSimple Tire geometry");
    for(int i=0;i<4;++i)
    {
        delete mTires[i];
        const float diameter=Physics::Info::WheelDiameter(mTireInfo,i<2);
        void* currentMemory=Wheel::operator new(sizeof(Tire));
        Tire* createdTire=0;
        if(currentMemory)
        {
            try
            {
                createdTire=::new(currentMemory) Tire(static_cast<float>(static_cast<long double>(diameter)*0.5f),i,&mTireInfo,&mBrakeInfo);
            }
            catch(...)
            {
                Wheel::operator delete(currentMemory,sizeof(Tire));
                throw;
            }
        }
        mTires[i]=createdTire;
    }
    const UMath::Vector3 dimension=GetOwner()->GetRigidBody()->GetDimension();
    const long double frontSection=static_cast<long double>(mTireInfo.SECTION_WIDTH().At(0))*0.0010000000474974513f;
    const float wheelbase=mSuspensionInfo.WHEEL_BASE();
    const float axle_width_f=static_cast<float>(static_cast<long double>(mSuspensionInfo.TRACK_WIDTH().At(0))-frontSection);
    const long double axle_width_r=static_cast<long double>(mSuspensionInfo.TRACK_WIDTH().At(1))-static_cast<long double>(mTireInfo.SECTION_WIDTH().At(1))*0.0010000000474974513f;
    const float front_axle=mSuspensionInfo.FRONT_AXLE();
    UMath::Vector3 fl;fl.x=static_cast<float>(static_cast<long double>(axle_width_f)*-0.5f);fl.y=-dimension.y;fl.z=front_axle;
    mTires[0]->SetLocalArm(fl);
    UMath::Vector3 fr;fr.x=static_cast<float>(static_cast<long double>(axle_width_f)*0.5f);fr.y=-dimension.y;fr.z=front_axle;
    mTires[1]->SetLocalArm(fr);
    const long double rearAxle=static_cast<long double>(front_axle)-wheelbase;
    UMath::Vector3 rl;rl.x=static_cast<float>(axle_width_r*-0.5f);rl.y=-dimension.y;rl.z=static_cast<float>(rearAxle);
    mTires[2]->SetLocalArm(rl);
    UMath::Vector3 rr;rr.x=static_cast<float>(axle_width_r*0.5f);rr.y=-dimension.y;rr.z=static_cast<float>(rearAxle);
    mTires[3]->SetLocalArm(rr);
}

SuspensionSimple::SuspensionSimple(const BehaviorParams& bp,const SuspensionParams& sp )
    : Chassis(bp),Sim::Collision::IListener(),IAttributeable(),Debugable(),
      mBrakeInfo(GetOwner(),0),mTireInfo(GetOwner(),0),
      mSuspensionInfo(GetOwner(),0),mDrivetrainInfo(GetOwner(),0),
      mRB(0),mRBComplex(0),mInput(0),
      mFrictionBoost(1.0f),mDraft(1.0f),mPowerSliding(false),
      mYawControlMultiplier(1.0f),mNumWheelsOnGround(0),mAgainstWall(0.0f),
      mMaxSteering(45.0f),mTimeInAir(0.0f),mSleepTime(0.0f),mDriftPhysics(false)
{
    EnableProfile("SuspensionSimple");
    mWheelSteer[1]=0.0f;mWheelSteer[0]=0.0f;
    GetOwner()->PcQueryInterface(&mRB);
    GetOwner()->PcQueryInterface(&mRBComplex);
    GetOwner()->PcQueryInterface(&mInput);
    GetOwner()->PcQueryInterface(&mTrany);
    GetOwner()->PcQueryInterface(&mCheater);
    Sim::Collision::AddListener(this,GetOwner(),"SuspensionSimple");
    mTires[0]=0;mTires[1]=0;mTires[2]=0;mTires[3]=0;
    CreateTires();
}

// Native006900E0 has only inherited SimSurface/Attrib destruction.
SuspensionSimple::Tire::~Tire() {}

// Complete standalone native callbacks00690040,006900F0,006904C0.
void SuspensionSimple::Tire::EndFrame(float dT ) {}
void SuspensionSimple::OnAttributeChange(const Attrib::Collection* collection ,unsigned int key ) {}
void SuspensionSimple::OnDebugDraw() {}

// Native0069F900..0069F9B2.
void SuspensionSimple::OnBehaviorChange(const UCrc32& mechanic)
{
    Chassis::OnBehaviorChange(mechanic);
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
        GetOwner()->PcQueryInterface<IInput>(&mInput);
    else if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<ICollisionBody>(&mRBComplex);
        GetOwner()->PcQueryInterface<IRigidBody>(&mRB);
    }
    else if(mechanic.GetValue()==BEHAVIOR_MECHANIC_ENGINE.GetHash32())
        GetOwner()->PcQueryInterface<ITransmission>(&mTrany);
    else if(mechanic.GetValue()==BEHAVIOR_MECHANIC_AI.GetHash32())
        mCheater=GetOwner()->PcQueryInterface<ICheater>();
}

// Native00690100..00690230; receiver is the ISuspension subobject.
void SuspensionSimple::MatchSpeed(float speed)
{
    for(unsigned int i=0;i<4;++i)mTires[i]->MatchSpeed(speed);
}

// Native009377FC is zero-filled byte storage, written only by Reset in retail.
// Original variable spelling remains unconfirmed and is recorded separately.
bool simpleSuspensionResetFlag=false;

// Native006902F0..006903BB.
void SuspensionSimple::Reset()
{
    IRigidBody& rigidBody=*GetOwner()->GetRigidBody();
    unsigned int numonground=0;
    for(unsigned int i=0;i<4;++i)
    {
        Tire& wheel=*mTires[i];
        wheel.Reset();
        if(wheel.InitPosition(rigidBody,wheel.GetRadius()))
        {
            float newCompression = GetRideHeight(i) + wheel.GetNormal().w;
            if (newCompression <= 1.0e-6f)
                newCompression = 0.0f;
            wheel.SetCompression(newCompression > 0.0f ? newCompression : 0.0f);
            if(newCompression>0.0f)++numonground;
        }
    }
    mNumWheelsOnGround=numonground;
    mAgainstWall=0.0f;
    mTimeInAir=0.0f;
    mSleepTime=0.0f;
    simpleSuspensionResetFlag=true;
}

// Native0069F9C0..0069FB1B; receiver is the IListener subobject.
void SuspensionSimple::OnCollision(const Sim::Collision::Info& cinfo)
{
    if(cinfo.type!=Sim::Collision::Info::WORLD)return;
    const float normalY=cinfo.normal.y<0.0f?-(cinfo.normal.y):cinfo.normal.y;
    if(!(normalY<0.10000000149011612f)||mAgainstWall!=0.0f||!mRBComplex)return;
    if(!(PcMagnitudeUMathVector3(cinfo.closingVel)<7.5f))return;
    const UMath::Vector3& forward=mRBComplex->GetForwardVector();
    const UMath::Vector3& vRight=mRBComplex->GetRightVector();
    if(!(PcDotUMathVector3(cinfo.normal,forward)<=0.0f))return;
    UMath::Vector3 rpos;
    PcSubtractUMathVector3(cinfo.position,mRB->GetPosition(),rpos);
    const float positionAlongForward=static_cast<float>(((rpos.z)*forward.z+
        (rpos.y)*forward.y)+(rpos.x)*forward.x);
    const UMath::Vector3 dimension = mRB->GetDimension();
    if(!((dimension.z)*0.75f<positionAlongForward))return;
    const float side=PcDotUMathVector3(cinfo.normal,vRight);
    mAgainstWall=static_cast<float>((side>0.0f?1.0f:-1.0f)-side);
}

// Native006903C0..006904B7.
void SuspensionSimple::DoWallSteer(State& state)
{
    const float wall=mAgainstWall;
    if(wall==0.0f||GetNumWheelsOnGround()<=2||!(state.gas_input>0.0f))return;
    const float dW=static_cast<float>(state.steer_input)*state.gas_input*0.125f;
    if(static_cast<float>(wall)*dW<0.0f)return;
    const float absoluteWall=wall<0.0f?-static_cast<float>(wall):wall;
    UMath::Vector3 chg={0.0f,static_cast<float>(absoluteWall*dW),0.0f};
    PcRotateVector3ByMatrix4(chg,state.matrix,chg);
    chg.x=static_cast<float>(static_cast<float>(chg.x)+state.angular_vel.x);
    chg.y=static_cast<float>(static_cast<float>(chg.y)+state.angular_vel.y);
    chg.z=static_cast<float>(static_cast<float>(chg.z)+state.angular_vel.z);
    mRB->SetAngularVelocity(chg);
}

// Native0069FB20..0069FBFD.
#pragma optimize("s", on)
#pragma auto_inline(off)
void SuspensionSimple::DoSteering(State& state,UMath::Vector3& right,UMath::Vector3& left)
{
    float braking=state.ebrake_input>state.brake_input?state.ebrake_input:state.brake_input;
    const float offThrottle=static_cast<float>(1.0f-state.gas_input);
    if(!(braking>offThrottle))braking=offThrottle;
    const float maximum=braking*15.0f+45.0f;
    mMaxSteering=static_cast<float>(maximum);
    float steer_input=maximum*state.steer_input;
    if(state.driver_style!=1)steer_input*=mTireInfo.STEERING();
    UMath::Vector4 r4,l4;
    ComputeAckerman(static_cast<float>(steer_input*0.0027777778450399637f),state,&l4,&r4);
    { const UMath::Vector3 value = {r4.x,r4.y,r4.z}; right = value; }
    { const UMath::Vector3 value = {l4.x,l4.y,l4.z}; left = value; }
    mWheelSteer[0]=l4.w;
    mWheelSteer[1]=r4.w;
    DoWallSteer(state);
}
#pragma auto_inline(on)
#pragma optimize("", on)

// Original own DoAerobatics scope014D18BC; full PC inline006B2B2F..006B2B3B.
// Only the existing Chassis operation is present; no separate wrapper credit.
void SuspensionSimple::DoAerobatics(State& state)
{
    DoJumpStabilizer(state);
}

// Native006B2870..006B2BF7.
void SuspensionSimple::OnTaskSimulate(float dT)
{
    if(!mInput||!mRBComplex||!mRB||!mRBComplex->IsModeling())return;
    const float extra_ride=mNumWheelsOnGround>=2?2.0f:(mNumWheelsOnGround==0?-10.0f:0.0f);
    SetCOG(0.0f,extra_ride);
    State state;
    ComputeState(dT,state);
    if(mSleepTime>3.0f&&DoSleep(state)==SS_ALL)return;
    const float max_slip=ComputeMaxSlip(state);
    const float grip_scale=ComputeLateralGripScale(state);
    const float traction_scale=ComputeTractionScale(state);
    for(unsigned int i=0;i<4;++i)mTires[i]->BeginFrame(max_slip,grip_scale,traction_scale);
    const float yaw=static_cast<float>((mRB->GetAngularVelocity().y)*0.25f);
    const float oversteer=(GetVehicle()->GetSlipAngle())-
        (yaw)*0.15915493667125702f;
    const float oversteerangle=static_cast<float>(oversteer<0.0f?-oversteer:oversteer);
    const float steerGrip=PcClampedRangeFraction(oversteerangle,0.0f,0.0972222238779068f);
    float grip_factor=(PcClampedRangeFraction(state.speed,0.0f,20.0f))*steerGrip*0.15000000596046448f;
    if(state.driverClass==DRIVER_REMOTE)grip_factor=0.0f;
    grip_factor+=1.0f;
    mTires[2]->SetTractionBoost(static_cast<float>(grip_factor));
    mTires[3]->SetTractionBoost(static_cast<float>(grip_factor));
    float drag_pct=1.0f,aero_pct=1.0f;
    if(mCheater)
    {
        const float cheat=mCheater->GetCatchupCheat();
        drag_pct=static_cast<float>(1.0f-cheat);
        aero_pct=static_cast<float>(cheat*0.5f+1.0f);
    }
    if(state.driver_style==1)aero_pct=aero_pct>1.5f?aero_pct:1.5f;
    DoAerodynamics(state,drag_pct,aero_pct,mTires[0]->GetLocalArm().z,mTires[2]->GetLocalArm().z,0);
    DoDriveForces(state);
    DoWheelForces(state);
    for(unsigned int i=0;i<4;++i)mTires[i]->UpdateTime(dT);
    mAgainstWall=0.0f;
    if(GetNumWheelsOnGround()!=0)mTimeInAir=0.0f;
    else mTimeInAir=static_cast<float>((dT)+mTimeInAir);
    if(!(state.flags&State::IS_DESTROYED))DoAerobatics(state);
    if(DoSleep(state)==SS_ALL)
    {
        for(unsigned int i=0;i<4;++i)mTires[i]->Stop();
        mSleepTime=static_cast<float>((dT)+mSleepTime);
    }
    else mSleepTime=0.0f;
}

void bBreak();

// Native006B6B50..006B6BE6; original trivial sp copy is dead in the PC.
Behavior* SuspensionSimple::Construct(const BehaviorParams& params)
{
    const Sim::Param* p = &params.fparams;
    const UCrc32 type = SuspensionParams::TypeName();
    if (p->GetName() != UCrc32(0xA6B47FACu))
        p = 0;
    else if (p->GetType() != type) {
        bBreak();
        p = 0;
    }
    const SuspensionParams sp=*static_cast<const SuspensionParams*>(p->GetData());
    return new SuspensionSimple(params,sp);
}

// Original prototype; native CRT00888630 storage00938204.
Behavior::Prototype __SuspensionSimple(UCrc32("SuspensionSimple"),&SuspensionSimple::Construct);

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(SuspensionSimple)==0x13C,"PC SuspensionSimple allocation geometry");
#endif

extern "C" float rsqrt(float);
float VU0_Atan2(float opposite,float adjacent);

// Native0069F020..0069F6BA has six float arguments and RET18. The PS2 own
// definition has five; steerDragScale names the observed PC-only sixth value.
float SuspensionSimple::Tire::UpdateLoaded(float lat_vel,float fwd_vel,float body_speed,float load,float dT,float steerDragScale)
{
    if(mLoad<=0.0f&&!mBrakeLocked)mAV=static_cast<float>((fwd_vel)/mRadius);
    const float foward_acc=static_cast<float>(((fwd_vel)-mRoadSpeed)/dT);
    mRoadSpeed=fwd_vel;
    mLateralSpeed=lat_vel;
    mLoad=load>0.0f?load:0.0f;
    mTraction=1.0f;
    mBrakeLocked=mEBrake>0.0f&&mAxleIndex==1;
    const bool braking=(mEBrake)+mBrake>0.0f;
    const float absoluteForward=fwd_vel<0.0f?-fwd_vel:fwd_vel;
    if(braking)
    {
        float total_brake;
        if(absoluteForward<1.0f)
        {
            const float inverseRadius=-1.0f/mRadius;
            const float ebt=inverseRadius*mEBrake*fwd_vel*load;
            const float bt=inverseRadius*mBrake*fwd_vel*load;
            total_brake=ebt+bt;
        }
        else
        {
            const volatile float torqueScale=1.3558000326156616f;
            const float bt=(mBrakes->BRAKES().At(mAxleIndex))*torqueScale*mBrake*10.0f;
            const float ebt=(mBrakes->EBRAKE())*torqueScale*mEBrake*10.0f;
            total_brake=bt+ebt;
            if(mAV>0.0f)total_brake=-total_brake;
        }
        mAppliedTorque=static_cast<float>(total_brake+mAppliedTorque);
    }
    mSlipAngle=VU0_Atan2(lat_vel,absoluteForward);
    if(mBrakeLocked||mAllowSlip)mSlip=static_cast<float>((mAV)*mRadius-fwd_vel);
    else mSlip=0.0f;
    bool is_slipping=false;
    float slip_ratio=1.0f;
    const float absoluteSlip=mSlip<0.0f?-(mSlip):mSlip;
    if(mAllowSlip&&absoluteSlip>mMaxSlip)
    {
        is_slipping=true;
        slip_ratio=static_cast<float>((mMaxSlip)/absoluteSlip);
        mTraction=static_cast<float>((slip_ratio)*mTraction);
    }
    const float slipMagnitude=rsqrt(static_cast<float>((mSlip)*mSlip+
        (lat_vel)*lat_vel));
    const float absoluteAngle=mSlipAngle<0.0f?-mSlipAngle:mSlipAngle;
    float lateralForce=(PcClampedRangeFraction(absoluteAngle,0.0f,0.03333333507180214f))*
        mSpecs->GRIP_SCALE().At(mAxleIndex)*mGripBoost*mTractionBoost*mLoad*1.5399999618530273f;
    mLateralForce=static_cast<float>(lateralForce);
    if(mSlipAngle>0.0f)mLateralForce=static_cast<float>(-lateralForce);
    if(mBrakeLocked&&slipMagnitude>1.0f)
    {
        const float dynamicfriction=mSpecs->DYNAMIC_GRIP().At(mAxleIndex);
        mLongitudeForce=static_cast<float>(((dynamicfriction)*mTractionBoost*mSlip*mLoad)/
            ((slipMagnitude)*1.5f));
        mLateralForce=static_cast<float>(((mTractionBoost)/slipMagnitude)*dynamicfriction*
            lat_vel*mLoad*-1.5f);
    }
    else
    {
        const float torqueForce=(mAppliedTorque)/mRadius;
        if(is_slipping)
        {
            const float groundfriction=(PcClampedRangeFraction(body_speed,
                13.410900115966797f,22.351499557495117f))*0.1499999761581421f+0.8500000238418579f;
            const float force=static_cast<float>(groundfriction*mSpecs->DYNAMIC_GRIP().At(mAxleIndex)*mTractionBoost/
                slipMagnitude*mLoad*mSlip);
            mLongitudeForce=PcLimitScalarBySameSign(force,static_cast<float>(torqueForce));
        }
        else mLongitudeForce=static_cast<float>(torqueForce);
    }
    if(mAllowSlip&&!is_slipping&&!mBrakeLocked)
    {
        const float acc_diff=((mAngularAcc)*mRadius-foward_acc)/mRadius;
        mLongitudeForce=static_cast<float>(acc_diff*10.0f+mLongitudeForce);
    }
    const float total_force_sq=static_cast<float>((mLongitudeForce)*mLongitudeForce+
        (mLateralForce)*mLateralForce);
    const float forceLimit=((mBrake)*2.5f+1.0f)*mSpecs->STATIC_GRIP().At(mAxleIndex)*
        mTractionBoost*mLoad;
    const float max_force=static_cast<float>(forceLimit);
    if(forceLimit*max_force<total_force_sq&&total_force_sq>0.0000009999999974752427f)
    {
        const float ratio=(max_force)/rsqrt(total_force_sq);
        mTraction=static_cast<float>(ratio*mTraction);
        mLateralForce=static_cast<float>(ratio*mLateralForce);
        mLongitudeForce=static_cast<float>(ratio*mLongitudeForce);
        slip_ratio=static_cast<float>(ratio*ratio*slip_ratio);
    }
    if(absoluteForward>1.0f)
        mLongitudeForce=static_cast<float>((mLongitudeForce)-
            (std::sin((mSlipAngle)*6.2831854820251465f)/mSpecs->GRIP_SCALE().At(mAxleIndex))*
            mLateralForce*steerDragScale);
    else
    {
        const float lateral=lat_vel<0.0f?-(lat_vel):lat_vel;
        mLateralForce=static_cast<float>((lateral<1.0f?lateral:1.0f)*mLateralForce);
    }
    if(!braking&&static_cast<unsigned int>(mWheelIndex)>1)
    {
        mLongitudeForce=static_cast<float>((mSurface.DRIVE_GRIP())*mLongitudeForce);
        mLateralForce=static_cast<float>((mSurface.LATERAL_GRIP())*mLateralForce);
    }
    if(mBrakeLocked)
    {
        mAngularAcc=0.0f;
        mAV=0.0f;
    }
    else if(mAllowSlip&&slip_ratio<1.0f)
    {
        const float torque=(mAppliedTorque)-(mLongitudeForce)*mRadius;
        const float averagedTorque=(torque+mLastTorque)*0.5f;
        mLastTorque=static_cast<float>(averagedTorque);
        const float effective_torque=averagedTorque-(mSurface.ROLLING_RESISTANCE())*mAV*1.5f;
        float acceleration=effective_torque*0.10000000149011612f-
            ((slip_ratio)*mSlip)/((dT)*mRadius);
        mAngularAcc=static_cast<float>(acceleration);
        acceleration=((foward_acc)/mRadius-acceleration)*slip_ratio+acceleration;
        mAngularAcc=static_cast<float>(acceleration);
        mAV=static_cast<float>(acceleration*dT+mAV);
    }
    else mAV=static_cast<float>((mRoadSpeed)/mRadius);
    return mLateralForce;
}

namespace VehicleSystem { extern float ENABLE_ROLL_STOPS_THRESHOLD; }

// Native006AC480..006AD192. Complete four-wheel contact and rigid-body pass.
#pragma inline_depth(0)
void SuspensionSimple::DoWheelForces(State& state)
{
    const float dT=state.time;
    UMath::Vector3 steerR=UMath::Vector3::kZero,steerL=UMath::Vector3::kZero;
    DoSteering(state,steerR,steerL);
    mTires[2]->SetEBrake(state.ebrake_input);
    mTires[3]->SetEBrake(state.ebrake_input);
    mTires[0]->SetBrake(state.brake_input);
    mTires[1]->SetBrake(state.brake_input);
    for(unsigned int i=2;i<4;++i)
    {
        // Both retained native branches perform the same brake store.
        if(state.gas_input>0.800000011920929f&&state.brake_input>0.5f&&
            (state.local_vel.z)*2.236989974975586f<10.0f)
            mTires[i]->SetBrake(state.brake_input);
        else mTires[i]->SetBrake(state.brake_input);
    }
    float steerDragScale=0.5f;
    if(state.driverClass==DRIVER_RACER&&state.driver_style!=1)
    {
        const float cheat=mCheater?mCheater->GetCatchupCheat():0.0f;
        steerDragScale=static_cast<float>(cheat*0.26999998092651367f+0.23000000417232513f);
    }
    const float mass=state.mass;
    unsigned int wheelsOnGround=0;
    float maxDelta=0.0f;
    float shock_specs[2],spring_specs[2],travel_specs[2],rideheight_specs[2];
    float shock_ext_specs[2],shock_valving[2],shock_digression[2],progression[2];
    for(unsigned int i=0;i<2;++i)
    {
        progression[i]=mSuspensionInfo.SPRING_PROGRESSION().At(i);
        shock_specs[i]=static_cast<float>((mSuspensionInfo.SHOCK_STIFFNESS().At(i))*175.12680053710938f);
        shock_ext_specs[i]=static_cast<float>((mSuspensionInfo.SHOCK_EXT_STIFFNESS().At(i))*175.12680053710938f);
        shock_valving[i]=static_cast<float>((mSuspensionInfo.SHOCK_VALVING().At(i))*0.02539999969303608f);
        shock_digression[i]=static_cast<float>(1.0f-mSuspensionInfo.SHOCK_DIGRESSION().At(i));
        spring_specs[i]=static_cast<float>((mSuspensionInfo.SPRING_STIFFNESS().At(i))*175.12680053710938f);
        travel_specs[i]=static_cast<float>((mSuspensionInfo.TRAVEL().At(i))*0.02539999969303608f);
        rideheight_specs[i]=static_cast<float>((mSuspensionInfo.RIDE_HEIGHT().At(i))*0.02539999969303608f);
    }
    const float frontSway=(mSuspensionInfo.SWAYBAR_STIFFNESS().At(0))*175.12680053710938f;
    const float rearSway=(mSuspensionInfo.SWAYBAR_STIFFNESS().At(1))*175.12680053710938f;
    float sway_stiffness[4];
    const float frontDifference=((mTires[0]->GetCompression())-mTires[1]->GetCompression())*frontSway;
    sway_stiffness[0]=static_cast<float>(frontDifference);
    sway_stiffness[1]=static_cast<float>(-frontDifference);
    sway_stiffness[2]=static_cast<float>(((mTires[2]->GetCompression())-mTires[3]->GetCompression())*rearSway);
    sway_stiffness[3]=-sway_stiffness[2];
    UMath::Vector4 steering_normals[4]={
        {steerL.x,steerL.y,steerL.z,1.0f},{steerR.x,steerR.y,steerR.z,1.0f},
        {state.matrix.v2.x,state.matrix.v2.y,state.matrix.v2.z,1.0f},
        {state.matrix.v2.x,state.matrix.v2.y,state.matrix.v2.z,1.0f}
    };
    bool resolve=false;
    for(unsigned int i=0;i<4;++i)
    {
        const unsigned int axle=i>>1;
        Tire& wheel=*mTires[i];
        wheel.UpdatePosition(state.angular_vel,state.linear_vel,state.matrix,state.world_cog,state.time,
            wheel.GetRadius(),true,state.collider,static_cast<float>((state.dimension.y)*2.0f));
        const UMath::Vector4& groundNormal=wheel.GetNormal();
        const UMath::Vector4& forwardNormal=steering_normals[i];
        UMath::Vector3 lateralNormal={
            static_cast<float>((forwardNormal.z)*groundNormal.y-(forwardNormal.y)*groundNormal.z),
            static_cast<float>((forwardNormal.x)*groundNormal.z-(groundNormal.x)*forwardNormal.z),
            static_cast<float>((groundNormal.x)*forwardNormal.y-(forwardNormal.x)*groundNormal.y)
        };
        PcNormalizeUMathVector3Threshold(lateralNormal,lateralNormal);
        const float penetration=groundNormal.w;
        const float alignment=((groundNormal.x)*state.matrix.v1.x+
            (state.matrix.v1.z)*groundNormal.z)+(groundNormal.y)*state.matrix.v1.y;
        const float alignmentSpill=static_cast<float>(alignment);
        const float upness=alignment<1.0f?(0.0f>alignmentSpill?0.0f:alignmentSpill):1.0f;
        float compression=(upness)*rideheight_specs[axle]+penetration;
        const float max_compression=travel_specs[axle];
        if(wheel.GetCompression()==0.0f)
        {
            const float delta=compression-max_compression;
            maxDelta=maxDelta>delta?maxDelta:static_cast<float>(delta);
        }
        if(!(compression>0.0f))compression=0.0f;
        float newCompression=static_cast<float>(compression);
        if(compression>max_compression)
        {
            const float delta=compression-max_compression;
            maxDelta=maxDelta>delta?maxDelta:static_cast<float>(delta);
            newCompression=max_compression;
        }
        if(newCompression>0.0000009999999974752427f&&upness>VehicleSystem::ENABLE_ROLL_STOPS_THRESHOLD)
        {
            ++wheelsOnGround;
            const float inverseTime=static_cast<float>(1.0f/dT);
            float rise=((newCompression)-wheel.GetCompression())*inverseTime;
            const float riseSpill=static_cast<float>(rise);
            if(shock_valving[axle]>0.0000009999999974752427f&&shock_digression[axle]<1.0f)
            {
                const float absoluteRise=rise<0.0f?-rise:rise;
                const float absoluteRiseSpill=static_cast<float>(absoluteRise);
                if(absoluteRise>shock_valving[axle])
                {
                    rise=std::pow((absoluteRiseSpill)/shock_valving[axle],
                        shock_digression[axle])*shock_valving[axle];
                    if(!(riseSpill>0.0f))rise=-rise;
                }
            }
            const float spring=static_cast<float>(((newCompression)*progression[axle]+1.0f)*
                spring_specs[axle]*newCompression);
            float damp=rise*(rise>0.0f?shock_specs[axle]:shock_ext_specs[axle]);
            if(damp>(mass)*mSuspensionInfo.SHOCK_BLOWOUT()*9.8100004196167f)damp=0.0f;
            const float springTotal=damp+sway_stiffness[i]+spring;
            const float springForce=springTotal>0.0f?static_cast<float>(springTotal):0.0f;
            const UMath::Vector3& wp=wheel.GetVelocity();
            const float lateralVelocity=static_cast<float>(((lateralNormal.z)*wp.z+
                (lateralNormal.y)*wp.y)+(lateralNormal.x)*wp.x);
            const float traction_force=wheel.UpdateLoaded(lateralVelocity,state.local_vel.z,state.local_vel.z,
                springForce,state.time,steerDragScale);
            float lateralLimit=((inverseTime)*lateralVelocity)*((mass)*0.25f);
            if(lateralLimit<0.0f)lateralLimit=-lateralLimit;
            const float lowerLimit=static_cast<float>(-lateralLimit);
            float lateral=traction_force<lateralLimit?(traction_force):lateralLimit;
            if(lowerLimit>lateral)lateral=lowerLimit;
            const UMath::Vector3 lateralForce={
                static_cast<float>((lateralNormal.x)*lateral),
                static_cast<float>((lateralNormal.y)*lateral),
                static_cast<float>((lateralNormal.z)*lateral)
            };
            UMath::Vector3 driveForce={
                static_cast<float>((lateralNormal.y)*groundNormal.z-(lateralNormal.z)*groundNormal.y),
                static_cast<float>((lateralNormal.z)*groundNormal.x-(lateralNormal.x)*groundNormal.z),
                static_cast<float>((lateralNormal.x)*groundNormal.y-(lateralNormal.y)*groundNormal.x)
            };
            PcNormalizeUMathVector3Threshold(driveForce,driveForce);
            const float longitudeForce=wheel.GetLongitudeForce();
            const float driveX=(driveForce.x)*longitudeForce;
            driveForce.y=static_cast<float>((driveForce.y)*longitudeForce);
            driveForce.z=static_cast<float>((driveForce.z)*longitudeForce);
            const UMath::Vector3 verticalForce={
                static_cast<float>((springForce)*state.matrix.v1.x),
                static_cast<float>((springForce)*state.matrix.v1.y),
                static_cast<float>((springForce)*state.matrix.v1.z)
            };
            const float horizontalZ=static_cast<float>((driveForce.z)+lateralForce.z);
            const UMath::Vector3 force={
                static_cast<float>((driveX+lateralForce.x)+verticalForce.x),
                static_cast<float>(((driveForce.y)+lateralForce.y)+verticalForce.y),
                static_cast<float>((horizontalZ)+verticalForce.z)
            };
            wheel.SetForce(force);
            resolve=true;
        }
        else
        {
            wheel.SetForce(UMath::Vector3::kZero);
            wheel.UpdateFree(dT);
        }
        if(newCompression==0.0f)wheel.IncAirTime(dT);
        else wheel.SetAirTime(0.0f);
        wheel.SetCompression(newCompression);
    }
    if(resolve)
    {
        UMath::Vector3 total_torque=UMath::Vector3::kZero,total_force=UMath::Vector3::kZero;
        for(unsigned int i=0;i<4;++i)
        {
            Tire& wheel=*mTires[i];
            const UMath::Vector3& arm=wheel.GetLocalArm();
            const float localY=static_cast<float>(((arm.y)+wheel.GetCompression())-rideheight_specs[i>>1]);
            UMath::Vector3 p;
            p.x=static_cast<float>((((localY)*state.matrix.v1.x+(arm.x)*state.matrix.v0.x)+
                (arm.z)*state.matrix.v2.x)+state.matrix.v3.x);
            p.y=static_cast<float>((((localY)*state.matrix.v1.y+(arm.x)*state.matrix.v0.y)+
                (arm.z)*state.matrix.v2.y)+state.matrix.v3.y);
            p.z=static_cast<float>((((arm.z)*state.matrix.v2.z+(arm.x)*state.matrix.v0.z)+
                (localY)*state.matrix.v1.z)+state.matrix.v3.z);
            wheel.SetPosition(p);
            const float rZSpill=static_cast<float>((p.z)-state.world_cog.z);
            const float rX=static_cast<float>(((p.x)-state.world_cog.x)-state.matrix.v3.x);
            const float rY=((p.y)-state.world_cog.y)-state.matrix.v3.y;
            const float rZ=(rZSpill)-state.matrix.v3.z;
            const UMath::Vector3& force=wheel.GetForce();
            const UMath::Vector3 torque={
                static_cast<float>(rY*force.z-rZ*force.y),
                static_cast<float>(rZ*force.x-(rX)*force.z),
                static_cast<float>((rX)*force.y-rY*force.x)
            };
            total_force.x=static_cast<float>((total_force.x)+force.x);
            total_force.y=static_cast<float>((total_force.y)+force.y);
            total_force.z=static_cast<float>((total_force.z)+force.z);
            total_torque.x=static_cast<float>((torque.x)+total_torque.x);
            total_torque.y=static_cast<float>((torque.y)+total_torque.y);
            total_torque.z=static_cast<float>((torque.z)+total_torque.z);
        }
        const float yaw=((total_torque.z)*state.matrix.v1.z+
            (total_torque.y)*state.matrix.v1.y)+(total_torque.x)*state.matrix.v1.x;
        const float counter_yaw=yaw*mTireInfo.YAW_SPEED()-yaw;
        total_torque.x=static_cast<float>(counter_yaw*state.matrix.v1.x+total_torque.x);
        total_torque.y=static_cast<float>(counter_yaw*state.matrix.v1.y+total_torque.y);
        total_torque.z=static_cast<float>(counter_yaw*state.matrix.v1.z+total_torque.z);
        mRB->Resolve(total_force,total_torque);
    }
    if(maxDelta>0.0f)
    {
        for(unsigned int i=0;i<4;++i)
            mTires[i]->SetY(static_cast<float>((maxDelta)+mTires[i]->GetPosition().y));
        mRB->ModifyYPos(maxDelta);
    }
    if(wheelsOnGround&&!mNumWheelsOnGround)
    {
        state.local_angular_vel.y=static_cast<float>((state.local_angular_vel.y)*0.5f);
        const UMath::Vector3& angular=state.local_angular_vel;
        state.angular_vel.x=static_cast<float>(((angular.z)*state.matrix.v2.x+
            (angular.y)*state.matrix.v1.x)+(angular.x)*state.matrix.v0.x);
        state.angular_vel.y=static_cast<float>(((angular.z)*state.matrix.v2.y+
            (angular.y)*state.matrix.v1.y)+(angular.x)*state.matrix.v0.y);
        state.angular_vel.z=static_cast<float>(((angular.z)*state.matrix.v2.z+
            (angular.y)*state.matrix.v1.z)+(angular.x)*state.matrix.v0.z);
        mRB->SetAngularVelocity(state.angular_vel);
    }
    mNumWheelsOnGround=wheelsOnGround;
}
#pragma inline_depth()

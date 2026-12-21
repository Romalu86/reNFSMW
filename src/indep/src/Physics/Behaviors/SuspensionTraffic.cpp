#include "Chassis.h"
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
#include "../../interfaces/simables/IINput.h"
#include "../PhysicsObject.h"
#include "../../physics/PhysicsInfo.hpp"
#include "../../../bware/inc/bMath.hpp"
#include <cmath>
#include <new>
struct SuspensionParams; class IHumanAI; class ICheater; class IDynamicsEntity; class IDamageable;
#include "../../Main/AEClient.h"
// Original named members and native factory/force/lifetime chain.
class SuspensionTraffic : public Chassis {
public:
    class Tire : public Wheel {
public:
    float GetTraction() const; float GetRadius() const; float GetAngularVelocity() const; void SetAngularVelocity(float);
    float GetLoad() const; float GetCurrentSlip() const; float GetLateralSpeed() const;
    float GetSlipAngle() const;
    Tire(float,int,const Attrib::Gen::tires*,const Attrib::Gen::brakes*);
    ~Tire();
    void BeginFrame(); void EndFrame(float); void UpdateFree(float);
    void UpdateLoaded(float,float,float,float);
private:
    float mRadius,mBrake,mEBrake,mAV,mLoad,mLateralForce,mLongitudeForce,mAppliedTorque,mSlip,mLastTorque;
    int mWheelIndex; float mRoadSpeed; const Attrib::Gen::tires* mSpecs; const Attrib::Gen::brakes* mBrakes;
    float mSlipAngle; int mAxleIndex; bool mSlipping; float mLateralSpeed;
public:
    void SetBrake(float brake);
public:
    void SetEBrake(float ebrake);
public:
    void Stop();
public:
    void ApplyTorque(float torque);
public:
    float GetLateralForce() const;
public:
    float GetLongitudeForce() const;
    };
    SuspensionTraffic(const BehaviorParams&,const SuspensionParams&); ~SuspensionTraffic() ;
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
protected:
    void OnBehaviorChange(const UCrc32&) ;
    Tire& GetWheel(unsigned int); const Tire& GetWheel(unsigned int) const;
private:
    float DoHP2Steering(State&);
    void DoSteering(State&,UMath::Vector3&,UMath::Vector3&);
    void DoWheelForces(State&);
    void DoSimpleAero(State&);
    void DoDriveForces(State&);
    BehaviorSpecsPtr<Attrib::Gen::tires> mTireInfo;
    BehaviorSpecsPtr<Attrib::Gen::brakes> mBrakeInfo;
    BehaviorSpecsPtr<Attrib::Gen::chassis> mSuspensionInfo;
    BehaviorSpecsPtr<Attrib::Gen::transmission> mDrivetrainInfo;
    IRigidBody* mRB; ICollisionBody* mRBComplex; IInput* mInput; ITransmission* mTransmission;
    float mLastSteer; unsigned int mNumWheelsOnGround; float mMaxSteering;
    Tire* mTires[4];
};


float SuspensionTraffic::GetWheelAngularVelocity(int index) const
{
    return mTires[index]->GetAngularVelocity();
}


inline float SuspensionTraffic::Tire::GetAngularVelocity() const
{
    return mAV;
}


float SuspensionTraffic::GetWheelRadius(unsigned int index) const
{
    return mTires[index]->GetRadius();
}


inline float SuspensionTraffic::Tire::GetRadius() const
{
    return mRadius;
}


float SuspensionTraffic::GetWheelSlip(unsigned int index) const
{
    return mTires[index]->GetCurrentSlip();
}


inline float SuspensionTraffic::Tire::GetCurrentSlip() const
{
    return mSlip;
}


float SuspensionTraffic::GetWheelSkid(unsigned int index) const
{
    return mTires[index]->GetLateralSpeed();
}


inline float SuspensionTraffic::Tire::GetLateralSpeed() const
{
    return mLateralSpeed;
}


float SuspensionTraffic::GetWheelLoad(unsigned int index) const
{
    return mTires[index]->GetLoad();
}


inline float SuspensionTraffic::Tire::GetLoad() const
{
    return mLoad;
}


float SuspensionTraffic::GetWheelSlipAngle(unsigned int index) const
{
    return mTires[index]->GetSlipAngle();
}


inline float SuspensionTraffic::Tire::GetSlipAngle() const
{
    return mSlipAngle;
}


const UMath::Vector3& SuspensionTraffic::GetWheelPos(unsigned int index) const
{
    return mTires[index]->GetPosition();
}


const UMath::Vector3& SuspensionTraffic::GetWheelLocalPos(unsigned int index) const
{
    return mTires[index]->GetLocalArm();
}


float SuspensionTraffic::GetCompression(unsigned int index) const
{
    return mTires[index]->GetCompression();
}


const UMath::Vector4& SuspensionTraffic::GetWheelRoadNormal(unsigned int index) const
{
    return mTires[index]->GetNormal();
}


const SimSurface& SuspensionTraffic::GetWheelRoadSurface(unsigned int index) const
{
    return mTires[index]->GetSurface();
}


const UMath::Vector3& SuspensionTraffic::GetWheelVelocity(unsigned int index) const
{
    return mTires[index]->GetVelocity();
}


bool SuspensionTraffic::IsWheelOnGround(unsigned int i) const
{
    return mTires[i]->IsOnGround();
}


float SuspensionTraffic::GetWheelRoadHeight(unsigned int index) const
{
    return mTires[index]->GetNormal().w;
}


unsigned int SuspensionTraffic::GetNumWheels() const
{
    return 4;
}


int SuspensionTraffic::GetNumWheelsOnGround() const
{
    return static_cast<int>(mNumWheelsOnGround);
}


void SuspensionTraffic::ApplyVehicleEntryForces(bool,const UMath::Vector3&,bool)
{

}


void SuspensionTraffic::SetWheelAngularVelocity(int,float)
{

}


float SuspensionTraffic::GetToleratedSlip(unsigned int) const
{
    return 1.0f;
}


float SuspensionTraffic::GetWheelTraction(unsigned int index) const
{
    return mTires[index]->GetTraction();
}


inline float SuspensionTraffic::Tire::GetTraction() const
{
    return mEBrake>0.0f?0.0f:1.0f;
}


float SuspensionTraffic::GetWheelSteer(unsigned int) const
{
    return mLastSteer*0.0027777778450399637f;
}


float SuspensionTraffic::GetMaxSteering() const
{
    return mMaxSteering*0.0027777778450399637f;
}


UMath::Vector3 SuspensionTraffic::GetWheelCenterPos(unsigned int i) const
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


void SuspensionTraffic::MatchSpeed(float speed)
{
    mTires[0]->SetAngularVelocity(speed/mTires[0]->GetRadius());
    mTires[1]->SetAngularVelocity(speed/mTires[1]->GetRadius());
    mTires[2]->SetAngularVelocity(speed/mTires[2]->GetRadius());
    mTires[3]->SetAngularVelocity(speed/mTires[3]->GetRadius());
}


SuspensionTraffic::Tire::Tire(float radius,int index,const Attrib::Gen::tires* specs,const Attrib::Gen::brakes* brakes)
: Wheel(0),mRadius(radius>0.100000001490116119384765625f?radius:0.100000001490116119384765625f),mBrake(0),mEBrake(0),mAV(0),mLoad(0),mLateralForce(0),mLongitudeForce(0),mAppliedTorque(0),mSlip(0),mLastTorque(0),mWheelIndex(index),mRoadSpeed(0),mSpecs(specs),mBrakes(brakes),mSlipAngle(0),mAxleIndex(index>>1),mSlipping(false),mLateralSpeed(0)
{}


void SuspensionTraffic::Tire::BeginFrame()
{mAppliedTorque=0.0f;mForce=UMath::Vector3::kZero;mLateralForce=0.0f;mLongitudeForce=0.0f;}


void SuspensionTraffic::Tire::UpdateFree(float dT )
{mLoad=0.0f;mSlip=0.0f;mSlipping=false;mSlipAngle=0.0f;if(mEBrake>0.0f || mBrake>0.0f)mAV=0.0f;mLateralForce=0.0f;mLongitudeForce=0.0f;}


void SuspensionTraffic::Tire::SetBrake(float brake)
{mBrake=brake;}


void SuspensionTraffic::Tire::SetEBrake(float ebrake)
{mEBrake=ebrake;}


void SuspensionTraffic::Tire::SetAngularVelocity(float w)
{mAV=w;}


void SuspensionTraffic::Tire::Stop()
{mAV=0.0f;mSlip=0.0f;mRoadSpeed=0.0f;mSlipAngle=0.0f;}


void SuspensionTraffic::Tire::ApplyTorque(float torque)
{mAppliedTorque=static_cast<float>(static_cast<long double>(torque)+mAppliedTorque);}


float SuspensionTraffic::Tire::GetLateralForce() const
{return mLateralForce;}


float SuspensionTraffic::Tire::GetLongitudeForce() const
{return mLongitudeForce;}


void SuspensionTraffic::DoSimpleAero(State& state)
{
    const double drag = -(static_cast<double>(mSuspensionInfo->DRAG_COEFFICIENT()) * state.speed);
    UMath::Vector3 drag_vector;
    drag_vector.x = state.linear_vel.x;
    drag_vector.y = state.linear_vel.y;
    drag_vector.z = state.linear_vel.z;
    const volatile float roundedDrag = static_cast<float>(drag);
    drag_vector.x = static_cast<float>(drag_vector.x * drag);
    drag_vector.y *= roundedDrag;
    drag_vector.z *= roundedDrag;
    mRB->ResolveForce(drag_vector);
}


void SuspensionTraffic::OnTaskSimulate(float dT)
{
    if(!mInput || !mRBComplex || !mRB)return;
    SetCOG(0.0f,0.0f);
    State state;
    ComputeState(dT,state);
    mTires[0]->BeginFrame();mTires[1]->BeginFrame();mTires[2]->BeginFrame();mTires[3]->BeginFrame();
    DoSimpleAero(state);DoDriveForces(state);DoWheelForces(state);
    for(unsigned int i=0;i<4;++i)mTires[i]->UpdateTime(dT);
    if(DoSleep(state)==SS_ALL)
    { mTires[0]->Stop();mTires[1]->Stop();mTires[2]->Stop();mTires[3]->Stop(); }
}


void SuspensionTraffic::Reset()
{
    IRigidBody& rigidBody=*GetOwner()->GetRigidBody();
    unsigned int numonground=0;
    for(unsigned int i=0;i<GetNumWheels();++i)
    {
        Tire& wheel=*mTires[i];
        if(wheel.InitPosition(rigidBody,wheel.GetRadius()))
        {
            float newCompression=static_cast<float>(GetRideHeight(i))+wheel.GetNormal().w;
            if(newCompression<0.0f)newCompression=0.0f;
            wheel.SetCompression(static_cast<float>(newCompression));
            if(newCompression>0.0f)++numonground;
        }
    }
    mNumWheelsOnGround=numonground;
}

// Complete original authored destructor; compiler deleting wrapper adds no source body.
SuspensionTraffic::~SuspensionTraffic()
{
    for(int i=0;i<4;++i) delete mTires[i];
}

void SuspensionTraffic::DoDriveForces(State& state )
{
    if(!mTransmission) return;
    float drive_torque=mTransmission->GetDriveTorque();
    if(drive_torque==0.0f) return;
    float torquesplit=mDrivetrainInfo->TORQUE_SPLIT();
    for(unsigned int i=0;i<4;++i) {
        if(mTires[i]->IsOnGround()) {
            float torque=(i<2?(1.0f-torquesplit):torquesplit)*drive_torque;
            if((torque<0.0f?-torque:torque)>=0.0f)
                mTires[i]->ApplyTorque(torque*0.5f);
        }
    }
}

// Native0068FAC0 has only the inherited SimSurface/Instance destruction.
SuspensionTraffic::Tire::~Tire() {}

// Native0068F740..0068F743 is the complete original empty callback.
void SuspensionTraffic::Tire::EndFrame(float dT ) {}

extern float BrakingTorque;
extern float EBrakingTorque;
extern "C" float rsqrt(float);
float VU0_Atan2(float opposite,float adjacent);

// Native0068F7B0..0068FAB4; dT is present but unused in the native method.
void SuspensionTraffic::Tire::UpdateLoaded(float lat_vel,float fwd_vel,float load,float dT )
{
    if(mLoad<=0.0f)mAV=static_cast<float>((fwd_vel)/mRadius);
    mRoadSpeed=fwd_vel;
    mLateralSpeed=lat_vel;
    mLoad=load>0.0f?load:0.0f;
    if(mBrake>0.0f)
    {
        float torque=(mBrakes->BRAKES().At(mAxleIndex))*
            1.3558000326156616f*BrakingTorque*mBrake;
        if(mAV>0.0f)torque=-torque;
        mAppliedTorque=static_cast<float>(torque+mAppliedTorque);
    }
    if(mEBrake>0.0f)
    {
        float torque=(mBrakes->EBRAKE())*
            1.3558000326156616f*EBrakingTorque*mEBrake;
        if(mAV>0.0f)torque=-torque;
        mAppliedTorque=static_cast<float>(torque+mAppliedTorque);
    }
    const float absoluteForward=fwd_vel<0.0f?-fwd_vel:fwd_vel;
    mSlipAngle=VU0_Atan2(lat_vel,absoluteForward);
    const float slip=(mAV)*mRadius-fwd_vel;
    mSlip=mEBrake>0.0f&&absoluteForward>1.0f?static_cast<float>(slip):0.0f;
    const float slipSquared=static_cast<float>(slip*slip+(lat_vel)*lat_vel);
    const float slip_speed=rsqrt(slipSquared);
    if(mEBrake>0.5f&&slip_speed>1.0f)
    {
        mSlipping=true;
        mLongitudeForce=static_cast<float>(((mSpecs->GRIP_SCALE().At(mAxleIndex))/
            slip_speed)*fwd_vel*mLoad*-2.0f);
    }
    else mLongitudeForce=static_cast<float>((mAppliedTorque)/mRadius);
    const float lateralForce=(lat_vel)*mSpecs->GRIP_SCALE().At(mAxleIndex)*mLoad*-2.0f;
    mLateralForce=static_cast<float>(lateralForce);
    if(slip_speed>1.0f)mLateralForce=static_cast<float>(lateralForce/slip_speed);
    if(absoluteForward>1.0f)
        mLongitudeForce=static_cast<float>((mLongitudeForce)-
            std::sin((mSlipAngle)*6.2831854820251465f)*mLateralForce*0.5f);
    else
    {
        const float lateral=lat_vel<0.0f?-(lat_vel):lat_vel;
        mLateralForce=static_cast<float>((lateral<1.0f?lateral:1.0f)*mLateralForce);
    }
    mAV=static_cast<float>(((1.0f-mEBrake)/mRadius)*fwd_vel);
}

// Native006B20F0..006B23EF. The supplied parameter sp has no native reads.
SuspensionTraffic::SuspensionTraffic(const BehaviorParams& bp,const SuspensionParams& sp )
    : Chassis(bp),mTireInfo(GetOwner(),0),mBrakeInfo(GetOwner(),0),
      mSuspensionInfo(GetOwner(),0),mDrivetrainInfo(GetOwner(),0),
      mRB(0),mRBComplex(0),mInput(0),
      mLastSteer(0.0f),mNumWheelsOnGround(0),mMaxSteering(45.0f)
{
    EnableProfile("SuspensionTraffic");
    mRB=GetOwner()->PcQueryInterface<IRigidBody>();
    mRBComplex=GetOwner()->PcQueryInterface<ICollisionBody>();
    mInput=GetOwner()->PcQueryInterface<IInput>();
    mTransmission=GetOwner()->PcQueryInterface<ITransmission>();
    for(int i=0;i<4;++i)
    {
        const float diameter=Physics::Info::WheelDiameter(mTireInfo,i<2);
        void* memory=Wheel::operator new(sizeof(Tire));
        Tire* tire=0;
        if(memory)
        {
            try
            {
                tire=::new(memory) Tire(static_cast<float>(static_cast<long double>(diameter)*0.5f),i,&mTireInfo,&mBrakeInfo);
            }
            catch(...)
            {
                Wheel::operator delete(memory,sizeof(Tire));
                throw;
            }
        }
        mTires[i]=tire;
    }
    const UMath::Vector3 dimension=GetOwner()->GetRigidBody()->GetDimension();
    const float wheelbase=mSuspensionInfo.WHEEL_BASE();
    const float axle_width_f=static_cast<float>(static_cast<long double>(mSuspensionInfo.TRACK_WIDTH().At(0))-
        static_cast<long double>(mTireInfo.SECTION_WIDTH().At(0))*0.0010000000474974513f);
    const long double axle_width_r=static_cast<long double>(mSuspensionInfo.TRACK_WIDTH().At(1))-
        static_cast<long double>(mTireInfo.SECTION_WIDTH().At(1))*0.0010000000474974513f;
    const float front_axle=mSuspensionInfo.FRONT_AXLE();
    const UMath::Vector3 fl={static_cast<float>(static_cast<long double>(axle_width_f)*-0.5f),-dimension.y,front_axle};
    mTires[0]->SetLocalArm(fl);
    const UMath::Vector3 fr={static_cast<float>(static_cast<long double>(axle_width_f)*0.5f),-dimension.y,front_axle};
    mTires[1]->SetLocalArm(fr);
    const long double rearAxle=static_cast<long double>(front_axle)-wheelbase;
    const UMath::Vector3 rl={static_cast<float>(axle_width_r*-0.5f),-dimension.y,static_cast<float>(rearAxle)};
    mTires[2]->SetLocalArm(rl);
    const UMath::Vector3 rr={static_cast<float>(axle_width_r*0.5f),-dimension.y,static_cast<float>(rearAxle)};
    mTires[3]->SetLocalArm(rr);
}

// Native0069ED90..0069EE1F.
void SuspensionTraffic::OnBehaviorChange(const UCrc32& mechanic)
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
        GetOwner()->PcQueryInterface<ITransmission>(&mTransmission);
}

// Native0068FCE0..0068FCFF.
float SuspensionTraffic::DoHP2Steering(State& state)
{
    const float newsteer=static_cast<float>(mMaxSteering)*state.steer_input;
    mLastSteer=static_cast<float>(newsteer);
    return static_cast<float>(newsteer*0.0027777778450399637f);
}

// Native0068FD00..0068FD5C contains the inlined DoHP2Steering operation.
void SuspensionTraffic::DoSteering(State& state,UMath::Vector3& right,UMath::Vector3& left)
{
    const float newsteer=static_cast<float>(mMaxSteering)*state.steer_input;
    mLastSteer=static_cast<float>(newsteer);
    const float angle=(newsteer*0.0027777778450399637f)*6.2831854820251465f;
    right.y=0.0f;
    right.z=static_cast<float>(std::cos(angle));
    right.x=static_cast<float>(std::sin(angle));
    PcRotateVector3ByMatrix4(right,state.matrix,right);
    left=right;
}

void bBreak();

// Native006B6AB0..006B6B46. The original trivial sp copy is dead in the PC.
Behavior* SuspensionTraffic::Construct(const BehaviorParams& params)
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
    return new SuspensionTraffic(params,sp);
}

// Native CRT008885F0 registers the original __SuspensionTraffic prototype.
Behavior::Prototype __SuspensionTraffic(UCrc32("SuspensionTraffic"),&SuspensionTraffic::Construct);

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(SuspensionTraffic)==0x10C,"PC SuspensionTraffic allocation geometry");
static_assert(sizeof(SuspensionTraffic::Tire)==0x10C,"PC SuspensionTraffic Tire allocation geometry");
#endif

namespace VehicleSystem { extern float ENABLE_ROLL_STOPS_THRESHOLD; }

// Native006AB2B0..006AC09F. Complete wheel contact, force and position pass.
#pragma inline_depth(0)
void SuspensionTraffic::DoWheelForces(State& state)
{
    const float dT=state.time;
    UMath::Vector3 steerR=UMath::Vector3::kZero,steerL=UMath::Vector3::kZero;
    DoSteering(state,steerR,steerL);
    mTires[0]->SetBrake(state.brake_input);
    mTires[1]->SetBrake(state.brake_input);
    mTires[2]->SetBrake(state.brake_input);
    mTires[2]->SetEBrake(state.ebrake_input);
    mTires[3]->SetBrake(state.brake_input);
    mTires[3]->SetEBrake(state.ebrake_input);
    const float mass=state.mass;
    UMath::Vector3 cog;
    cog.x=static_cast<float>(((state.cog.z)*state.matrix.v2.x+
        (state.cog.x)*state.matrix.v0.x)+(state.cog.y)*state.matrix.v1.x);
    cog.y=static_cast<float>(((state.cog.x)*state.matrix.v0.y+
        (state.cog.y)*state.matrix.v1.y)+(state.cog.z)*state.matrix.v2.y);
    cog.z=static_cast<float>(((state.cog.z)*state.matrix.v2.z+
        (state.cog.y)*state.matrix.v1.z)+(state.cog.x)*state.matrix.v0.z);
    float shock_specs[2],spring_specs[2],travel_specs[2],rideheight_specs[2],progression[2];
    for(unsigned int axle=0;axle<2;++axle)
    {
        shock_specs[axle]=static_cast<float>((mSuspensionInfo.SHOCK_STIFFNESS().At(axle))*175.12680053710938f);
        spring_specs[axle]=static_cast<float>((mSuspensionInfo.SPRING_STIFFNESS().At(axle))*175.12680053710938f);
        travel_specs[axle]=static_cast<float>((mSuspensionInfo.TRAVEL().At(axle))*0.02539999969303608f);
        rideheight_specs[axle]=static_cast<float>((mSuspensionInfo.RIDE_HEIGHT().At(axle))*0.02539999969303608f);
        progression[axle]=mSuspensionInfo.SPRING_PROGRESSION().At(axle);
    }
    const float frontSway=(mSuspensionInfo.SWAYBAR_STIFFNESS().At(0))*175.12680053710938f;
    const float rearSway=(mSuspensionInfo.SWAYBAR_STIFFNESS().At(1))*175.12680053710938f;
    float sway_stiffness[4];
    sway_stiffness[0]=static_cast<float>(((mTires[0]->GetCompression())-mTires[1]->GetCompression())*frontSway);
    sway_stiffness[1]=-sway_stiffness[0];
    sway_stiffness[2]=static_cast<float>(((mTires[2]->GetCompression())-mTires[3]->GetCompression())*rearSway);
    sway_stiffness[3]=-sway_stiffness[2];
    UMath::Vector4 steering_normals[4]={
        {steerL.x,steerL.y,steerL.z,1.0f},{steerR.x,steerR.y,steerR.z,1.0f},
        {state.matrix.v2.x,state.matrix.v2.y,state.matrix.v2.z,1.0f},
        {state.matrix.v2.x,state.matrix.v2.y,state.matrix.v2.z,1.0f}
    };
    unsigned int wheelsOnGround=0;
    float maxDelta=0.0f;
    bool resolve=false;
    for(unsigned int i=0;i<4;++i)
    {
        const unsigned int axle=i>>1;
        Tire& wheel=*mTires[i];
        wheel.UpdatePosition(state.angular_vel,state.linear_vel,state.matrix,cog,state.time,
            wheel.GetRadius(),true,state.collider,static_cast<float>((state.dimension.y)*2.0f));
        const UMath::Vector4& groundNormal=wheel.GetNormal();
        const UMath::Vector4& forwardNormal=steering_normals[i];
        const float groundYForwardZ=static_cast<float>((forwardNormal.z)*groundNormal.y);
        const float groundZForwardY=static_cast<float>((forwardNormal.y)*groundNormal.z);
        const float groundZForwardX=static_cast<float>((groundNormal.z)*forwardNormal.x);
        const float groundXForwardZ=static_cast<float>((forwardNormal.z)*groundNormal.x);
        const float groundXForwardY=static_cast<float>((forwardNormal.y)*groundNormal.x);
        const float groundYForwardX=static_cast<float>((groundNormal.y)*forwardNormal.x);
        UMath::Vector3 lateralNormal={
            static_cast<float>((groundYForwardZ)-groundZForwardY),
            static_cast<float>((groundZForwardX)-groundXForwardZ),
            static_cast<float>((groundXForwardY)-groundYForwardX)
        };
        PcNormalizeUMathVector3Threshold(lateralNormal,lateralNormal);
        const float penetration=groundNormal.w;
        const float alignment=((groundNormal.y)*state.matrix.v1.y+
            (groundNormal.x)*state.matrix.v1.x)+(groundNormal.z)*state.matrix.v1.z;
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
        if(newCompression>0.0f&&upness>VehicleSystem::ENABLE_ROLL_STOPS_THRESHOLD)
        {
            ++wheelsOnGround;
            const float spring=((newCompression)*progression[axle]+1.0f)*
                spring_specs[axle]*newCompression;
            const float inverseTime=static_cast<float>(1.0f/dT);
            float damp=(((newCompression)-wheel.GetCompression())*inverseTime)*shock_specs[axle];
            if(damp>(mass)*mSuspensionInfo.SHOCK_BLOWOUT()*9.8100004196167f)damp=0.0f;
            const float springTotal=damp+sway_stiffness[i]+spring;
            const float springForce=springTotal>0.0f?static_cast<float>(springTotal):0.0f;
            const UMath::Vector3 verticalForce={
                static_cast<float>((state.matrix.v1.x)*springForce),
                static_cast<float>((state.matrix.v1.y)*springForce),
                static_cast<float>((state.matrix.v1.z)*springForce)
            };
            UMath::Vector3 c={
                static_cast<float>((groundZForwardY)-groundYForwardZ),
                static_cast<float>((groundXForwardZ)-groundZForwardX),
                static_cast<float>((groundYForwardX)-groundXForwardY)
            };
            const float crossX=static_cast<float>((c.y)*forwardNormal.z-(c.z)*forwardNormal.y);
            const float crossY=static_cast<float>((c.z)*forwardNormal.x-(forwardNormal.z)*c.x);
            const float crossZ=static_cast<float>((forwardNormal.y)*c.x-(c.y)*forwardNormal.x);
            c.x=crossX;c.y=crossY;c.z=crossZ;
            float d2=(((c.y)*groundNormal.y+(c.x)*groundNormal.x)+
                (c.z)*groundNormal.z)*4.0f-3.0f;
            if(!(d2>0.30000001192092896f))d2=0.30000001192092896f;
            const float loadFactor=static_cast<float>(d2);
            const UMath::Vector3& wp=wheel.GetVelocity();
            const float velocitySquared=static_cast<float>(((wp.x)*wp.x+
                (wp.z)*wp.z)+(wp.y)*wp.y);
            (void)rsqrt(velocitySquared);
            const float lateralVelocity=static_cast<float>(((lateralNormal.x)*wp.x+
                (lateralNormal.y)*wp.y)+(lateralNormal.z)*wp.z);
            const float forwardVelocity=static_cast<float>(((forwardNormal.x)*wp.x+
                (forwardNormal.y)*wp.y)+(forwardNormal.z)*wp.z);
            const float load=static_cast<float>((springForce)*loadFactor);
            wheel.UpdateLoaded(lateralVelocity,forwardVelocity,load,state.time);
            float lateralLimit=((inverseTime)*lateralVelocity)*((mass)*0.25f);
            if(lateralLimit<0.0f)lateralLimit=-lateralLimit;
            const float lowerLimit=static_cast<float>(-lateralLimit);
            const float tireForce=wheel.GetLateralForce();
            float lateral=tireForce<lateralLimit?(tireForce):lateralLimit;
            if(lowerLimit>lateral)lateral=lowerLimit;
            const UMath::Vector3 lateralForce={
                static_cast<float>((lateralNormal.x)*lateral),
                static_cast<float>((lateralNormal.y)*lateral),
                static_cast<float>((lateralNormal.z)*lateral)
            };
            UMath::Vector3 vNorm={
                static_cast<float>((lateralNormal.y)*groundNormal.z-(lateralNormal.z)*groundNormal.y),
                static_cast<float>((lateralNormal.z)*groundNormal.x-(groundNormal.z)*lateralNormal.x),
                static_cast<float>((groundNormal.y)*lateralNormal.x-(lateralNormal.y)*groundNormal.x)
            };
            PcNormalizeUMathVector3Threshold(vNorm,vNorm);
            const float driveX=(vNorm.x)*wheel.GetLongitudeForce();
            const float driveY=static_cast<float>((vNorm.y)*wheel.GetLongitudeForce());
            const float driveZ=static_cast<float>((vNorm.z)*wheel.GetLongitudeForce());
            const float horizontalZ=static_cast<float>((lateralForce.z)+driveZ);
            const UMath::Vector3 force={
                static_cast<float>((driveX+lateralForce.x)+verticalForce.x),
                static_cast<float>(((lateralForce.y)+driveY)+verticalForce.y),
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
        UMath::Vector3 cg;
        cg.x=static_cast<float>((((state.cog.y)*state.matrix.v1.x+
            (state.cog.z)*state.matrix.v2.x)+(state.cog.x)*state.matrix.v0.x)+state.matrix.v3.x);
        cg.y=static_cast<float>((((state.cog.y)*state.matrix.v1.y+
            (state.cog.z)*state.matrix.v2.y)+(state.cog.x)*state.matrix.v0.y)+state.matrix.v3.y);
        cg.z=static_cast<float>((((state.cog.z)*state.matrix.v2.z+
            (state.cog.y)*state.matrix.v1.z)+(state.cog.x)*state.matrix.v0.z)+state.matrix.v3.z);
        for(unsigned int i=0;i<GetNumWheels();++i)
        {
            Tire& wheel=*mTires[i];
            const UMath::Vector3& arm=wheel.GetLocalArm();
            const float localY=static_cast<float>(((arm.y)+wheel.GetCompression())-rideheight_specs[i>>1]);
            UMath::Vector3 p;
            p.x=static_cast<float>((((localY)*state.matrix.v1.x+(arm.z)*state.matrix.v2.x)+
                (arm.x)*state.matrix.v0.x)+state.matrix.v3.x);
            p.y=static_cast<float>((((localY)*state.matrix.v1.y+(arm.z)*state.matrix.v2.y)+
                (arm.x)*state.matrix.v0.y)+state.matrix.v3.y);
            p.z=static_cast<float>((((arm.z)*state.matrix.v2.z+(localY)*state.matrix.v1.z)+
                (arm.x)*state.matrix.v0.z)+state.matrix.v3.z);
            wheel.SetPosition(p);
            const float rX=(p.x)-cg.x;
            const float rY=((p.y)-cg.y)*0.5f;
            const float rZ=(p.z)-cg.z;
            const float rYSpill=static_cast<float>(rY);
            const UMath::Vector3& force=wheel.GetForce();
            const UMath::Vector3 torque={
                static_cast<float>(rY*force.z-rZ*force.y),
                static_cast<float>(rZ*force.x-rX*force.z),
                static_cast<float>(rX*force.y-(rYSpill)*force.x)
            };
            mRB->Resolve(force,torque);
        }
    }
    if(maxDelta>0.0f)
    {
        for(unsigned int i=0;i<GetNumWheels();++i)
            mTires[i]->SetY(static_cast<float>((maxDelta)+mTires[i]->GetPosition().y));
        mRB->ModifyYPos(maxDelta);
    }
    mNumWheelsOnGround=wheelsOnGround;
}
#pragma inline_depth()

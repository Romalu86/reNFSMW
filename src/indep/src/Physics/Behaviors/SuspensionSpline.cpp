#include "Chassis.h"
#include "../PhysicsObject.h"
#include "../../physics/PhysicsInfo.hpp"
#include "../../Sim/Simulation.h"
#include "../../../bware/inc/bMath.hpp"
#include "../../../libs/support/utility/UVectorMath.h"
#include <new>
#include "../Wheel.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IINput.h"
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
// Original named members and native NIS/contact/creation chain.
class SuspensionSpline : public Chassis, public INISCarControl {
public:
    class Tire : public Wheel {
public:
    float GetTraction() const; float GetRadius() const; float GetAngularVelocity() const; void SetAngularVelocity(float);
    float GetLoad() const; float GetCurrentSlip() const; float GetLateralSpeed() const;
    float GetSlipAngle() const;
    float GetRoadSpeed() const; void MatchSpeed(float);
    Tire(float); void SetLocked(bool); void SetBurnout(float);
    ~Tire();
    void BeginFrame(); void EndFrame(float); void UpdateFree(float); void UpdateLoaded(float,float,float,float);
private:
    bool mLocked; float mBurnout,mRadius,mAV,mSlip,mRoadSpeed,mSlipAngle,mLateralSpeed,mLoad;
    };
    SuspensionSpline(const BehaviorParams&,const SuspensionParams&); ~SuspensionSpline() ;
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
    float GetBurnout() const ; void SetBurnout(float) ; void SetBrakeLock(bool,bool) ;
    void SetConstraintAngle(float) ; void SetSteering(float,float) ;
    bool SetNISPosition(const UMath::Matrix4&,bool,float) ; void RestoreState() ;
    void SetAnimPitch(float,float) ; void SetAnimRoll(float,float) ; void SetAnimShake(float,float,float,float) ;
    float GetAnimPitch() const ; float GetAnimRoll() const ; float GetAnimShake() const ;
    virtual void NISCarTweaks(float); float AngleToAIAngle(float); void GetWheelBase(float*,float*);
protected:
    void OnBehaviorChange(const UCrc32&) ;
    Tire& GetWheel(unsigned int); const Tire& GetWheel(unsigned int) const;
private:
    void DoSteering(State&,UMath::Vector3&,UMath::Vector3&);
    void DoWheelForces(State&);
    BehaviorSpecsPtr<Attrib::Gen::tires> mTireInfo;
    BehaviorSpecsPtr<Attrib::Gen::chassis> mSuspensionInfo;
    BehaviorSpecsPtr<Attrib::Gen::transmission> mDrivetrainInfo;
    IRigidBody* mRB; ICollisionBody* mCollisionBody; IInput* mInput; IEngine* mIEngine;
    unsigned int mNumWheelsOnGround; float mMaxSteering,mSteering,mNISSteering,mNISSteeringWeight,mTimeInAir,mBurnout;
    bool mBrakeLockFront,mBrakeLockRear; float mConstraint; UMath::Matrix4 mNISPosition;
    float mAnimatedPitchLength,mAnimatedPitch,mAnimatedPitchDelta,mAnimatedPitchTime;
    float mAnimatedRollLength,mAnimatedRoll,mAnimatedRollDelta,mAnimatedRollTime;
    float mAnimatedShakeLength,mAnimatedShakeCycleRate,mAnimatedShakeRamp,mAnimatedShake,mAnimatedShakeDelta,mAnimatedShakeTime;
    Tire* mTires[4];
};


float SuspensionSpline::GetWheelAngularVelocity(int index) const
{
    return mTires[index]->GetAngularVelocity();
}


inline float SuspensionSpline::Tire::GetAngularVelocity() const
{
    return mAV;
}


float SuspensionSpline::GetWheelRadius(unsigned int index) const
{
    return mTires[index]->GetRadius();
}


inline float SuspensionSpline::Tire::GetRadius() const
{
    return mRadius;
}


float SuspensionSpline::GetWheelSlip(unsigned int index) const
{
    return mTires[index]->GetCurrentSlip();
}


inline float SuspensionSpline::Tire::GetCurrentSlip() const
{
    return mSlip;
}


float SuspensionSpline::GetWheelSkid(unsigned int index) const
{
    return mTires[index]->GetLateralSpeed();
}


inline float SuspensionSpline::Tire::GetLateralSpeed() const
{
    return mLateralSpeed;
}


float SuspensionSpline::GetWheelLoad(unsigned int index) const
{
    return mTires[index]->GetLoad();
}


inline float SuspensionSpline::Tire::GetLoad() const
{
    return mLoad;
}


float SuspensionSpline::GetWheelSlipAngle(unsigned int index) const
{
    return mTires[index]->GetSlipAngle();
}


inline float SuspensionSpline::Tire::GetSlipAngle() const
{
    return mSlipAngle;
}


const UMath::Vector3& SuspensionSpline::GetWheelPos(unsigned int index) const
{
    return mTires[index]->GetPosition();
}


const UMath::Vector3& SuspensionSpline::GetWheelLocalPos(unsigned int index) const
{
    return mTires[index]->GetLocalArm();
}


float SuspensionSpline::GetCompression(unsigned int index) const
{
    return mTires[index]->GetCompression();
}


const UMath::Vector4& SuspensionSpline::GetWheelRoadNormal(unsigned int index) const
{
    return mTires[index]->GetNormal();
}


const SimSurface& SuspensionSpline::GetWheelRoadSurface(unsigned int index) const
{
    return mTires[index]->GetSurface();
}


const UMath::Vector3& SuspensionSpline::GetWheelVelocity(unsigned int index) const
{
    return mTires[index]->GetVelocity();
}


bool SuspensionSpline::IsWheelOnGround(unsigned int i) const
{
    return mTires[i]->IsOnGround();
}


float SuspensionSpline::GetWheelRoadHeight(unsigned int index) const
{
    return mTires[index]->GetNormal().w;
}


unsigned int SuspensionSpline::GetNumWheels() const
{
    return 4;
}


int SuspensionSpline::GetNumWheelsOnGround() const
{
    return static_cast<int>(mNumWheelsOnGround);
}


void SuspensionSpline::ApplyVehicleEntryForces(bool,const UMath::Vector3&,bool)
{

}


void SuspensionSpline::SetWheelAngularVelocity(int,float)
{

}


float SuspensionSpline::GetToleratedSlip(unsigned int) const
{
    return 0.5f;
}


float SuspensionSpline::GetWheelTraction(unsigned int index) const
{
    return mTires[index]->GetTraction();
}


inline float SuspensionSpline::Tire::GetTraction() const
{
    return mLocked?0.0f:1.0f;
}


float SuspensionSpline::GetWheelSteer(unsigned int wheel) const
{
    return wheel<2?mSteering:0.0f;
}


float SuspensionSpline::GetMaxSteering() const
{
    return mMaxSteering;
}


UMath::Vector3 SuspensionSpline::GetWheelCenterPos(unsigned int i) const
{
    UMath::Vector3 pos=mTires[i]->GetPosition();
    if(!mCollisionBody) return pos;
    const float radius=GetWheelRadius(i);
    const UMath::Vector3& up=mCollisionBody->GetUpVector();
    pos.x=radius*up.x+pos.x;
    pos.y=radius*up.y+pos.y;
    const float offsetZ=radius*up.z;
    pos.z=offsetZ+pos.z;
    return pos;
}


float SuspensionSpline::GetBurnout() const
{
    return mBurnout;
}


void SuspensionSpline::SetBurnout(float speed)
{
    mBurnout=speed;
}


void SuspensionSpline::SetBrakeLock(bool front,bool rear)
{
    mBrakeLockFront=front;
    mBrakeLockRear=rear;
}


void SuspensionSpline::SetConstraintAngle(float angle)
{
    if(angle<80.0f)
    {
        if(0.0f>angle)
        {
            mConstraint=0.0f;
            return;
        }
        mConstraint=angle;
    }
    else mConstraint=80.0f;
}


void SuspensionSpline::SetSteering(float angle,float weight)
{
    const float minimum=-mMaxSteering;
    float steer=angle<mMaxSteering?angle:mMaxSteering;
    if(minimum>steer) steer=minimum;
    mNISSteering=steer;
    if(!(weight<1.0f)) weight=1.0f;
    else if(0.0f>weight) weight=0.0f;
    mNISSteeringWeight=weight;
}


float SuspensionSpline::GetAnimPitch() const
{
    return mAnimatedPitch;
}


float SuspensionSpline::GetAnimRoll() const
{
    return mAnimatedRoll;
}


float SuspensionSpline::GetAnimShake() const
{
    return mAnimatedShake;
}


SuspensionSpline::Tire::Tire(float radius)
: Wheel(0),mLocked(false),mBurnout(0),mRadius(radius>0.100000001490116119384765625f?radius:0.100000001490116119384765625f),
  mAV(0),mSlip(0),mRoadSpeed(0),mSlipAngle(0),mLateralSpeed(0),mLoad(0)
{}


void SuspensionSpline::Tire::BeginFrame()
{
    mForce=UMath::Vector3::kZero;
    mLoad=0.0f;
}


void SuspensionSpline::Tire::UpdateFree(float dT )
{mSlip=0.0f;mSlipAngle=0.0f;if(mLocked)mAV=0.0f;}


void SuspensionSpline::Tire::SetLocked(bool locked)
{mLocked=locked;}


void SuspensionSpline::Tire::SetBurnout(float speed)
{mBurnout=speed;}


float SuspensionSpline::Tire::GetRoadSpeed() const
{return mRoadSpeed;}


void SuspensionSpline::Tire::MatchSpeed(float speed)
{const long double angularVelocity=static_cast<long double>(speed)/mRadius;mSlip=0.0f;mRoadSpeed=speed;mSlipAngle=0.0f;mLateralSpeed=0.0f;mLocked=false;mAV=static_cast<float>(angularVelocity);}

float VU0_Atan2(float,float);


void SuspensionSpline::Tire::UpdateLoaded(float lat_vel,float fwd_vel,float load,float dT )
{
    mLoad=load;mRoadSpeed=fwd_vel;mLateralSpeed=lat_vel;
    const float forwardMagnitude=fwd_vel<0.0f?-fwd_vel:fwd_vel;
    mSlipAngle=VU0_Atan2(lat_vel,forwardMagnitude);
    if(mLocked)mAV=0.0f;
    else mAV=static_cast<float>((static_cast<float>(fwd_vel)+mBurnout)/mRadius);
    mSlip=static_cast<float>(static_cast<float>(mRadius)*mAV-fwd_vel);
}


void SuspensionSpline::GetWheelBase(float* width,float* length)
{
    UMath::Vector3 dimension;
    GetOwner()->GetRigidBody()->GetDimension(dimension);
    if(width)*width=dimension.x;
    if(length)*length=dimension.z;
}


void SuspensionSpline::MatchSpeed(float speed)
{
    mTires[0]->MatchSpeed(speed);
    mTires[1]->MatchSpeed(speed);
    mTires[2]->MatchSpeed(speed);
    mTires[3]->MatchSpeed(speed);
}

// Original global014E784C; native zero-initialized BSS937800.
#pragma bss_seg(".bss$418")
float gNIS_AeroDynamics;
#pragma bss_seg(MW_ZERO_SECTION)


void SuspensionSpline::OnTaskSimulate(float dT)
{
    if(!mInput || !mCollisionBody || !mRB)return;
    SetCOG(0.0f,0.0f);
    State state;
    ComputeState(dT,state);
    mTires[0]->BeginFrame();
    mTires[0]->SetLocked(mBrakeLockFront);
    if(mDrivetrainInfo->TORQUE_SPLIT()!=0.0f)mTires[0]->SetBurnout(mBurnout);
    mTires[1]->BeginFrame();
    mTires[1]->SetLocked(mBrakeLockFront);
    if(mDrivetrainInfo->TORQUE_SPLIT()!=0.0f)mTires[1]->SetBurnout(mBurnout);
    mTires[2]->BeginFrame();
    mTires[2]->SetLocked(mBrakeLockRear);
    if(mDrivetrainInfo->TORQUE_SPLIT()!=1.0f)mTires[2]->SetBurnout(mBurnout);
    mTires[3]->BeginFrame();
    mTires[3]->SetLocked(mBrakeLockRear);
    if(mDrivetrainInfo->TORQUE_SPLIT()!=1.0f)mTires[3]->SetBurnout(mBurnout);
    mInput->SetControlGas(mBurnout!=0.0f?1.0f:0.5f);
    if(!mBrakeLockFront && mBrakeLockRear)
    { mInput->SetControlHandBrake(1.0f);mInput->SetControlBrake(0.0f); }
    else
    { mInput->SetControlBrake(mBrakeLockFront && mBrakeLockRear?1.0f:0.0f);mInput->SetControlHandBrake(0.0f); }
    DoWheelForces(state);
    for(unsigned int i=0;i<4;++i)mTires[i]->UpdateTime(dT);
    if(GetNumWheelsOnGround())mTimeInAir=0.0f;
    else mTimeInAir=static_cast<float>((dT)+mTimeInAir);
    if(gNIS_AeroDynamics>0.0f)
        DoAerodynamics(state,0.0f,gNIS_AeroDynamics,mTires[0]->GetLocalArm().z,mTires[2]->GetLocalArm().z,0);
}


void SuspensionSpline::Reset()
{
    IRigidBody& rigidBody=*GetOwner()->GetRigidBody();
    UMath::Vector3 vUp;rigidBody.GetUpVector(vUp);
    unsigned int numonground=0;
    for(unsigned int i=0;i<GetNumWheels();++i)
    {
        Tire& wheel=*mTires[i];
        wheel.Wheel::Reset();
        if(wheel.InitPosition(rigidBody,wheel.GetRadius()))
        {
            const UMath::Vector4& normal=wheel.GetNormal();
            const float dot=((vUp.z)*normal.z+(vUp.y)*normal.y)+(vUp.x)*normal.x;
            const float dotSpill=static_cast<float>(dot);
            const float upness=dot<1.0f?(0.0f>dotSpill?0.0f:dotSpill):1.0f;
            float newCompression=(GetRideHeight(i))*upness+wheel.GetNormal().w;
            if(newCompression<0.0f)newCompression=0.0f;
            wheel.SetCompression(static_cast<float>(newCompression));
            if(newCompression>0.0f)++numonground;
        }
    }
    mNumWheelsOnGround=numonground;
    mTimeInAir=0.0f;
}

// Complete original authored destructor; compiler deleting wrapper adds no source body.
SuspensionSpline::~SuspensionSpline()
{
    for(int i=0;i<4;++i) delete mTires[i];
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/Iengine.h"

void SuspensionSpline::OnBehaviorChange(const UCrc32& mechanic)
{
    Chassis::OnBehaviorChange(mechanic);
    const unsigned int key=mechanic.GetValue();
    if(key==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mInput);
    }
    else if(key==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<ICollisionBody>(&mCollisionBody);
        GetOwner()->PcQueryInterface<IRigidBody>(&mRB);
    }
    else if(key==BEHAVIOR_MECHANIC_ENGINE.GetHash32())
    {
        GetOwner()->PcQueryInterface<IEngine>(&mIEngine);
    }
}

#include <cmath>
float VU0_Atan2(float opposite,float adjacent);

void SuspensionSpline::DoSteering(State& state,UMath::Vector3& right,UMath::Vector3& left)
{
    float steering=0.0f;
    if(state.speed>1.0f)
    {
        float a=state.local_vel.z;
        if(a<0.0f) a=-a;
        steering=VU0_Atan2(state.local_vel.x,a);
        if(state.local_vel.z<0.0f) steering=-steering;
    }
    float a=(state.local_vel.z)*0.019999999552965164f;
    if(a<0.0f) a=-a;
    steering*=1.0f-a*0.800000011920929f;
    steering*=1.0f-(mNISSteeringWeight);
    steering=(mNISSteering)*mNISSteeringWeight+steering;
    mSteering=static_cast<float>(steering);
    const float maximum=mMaxSteering;
    const float minimum=-mMaxSteering;
    if(!(steering<maximum)) steering=maximum;
    if(minimum>steering) steering=minimum;
    mSteering=static_cast<float>(steering);
    right.y=0.0f;
    right.z=static_cast<float>(std::cos(steering*6.2831854820251465f));
    right.x=static_cast<float>(std::sin(steering*6.2831854820251465f));
    PcRotateVector3ByMatrix4(right,state.matrix,right);
    left.x=right.x;left.y=right.y;left.z=right.z;
}

// Native00690E50 contains only inherited SimSurface destruction.
SuspensionSpline::Tire::~Tire() {}

// Native00690D60 is RET4; original own procedure014E2758.
void SuspensionSpline::Tire::EndFrame(float dT ) {}

// Native006B30C0..006B3467; no read of the original sp parameter.
SuspensionSpline::SuspensionSpline(const BehaviorParams& bp,const SuspensionParams& sp )
    : Chassis(bp),INISCarControl(bp.fowner),mTireInfo(GetOwner(),0),
      mSuspensionInfo(GetOwner(),0),mDrivetrainInfo(GetOwner(),0),
      mRB(0),mCollisionBody(0),mInput(0),mNumWheelsOnGround(0),
      mMaxSteering(0.125f),mSteering(0.0f),mNISSteering(0.0f),mNISSteeringWeight(0.0f),
      mTimeInAir(0.0f),mBurnout(0.0f),mBrakeLockFront(false),mBrakeLockRear(false),
      mConstraint(60.0f),mNISPosition(UMath::Matrix4::kIdentity),
      mAnimatedPitchLength(0.0f),mAnimatedPitch(0.0f),mAnimatedPitchDelta(0.0f),mAnimatedPitchTime(0.0f),
      mAnimatedRollLength(0.0f),mAnimatedRoll(0.0f),mAnimatedRollDelta(0.0f),mAnimatedRollTime(0.0f),
      mAnimatedShakeLength(0.0f),mAnimatedShakeCycleRate(0.0f),mAnimatedShakeRamp(0.0f),
      mAnimatedShake(0.0f),mAnimatedShakeDelta(0.0f),mAnimatedShakeTime(0.0f)
{
    EnableProfile("SuspensionSpline");
    mRB=GetOwner()->PcQueryInterface<IRigidBody>();
    mCollisionBody=GetOwner()->PcQueryInterface<ICollisionBody>();
    mInput=GetOwner()->PcQueryInterface<IInput>();
    mIEngine=GetOwner()->PcQueryInterface<IEngine>();
    for(int i=0;i<4;++i)
    {
        const float diameter=Physics::Info::WheelDiameter(mTireInfo,i<2);
        void* memory=Wheel::operator new(sizeof(Tire));Tire* tire=0;
        if(memory)
        {
            try {tire=::new(memory) Tire(static_cast<float>(static_cast<long double>(diameter)*0.5f));}
            catch(...) {Wheel::operator delete(memory,sizeof(Tire));throw;}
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

void bBreak();

// Native006B6C90..006B6D26; original trivial sp copy is PC-dead.
Behavior* SuspensionSpline::Construct(const BehaviorParams& params)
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
    return new SuspensionSpline(params,sp);
}

// Original prototype and CRT008886B0, native storage00938348.
Behavior::Prototype __SuspensionSpline(UCrc32("SuspensionSpline"),&SuspensionSpline::Construct);

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(SuspensionSpline)==0x190,"PC SuspensionSpline allocation geometry");
static_assert(sizeof(SuspensionSpline::Tire)==0xE8,"PC SuspensionSpline tire geometry");
#endif

// Native006A0100..006A0142, receiver is the INISCarControl subobject.
void SuspensionSpline::RestoreState()
{
    mInput->ClearInput();
    mBurnout=0.0f;mBrakeLockFront=false;mBrakeLockRear=false;mConstraint=60.0f;
    mNISSteering=0.0f;mNISSteeringWeight=0.0f;
    INISCarEngine* engine;
    GetOwner()->PcQueryInterface<INISCarEngine>(&engine);
    if(engine)engine->RestoreState();
}

// Original own definition0155F810; native inline conversion in all three
// animation setters. The common wrapper adds no independent source credit.
float SuspensionSpline::AngleToAIAngle(float x)
{
    return static_cast<float>(static_cast<long double>(x)*0.000030517578125f);
}

// Native006AE4B0..006AE56E.
void SuspensionSpline::SetAnimPitch(float dip,float time)
{
    mAnimatedPitchLength=time;mAnimatedPitchTime=0.0f;mAnimatedPitch=0.0f;
    float length;GetWheelBase(0,&length);
    const float halfLength=static_cast<float>((length)*0.5f);
    if(dip<0.0f)mAnimatedPitchDelta=-AngleToAIAngle(static_cast<float>(bATan(halfLength,-dip)));
    else mAnimatedPitchDelta=AngleToAIAngle(static_cast<float>(bATan(halfLength,dip)));
}

// Native006AE570..006AE62E.
void SuspensionSpline::SetAnimRoll(float dip,float time)
{
    mAnimatedRollLength=time;mAnimatedRollTime=0.0f;mAnimatedRoll=0.0f;
    float width;GetWheelBase(&width,0);
    const float halfWidth=static_cast<float>((width)*0.5f);
    if(dip<0.0f)mAnimatedRollDelta=-AngleToAIAngle(static_cast<float>(bATan(halfWidth,-dip)));
    else mAnimatedRollDelta=AngleToAIAngle(static_cast<float>(bATan(halfWidth,dip)));
}

// Native006AE630..006AE702.
void SuspensionSpline::SetAnimShake(float dip,float cycleRate,float cycleRamp,float time)
{
    mAnimatedShakeLength=time;mAnimatedShakeCycleRate=cycleRate;mAnimatedShakeRamp=cycleRamp;
    mAnimatedShakeTime=0.0f;mAnimatedShake=0.0f;
    float width;GetWheelBase(&width,0);
    const float halfWidth=static_cast<float>((width)*0.5f);
    if(dip<0.0f)mAnimatedShakeDelta=-AngleToAIAngle(static_cast<float>(bATan(halfWidth,-dip)));
    else mAnimatedShakeDelta=AngleToAIAngle(static_cast<float>(bATan(halfWidth,dip)));
}

// Native00690EA0..0069110C, preserving native elapsed-time spills,
// half-length weighting, integer cycle/ramp truncation and bCos phase.
void SuspensionSpline::NISCarTweaks(float dT)
{
    if(mAnimatedPitchLength!=0.0f)
    {
        const float elapsed=(dT)+mAnimatedPitchTime;
        const float elapsedSpill=static_cast<float>(elapsed);mAnimatedPitchTime=elapsedSpill;
        if(elapsed<mAnimatedPitchLength)
        {
            const float halfLength=(mAnimatedPitchLength)*0.5f;
            float timePos=(elapsedSpill)*0.5f;
            if(elapsedSpill>halfLength)timePos=halfLength-timePos;
            mAnimatedPitch=static_cast<float>((timePos/halfLength)*mAnimatedPitchDelta);
        }
        else {mAnimatedPitch=0.0f;mAnimatedPitchLength=0.0f;}
    }
    if(mAnimatedRollLength!=0.0f)
    {
        const float elapsed=(dT)+mAnimatedRollTime;
        const float elapsedSpill=static_cast<float>(elapsed);mAnimatedRollTime=elapsedSpill;
        if(elapsed<mAnimatedRollLength)
        {
            const float halfLength=(mAnimatedRollLength)*0.5f;
            float timePos=(elapsedSpill)*0.5f;
            if(elapsedSpill>halfLength)timePos=halfLength-timePos;
            mAnimatedRoll=static_cast<float>((timePos/halfLength)*mAnimatedRollDelta);
        }
        else {mAnimatedRoll=0.0f;mAnimatedRollLength=0.0f;}
    }
    if(mAnimatedShakeLength!=0.0f&&mAnimatedShakeCycleRate!=0.0f)
    {
        const float elapsed=(dT)+mAnimatedShakeTime;
        const float elapsedSpill=static_cast<float>(elapsed);mAnimatedShakeTime=elapsedSpill;
        if(elapsed<mAnimatedShakeLength)
        {
            const float inverseCycle=1.0f/mAnimatedShakeCycleRate;
            const float totalCycles=static_cast<float>(static_cast<int>(static_cast<long long>(inverseCycle*mAnimatedShakeLength)));
            const float cycleCount=static_cast<float>(static_cast<int>(static_cast<long long>((elapsedSpill)*inverseCycle)));
            const float rampCycles=static_cast<float>(static_cast<int>(static_cast<long long>(inverseCycle*mAnimatedShakeRamp+0.9900000095367432f)));
            const float cycleTime=(elapsedSpill)-(cycleCount)*mAnimatedShakeCycleRate;
            float ramp=1.0f;
            if(rampCycles>0.0f)
            {
                if(cycleCount<rampCycles)ramp=static_cast<float>((cycleCount)/rampCycles);
                else if((totalCycles)-rampCycles<cycleCount)
                    ramp=static_cast<float>(((totalCycles)-cycleCount)/rampCycles);
            }
            const int phase=static_cast<int>(static_cast<long long>(cycleTime*inverseCycle*23592960.0f));
            const unsigned short angle=static_cast<unsigned short>(phase/360);
            mAnimatedShake=static_cast<float>((bCos(angle))*mAnimatedShakeDelta*ramp);
        }
        else {mAnimatedShake=0.0f;mAnimatedShakeDelta=0.0f;mAnimatedShakeRamp=0.0f;mAnimatedShakeLength=0.0f;}
    }
}

void MATRIX4_multxrot(const UMath::Matrix4*,float,UMath::Matrix4*);
void MATRIX4_multzrot(const UMath::Matrix4*,float,UMath::Matrix4*);

// Native00691110..00691550. The initial placement and subsequent horizontal
// path/velocity/orientation updates retain their different original effects.
bool SuspensionSpline::SetNISPosition(const UMath::Matrix4& position,bool initial,float dT)
{
    NISCarTweaks(dT);
    if(initial)
    {
        const UMath::Vector3 initialPosition={position.v3.x,position.v3.y,position.v3.z};
        const UMath::Vector3 initialForward={position.v2.x,position.v2.y,position.v2.z};
        const bool success=GetVehicle()->SetVehicleOnGround(initialPosition,initialForward);
        GetVehicle()->SetSpeed(0.0f);
        mNISPosition=position;
        mRB->SetLinearVelocity(UMath::Vector3::kZero);
        mRB->SetAngularVelocity(UMath::Vector3::kZero);
        RestoreState();
        return success;
    }
    (void)VU0_Atan2(position.v2.z,-position.v2.x);
    float angular_velocity_y;
    UMath::Vector3 linear_velocity_xz;
    if(dT>0.0000009999999974752427f)
    {
        const float deltaX=(position.v3.x)-mNISPosition.v3.x;
        const float deltaZ=(position.v3.z)-mNISPosition.v3.z;
        const float inverseTime=1.0f/dT;
        const float inverseTimeSpill=static_cast<float>(inverseTime);
        linear_velocity_xz.x=static_cast<float>(inverseTime*deltaX);
        linear_velocity_xz.z=static_cast<float>(inverseTime*deltaZ);
        const float oldHeading=VU0_Atan2(mNISPosition.v2.z,-mNISPosition.v2.x);
        const float heading=VU0_Atan2(position.v2.z,-position.v2.x);
        const float deltaRotation=heading*6.2831854820251465f-(oldHeading)*6.2831854820251465f;
        angular_velocity_y=static_cast<float>(deltaRotation*inverseTimeSpill);
    }
    else {linear_velocity_xz.x=0.0f;linear_velocity_xz.z=0.0f;angular_velocity_y=0.0f;}
    mNISPosition=position;
    UMath::Vector3 pos=mRB->GetPosition();pos.x=mNISPosition.v3.x;pos.z=mNISPosition.v3.z;mRB->SetPosition(pos);
    UMath::Vector3 vel=mRB->GetLinearVelocity();vel.x=linear_velocity_xz.x;vel.z=linear_velocity_xz.z;mRB->SetLinearVelocity(vel);
    UMath::Vector3 avel=mRB->GetAngularVelocity();avel.y=angular_velocity_y;mRB->SetAngularVelocity(avel);
    UMath::Matrix4 matrix;mRB->GetMatrix4(matrix);
    UMath::Vector4 cross;PcCrossUMathVector4XYZ(matrix.v1,mNISPosition.v1,cross);
    const float clampedX=cross.x<1.0f?(-1.0f>cross.x?-1.0f:cross.x):1.0f;
    const float pitch=static_cast<float>(std::asin((clampedX))*0.15915493667125702f);
    const float clampedZ=cross.z<1.0f?(-1.0f>cross.z?-1.0f:cross.z):1.0f;
    const float roll=std::asin((clampedZ))*0.15915493667125702f;
    const float limit=(mConstraint)*0.0013888889225199819f;
    const float upper=static_cast<float>(limit),lower=static_cast<float>(-limit);
    float clampedRoll=roll<upper?roll:upper;if(lower>clampedRoll)clampedRoll=lower;
    float clampedPitch=pitch<upper?pitch:upper;if(lower>clampedPitch)clampedPitch=lower;
    if(roll!=clampedRoll)MATRIX4_multzrot(&matrix,static_cast<float>(roll-clampedRoll),&matrix);
    if(pitch!=clampedPitch)MATRIX4_multxrot(&matrix,static_cast<float>((pitch)-clampedPitch),&matrix);
    UMath::Matrix4 invorient=matrix;::OrthoInverse(invorient);
    UMath::Matrix4 localmatrix;VU0_MATRIX4_mult(invorient,mNISPosition,localmatrix);
    const float deltaRotation=VU0_Atan2(localmatrix.v2.x,localmatrix.v2.z);
    VU0_MATRIX4setyrot(localmatrix,deltaRotation);
    VU0_MATRIX4_mult(localmatrix,matrix,matrix);
    mRB->SetOrientation(matrix);
    return true;
}

extern "C" float rsqrt(float);
namespace VehicleSystem { extern float ENABLE_ROLL_STOPS_THRESHOLD; }

// Native006AE710..006AF43D. NIS suspension keeps the vertical resultant
// and pitch/roll torque while the path controller supplies horizontal motion.
#pragma inline_depth(0)
void SuspensionSpline::DoWheelForces(State& state)
{
    const float dT=state.time;
    UMath::Vector3 steerR=UMath::Vector3::kZero,steerL=UMath::Vector3::kZero;
    DoSteering(state,steerR,steerL);
    const float mass=state.mass;
    unsigned int wheelsOnGround=0;float maxDelta=0.0f;
    UMath::Vector3 cog;PcRotateVector3ByMatrix4(state.cog,state.matrix,cog);
    (void)Sim::GetTime();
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
    sway_stiffness[0]=static_cast<float>(frontDifference);sway_stiffness[1]=static_cast<float>(-frontDifference);
    sway_stiffness[2]=static_cast<float>(((mTires[2]->GetCompression())-mTires[3]->GetCompression())*rearSway);
    sway_stiffness[3]=-sway_stiffness[2];
    const UMath::Vector4 steering_normals[4]={
        {steerL.x,steerL.y,steerL.z,1.0f},{steerR.x,steerR.y,steerR.z,1.0f},
        {state.matrix.v2.x,state.matrix.v2.y,state.matrix.v2.z,1.0f},
        {state.matrix.v2.x,state.matrix.v2.y,state.matrix.v2.z,1.0f}
    };
    UMath::Vector3 cg;PcTransformPoint3ByMatrix4(state.cog,state.matrix,cg);
    UMath::Vector3 total_force=UMath::Vector3::kZero,total_torque=UMath::Vector3::kZero;
    bool resolve=false;
    for(unsigned int i=0;i<4;++i)
    {
        const unsigned int axle=i>>1;Tire& wheel=*mTires[i];
        wheel.UpdatePosition(state.angular_vel,state.linear_vel,state.matrix,cog,state.time,
            wheel.GetRadius(),true,state.collider,static_cast<float>((state.dimension.y)*2.0f));
        const UMath::Vector4& groundNormal=wheel.GetNormal();
        const UMath::Vector4& forwardNormal=steering_normals[i];
        // Native spills both products before each subtraction, and reuses
        // these same six products for the contact-load projection below.
        const float zy=static_cast<float>((forwardNormal.z)*groundNormal.y);
        const float yz=static_cast<float>((forwardNormal.y)*groundNormal.z);
        const float xz=static_cast<float>((forwardNormal.x)*groundNormal.z);
        const float zx=static_cast<float>((forwardNormal.z)*groundNormal.x);
        const float yx=static_cast<float>((forwardNormal.y)*groundNormal.x);
        const float xy=static_cast<float>((forwardNormal.x)*groundNormal.y);
        UMath::Vector3 lateralNormal={static_cast<float>((zy)-yz),
            static_cast<float>((xz)-zx),static_cast<float>((yx)-xy)};
        PcNormalizeUMathVector3Threshold(lateralNormal,lateralNormal);
        const float penetration=groundNormal.w;
        const float alignment=((groundNormal.y)*state.matrix.v1.y+
            (groundNormal.z)*state.matrix.v1.z)+(groundNormal.x)*state.matrix.v1.x;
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
            maxDelta=maxDelta>delta?maxDelta:static_cast<float>(delta);newCompression=max_compression;
        }
        if(newCompression>0.0f&&upness>VehicleSystem::ENABLE_ROLL_STOPS_THRESHOLD)
        {
            ++wheelsOnGround;
            float rise=((newCompression)-wheel.GetCompression())/dT;
            const float riseSpill=static_cast<float>(rise);
            if(shock_valving[axle]>0.0000009999999974752427f&&shock_digression[axle]<1.0f)
            {
                const float absoluteRise=rise<0.0f?-rise:rise;
                const float absoluteRiseSpill=static_cast<float>(absoluteRise);
                if(absoluteRise>shock_valving[axle])
                {
                    rise=std::pow((absoluteRiseSpill)/shock_valving[axle],shock_digression[axle])*shock_valving[axle];
                    if(!(riseSpill>0.0f))rise=-rise;
                }
            }
            const float spring=static_cast<float>(((newCompression)*progression[axle]+1.0f)*spring_specs[axle]*newCompression);
            float damp=rise*(rise>0.0f?shock_specs[axle]:shock_ext_specs[axle]);
            if(damp>(mass)*mSuspensionInfo.SHOCK_BLOWOUT()*9.8100004196167f)damp=0.0f;
            float springForce=(damp+sway_stiffness[i])+spring;if(!(springForce>0.0f))springForce=0.0f;
            const UMath::Vector3 verticalForce={
                static_cast<float>(springForce*state.matrix.v1.x),static_cast<float>(springForce*state.matrix.v1.y),static_cast<float>(springForce*state.matrix.v1.z)
            };
            UMath::Vector3 c={static_cast<float>((yz)-zy),
                static_cast<float>((zx)-xz),static_cast<float>((xy)-yx)};
            const UMath::Vector3 projectedNormal={
                static_cast<float>((c.y)*forwardNormal.z-(c.z)*forwardNormal.y),
                static_cast<float>((c.z)*forwardNormal.x-(forwardNormal.z)*c.x),
                static_cast<float>((forwardNormal.y)*c.x-(c.y)*forwardNormal.x)
            };
            const float d2=((projectedNormal.z)*groundNormal.z+
                (projectedNormal.y)*groundNormal.y)+(projectedNormal.x)*groundNormal.x;
            const float loadScale=d2*4.0f-3.0f;
            const float load=static_cast<float>(springForce*(loadScale>0.30000001192092896f?loadScale:0.30000001192092896f));
            const UMath::Vector3& wp=wheel.GetVelocity();
            const float lateralVelocity=static_cast<float>(((lateralNormal.z)*wp.z+
                (lateralNormal.x)*wp.x)+(lateralNormal.y)*wp.y);
            const float forwardVelocity=static_cast<float>(((forwardNormal.z)*wp.z+
                (forwardNormal.x)*wp.x)+(forwardNormal.y)*wp.y);
            const float inverseTime=1.0f/state.time;
            const UMath::Vector3 local_acc={
                static_cast<float>(((lateralVelocity)-wheel.GetLateralSpeed())*inverseTime),0.0f,
                static_cast<float>(((forwardVelocity)-wheel.GetRoadSpeed())*inverseTime)
            };
            wheel.UpdateLoaded(lateralVelocity,forwardVelocity,load,state.time);
            const float wheelMass=(state.mass)*0.25f;
            const float localForceX=wheelMass*local_acc.x,localForceY=wheelMass*0.0f,localForceZ=wheelMass*local_acc.z;
            const float lateralX=(lateralNormal.x)*-localForceX;
            const float lateralY=static_cast<float>((lateralNormal.y)*-localForceX);
            const float lateralZ=static_cast<float>((lateralNormal.z)*-localForceX);
            UMath::Vector3 lateralForce={static_cast<float>((forwardNormal.x)*localForceZ+lateralX),
                static_cast<float>((forwardNormal.y)*localForceZ+lateralY),
                static_cast<float>((forwardNormal.z)*localForceZ+lateralZ)};
            const float forceSquared=static_cast<float>((localForceY*localForceY+localForceZ*localForceZ)+localForceX*localForceX);
            const float forceMagnitude=rsqrt(forceSquared);
            float frictionZ=lateralForce.z;
            if(forceMagnitude>(load)*mTireInfo.STATIC_GRIP().At(axle))
            {
                const float ratio=((mTireInfo.DYNAMIC_GRIP().At(axle))/forceMagnitude)*load;
                lateralForce.x=static_cast<float>((lateralForce.x)*ratio);
                lateralForce.y=static_cast<float>((lateralForce.y)*ratio);
                frictionZ=ratio*lateralForce.z;
            }
            const UMath::Vector3 force={static_cast<float>((lateralForce.x)+verticalForce.x),
                static_cast<float>((lateralForce.y)+verticalForce.y),static_cast<float>(frictionZ+verticalForce.z)};
            const UMath::Vector3& arm=wheel.GetLocalArm();
            UMath::Vector3 p={arm.x,static_cast<float>(((arm.y)+wheel.GetCompression())-rideheight_specs[axle]),arm.z};
            PcTransformPoint3ByMatrix4(p,state.matrix,p);wheel.SetPosition(p);
            const float rx=(p.x)-cg.x,ry=(p.y)-cg.y,rz=(p.z)-cg.z;
            const UMath::Vector3 torque={static_cast<float>(ry*force.z-rz*force.y),
                static_cast<float>(rz*force.x-rx*force.z),static_cast<float>(rx*force.y-ry*force.x)};
            total_torque.x=static_cast<float>((total_torque.x)+torque.x);
            total_torque.y=static_cast<float>((torque.y)+total_torque.y);
            total_torque.z=static_cast<float>((torque.z)+total_torque.z);
            total_force.x=static_cast<float>((verticalForce.x)+total_force.x);
            total_force.y=static_cast<float>((total_force.y)+verticalForce.y);
            total_force.z=static_cast<float>((verticalForce.z)+total_force.z);
            resolve=true;
        }
        else {wheel.SetForce(UMath::Vector3::kZero);wheel.UpdateFree(dT);}
        if(newCompression==0.0f)wheel.IncAirTime(dT);else wheel.SetAirTime(0.0f);
        wheel.SetCompression(newCompression);
    }
    if(resolve)
    {
        mRB->ConvertWorldToLocal(total_torque,false);mRB->ConvertWorldToLocal(total_force,false);
        total_torque.y=0.0f;total_force.x=0.0f;total_force.z=0.0f;
        mRB->ConvertLocalToWorld(total_torque,false);mRB->ConvertLocalToWorld(total_force,false);
        mRB->Resolve(total_force,total_torque);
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

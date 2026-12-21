#include "../Behavior.h"
#include <cmath>
#include <new>
#include "../../../../pc/src/GraphicsEncodedIntegers.h"
#include "../../physics/PhysicsInfo.hpp"
#include "Chassis.h"
#include "../../Sim/Simulation.h"
#include "../../input/ISteeringWheel.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../frontend/database/FEDatabase.hpp"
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
// Original named members; complete inherited/attribute/container ABI remains partial.
class SuspensionRacer : public Chassis, public Sim::Collision::IListener, public IAttributeable, private Debugable {
public:
    // Original raw Differential32-byte type, FDR24 014A45A4.
    struct Differential {
        float angular_vel[2];
        int has_traction[2];
        float bias0,factor,torque_split[2];
        Differential();
        void CalcSplit(bool locked);
    };
    struct Drift { enum eState { D_OUT,D_ENTER,D_IN,D_EXIT }; eState State; float Value; Drift(); void Reset(); };
    class Burnout { public: Burnout(); void Update(float,float,float,int,float); int GetState() const; float GetTraction() const; void Reset();
    private:
        void SetState(int state); void SetBurnOutTime(float time); void SetTraction(float traction);
        float GetBurnOutTime(); float DecBurnOutTime(float dT); void ClearBurnOutAllow(); float IncBurnOutAllow(float dT);
        int mState; float mBurnOutTime,mTraction,mBurnOutAllow; };
    struct Steering { float Previous; float Wheels[2]; float Maximum,LastMaximum,LastInput;
        AverageWindow InputAverage,InputSpeedCoeffAverage; float CollisionTimer,WallNoseTurn,WallSideTurn,YawControl;
        Steering(); void Reset(); };
    class Tire : public Wheel {
public:
    enum LastRotationSign { WAS_POSITIVE,WAS_ZERO,WAS_NEGATIVE };
    float GetTraction() const; float GetRadius() const; float GetAngularVelocity() const; void SetAngularVelocity(float);
    float GetLoad() const; float GetCurrentSlip() const; float GetLateralSpeed() const;
    float GetSlipAngle() const;
    float GetToleratedSlip() const;
    float GetRoadSpeed() const; void MatchSpeed(float);
    bool IsBrakeLocked() const;
    Tire(float,int,const Attrib::Gen::tires*,const Attrib::Gen::brakes*);
    ~Tire();
    void BeginFrame(float,float,float,float); void UpdateFree(float);
    float UpdateLoaded(float,float,float,float,float);
    void CheckForBrakeLock(float); void CheckSign();
    void SetBottomOutTime(float time);
private:
    float ComputeLateralForce(float load,float slip_angle);
    float GetPilotFactor(float speed);
private:
    float mRadius,mBrake,mEBrake,mAV,mLoad,mLateralForce,mLongitudeForce,mDriveTorque,mBrakeTorque,mLateralBoost,mTractionBoost,mSlip,mLastTorque;
    int mWheelIndex; float mRoadSpeed; const Attrib::Gen::tires* mSpecs; const Attrib::Gen::brakes* mBrakes;
    float mAngularAcc; int mAxleIndex; float mTraction,mBottomOutTime,mSlipAngle; UMath::Vector2 mTractionCircle;
    float mMaxSlip,mGripBoost,mDriftFriction,mLateralSpeed; bool mBrakeLocked; LastRotationSign mLastSign; float mDragReduction;
public:
    void SetBrake(float brake);
public:
    void SetEBrake(float ebrake);
public:
    float GetEBrake() const;
public:
    void SetLateralBoost(float f);
public:
    void ScaleTractionBoost(float scale);
public:
    void SetDriftFriction(float scale);
public:
    void ApplyDriveTorque(float torque);
public:
    void ApplyBrakeTorque(float torque);
public:
    float GetTotalTorque() const;
public:
    float GetDriveTorque() const;
public:
    float GetLongitudeForce() const;
public:
    bool IsSteeringWheel() const;
public:
    void SetTractionCircle(const UMath::Vector2& circle);
public:
    bool IsSlipping() const;
    };
    SuspensionRacer(const BehaviorParams&,const SuspensionParams&); ~SuspensionRacer() ;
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
    virtual void OnDebugDraw();
    float GetRideHeight(unsigned int) const ;
protected:
    void OnBehaviorChange(const UCrc32&) ;
    float CalculateSteeringSpeed(Chassis::State& state);
    float CalculateMaxSteering(Chassis::State& state, ISteeringWheel::SteeringType steer_type);
    bool RearWheelDrive() const;
    bool FrontWheelDrive() const;
    float DoAISteering(Chassis::State& state);
    float DoHumanSteering(Chassis::State& state);
    void DoWallSteer(Chassis::State& state);
    void DoSteering(Chassis::State& state,UMath::Vector3& right,UMath::Vector3& left);
    void DoDriveForces(Chassis::State& state);
    void DoWheelForces(Chassis::State& state);
    void TuneWheelParams(Chassis::State& state);
    void DoDrifting(const Chassis::State& state);
    Tire& GetWheel(unsigned int); const Tire& GetWheel(unsigned int) const;
private:
    bool PcIsDrivenWheel(unsigned int index) const;
    float CalcYawControlLimit(float speed) const;
    void CreateTires();
    BehaviorSpecsPtr<Attrib::Gen::tires> mTireInfo;
    BehaviorSpecsPtr<Attrib::Gen::brakes> mBrakeInfo;
    BehaviorSpecsPtr<Attrib::Gen::chassis> mSuspensionInfo;
    BehaviorSpecsPtr<Attrib::Gen::transmission> mTranyInfo;
    IRigidBody* mRB; ICollisionBody* mCollisionBody; ITransmission* mTransmission; IHumanAI* mHumanAI;
    float mGameBreaker; unsigned int mNumWheelsOnGround; float mLastGroundCollision;
    Drift mDrift; Burnout mBurnOut; Steering mSteering;
    Tire* mTires[4];
};


float SuspensionRacer::GetWheelTraction(unsigned int index) const
{
    return mTires[index]->GetTraction();
}


inline float SuspensionRacer::Tire::GetTraction() const
{
    return mTraction;
}


float SuspensionRacer::GetWheelRadius(unsigned int index) const
{
    return mTires[index]->GetRadius();
}


inline float SuspensionRacer::Tire::GetRadius() const
{
    return mRadius;
}


float SuspensionRacer::GetWheelSlip(unsigned int index) const
{
    return mTires[index]->GetCurrentSlip();
}


inline float SuspensionRacer::Tire::GetCurrentSlip() const
{
    return mSlip;
}


float SuspensionRacer::GetToleratedSlip(unsigned int index) const
{
    return mTires[index]->GetToleratedSlip();
}


inline float SuspensionRacer::Tire::GetToleratedSlip() const
{
    return mMaxSlip;
}


float SuspensionRacer::GetWheelSkid(unsigned int index) const
{
    return mTires[index]->GetLateralSpeed();
}


inline float SuspensionRacer::Tire::GetLateralSpeed() const
{
    return mLateralSpeed;
}


float SuspensionRacer::GetWheelLoad(unsigned int index) const
{
    return mTires[index]->GetLoad();
}


inline float SuspensionRacer::Tire::GetLoad() const
{
    return mLoad;
}


float SuspensionRacer::GetWheelSlipAngle(unsigned int index) const
{
    return mTires[index]->GetSlipAngle();
}


inline float SuspensionRacer::Tire::GetSlipAngle() const
{
    return mSlipAngle;
}


const UMath::Vector3& SuspensionRacer::GetWheelPos(unsigned int index) const
{
    return mTires[index]->GetPosition();
}


const UMath::Vector3& SuspensionRacer::GetWheelLocalPos(unsigned int index) const
{
    return mTires[index]->GetLocalArm();
}


float SuspensionRacer::GetCompression(unsigned int index) const
{
    return mTires[index]->GetCompression();
}


const UMath::Vector4& SuspensionRacer::GetWheelRoadNormal(unsigned int index) const
{
    return mTires[index]->GetNormal();
}


const SimSurface& SuspensionRacer::GetWheelRoadSurface(unsigned int index) const
{
    return mTires[index]->GetSurface();
}


const UMath::Vector3& SuspensionRacer::GetWheelVelocity(unsigned int index) const
{
    return mTires[index]->GetVelocity();
}


bool SuspensionRacer::IsWheelOnGround(unsigned int i) const
{
    return mTires[i]->IsOnGround();
}


float SuspensionRacer::GetWheelRoadHeight(unsigned int index) const
{
    return mTires[index]->GetNormal().w;
}


unsigned int SuspensionRacer::GetNumWheels() const
{
    return 4;
}


int SuspensionRacer::GetNumWheelsOnGround() const
{
    return static_cast<int>(mNumWheelsOnGround);
}


void SuspensionRacer::ApplyVehicleEntryForces(bool,const UMath::Vector3&,bool)
{

}


void SuspensionRacer::SetWheelAngularVelocity(int index,float velocity)
{
    mTires[index]->SetAngularVelocity(velocity);
}


inline void SuspensionRacer::Tire::SetAngularVelocity(float velocity)
{
    mAV=velocity;
}


float SuspensionRacer::GetWheelSteer(unsigned int wheel) const
{
    return wheel<2?mSteering.Wheels[wheel]*0.15915493667125702f:0.0f;
}


float SuspensionRacer::GetMaxSteering() const
{
    return mSteering.Maximum*0.0027777778450399637f;
}


UMath::Vector3 SuspensionRacer::GetWheelCenterPos(unsigned int i) const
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


float SuspensionRacer::GetWheelAngularVelocity(int index) const
{
    const Tire& tire=*mTires[index];
    if(tire.IsBrakeLocked()) return 0.0f;
    if(tire.IsOnGround() && !(tire.GetTraction()<1.0f)) return tire.GetRoadSpeed()/tire.GetRadius();
    return tire.GetAngularVelocity();
}


inline bool SuspensionRacer::Tire::IsBrakeLocked() const
{
    return mBrakeLocked;
}


inline float SuspensionRacer::Tire::GetRoadSpeed() const
{
    return mRoadSpeed;
}


inline float SuspensionRacer::Tire::GetAngularVelocity() const
{
    return mAV;
}


#pragma optimize("s", on)
#pragma inline_depth(0)
float SuspensionRacer::GetRideHeight(unsigned int idx) const
{
    const float ride=Chassis::GetRideHeight(idx);
    const Physics::Tunings* tunings=GetVehicle()->GetTunings();
    if(tunings) return tunings->Value[Physics::Tunings::RIDEHEIGHT]*0.02539999969303608f+ride;
    return ride;
}
#pragma inline_depth()
#pragma optimize("", on)


void SuspensionRacer::Tire::MatchSpeed(float speed)
{
    const long double angularVelocity=static_cast<long double>(speed)/mRadius;
    mRoadSpeed=speed;
    mBrakeLocked=false;
    mSlip=0.0f;
    mAngularAcc=0.0f;
    mLastTorque=0.0f;
    mBrake=0.0f;
    mEBrake=0.0f;
    mLateralSpeed=0.0f;
    mTraction=1.0f;
    mAV=static_cast<float>(angularVelocity);
}


void SuspensionRacer::Burnout::Reset()
{
    mTraction=1.0f;
    mState=0;
    mBurnOutTime=0.0f;
    mBurnOutAllow=0.0f;
}


void SuspensionRacer::Drift::Reset() { State=D_OUT; Value=0.0f; }


void SuspensionRacer::MatchSpeed(float speed)
{
    mTires[0]->MatchSpeed(speed);
    mTires[1]->MatchSpeed(speed);
    mTires[2]->MatchSpeed(speed);
    mTires[3]->MatchSpeed(speed);
    mBurnOut.Reset();
    mDrift.Reset();
}


void SuspensionRacer::OnDebugDraw() {}

// Original mutable YawFrictionBoost globals, own records014B3AB4..014B3AFC.
#pragma data_seg(".data$103")
float YawEBrakeThreshold=0.5f;
#pragma data_seg()
#pragma data_seg(".data$104")
float YawAngleThreshold=20.0f;
#pragma data_seg()
#pragma bss_seg(".bss$415")
float LowSpeedSpeed;
#pragma bss_seg()
#pragma data_seg(".data$100")
float HighSpeedSpeed=30.0f;
#pragma data_seg()
#pragma bss_seg(".bss$416")
float LowSpeedYawBoost;
#pragma bss_seg()
#pragma data_seg(".data$102")
float HighSpeedYawBoost=1.0f;
#pragma data_seg()
#pragma data_seg(".data$101")
float MaxYawBonus=0.3499999940395355f;
#pragma data_seg()


float YawFrictionBoost(float yaw,float ebrake,float speed,float yawcontrol,float grade)
{
    const float retval=static_cast<float>(std::fabs(grade))+1.0f;
    const float absoluteYaw=std::fabs(yaw);
    if (ebrake>YawEBrakeThreshold && absoluteYaw<static_cast<float>(YawAngleThreshold)*0.01745329238474369049072265625f)
        return static_cast<float>(retval);
    const float speed_factor=(static_cast<float>(speed)-LowSpeedSpeed)/(static_cast<float>(HighSpeedSpeed)-LowSpeedSpeed);
    const float boost=(static_cast<float>(HighSpeedYawBoost)-LowSpeedYawBoost)*speed_factor+LowSpeedYawBoost;
    float bonus=boost*absoluteYaw*yawcontrol;
    if (bonus>MaxYawBonus) bonus=MaxYawBonus;
    return static_cast<float>(retval+bonus);
}


SuspensionRacer::Tire::Tire(float radius,int index,const Attrib::Gen::tires* specs,const Attrib::Gen::brakes* brakes)
: Wheel(1),mRadius(radius>0.100000001490116119384765625f?radius:0.100000001490116119384765625f),mBrake(0),mEBrake(0),mAV(0),mLoad(0),mLateralForce(0),mLongitudeForce(0),mDriveTorque(0),mBrakeTorque(0),mLateralBoost(1),mTractionBoost(1),mSlip(0),mLastTorque(0),mWheelIndex(index),mRoadSpeed(0),mSpecs(specs),mBrakes(brakes),mAngularAcc(0),mAxleIndex(index>>1),mTraction(1),mBottomOutTime(0),mSlipAngle(0),mMaxSlip(0.5f),mGripBoost(1),mDriftFriction(1),mLateralSpeed(0),mBrakeLocked(false),mLastSign(WAS_ZERO),mDragReduction(0)
{mTractionCircle.x=1.0f;mTractionCircle.y=1.0f;}


void SuspensionRacer::Tire::BeginFrame(float max_slip,float grip_boost,float traction_boost,float drag_reduction)
{
    mMaxSlip=max_slip;
    mDriveTorque=0.0f;
    mBrakeTorque=0.0f;
    mForce=UMath::Vector3::kZero;
    mLateralForce=0.0f;
    mLongitudeForce=0.0f;
    const UMath::Vector2 circle={1.0f,1.0f};
    mTractionCircle=circle;
    mTractionBoost=traction_boost;
    mGripBoost=grip_boost;
    mDriftFriction=1.0f;
    mDragReduction=drag_reduction;
}

// Original global014A5A98; PC008F8AB0 initialized10.0.
#pragma data_seg(".data$096")
float WheelMomentOfInertia=10.0f;
#pragma data_seg()


void SuspensionRacer::Tire::SetBrake(float brake)
{mBrake=brake;}


void SuspensionRacer::Tire::SetEBrake(float ebrake)
{mEBrake=ebrake;}


float SuspensionRacer::Tire::GetEBrake() const
{return mEBrake;}


void SuspensionRacer::Tire::SetLateralBoost(float f)
{mLateralBoost=f;}


void SuspensionRacer::Tire::ScaleTractionBoost(float scale)
{mTractionBoost=static_cast<float>(static_cast<long double>(scale)*mTractionBoost);}


void SuspensionRacer::Tire::SetDriftFriction(float scale)
{mDriftFriction=scale;}


void SuspensionRacer::Tire::ApplyDriveTorque(float torque)
{if(!mBrakeLocked)mDriveTorque=static_cast<float>(static_cast<long double>(torque)+mDriveTorque);}


void SuspensionRacer::Tire::ApplyBrakeTorque(float torque)
{if(!mBrakeLocked)mBrakeTorque=static_cast<float>(static_cast<long double>(torque)+mBrakeTorque);}


float SuspensionRacer::Tire::GetTotalTorque() const
{return static_cast<float>(static_cast<long double>(mBrakeTorque)+mDriveTorque);}


float SuspensionRacer::Tire::GetDriveTorque() const
{return mDriveTorque;}


float SuspensionRacer::Tire::GetLongitudeForce() const
{return mLongitudeForce;}


bool SuspensionRacer::Tire::IsSteeringWheel() const
{return mWheelIndex<2;}


void SuspensionRacer::Tire::SetTractionCircle(const UMath::Vector2& circle)
{mTractionCircle.x=circle.x;mTractionCircle.y=circle.y;}


bool SuspensionRacer::Tire::IsSlipping() const
{return mTraction<1.0f;}

// Original global records014A4B68/014A4B74; PC8F8A90/8F8A94.
float BrakingTorque=4.0f;
float EBrakingTorque=10.0f;


void SuspensionRacer::Tire::CheckForBrakeLock(float ground_force)
{
    static float StaticToDynamicBrakeForceRatio=1.2000000476837158203125f;
    static float BrakeLockAngularVelocityFactor=100.0f;
    const float bt=(mBrakes->BRAKES().At(mAxleIndex))*1.35580003261566162109375f*mBrakes->BRAKE_LOCK().At(mAxleIndex)*BrakingTorque*mBrake;
    const float ebt=(mBrakes->EBRAKE())*1.35580003261566162109375f*EBrakingTorque*mEBrake;
    const float available_torque=(bt+ebt)*StaticToDynamicBrakeForceRatio;
    const float absVelocity=mAV<0.0f?-(mAV):(mAV);
    if(available_torque>(mRadius)*ground_force+(BrakeLockAngularVelocityFactor)*absVelocity)
    {
        mBrakeLocked=available_torque>1.0f;
        mAV=0.0f;
    }
    else mBrakeLocked=false;
}


void SuspensionRacer::Tire::CheckSign()
{
    if(mLastSign==WAS_POSITIVE)
    {
        if(mAV<0.0f)mAV=0.0f;
    }
    else if(mLastSign==WAS_NEGATIVE && mAV>0.0f)mAV=0.0f;
    if(mAV>0.0000009999999974752427078783512115478515625f)mLastSign=WAS_POSITIVE;
    else if(mAV<-0.0000009999999974752427078783512115478515625f)mLastSign=WAS_NEGATIVE;
    else mLastSign=WAS_ZERO;
}


void SuspensionRacer::Tire::UpdateFree(float dT)
{
    mLoad=0.0f;mSlip=0.0f;mTraction=0.0f;mSlipAngle=0.0f;
    CheckForBrakeLock(0.0f);
    if(mBrakeLocked){mAngularAcc=0.0f;mAV=0.0f;}
    else
    {
        float brakingTorque=(mBrakes->BRAKES().At(mAxleIndex))*1.35580003261566162109375f*BrakingTorque*mBrake;
        const float ebt=static_cast<float>((mBrakes->EBRAKE())*1.35580003261566162109375f*EBrakingTorque*mEBrake);
        if(mAV>0.0f)brakingTorque=-brakingTorque;
        float totalBrake=brakingTorque+mBrakeTorque;
        mBrakeTorque=static_cast<float>(totalBrake);
        totalBrake+=mAV>0.0f?-(ebt):(ebt);
        mBrakeTorque=static_cast<float>(totalBrake);
        const float acceleration=(totalBrake+mDriveTorque)/WheelMomentOfInertia;
        mAngularAcc=static_cast<float>(acceleration);
        mAV=static_cast<float>(acceleration*dT+mAV);
    }
    CheckSign();mLateralForce=0.0f;mLongitudeForce=0.0f;
}


void SuspensionRacer::Steering::Reset()
{
    Previous=0.0f;Wheels[1]=0.0f;Wheels[0]=0.0f;
    Maximum=45.0f;LastMaximum=45.0f;LastInput=0.0f;
    InputAverage.Reset(0.0f);InputSpeedCoeffAverage.Reset(0.0f);
    CollisionTimer=0.0f;WallNoseTurn=0.0f;WallSideTurn=0.0f;YawControl=1.0f;
}


void SuspensionRacer::Reset()
{
    IRigidBody& rigidBody=*GetOwner()->GetRigidBody();
    UMath::Vector3 vUp;rigidBody.GetUpVector(vUp);
    mGameBreaker=0.0f;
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
    mSteering.Reset();mBurnOut.Reset();mDrift.Reset();
}

namespace Sim { namespace Collision { void RemoveListener(IListener*); } }

// Complete original authored destructor; compiler deleting wrapper adds no source body.
SuspensionRacer::~SuspensionRacer()
{
    Sim::Collision::RemoveListener(this);
    for(int i=0;i<4;++i) delete mTires[i];
}

// Original steering tables014B0FD0..014B1090; PC serialized Table images.
float SteeringRangeData[10]={40.0f,20.0f,10.0f,5.5f,4.5f,3.25f,2.9000000953674316f,2.9000000953674316f,2.9000000953674316f,2.9000000953674316f};
Table SteeringRangeTable(SteeringRangeData,10,0.0f,160.0f);
float SteeringWheelRangeData[10]={45.0f,15.0f,11.0f,8.0f,7.0f,7.0f,7.0f,7.0f,7.0f,7.0f};
Table SteeringWheelRangeTable(SteeringWheelRangeData,10,0.0f,160.0f);
float SteeringInputRangeData[6]={1.0f,1.0f,1.100000023841858f,1.2000000476837158f,1.25f,1.350000023841858f};
Table SteeringRangeCoeffTable(SteeringInputRangeData,6,0.0f,1.0f);
float SteeringSpeedData[10]={1.0f,1.0f,1.0f,0.5600000023841858f,0.5f,0.3499999940395355f,0.30000001192092896f,0.30000001192092896f,0.30000001192092896f,0.30000001192092896f};
Table SteeringSpeedTable(SteeringSpeedData,10,0.0f,160.0f);
float SteeringInputSpeedData[6]={1.0f,1.0499999523162842f,1.100000023841858f,1.5f,2.200000047683716f,3.0999999046325684f};
Table SteeringInputSpeedCoeffTable(SteeringInputSpeedData,6,0.0f,10.0f);
float SteeringInputData[6]={1.0f,1.0499999523162842f,1.100000023841858f,1.2000000476837158f,1.2999999523162842f,1.399999976158142f};
Table SteeringInputCoeffTable(SteeringInputData,6,0.0f,1.0f);
float JoystickInputToSteerRemap1[21]={-1.0f,-0.7120000123977661f,-0.453000009059906f,-0.30300000309944153f,-0.2160000056028366f,-0.14800000190734863f,-0.11599999666213989f,-0.07999999821186066f,-0.061000000685453415f,-0.03400000184774399f,0.0f,0.03400000184774399f,0.061000000685453415f,0.07999999821186066f,0.11599999666213989f,0.14800000190734863f,0.2160000056028366f,0.30300000309944153f,0.453000009059906f,0.7120000123977661f,1.0f};
float JoystickInputToSteerRemap2[21]={-1.0f,-0.7360000014305115f,-0.5419999957084656f,-0.4000000059604645f,-0.2919999957084656f,-0.21400000154972076f,-0.1599999964237213f,-0.12300000339746475f,-0.07800000160932541f,-0.035999998450279236f,0.0f,0.035999998450279236f,0.07800000160932541f,0.12300000339746475f,0.1599999964237213f,0.21400000154972076f,0.2919999957084656f,0.4000000059604645f,0.5419999957084656f,0.7360000014305115f,1.0f};
float JoystickInputToSteerRemap3[21]={-1.0f,-0.800000011920929f,-0.6150000095367432f,-0.4830000102519989f,-0.3880000114440918f,-0.2879999876022339f,-0.2199999988079071f,-0.16099999845027924f,-0.11100000143051147f,-0.05700000002980232f,0.0f,0.05700000002980232f,0.11100000143051147f,0.16099999845027924f,0.2199999988079071f,0.2879999876022339f,0.3880000114440918f,0.4830000102519989f,0.6150000095367432f,0.800000011920929f,1.0f};
float JoystickInputToSteerRemapDrift[21]={-1.0f,-1.0f,-0.6880000233650208f,-0.492000013589859f,-0.3190000057220459f,-0.2280000001192093f,-0.1599999964237213f,-0.12300000339746475f,-0.08500000089406967f,-0.05000000074505806f,0.0f,0.05000000074505806f,0.08500000089406967f,0.12300000339746475f,0.1599999964237213f,0.2280000001192093f,0.3190000057220459f,0.492000013589859f,0.6880000233650208f,1.0f,1.0f};
Table SteerInputRemapTables[4]={
    Table(JoystickInputToSteerRemap1,21,-1.0f,1.0f),
    Table(JoystickInputToSteerRemap2,21,-1.0f,1.0f),
    Table(JoystickInputToSteerRemap3,21,-1.0f,1.0f),
    Table(JoystickInputToSteerRemapDrift,21,-1.0f,1.0f)
};
namespace Sim { float GetTime(); }

#pragma optimize("s", on)
#pragma inline_depth(1)
float SuspensionRacer::CalculateSteeringSpeed(Chassis::State& state)
{
    float steer_input=(state.steer_input-mSteering.LastInput)/state.time;
    float time_now=Sim::GetTime();
    mSteering.InputSpeedCoeffAverage.Record(
        SteeringInputSpeedCoeffTable.GetValue(std::fabs(steer_input)),time_now);
    const volatile double steeringDegrees=static_cast<double>(SteeringSpeedTable.GetValue(state.local_vel.z))*180.0f;
    const volatile float steer_speed=steeringDegrees*
        mSteering.InputSpeedCoeffAverage.GetValue();
    return SteeringInputCoeffTable.GetValue(std::fabs(mSteering.InputAverage.GetValue()))*steer_speed;
}
#pragma inline_depth()
#pragma optimize("", on)

float SuspensionRacer::DoAISteering(Chassis::State& state)
{
    mSteering.Maximum=45.0f;
    if(state.driver_style!=1)
        mSteering.Maximum=mTireInfo->STEERING()*45.0f;
    return state.steer_input*mSteering.Maximum*0.00277777784503996372222900390625f;
}

inline void SuspensionRacer::Tire::SetBottomOutTime(float time)
{
    mBottomOutTime=time;
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/Itransmission.h"
void SuspensionRacer::OnBehaviorChange(const UCrc32& mechanic)
{
    Chassis::OnBehaviorChange(mechanic);
    const unsigned int key=mechanic.GetValue();
    if(key==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<ICollisionBody>(&mCollisionBody);
        GetOwner()->PcQueryInterface<IRigidBody>(&mRB);
    }
    else if(key==BEHAVIOR_MECHANIC_ENGINE.GetHash32())
    {
        GetOwner()->PcQueryInterface<ITransmission>(&mTransmission);
    }
    else if(key==BEHAVIOR_MECHANIC_AI.GetHash32())
    {
        GetOwner()->PcQueryInterface<IHumanAI>(&mHumanAI);
    }
}

void SuspensionRacer::DoSteering(Chassis::State& state,UMath::Vector3& right,UMath::Vector3& left)
{
    const float truesteer=(mHumanAI && mHumanAI->IsPlayerSteering())
        ? DoHumanSteering(state) : DoAISteering(state);
    UMath::Vector4 r4,l4;
    ComputeAckerman(truesteer,state,&l4,&r4);
    right.x=r4.x; right.y=r4.y; right.z=r4.z;
    left.x=l4.x; left.y=l4.y; left.z=l4.z;
    mSteering.Wheels[1]=r4.w;
    mSteering.Wheels[0]=l4.w;
    DoWallSteer(state);
}

#include "../../../bware/inc/bMath.hpp"
// Original burnout and tire load tables; native images8F8A70/8F8FA8.
#pragma data_seg(push, ".data$546")
float BurnOutCancelSlipValue=0.5f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$547")
float BurnOutYawCancel=0.5f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$548")
float BurnOutAllowTime=1.0f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$549")
float BurnOutMaxSpeed=20.0f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$550")
float BurnOutFishTailTime=2.0f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$551")
int BurnOutFishTails=6;
#pragma data_seg(pop)
GraphEntry<float> BurnoutFrictionData[6]={{0.0f,1.0f},{5.0f,0.800000011920929f},{9.0f,0.8999999761581421f},{12.600000381469727f,0.8330000042915344f},{17.100000381469727f,0.7200000286102295f},{25.0f,0.6499999761581421f}};
#pragma data_seg(push, ".data$554")
tGraph<float> BurnoutFrictionTable(BurnoutFrictionData,6);
#pragma data_seg(pop)
float ZeroDegreeTable[6]={0.0f,0.0f,0.0f,0.0f,0.0f,0.0f};
Table ZeroDegree(ZeroDegreeTable,6,0.0f,10.0f);
float TwoDegreeTable[6]={0.0f,1.2000000476837158f,2.299999952316284f,3.0f,3.0f,2.799999952316284f};
Table TwoDegree(TwoDegreeTable,6,0.0f,10.0f);
float FourDegreeTable[6]={0.0f,1.7000000476837158f,3.200000047683716f,4.300000190734863f,5.099999904632568f,5.199999809265137f};
Table FourDegree(FourDegreeTable,6,0.0f,10.0f);
float SixDegreeTable[6]={0.0f,1.7999999523162842f,3.5f,4.900000095367432f,5.800000190734863f,6.099999904632568f};
Table SixDegree(SixDegreeTable,6,0.0f,10.0f);
float EightDegreeTable[6]={0.0f,1.8300000429153442f,3.5999999046325684f,5.0f,5.960000038146973f,6.400000095367432f};
Table EightDegree(EightDegreeTable,6,0.0f,10.0f);
float TenDegreeTable[6]={0.0f,1.8600000143051147f,3.700000047683716f,5.099999904632568f,6.130000114440918f,6.699999809265137f};
Table TenDegree(TenDegreeTable,6,0.0f,10.0f);
float TwelveDegreeTable[6]={0.0f,1.899999976158142f,3.799999952316284f,5.199999809265137f,6.300000190734863f,7.099999904632568f};
Table TwelveDegree(TwelveDegreeTable,6,0.0f,10.0f);
Table* LoadSensitivityTable[7]={&ZeroDegree,&TwoDegree,&FourDegree,&SixDegree,&EightDegree,&TenDegree,&TwelveDegree};

void SuspensionRacer::Differential::CalcSplit(bool locked)
{
    if(!has_traction[0] || !has_traction[1] || locked || factor<=0.0f) {
        torque_split[0]=bias0;
        torque_split[1]=1.0f-bias0;
        return;
    }
    const float nativeBias1=1.0f-bias0;
    const float bias1=static_cast<float>(nativeBias1);
    const float av_0=static_cast<float>(nativeBias1*angular_vel[0]);
    const float nativeAV1=static_cast<float>(angular_vel[1])*bias0;
    const float av_1=static_cast<float>(nativeAV1);
    float magnitude=nativeAV1+av_0;
    if(magnitude<0.0f) magnitude=-magnitude;
    if(magnitude>9.999999974752427e-7f) {
        const float reciprocal=static_cast<float>(1.0f/magnitude);
        const float retain=1.0f-factor;
        torque_split[0]=static_cast<float>(static_cast<float>(PcScalarAbsoluteOrdered(av_1))*reciprocal*static_cast<long double>(factor)+
                                           static_cast<float>(retain)*bias0);
        torque_split[1]=static_cast<float>(static_cast<float>(PcScalarAbsoluteOrdered(av_0))*reciprocal*static_cast<long double>(factor)+
                                           static_cast<float>(retain)*bias1);
    } else {
        torque_split[0]=bias0;
        torque_split[1]=bias1;
    }
    torque_split[0]=PcClampScalarUpperFirst(torque_split[0],0.0f,1.0f);
    torque_split[1]=PcClampScalarUpperFirst(torque_split[1],0.0f,1.0f);
}

void SuspensionRacer::Burnout::Update(float dT,float speedmph,float max_slip,int max_slip_wheel,float yaw)
{
    if(mState) {
        if(speedmph>5.0f) {
            float turn=static_cast<float>(yaw)*6.2831854820251465f;
            if(turn<0.0f) turn=-turn;
            if(turn>BurnOutYawCancel) {
                Reset();
                return;
            }
        }
        if(max_slip<BurnOutCancelSlipValue) {
            const float allow=static_cast<float>(dT)+mBurnOutAllow;
            mBurnOutAllow=static_cast<float>(allow);
            if(allow>BurnOutAllowTime) Reset();
        } else {
            mBurnOutAllow=0.0f;
            const float remaining=static_cast<float>(mBurnOutTime)-dT;
            mBurnOutTime=static_cast<float>(remaining);
            if(remaining<0.0f) {
                --mState;
                mBurnOutTime=BurnOutFishTailTime;
            }
        }
    } else if(speedmph<BurnOutMaxSpeed && max_slip>0.5f) {
        float burnout_coeff;
        BurnoutFrictionTable.GetValue(&burnout_coeff,max_slip);
        mTraction=static_cast<float>(static_cast<float>(burnout_coeff)*0.7142857313156128f);
        const float states=(1.5f-burnout_coeff)*BurnOutFishTails+(max_slip_wheel&1);
        mState=static_cast<int>(static_cast<long long>(states));
        mBurnOutTime=BurnOutFishTailTime;
        mBurnOutAllow=0.0f;
    }
}

float SuspensionRacer::Tire::ComputeLateralForce(float load,float slip_angle)
{
    const long double angle=static_cast<long double>(slip_angle)*360.0f*0.5f;
    float norm_angle;
    static_cast<volatile float&>(norm_angle)=static_cast<float>(angle);
    const int slip_angle_table=static_cast<int>(static_cast<long long>(angle));
    static const float loadScale=0.0010000000474974513f;
    const float normalized_load=static_cast<float>(static_cast<long double>(load)*static_cast<const volatile float&>(loadScale)*0.800000011920929f);
    if(slip_angle_table>=6) {
        const float grip=mSpecs->GRIP_SCALE().At(mAxleIndex);
        const long double force=LoadSensitivityTable[6]->GetValue(normalized_load);
        return static_cast<float>(force*static_cast<int>(graphicsIntegerAllocation[2])*mGripBoost*grip*2500.0f);
    }
    const float low=LoadSensitivityTable[slip_angle_table]->GetValue(normalized_load);
    const long double high=LoadSensitivityTable[slip_angle_table+1]->GetValue(normalized_load);
    const long double extra=static_cast<long double>(norm_angle)-slip_angle_table;
    const long double force=(high-low)*extra+low;
    return static_cast<float>(force*mSpecs->GRIP_SCALE().At(mAxleIndex)*static_cast<int>(graphicsIntegerAllocation[2])*mGripBoost*2500.0f);
}

bool SuspensionRacer::PcIsDrivenWheel(unsigned int index) const
{
    return (index>1u && mTranyInfo->TORQUE_SPLIT()<1.0f) || (index<2u && mTranyInfo->TORQUE_SPLIT()>0.0f);
}

float SuspensionRacer::Tire::GetPilotFactor(float speed)
{
    if (mBrakeLocked) return 1.0f;
    if (mAV<0.0f) return 1.0f;
    if (mWheelIndex<2) return 1.0f;
    const float wide=((speed)-13.410900115966797f)*0.11184931546449661f;
    float fraction=static_cast<float>(wide);
    if(!(wide<1.0f)) fraction=1.0f;
    else if(0.0f>fraction) fraction=0.0f;
    return static_cast<float>((fraction)*0.1499999761581421f+0.8500000238418579f);
}

SuspensionRacer::Burnout::Burnout() : mState(0),mBurnOutTime(0.0f),mTraction(1.0f),mBurnOutAllow(0.0f) {}

int SuspensionRacer::Burnout::GetState() const { return mState; }

float SuspensionRacer::Burnout::GetTraction() const { return mTraction; }

void SuspensionRacer::Burnout::SetState(int state) { mState=state; }

void SuspensionRacer::Burnout::SetBurnOutTime(float time) { mBurnOutTime=time; }

void SuspensionRacer::Burnout::SetTraction(float traction) { mTraction=traction; }

float SuspensionRacer::Burnout::DecBurnOutTime(float dT)
{
    const long double updatedTime=static_cast<long double>(mBurnOutTime)-dT;
    mBurnOutTime=static_cast<float>(updatedTime);
    return static_cast<float>(updatedTime);
}

void SuspensionRacer::Burnout::ClearBurnOutAllow() { mBurnOutAllow=0.0f; }

float SuspensionRacer::Burnout::IncBurnOutAllow(float dT)
{
    const long double allowance=static_cast<long double>(dT)+mBurnOutAllow;
    mBurnOutAllow=static_cast<float>(allowance);
    return static_cast<float>(allowance);
}

SuspensionRacer::Drift::Drift() : State(D_OUT),Value(0.0f) {}

SuspensionRacer::Differential::Differential()
{
    angular_vel[0]=0.0f;
    angular_vel[1]=0.0f;
    has_traction[0]=0;
    has_traction[1]=0;
    bias0=0.0f;
    factor=0.0f;
    torque_split[0]=0.0f;
    torque_split[1]=0.0f;
}

// Original PostCollisionSteerReductionData/Table014AFF68/014AFF74; CRT888510.
bVector2 PostCollisionSteerReductionData[4]= {bVector2(0.0f, 0.20000000298023224f),bVector2(0.20000000298023224f, 0.5f),bVector2(0.5f, 0.699999988079071f),bVector2(0.699999988079071f, 1.0f)};
Graph PostCollisionSteerReductionTable(PostCollisionSteerReductionData,4);
float BrakeSteeringRangeMultiplier=1.4500000476837158f;

void SuspensionRacer::DoWallSteer(Chassis::State& state)
{
    float wall=mSteering.WallNoseTurn;
    if(wall!=0.0f && mNumWheelsOnGround>2 && state.gas_input>0.0f)
    {
        const float dW=(static_cast<float>(state.steer_input)*state.gas_input)*0.125f;
        if(static_cast<float>(wall)*dW<0.0f)return;
        UMath::Vector3 chg;
        chg.x=0.0f;
        chg.y=static_cast<float>((wall<0.0f?-static_cast<float>(wall):static_cast<float>(wall))*dW);
        chg.z=0.0f;
        PcRotateVector3ByMatrix4(chg,state.matrix,chg);
        chg.x=static_cast<float>(static_cast<float>(chg.x)+state.angular_vel.x);
        chg.y=static_cast<float>(static_cast<float>(chg.y)+state.angular_vel.y);
        chg.z=static_cast<float>(static_cast<float>(chg.z)+state.angular_vel.z);
        mRB->SetAngularVelocity(chg);
    }
    const float input=static_cast<float>(state.steer_input)*state.gas_input;
    const float storedInput=static_cast<float>(input);
    wall=mSteering.WallSideTurn;
    if(input*wall>0.0f && mNumWheelsOnGround>2 && state.gear==0)
    {
        const float dW=static_cast<float>(storedInput)*-0.125f;
        UMath::Vector3 chg;
        chg.x=0.0f;
        chg.y=static_cast<float>((wall<0.0f?-static_cast<float>(wall):static_cast<float>(wall))*dW);
        chg.z=0.0f;
        PcRotateVector3ByMatrix4(chg,state.matrix,chg);
        chg.x=static_cast<float>(static_cast<float>(chg.x)+state.angular_vel.x);
        chg.y=static_cast<float>(static_cast<float>(chg.y)+state.angular_vel.y);
        chg.z=static_cast<float>(static_cast<float>(chg.z)+state.angular_vel.z);
        mRB->SetAngularVelocity(chg);
    }
}

float SuspensionRacer::CalcYawControlLimit(float speed) const
{
    if(mTransmission)
    {
        const float maxspeed=mTransmission->GetMaxSpeedometer();
        if(maxspeed<=0.0f)return 0.0f;
        const float unclampedSpeedRatio=(speed<0.0f?-static_cast<float>(speed):static_cast<float>(speed))/maxspeed;
        const float ratio=unclampedSpeedRatio<1.0f?static_cast<float>(unclampedSpeedRatio):1.0f;
        const unsigned int numunits=mTireInfo.Num_YAW_CONTROL();
        if(numunits>1)
        {
            const unsigned int last=numunits-1;
            const float evaluatedPosition=static_cast<float>(last)*ratio;
            const unsigned int index1=static_cast<unsigned int>(static_cast<long long>(evaluatedPosition));
            const float interpolationFraction=static_cast<float>(evaluatedPosition-static_cast<float>(index1));
            const unsigned int currentNext=index1+1;
            const unsigned int index2=currentNext<last?currentNext:last;
            const float a=mTireInfo.YAW_CONTROL(index1);
            const float b=mTireInfo.YAW_CONTROL(index2);
            return static_cast<float>((static_cast<float>(b)-a)*interpolationFraction+a);
        }
    }
    return mTireInfo.YAW_CONTROL(0);
}

float SuspensionRacer::CalculateMaxSteering(Chassis::State& state,ISteeringWheel::SteeringType steer_type)
{
    const float steer_input=state.steer_input;
    float storedMaximum=SteeringRangeTable.GetValue(state.local_vel.z);
    if(steer_type==ISteeringWheel::kWheelSpeedInsensitive)return 45.0f;
    if(steer_type==ISteeringWheel::kWheelSpeedSensitive)
        storedMaximum=SteeringWheelRangeTable.GetValue(state.local_vel.z);
    const float tbcoeff=static_cast<float>(1.0L-((static_cast<long double>(state.gas_input)+1.0f-(static_cast<long double>(state.ebrake_input)+state.brake_input)*0.5f)*0.5f));
    const long double pedalCoefficient=SteeringSpeedTable.GetValue(state.local_vel.z);
    storedMaximum=static_cast<float>(((pedalCoefficient*BrakeSteeringRangeMultiplier)*tbcoeff+1.0f)*storedMaximum);
    const long double averageCoefficient=SteeringRangeCoeffTable.GetValue(std::fabs(mSteering.InputAverage.GetValue()));
    storedMaximum=static_cast<float>(averageCoefficient*storedMaximum);
    const Physics::Tunings* tunings=GetVehicle()->GetTunings();
    long double max_steering=storedMaximum;
    if(tunings)
    {
        max_steering=(static_cast<long double>(tunings->Value[Physics::Tunings::STEERING])*0.20000000298023223876953125f+1.0f)*storedMaximum;
        storedMaximum=static_cast<float>(max_steering);
    }
    if(mSteering.CollisionTimer>0.0f)
    {
        const long double wideSeconds=1.0L-mSteering.CollisionTimer;
        const float secs=static_cast<float>(wideSeconds);
        if(wideSeconds<1.0f && secs>0.0f)
        {
            const long double wideSpeedCoefficient=static_cast<long double>(state.local_vel.z)*0.01879820413887500762939453125f;
            const float speed_coeff=1.0L<wideSpeedCoefficient?1.0f:static_cast<float>(wideSpeedCoefficient);
            const long double collision_coeff=PostCollisionSteerReductionTable.GetValue(secs);
            max_steering=((1.0L-speed_coeff)*(1.0L-collision_coeff)+collision_coeff)*storedMaximum;
        }
    }
    const float yaw_left=static_cast<float>(static_cast<long double>(mTires[2]->GetSlipAngle())*360.0f);
    const float yawRight=static_cast<float>(static_cast<long double>(mTires[3]->GetSlipAngle())*360.0f);
    if(steer_input>0.0f && yawRight>0.0f)
    {
        if(!(max_steering>yawRight))max_steering=yawRight;
        if(!(max_steering<45.0f))max_steering=45.0f;
    }
    else if(steer_input<0.0f && yaw_left<0.0f)
    {
        const float counterYaw=-yaw_left;
        if(!(max_steering>counterYaw))max_steering=counterYaw;
        if(!(max_steering<45.0f))max_steering=45.0f;
    }
    else if(std::fabs(mSteering.InputAverage.GetValue())>=0.5f)
    {
        const float previousLimit=static_cast<float>(static_cast<long double>(mSteering.LastMaximum)-static_cast<long double>(state.time)*0.0f);
        if(!(max_steering>previousLimit))max_steering=previousLimit;
    }
    if(!(max_steering<45.0f))max_steering=45.0f;
    mSteering.LastMaximum=static_cast<float>(max_steering);
    return static_cast<float>(max_steering);
}

float SuspensionRacer::DoHumanSteering(Chassis::State& state)
{
    float steer=mSteering.Previous;
    float steer_input=state.steer_input;
    if(steer>=180.0f)steer=static_cast<float>(static_cast<long double>(steer)-360.0f);
    const float steering_coeff=mTireInfo.STEERING();
    ISteeringWheel::SteeringType steer_type=ISteeringWheel::kGamePad;
    IPlayer* player=GetOwner()->GetPlayer();
    if(player)
    {
        ISteeringWheel* device=player->GetSteeringDevice();
        if(device && device->IsConnected())steer_type=device->GetSteeringType();
    }
    const long double desired=(static_cast<long double>(CalculateMaxSteering(state,steer_type))*steering_coeff)*steer_input;
    float newsteer=static_cast<float>(desired);
    if(desired>-45.0f)
    {
        if(!(newsteer<45.0f))newsteer=45.0f;
    }
    else newsteer=-45.0f;
    const float desiredStored=newsteer;
    if(steer_type==ISteeringWheel::kGamePad)
    {
        steer_input=SteerInputRemapTables[0].GetValue(steer_input);
        const long double steering_speed=CalculateSteeringSpeed(state);
        const long double maxdiff=(steering_speed*steering_coeff)*state.time;
        const float upper=static_cast<float>(static_cast<long double>(steer)+maxdiff);
        const long double lower=static_cast<long double>(steer)-maxdiff;
        long double limited=desiredStored>lower?desiredStored:lower;
        if(upper<limited)limited=upper;
        newsteer=static_cast<float>(limited);
        if(std::fabs(limited)<0.0L)newsteer=0.0f;
    }
    mSteering.LastInput=steer_input;
    mSteering.Previous=newsteer;
    if(mGameBreaker>0.0f)
        newsteer=static_cast<float>((static_cast<long double>(state.steer_input)*60.0f-newsteer)*mGameBreaker+newsteer);
    const float updatedTime=Sim::GetTime();
    mSteering.InputAverage.Record(mSteering.LastInput,updatedTime);
    return static_cast<float>(static_cast<long double>(newsteer)*0.00277777784503996372222900390625f);
}

SuspensionRacer::Steering::Steering()
    : InputAverage(0.550000011920928955078125f,60.0f),
      InputSpeedCoeffAverage(0.1500000059604644775390625f,60.0f)
{
    Reset();
}

bool SuspensionRacer::RearWheelDrive() const
{
    return mTranyInfo.TORQUE_SPLIT()<1.0f;
}

bool SuspensionRacer::FrontWheelDrive() const
{
    return mTranyInfo.TORQUE_SPLIT()>0.0f;
}

SuspensionRacer::Tire& SuspensionRacer::GetWheel(unsigned int index)
{
    return *mTires[index];
}

SuspensionRacer::SuspensionRacer(const BehaviorParams& bp,const SuspensionParams& sp )
    : Chassis(bp),Sim::Collision::IListener(),IAttributeable(),Debugable(),
      mTireInfo(GetOwner(),0),mBrakeInfo(GetOwner(),0),
      mSuspensionInfo(GetOwner(),0),mTranyInfo(GetOwner(),0),
      mRB(0),mCollisionBody(0),mGameBreaker(0.0f),
      mNumWheelsOnGround(0),mLastGroundCollision(0.0f),
      mDrift(),mBurnOut(),mSteering()
{
    EnableProfile("SuspensionRacer");
    mRB=GetOwner()->PcQueryInterface<IRigidBody>();
    mCollisionBody=GetOwner()->PcQueryInterface<ICollisionBody>();
    mTransmission=GetOwner()->PcQueryInterface<ITransmission>();
    mHumanAI=GetOwner()->PcQueryInterface<IHumanAI>();
    Sim::Collision::AddListener(this,GetOwner(),"SuspensionRacer");
    mTires[0]=0;mTires[1]=0;mTires[2]=0;mTires[3]=0;
    CreateTires();
}

void SuspensionRacer::CreateTires()
{
    static_assert(sizeof(Wheel)==0xC4,"PC Wheel geometry");
    static_assert(sizeof(Tire)==0x140,"PC SuspensionRacer Tire geometry");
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

SuspensionRacer::Tire::~Tire() {}

// Native0068E520 is the complete original empty attribute callback.
void SuspensionRacer::OnAttributeChange(const Attrib::Collection* aspec ,unsigned int attribkey )
{
}

// Native006B1DD0..006B20E4, original own definition014AE738.
void SuspensionRacer::OnTaskSimulate(float dT)
{
    if(!mCollisionBody || !mRB) return;
    float ride_extra=0.0f;
    const Physics::Tunings* tunings=GetVehicle()->GetTunings();
    if(tunings) ride_extra=tunings->Value[Physics::Tunings::RIDEHEIGHT];
    ride_extra=static_cast<float>((mDrift.Value)*0.0f+ride_extra);
    SetCOG(0.0f,ride_extra);
    Chassis::State state;
    ComputeState(dT,state);
    const float collision_time=(mSteering.CollisionTimer)-state.time;
    mSteering.CollisionTimer=collision_time>0.0f?static_cast<float>(collision_time):0.0f;
    mGameBreaker=0.0f;
    IPlayer* player=GetOwner()->GetPlayer();
    if(player && player->InGameBreaker()) mGameBreaker=1.0f;
    else if(mGameBreaker>0.0f)
    {
        const float remaining=(mGameBreaker)-
            (state.time)*0.3333333432674408f;
        mGameBreaker=remaining>0.0f?static_cast<float>(remaining):0.0f;
    }
    if(mGameBreaker>0.0f)
    {
        const float scale=(state.mass)*mGameBreaker*-19.6200008392334f;
        UMath::Vector3 extra_df;
        extra_df.x=static_cast<float>(scale*state.matrix.v1.x);
        extra_df.y=static_cast<float>(scale*state.matrix.v1.y);
        extra_df.z=static_cast<float>(scale*state.matrix.v1.z);
        mRB->ResolveForce(extra_df);
    }
    float max_slip=static_cast<float>((PcClampedRangeFraction(state.speed,10.0f,71.0f))+0.5f);
    if(state.gear==G_REVERSE) max_slip=71.0f;
    const float grip_scale=ComputeLateralGripScale(state);
    float traction_scale=ComputeTractionScale(state);
    const float steerdrag_reduction=static_cast<float>(
        (mGameBreaker)*0.8500000238418579f+0.15000000596046448f);
    if(!(state.flags&Chassis::State::IS_STAGING))
    {
        const float launch=GetVehicle()->GetPerfectLaunch();
        if(launch>0.0f) traction_scale=static_cast<float>(launch*0.25f+traction_scale);
    }
    for(unsigned int i=0;i<4;++i)
        mTires[i]->BeginFrame(max_slip,grip_scale,traction_scale,steerdrag_reduction);
    const float drag_pct=static_cast<float>(1.0f-(mGameBreaker)*0.75f);
    const float aero_pct=state.driver_style==1?1.5f:1.0f;
    DoAerodynamics(state,drag_pct,aero_pct,mTires[0]->GetLocalArm().z,mTires[2]->GetLocalArm().z,tunings);
    DoDriveForces(state);
    DoWheelForces(state);
    for(unsigned int i=0;i<4;++i) mTires[i]->UpdateTime(dT);
    mSteering.WallNoseTurn=0.0f;
    mSteering.WallSideTurn=0.0f;
    DoTireHeat(state);
    DoJumpStabilizer(state);
    DoSleep(state);
}

// Native0069E530..0069E812; receiver is the original IListener subobject.
void SuspensionRacer::OnCollision(const Sim::Collision::Info& cinfo)
{
    if(cinfo.type==Sim::Collision::Info::WORLD || cinfo.type==Sim::Collision::Info::OBJECT)
    {
        float impulse=cinfo.objAImmobile?0.0f:cinfo.impulseA;
        bool movable=true;
        if(cinfo.objB==GetOwner()->GetInstanceHandle())
        {
            if(cinfo.objBImmobile) movable=false;
            else impulse=cinfo.impulseB;
        }
        if(movable && impulse>10.0f)
        {
            const float collision_time=PcClampedRangeFraction(impulse,10.0f,40.0f);
            mSteering.CollisionTimer=collision_time>mSteering.CollisionTimer?
                static_cast<float>(collision_time):mSteering.CollisionTimer;
        }
    }
    if(cinfo.type==Sim::Collision::Info::GROUND) mLastGroundCollision=Sim::GetTime();
    if(cinfo.type!=Sim::Collision::Info::WORLD) return;
    const float normal_y=cinfo.normal.y<0.0f?-(cinfo.normal.y):cinfo.normal.y;
    if(!(normal_y<0.1f) || !mCollisionBody) return;
    const float closing_speed_squared=
        ((cinfo.closingVel.x)*cinfo.closingVel.x+
         (cinfo.closingVel.y)*cinfo.closingVel.y)+
         (cinfo.closingVel.z)*cinfo.closingVel.z;
    if(!(closing_speed_squared<56.25f)) return;
    const UMath::Vector3& vFoward=mCollisionBody->GetForwardVector();
    const UMath::Vector3& vRight=mCollisionBody->GetRightVector();
    if(mSteering.WallNoseTurn==0.0f && PcMagnitudeSquaredUMathVector3(cinfo.objAVel)<6.25f &&
       PcDotUMathVector3(cinfo.normal,vFoward)<=0.0f)
    {
        UMath::Vector3 rpos;
        PcSubtractUMathVector3(cinfo.position,mRB->GetPosition(),rpos);
        const float forward_distance=static_cast<float>(
            ((rpos.z)*vFoward.z+(rpos.y)*vFoward.y)+
             (rpos.x)*vFoward.x);
        const UMath::Vector3 dimension = mRB->GetDimension();
        if((dimension.z)*0.75f<forward_distance)
        {
            const float side=PcDotUMathVector3(cinfo.normal,vRight);
            mSteering.WallNoseTurn=static_cast<float>((side>0.0f?1.0f:-1.0f)-side);
        }
    }
    if(mSteering.WallSideTurn==0.0f && GetVehicle()->GetSpeed()<0.0f)
    {
        const float side=PcDotUMathVector3(cinfo.normal,vRight);
        if(PcScalarAbsoluteOrdered(side)>9.999999974752427e-7f)
        {
            UMath::Vector3 rpos;
            PcSubtractUMathVector3(cinfo.position,mRB->GetPosition(),rpos);
            const float forward_distance=static_cast<float>(
                ((rpos.z)*vFoward.z+(rpos.y)*vFoward.y)+
                 (rpos.x)*vFoward.x);
            const float absolute_distance=PcScalarAbsoluteOrdered(forward_distance);
            const UMath::Vector3 dimension = mRB->GetDimension();
            if((dimension.z)*0.75f<absolute_distance)
                mSteering.WallSideTurn=side;
        }
    }
}

void bBreak();

Behavior* SuspensionRacer::Construct(const BehaviorParams& params)
{
    const Sim::Param* p = &params.fparams;
    const UCrc32 type = SuspensionParams::TypeName();
    if (p->GetName() != UCrc32(0xA6B47FACu))
        p = 0;
    else if (p->GetType() != type) {
        bBreak();
        p = 0;
    }
    // The original trivial typed copy is completely dead in the PC emission:
    // SuspensionRacer's constructor does not inspect sp. No default ctor runs.
    const SuspensionParams sp=*static_cast<const SuspensionParams*>(p->GetData());
    return new SuspensionRacer(params,sp);
}

// Original global014A83FC; native CRT008884D0..00888501.
Behavior::Prototype __SuspensionRacer(UCrc32("SuspensionRacer"),&SuspensionRacer::Construct);

#if (defined(_MSC_VER) && defined(_M_IX86)) || defined(__i386__)
static_assert(sizeof(VehicleBehavior) == 0x4C, "PC VehicleBehavior storage extent");
static_assert(sizeof(SuspensionRacer)==0x1C4,"PC SuspensionRacer allocation geometry");
static_assert(sizeof(SuspensionRacer)-sizeof(VehicleBehavior)==0x178,"Recovered SuspensionRacer payload extent");
#endif

// Native0068F0D0..0068F58E; original own scope014B8164.
float VU0_Atan2(float opposite,float adjacent);
void SuspensionRacer::DoDriveForces(Chassis::State& state)
{
    if(!mTransmission)return;
    const float drive_torque=mTransmission->GetDriveTorque();
    if(drive_torque==0.0f)return;
    Differential center_diff;
    center_diff.factor=mTranyInfo->DIFFERENTIAL(2);
    if(center_diff.factor>0.0f)
    {
        center_diff.bias0=mTranyInfo->TORQUE_SPLIT();
        center_diff.angular_vel[0]=static_cast<float>((mTires[0]->GetAngularVelocity())+mTires[1]->GetAngularVelocity());
        center_diff.angular_vel[1]=static_cast<float>((mTires[2]->GetAngularVelocity())+mTires[3]->GetAngularVelocity());
        center_diff.has_traction[0]=mTires[0]->GetCompression()>0.0f || mTires[1]->GetCompression()>0.0f;
        center_diff.has_traction[1]=mTires[2]->GetCompression()>0.0f || mTires[3]->GetCompression()>0.0f;
        center_diff.CalcSplit(false);
    }
    else
    {
        center_diff.torque_split[0]=mTranyInfo->TORQUE_SPLIT();
        center_diff.torque_split[1]=static_cast<float>(1.0f-center_diff.torque_split[0]);
    }
    for(unsigned int axle=0;axle<2;++axle)
    {
        const float axleTorque=(drive_torque)*center_diff.torque_split[axle];
        const float axle_torque=static_cast<float>(axleTorque);
        if(!((axleTorque<0.0f?-axleTorque:axleTorque)>0.0000009999999974752427f))continue;
        Differential diff;
        diff.bias0=0.5f;
        diff.factor=mTranyInfo->DIFFERENTIAL(axle);
        float traction_control[2]={1.0f,1.0f};
        float traction_boost[2]={1.0f,1.0f};
        bool locked_diff=false;
        const unsigned int index=axle*2;
        diff.angular_vel[0]=mTires[index]->GetAngularVelocity();
        diff.has_traction[0]=mTires[index]->GetCompression()>0.0f;
        diff.angular_vel[1]=mTires[index+1]->GetAngularVelocity();
        diff.has_traction[1]=mTires[index+1]->GetCompression()>0.0f;
        const float fwd_slip=static_cast<float>(
            (mTires[index]->GetCurrentSlip())*center_diff.torque_split[axle]*0.5f+
            (mTires[index+1]->GetCurrentSlip())*center_diff.torque_split[axle]*0.5f);
        const float lat_slip=static_cast<float>(
            (mTires[index]->GetLateralSpeed())*center_diff.torque_split[axle]*0.5f+
            (mTires[index+1]->GetLateralSpeed())*center_diff.torque_split[axle]*0.5f);
        if(mBurnOut.GetState()&1)
        {
            diff.bias0=static_cast<float>((mBurnOut.GetTraction())*0.5f);
            traction_boost[1]=mBurnOut.GetTraction();
            locked_diff=true;
        }
        else if(mBurnOut.GetState()&2)
        {
            diff.bias0=static_cast<float>(1.0f-(mBurnOut.GetTraction())*0.5f);
            traction_boost[0]=mBurnOut.GetTraction();
            locked_diff=true;
        }
        else
        {
            const float lateralDifference=(lat_slip)-state.local_vel.x;
            const float delta_lat_slip=static_cast<float>(lateralDifference);
            if(lateralDifference*state.steer_input>0.0f && (fwd_slip)*axle_torque>0.0f)
            {
                const float delta_fwd_slip=static_cast<float>((fwd_slip)-state.local_vel.z);
                const float traction_control_limit=PcClampedRangeFraction(delta_fwd_slip,1.0f,20.0f);
                if(traction_control_limit>0.0f)
                {
                    // Native006678F0 is VU0_Atan2 followed by conversion to degrees.
                    const float angle=static_cast<float>((VU0_Atan2(
                        delta_lat_slip,PcScalarAbsoluteOrdered(delta_fwd_slip)))*360.0f*state.steer_input);
                    const float control=(PcClampedRangeFraction(
                        PcScalarAbsoluteOrdered(angle),1.0f,16.0f))*traction_control_limit;
                    if(control>0.0f)
                    {
                        if(delta_lat_slip>0.0f)
                        {
                            traction_control[1]=static_cast<float>(1.0f-control);
                            traction_control[0]=static_cast<float>(1.0f-control*0.5f);
                            traction_boost[0]=static_cast<float>(control+1.0f);
                        }
                        else
                        {
                            traction_control[0]=static_cast<float>(1.0f-control);
                            traction_control[1]=static_cast<float>(1.0f-control*0.5f);
                            traction_boost[1]=static_cast<float>(control+1.0f);
                        }
                    }
                }
            }
        }
        diff.CalcSplit(locked_diff);
        for(unsigned int i=0;i<2;++i)
        {
            Tire& wheel=*mTires[index+i];
            if(wheel.GetCompression()>0.0f)
            {
                wheel.ApplyDriveTorque(diff.torque_split[i]*traction_control[i]*axle_torque);
                wheel.ScaleTractionBoost(traction_boost[i]);
            }
        }
    }
}

// Original global records014B4510..014B4534. Native static initializer888540,
// table initializer8885D0 and immutable image table8F8FB0 retain the exact points.
GraphEntry<float> DriftStabilizerData[7]={
    {0.0f,0.0f},{0.2617993950843811f,0.10000000149011612f},
    {0.5235987901687622f,0.44999998807907104f},{0.7853981852531433f,0.8500000238418579f},
    {1.0471975803375244f,0.949999988079071f},{1.5533430576324463f,1.149999976158142f},
    {1.5707963705062866f,0.0f}
};
#pragma data_seg(push, ".data$D03")
tGraph<float> DriftStabilizerTable(DriftStabilizerData,7);
#pragma data_seg(pop)
float DriftRearFrictionData[10]={1.100000023841858f,0.949999988079071f,0.8700000047683716f,
    0.7699999809265137f,0.6700000166893005f,0.6000000238418579f,0.5099999904632568f,
    0.4300000071525574f,0.3700000047683716f,0.3400000035762787f};
Table DriftRearFrictionTable(DriftRearFrictionData,10,0.0f,1.0f);

// Native006A9760..006A9B27, jump table006A9B28..006A9B38; own scope014B4DEC.
void SuspensionRacer::DoDrifting(const Chassis::State& state)
{
    if(mDrift.State!=Drift::D_OUT && ((state.flags&State::IS_STAGING) || state.driver_style==1))
    {
        mDrift.Reset();
        return;
    }
    float drift_change=0.0f;
    switch(mDrift.State)
    {
    case Drift::D_OUT: case Drift::D_EXIT: drift_change=-2.0f;break;
    case Drift::D_ENTER: case Drift::D_IN: drift_change=8.0f;break;
    }
    const float driftValue=(drift_change)*state.time+mDrift.Value;
    mDrift.Value=static_cast<float>(driftValue);
    if(driftValue<=0.0f)mDrift.Reset();
    else if(driftValue>=1.0f){mDrift.State=Drift::D_IN;mDrift.Value=1.0f;}
    if(mDrift.State>Drift::D_ENTER)
    {
        const float countersteer=mSteering.InputAverage.GetValue();
        if((state.local_angular_vel.y)*state.slipangle<0.0f &&
           PcScalarAbsoluteOrdered(state.slipangle)<=0.25f && state.speed>13.410900115966797f &&
           (countersteer)*state.slipangle<=0.0f &&
           PcScalarAbsoluteOrdered(state.slipangle)>0.03333333507180214f)
            mDrift.State=Drift::D_IN;
        else if((state.steer_input)*state.slipangle*state.linear_vel.x>0.03333333507180214f &&
                state.speed>13.410900115966797f)
            mDrift.State=Drift::D_IN;
        else if((PcScalarAbsoluteOrdered(state.slipangle))*state.linear_vel.x>0.03333333507180214f)
            mDrift.State=Drift::D_ENTER;
        else
            mDrift.State=Drift::D_EXIT;
    }
    else if(state.speed>13.410900115966797f &&
            (state.ebrake_input>0.5f || PcScalarAbsoluteOrdered(state.slipangle)>0.03333333507180214f))
        mDrift.State=Drift::D_ENTER;
    if(mDrift.Value<=0.0f)return;
    const float ang_vel=state.local_angular_vel.y;
    const float yaw=static_cast<float>((state.slipangle)*6.2831854820251465f);
    if(mGameBreaker<=0.0f && state.speed>15.646050453186035f && PcScalarAbsoluteOrdered(yaw)>0.5235899686813354f)
    {
        if(IPlayer* player=GetOwner()->GetPlayer())
            player->ChargeGameBreaker(static_cast<float>((mDrift.Value)*state.time*0.5f));
    }
    if((ang_vel)*yaw<0.0f && mNumWheelsOnGround>=2)
    {
        float ret;
        DriftStabilizerTable.GetValue(&ret,PcScalarAbsoluteOrdered(yaw));
        const float damping=static_cast<float>((state.inertia.y)*mDrift.Value*ret*ang_vel*-4.0f);
        UMath::Vector3 moment;
        const UMath::Vector3 axis={state.matrix.v1.x,state.matrix.v1.y,state.matrix.v1.z};
        PcScaleUMathVector3(axis,damping,moment);
        mRB->ResolveTorque(moment);
    }
    float countersteer=0.0f;
    if((yaw)*state.steer_input>0.0f)
        countersteer=PcScalarAbsoluteOrdered(state.steer_input);
    const float yawangularvel_coeff=((PcScalarAbsoluteOrdered(ang_vel))+
                                           PcScalarAbsoluteOrdered(yaw))*0.5f;
    const float driftcoeff=static_cast<float>(((countersteer)*4.0f+yawangularvel_coeff)*mDrift.Value);
    const float driftmult_rear=DriftRearFrictionTable.GetValue(driftcoeff);
    mTires[2]->SetDriftFriction(driftmult_rear);
    mTires[3]->SetDriftFriction(driftmult_rear);
}

// Original globals014B3A78..014B3AA8; native mutable storage8F8D24..8F8D34.
float EBrakeYawControlMin=0.5f;
float EBrakeYawControlOnSpeed=1.0f;
float EBrakeYawControlOffSpeed=20.0f;
float EBrake180Yaw=0.30000001192092896f;
float EBrake180Speed=80.0f;

// Native006A9B40..006AA013; original own scope014B640C.
void SuspensionRacer::TuneWheelParams(Chassis::State& state)
{
    const float ebrake=state.ebrake_input;
    const float t=state.time;
    const float speedmph=static_cast<float>((state.local_vel.z)*2.236989974975586f);
    const float car_yaw=static_cast<float>((state.slipangle)*6.2831854820251465f);
    float yawControl=mSteering.YawControl;
    if(ebrake>=0.5f)
    {
        yawControl-=(t)*EBrakeYawControlOffSpeed;
        if(yawControl<EBrakeYawControlMin)yawControl=EBrakeYawControlMin;
    }
    else
    {
        yawControl+=(t)*EBrakeYawControlOnSpeed;
        if(yawControl>1.0f)yawControl=1.0f;
    }
    mSteering.YawControl=static_cast<float>(yawControl);
    const float yawcontrol=static_cast<float>((1.0f-mDrift.Value)*yawControl);
    float brake_biased[2]={state.brake_input,state.brake_input};
    const Physics::Tunings* tunings=GetVehicle()->GetTunings();
    if(tunings)
    {
        brake_biased[0]=static_cast<float>(((tunings->Value[Physics::Tunings::BRAKES])*0.5f+1.0f)*brake_biased[0]);
        brake_biased[1]=static_cast<float>(brake_biased[1]-(brake_biased[1])*tunings->Value[Physics::Tunings::BRAKES]*0.5f);
    }
    float suspension_yaw_control_limit=CalcYawControlLimit(state.speed);
    IPlayer* player=GetOwner()->GetPlayer();
    if(state.driver_style==1)suspension_yaw_control_limit=0.10000000149011612f;
    else if(player)
    {
        PlayerSettings* settings=player->GetSettings();
        if(settings && !settings->Handling)
            suspension_yaw_control_limit=static_cast<float>((suspension_yaw_control_limit)+2.5f);
    }
    float max_slip=0.0f;
    int max_slip_wheel=0;
    for(int i=0;i<4;++i)
    {
        Tire& wheel=*mTires[i];
        float lateral_boost=1.0f;
        if(state.gas_input>0.800000011920929f && state.brake_input>0.5f &&
           PcScalarAbsoluteOrdered(speedmph)<10.0f && PcIsDrivenWheel(i))
            wheel.SetBrake(static_cast<float>((PcScalarAbsoluteOrdered(speedmph))*0.05000000074505806f));
        else
            wheel.SetBrake(brake_biased[i/2]);
        if(i>1)
        {
            float b=ebrake;
            if(ebrake>0.20000000298023224f && car_yaw>EBrake180Yaw && speedmph<EBrake180Speed)
                b=static_cast<float>((ebrake)+0.5f);
            wheel.SetEBrake(b);
        }
        else wheel.SetEBrake(0.0f);
        float friction_boost=1.0f;
        if(i>1)
            friction_boost=((YawFrictionBoost(car_yaw,wheel.GetEBrake(),state.speed,
                suspension_yaw_control_limit,state.matrix.v2.y))-1.0f)*yawcontrol+1.0f;
        if(mGameBreaker>0.0f && i<2)
        {
            const float over_boost=(PcScalarAbsoluteOrdered(state.steer_input))*mGameBreaker*0.75f+1.0f;
            lateral_boost=static_cast<float>(over_boost);
            friction_boost*=over_boost;
        }
        wheel.ScaleTractionBoost(static_cast<float>(friction_boost));
        wheel.SetLateralBoost(lateral_boost);
        if(tunings)
        {
            const float scale=(tunings->Value[Physics::Tunings::HANDLING])*0.20000000298023224f;
            UMath::Vector2 circle;
            circle.x=static_cast<float>(1.0f+scale);
            circle.y=static_cast<float>(1.0f-scale);
            wheel.SetTractionCircle(circle);
        }
        wheel.ScaleTractionBoost(state.shift_boost*state.nos_boost);
        if(state.blown_tires&(1<<i))
        {
            wheel.SetEBrake(0.0f);
            wheel.SetBrake(1.0f);
            wheel.ScaleTractionBoost(0.30000001192092896f);
        }
        if(wheel.GetCurrentSlip()>max_slip)
        {
            max_slip=wheel.GetCurrentSlip();
            max_slip_wheel=i;
        }
    }
    if(state.driver_style!=1 && state.gear==2 && state.gas_input>=1.0f)
        mBurnOut.Update(state.time,static_cast<float>((state.local_vel.z)*2.236989974975586f),
            max_slip,max_slip_wheel,state.slipangle);
    else mBurnOut.Reset();
    if(state.flags&State::IS_STAGING)
        for(int i=0;i<4;++i)mTires[i]->ScaleTractionBoost(0.25f);
    DoDrifting(state);
}

// Original RollingFriction014A5A8C; native8F8AAC. The separate low-speed
// threshold938298 is initialized by8884C0; its original spelling is unproved.
float RollingFriction=2.0f;
static float tireSlidingFrictionSpeedLimit=0.4470300078392029f;
extern "C" float rsqrt(float);

// Native0069DA90..0069E222; original own scope014A7154.
float SuspensionRacer::Tire::UpdateLoaded(float lat_vel,float fwd_vel,float body_speed,float load,float dT)
{
    const float brake_spec=(mBrakes->BRAKES().At(mAxleIndex))*1.3558000326156616f*BrakingTorque;
    const float ebrake_spec=static_cast<float>((mBrakes->EBRAKE())*1.3558000326156616f*EBrakingTorque);
    const float dynamic_grip=mSpecs->DYNAMIC_GRIP().At(mAxleIndex);
    const float static_grip=mSpecs->STATIC_GRIP().At(mAxleIndex);
    if(mLoad<=0.0f && !mBrakeLocked)
        mAV=static_cast<float>((fwd_vel)/mRadius);
    const float foward_acc=static_cast<float>(((fwd_vel)-mRoadSpeed)/dT);
    mRoadSpeed=fwd_vel;
    mLoad=load>0.0f?load:0.0f;
    mLateralSpeed=lat_vel;
    float bt=brake_spec*mBrake;
    const float ebt=static_cast<float>((ebrake_spec)*mEBrake);
    const float forwardMagnitude=PcScalarAbsoluteOrdered(fwd_vel);
    if(forwardMagnitude<1.0f)
    {
        const float inverseRadius=1.0f/mRadius;
        const float lowSpeedBrake=static_cast<float>(-(inverseRadius*mBrake*fwd_vel*load));
        const float lowSpeedEBrake=-(inverseRadius*mEBrake*fwd_vel*load);
        if(!mBrakeLocked)
        {
            mDriveTorque=static_cast<float>(-((mEBrake)*mDriveTorque)+mDriveTorque);
            mBrakeTorque=static_cast<float>((lowSpeedBrake)+mBrakeTorque);
            mBrakeTorque=static_cast<float>(lowSpeedEBrake+mBrakeTorque);
        }
    }
    else
    {
        if(mAV>0.0f)bt=-bt;
        if(!mBrakeLocked)mBrakeTorque=static_cast<float>(bt+mBrakeTorque);
        const float signedEBrake=mAV>0.0f?-(ebt):(ebt);
        if(!mBrakeLocked)mBrakeTorque=static_cast<float>(signedEBrake+mBrakeTorque);
    }
    mSlipAngle=VU0_Atan2(lat_vel,forwardMagnitude);
    const float slip_speed=static_cast<float>((mAV)*mRadius-fwd_vel);
    mSlip=slip_speed;
    const float lateralSquare=static_cast<float>((lat_vel)*lat_vel);
    const float slipMagnitude=rsqrt(static_cast<float>((slip_speed)*slip_speed+lateralSquare));
    const float pilot_factor=GetPilotFactor(body_speed);
    float dynamicfriction=1.0f;
    float groundfriction=0.0f;
    if(slipMagnitude>0.0000009999999974752427f && (lat_vel!=0.0f || fwd_vel!=0.0f))
    {
        const float friction=(dynamic_grip)*mTractionBoost*pilot_factor;
        dynamicfriction=static_cast<float>(friction);
        groundfriction=static_cast<float>(friction/slipMagnitude*mLoad);
        const float roadMagnitude=rsqrt(static_cast<float>((fwd_vel)*fwd_vel+lateralSquare));
        CheckForBrakeLock(static_cast<float>((mLoad)/roadMagnitude*dynamicfriction*forwardMagnitude));
    }
    float lateralForce;
    if(!(mTraction<1.0f) && !mBrakeLocked)
    {
        mBrakeLocked=false;
        mLongitudeForce=static_cast<float>(((mBrakeTorque)+mDriveTorque)/mRadius);
        lateralForce=ComputeLateralForce(mLoad,PcScalarAbsoluteOrdered(mSlipAngle));
        mLateralForce=static_cast<float>(lateralForce);
        if(lat_vel>0.0f)
        {
            lateralForce=-lateralForce;
            mLateralForce=static_cast<float>(lateralForce);
        }
        // The native fallthrough reloads the float after assigning the sign.
        lateralForce=mLateralForce;
    }
    else
    {
        const float forwardForce=static_cast<float>((slip_speed)*groundfriction);
        const float sideForce=static_cast<float>(-((groundfriction)*lat_vel));
        mLongitudeForce=forwardForce;
        mLateralForce=sideForce;
        if(body_speed<tireSlidingFrictionSpeedLimit && dynamicfriction>0.10000000149011612f)
        {
            const float inverseFriction=1.0f/dynamicfriction;
            mLateralForce=static_cast<float>((sideForce)*inverseFriction);
            mLongitudeForce=static_cast<float>(inverseFriction*forwardForce);
        }
        const float torque=static_cast<float>(((mBrakeTorque)+mDriveTorque)/mRadius);
        if((torque)*mLongitudeForce>0.0f)
        {
            if(mLongitudeForce>0.0f)
            {
                if(!(mLongitudeForce<torque))mLongitudeForce=torque;
            }
            else if(!(mLongitudeForce>torque))mLongitudeForce=torque;
        }
        lateralForce=mLateralForce;
    }
    lateralForce=(mLateralBoost)*mLateralForce;
    mLateralForce=static_cast<float>(lateralForce);
    if(mTraction>=1.0f && !mBrakeLocked)
    {
        const float acc_diff=((mAngularAcc)*mRadius-foward_acc)/mRadius;
        mLongitudeForce=static_cast<float>(acc_diff*WheelMomentOfInertia+mLongitudeForce);
    }
    bool use_ellipse=false;
    if(((mBrakeTorque)+mDriveTorque)*fwd_vel>0.0f && !mBrakeLocked)
    {
        use_ellipse=true;
        mLongitudeForce=static_cast<float>((mLongitudeForce)*1.5f);
    }
    lateralForce*=mTractionCircle.x;
    mLateralForce=static_cast<float>(lateralForce);
    const float longitudeForce=(mTractionCircle.y)*mLongitudeForce;
    mLongitudeForce=static_cast<float>(longitudeForce);
    const float resultantForce=rsqrt(static_cast<float>(longitudeForce*longitudeForce+lateralForce*lateralForce));
    mTraction=1.0f;
    const float max_force=static_cast<float>((mDriftFriction)*mTractionBoost*static_grip*mLoad*pilot_factor);
    float max_slip=mMaxSlip;
    if(resultantForce>max_force && resultantForce>0.0010000000474974513f)
    {
        const float ratio=(max_force)/resultantForce;
        mTraction=static_cast<float>(ratio);
        mLateralForce=static_cast<float>(ratio*mLateralForce);
        mLongitudeForce=static_cast<float>(ratio*mLongitudeForce);
        max_slip*=ratio*ratio;
    }
    else if(use_ellipse)
        mLongitudeForce=static_cast<float>((mLongitudeForce)*0.6666666865348816f);
    if(PcScalarAbsoluteOrdered(slip_speed)>max_slip)
        mTraction=static_cast<float>((mTraction)/PcScalarAbsoluteOrdered(slip_speed)*max_slip);
    mLateralForce=static_cast<float>((GetSurface().LATERAL_GRIP())*mLateralForce);
    const float surfaceLongitudeForce=(GetSurface().DRIVE_GRIP())*mLongitudeForce;
    mLongitudeForce=static_cast<float>(surfaceLongitudeForce);
    if(fwd_vel>1.0f)
    {
        const float sine=std::sin((mSlipAngle)*6.2831854820251465f);
        mLongitudeForce=static_cast<float>(surfaceLongitudeForce-
            sine*((mDragReduction)/mSpecs->GRIP_SCALE().At(mAxleIndex))*mLateralForce);
    }
    else
    {
        const float sideMagnitude=PcScalarAbsoluteOrdered(lat_vel);
        mLateralForce=static_cast<float>((sideMagnitude<1.0f?sideMagnitude:1.0f)*mLateralForce);
    }
    if(mBrakeLocked)mAngularAcc=0.0f;
    else
    {
        if(mTraction<1.0f)
        {
            const float effective_torque=(((mBrakeTorque)+mDriveTorque)-
                (mLongitudeForce)*mRadius+mLastTorque)*0.5f;
            mLastTorque=static_cast<float>(effective_torque);
            const float rolling_resistance=(RollingFriction)*GetSurface().ROLLING_RESISTANCE()*mAV;
            mAngularAcc=static_cast<float>((effective_torque-rolling_resistance)/WheelMomentOfInertia-
                (mTraction)*mSlip/((dT)*mRadius));
        }
        mAngularAcc=static_cast<float>(((foward_acc)/mRadius-mAngularAcc)*mTraction+mAngularAcc);
    }
    mAV=static_cast<float>((dT)*mAngularAcc+mAV);
    CheckSign();
    return mLateralForce;
}

namespace VehicleSystem { extern float ENABLE_ROLL_STOPS_THRESHOLD; }

// Native006AA020..006AAF41; original own definition014BA3F0.
void SuspensionRacer::DoWheelForces(Chassis::State& state)
{
    const float dT=state.time;
    UMath::Vector3 steerR=UMath::Vector3::kZero,steerL=UMath::Vector3::kZero;
    DoSteering(state,steerR,steerL);
    TuneWheelParams(state);
    unsigned int wheelsOnGround=0;
    float maxDelta=0.0f;
    const float mass=state.mass;
    float ride_extra=0.0f;
    const Physics::Tunings* tunings=GetVehicle()->GetTunings();
    if(tunings)ride_extra=tunings->Value[Physics::Tunings::RIDEHEIGHT];
    const float time=Sim::GetTime();
    float shock_specs[2],spring_specs[2],sway_specs[2],travel_specs[2],rideheight_specs[2];
    float shock_ext_specs[2],shock_valving[2],shock_digression[2],progression[2];
    for(unsigned int i=0;i<2;++i)
    {
        progression[i]=mSuspensionInfo->SPRING_PROGRESSION().At(i);
        shock_specs[i]=static_cast<float>(static_cast<long double>(mSuspensionInfo->SHOCK_STIFFNESS().At(i))*175.12680053710938f);
        shock_ext_specs[i]=static_cast<float>(static_cast<long double>(mSuspensionInfo->SHOCK_EXT_STIFFNESS().At(i))*175.12680053710938f);
        shock_valving[i]=static_cast<float>(static_cast<long double>(mSuspensionInfo->SHOCK_VALVING().At(i))*0.02539999969303608f);
        shock_digression[i]=static_cast<float>(1.0L-mSuspensionInfo->SHOCK_DIGRESSION().At(i));
        spring_specs[i]=static_cast<float>(static_cast<long double>(mSuspensionInfo->SPRING_STIFFNESS().At(i))*175.12680053710938f);
        sway_specs[i]=static_cast<float>(static_cast<long double>(mSuspensionInfo->SWAYBAR_STIFFNESS().At(i))*175.12680053710938f);
        travel_specs[i]=static_cast<float>(static_cast<long double>(mSuspensionInfo->TRAVEL().At(i))*0.02539999969303608f);
        rideheight_specs[i]=static_cast<float>(static_cast<long double>(mSuspensionInfo->RIDE_HEIGHT().At(i))*0.02539999969303608f+
            static_cast<long double>(ride_extra)*0.02539999969303608f);
    }
    float sway_stiffness[4];
    // The front sway conversion stays in the x87 register until this multiply.
    const long double frontSway=static_cast<long double>(mSuspensionInfo->SWAYBAR_STIFFNESS().At(0))*175.12680053710938f;
    sway_stiffness[0]=static_cast<float>((static_cast<long double>(mTires[0]->GetCompression())-mTires[1]->GetCompression())*frontSway);
    sway_stiffness[1]=-sway_stiffness[0];
    const long double rearSway=(static_cast<long double>(mTires[2]->GetCompression())-mTires[3]->GetCompression())*sway_specs[1];
    sway_stiffness[2]=static_cast<float>(rearSway);
    sway_stiffness[3]=static_cast<float>(-rearSway);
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
            wheel.GetRadius(),true,state.collider,static_cast<float>(static_cast<long double>(state.dimension.y)*2.0f));
        const UMath::Vector4& groundNormal=wheel.GetNormal();
        const UMath::Vector4& forwardNormal=steering_normals[i];
        const float groundYForwardZ=static_cast<float>(static_cast<long double>(forwardNormal.z)*groundNormal.y);
        const float groundZForwardY=static_cast<float>(static_cast<long double>(forwardNormal.y)*groundNormal.z);
        const float groundZForwardX=static_cast<float>(static_cast<long double>(groundNormal.z)*forwardNormal.x);
        const float groundXForwardZ=static_cast<float>(static_cast<long double>(forwardNormal.z)*groundNormal.x);
        const float groundXForwardY=static_cast<float>(static_cast<long double>(forwardNormal.y)*groundNormal.x);
        const float groundYForwardX=static_cast<float>(static_cast<long double>(groundNormal.y)*forwardNormal.x);
        UMath::Vector3 lateralNormal={
            static_cast<float>(static_cast<long double>(groundYForwardZ)-groundZForwardY),
            static_cast<float>(static_cast<long double>(groundZForwardX)-groundXForwardZ),
            static_cast<float>(static_cast<long double>(groundXForwardY)-groundYForwardX)
        };
        PcNormalizeUMathVector3Threshold(lateralNormal,lateralNormal);
        const float penetration=groundNormal.w;
        const long double alignment=(static_cast<long double>(groundNormal.y)*state.matrix.v1.y+
            static_cast<long double>(groundNormal.z)*state.matrix.v1.z)+static_cast<long double>(groundNormal.x)*state.matrix.v1.x;
        const float alignmentSpill=static_cast<float>(alignment);
        const float upness=alignment<1.0f?(0.0f>alignmentSpill?0.0f:alignmentSpill):1.0f;
        long double compression=static_cast<long double>(upness)*rideheight_specs[axle]+penetration;
        const float max_compression=travel_specs[axle];
        if(wheel.GetCompression()==0.0f)
        {
            const long double delta=compression-max_compression;
            maxDelta=maxDelta>delta?maxDelta:static_cast<float>(delta);
        }
        if(!(compression>0.0f))compression=0.0f;
        float newCompression=static_cast<float>(compression);
        if(compression>max_compression)
        {
            const long double delta=compression-max_compression;
            maxDelta=maxDelta>delta?maxDelta:static_cast<float>(delta);
            newCompression=max_compression;
            wheel.SetBottomOutTime(time);
        }
        if(newCompression>0.0f && upness>VehicleSystem::ENABLE_ROLL_STOPS_THRESHOLD)
        {
            ++wheelsOnGround;
            const float inverseTime=static_cast<float>(1.0L/dT);
            long double rise=(static_cast<long double>(newCompression)-wheel.GetCompression())*inverseTime;
            const float riseSpill=static_cast<float>(rise);
            const float spring=static_cast<float>((static_cast<long double>(newCompression)*progression[axle]+1.0f)*
                spring_specs[axle]*newCompression);
            if(shock_valving[axle]>0.0000009999999974752427f && shock_digression[axle]<1.0f)
            {
                const long double absoluteRise=rise<0.0f?-rise:rise;
                const float absoluteRiseSpill=static_cast<float>(absoluteRise);
                if(absoluteRise>shock_valving[axle])
                {
                    rise=std::pow(static_cast<long double>(absoluteRiseSpill)/shock_valving[axle],
                                  static_cast<long double>(shock_digression[axle]))*shock_valving[axle];
                    if(!(riseSpill>0.0f))rise=-rise;
                }
            }
            long double damp=rise*(rise>0.0f?shock_specs[axle]:shock_ext_specs[axle]);
            if(damp>static_cast<long double>(mass)*mSuspensionInfo->SHOCK_BLOWOUT()*9.8100004196167f)damp=0.0f;
            long double springForce=damp+sway_stiffness[i]+spring;
            if(!(springForce>0.0f))springForce=0.0f;
            const UMath::Vector3 verticalForce={
                static_cast<float>(static_cast<long double>(state.matrix.v1.x)*springForce),
                static_cast<float>(static_cast<long double>(state.matrix.v1.y)*springForce),
                static_cast<float>(static_cast<long double>(state.matrix.v1.z)*springForce)
            };
            UMath::Vector3 c={
                static_cast<float>(static_cast<long double>(groundZForwardY)-groundYForwardZ),
                static_cast<float>(static_cast<long double>(groundXForwardZ)-groundZForwardX),
                static_cast<float>(static_cast<long double>(groundYForwardX)-groundXForwardY)
            };
            const float crossX=static_cast<float>(static_cast<long double>(c.y)*forwardNormal.z-static_cast<long double>(c.z)*forwardNormal.y);
            const float crossY=static_cast<float>(static_cast<long double>(c.z)*forwardNormal.x-static_cast<long double>(forwardNormal.z)*c.x);
            const float crossZ=static_cast<float>(static_cast<long double>(forwardNormal.y)*c.x-static_cast<long double>(c.y)*forwardNormal.x);
            c.x=crossX;c.y=crossY;c.z=crossZ;
            long double d2=((static_cast<long double>(c.z)*groundNormal.z+static_cast<long double>(c.y)*groundNormal.y)+
                static_cast<long double>(c.x)*groundNormal.x)*4.0f-3.0f;
            if(!(d2>0.30000001192092896f))d2=0.30000001192092896f;
            const UMath::Vector3& wp=wheel.GetVelocity();
            const float lateralVelocity=static_cast<float>((static_cast<long double>(lateralNormal.y)*wp.y+
                static_cast<long double>(lateralNormal.x)*wp.x)+static_cast<long double>(lateralNormal.z)*wp.z);
            const float forwardVelocity=static_cast<float>((static_cast<long double>(forwardNormal.z)*wp.z+
                static_cast<long double>(forwardNormal.x)*wp.x)+static_cast<long double>(forwardNormal.y)*wp.y);
            const float load=static_cast<float>(d2*springForce);
            const float traction_force=wheel.UpdateLoaded(lateralVelocity,forwardVelocity,state.speed,load,state.time);
            long double lateralLimit=static_cast<long double>(inverseTime)*lateralVelocity*(static_cast<long double>(mass)*0.75f);
            if(lateralLimit<0.0f)lateralLimit=-lateralLimit;
            const float lowerLimit=static_cast<float>(-lateralLimit);
            long double lateral=traction_force<lateralLimit?static_cast<long double>(traction_force):lateralLimit;
            if(lowerLimit>lateral)lateral=lowerLimit;
            const UMath::Vector3 lateralForce={
                static_cast<float>(static_cast<long double>(lateralNormal.x)*lateral),
                static_cast<float>(static_cast<long double>(lateralNormal.y)*lateral),
                static_cast<float>(static_cast<long double>(lateralNormal.z)*lateral)
            };
            UMath::Vector3 driveDirection={
                static_cast<float>(static_cast<long double>(lateralNormal.y)*groundNormal.z-static_cast<long double>(lateralNormal.z)*groundNormal.y),
                static_cast<float>(static_cast<long double>(lateralNormal.z)*groundNormal.x-static_cast<long double>(groundNormal.z)*lateralNormal.x),
                static_cast<float>(static_cast<long double>(groundNormal.y)*lateralNormal.x-static_cast<long double>(lateralNormal.y)*groundNormal.x)
            };
            PcNormalizeUMathVector3Threshold(driveDirection,driveDirection);
            const long double driveX=static_cast<long double>(driveDirection.x)*wheel.GetLongitudeForce();
            const float driveY=static_cast<float>(static_cast<long double>(driveDirection.y)*wheel.GetLongitudeForce());
            const float driveZ=static_cast<float>(static_cast<long double>(driveDirection.z)*wheel.GetLongitudeForce());
            const float horizontalZ=static_cast<float>(static_cast<long double>(lateralForce.z)+driveZ);
            const UMath::Vector3 force={
                static_cast<float>((driveX+lateralForce.x)+verticalForce.x),
                static_cast<float>((static_cast<long double>(lateralForce.y)+driveY)+verticalForce.y),
                static_cast<float>(static_cast<long double>(horizontalZ)+verticalForce.z)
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
        for(unsigned int i=0;i<GetNumWheels();++i)
        {
            Tire& wheel=*mTires[i];
            const UMath::Vector3& arm=wheel.GetLocalArm();
            const float localY=static_cast<float>((static_cast<long double>(arm.y)+wheel.GetCompression())-rideheight_specs[i>>1]);
            UMath::Vector3 p;
            p.x=static_cast<float>(((static_cast<long double>(arm.z)*state.matrix.v2.x+static_cast<long double>(localY)*state.matrix.v1.x)+
                static_cast<long double>(arm.x)*state.matrix.v0.x)+state.matrix.v3.x);
            p.y=static_cast<float>(((static_cast<long double>(localY)*state.matrix.v1.y+static_cast<long double>(arm.z)*state.matrix.v2.y)+
                static_cast<long double>(arm.x)*state.matrix.v0.y)+state.matrix.v3.y);
            p.z=static_cast<float>(((static_cast<long double>(arm.z)*state.matrix.v2.z+static_cast<long double>(localY)*state.matrix.v1.z)+
                static_cast<long double>(arm.x)*state.matrix.v0.z)+state.matrix.v3.z);
            wheel.SetPosition(p);
            const float rX=static_cast<float>((static_cast<long double>(p.x)-state.world_cog.x)-state.matrix.v3.x);
            const long double rY=(static_cast<long double>(p.y)-state.world_cog.y)-state.matrix.v3.y;
            const float cogZ=static_cast<float>(static_cast<long double>(p.z)-state.world_cog.z);
            const long double rZ=static_cast<long double>(cogZ)-state.matrix.v3.z;
            const UMath::Vector3& force=wheel.GetForce();
            const UMath::Vector3 torque={
                static_cast<float>(rY*force.z-rZ*force.y),
                static_cast<float>(rZ*force.x-static_cast<long double>(rX)*force.z),
                static_cast<float>(static_cast<long double>(rX)*force.y-rY*force.x)
            };
            total_force.x=static_cast<float>(static_cast<long double>(total_force.x)+force.x);
            total_force.y=static_cast<float>(static_cast<long double>(total_force.y)+force.y);
            total_force.z=static_cast<float>(static_cast<long double>(total_force.z)+force.z);
            total_torque.x=static_cast<float>(static_cast<long double>(torque.x)+total_torque.x);
            total_torque.y=static_cast<float>(static_cast<long double>(torque.y)+total_torque.y);
            total_torque.z=static_cast<float>(static_cast<long double>(torque.z)+total_torque.z);
        }
        const long double yaw=(static_cast<long double>(total_torque.z)*state.matrix.v1.z+
            static_cast<long double>(total_torque.y)*state.matrix.v1.y)+static_cast<long double>(total_torque.x)*state.matrix.v1.x;
        long double scaledYaw=yaw*mTireInfo->YAW_SPEED();
        if(state.driver_style==1)scaledYaw*=1.600000023841858f;
        const long double counter_yaw=scaledYaw-yaw;
        total_torque.x=static_cast<float>(counter_yaw*state.matrix.v1.x+total_torque.x);
        total_torque.y=static_cast<float>(counter_yaw*state.matrix.v1.y+total_torque.y);
        total_torque.z=static_cast<float>(counter_yaw*state.matrix.v1.z+total_torque.z);
        mRB->Resolve(total_force,total_torque);
    }
    if(maxDelta>0.0f)
    {
        for(unsigned int i=0;i<GetNumWheels();++i)
            mTires[i]->SetY(static_cast<float>(static_cast<long double>(maxDelta)+mTires[i]->GetPosition().y));
        mRB->ModifyYPos(maxDelta);
    }
    if(wheelsOnGround && !mNumWheelsOnGround)
    {
        state.local_angular_vel.z=static_cast<float>(static_cast<long double>(state.local_angular_vel.z)*0.5f);
        state.local_angular_vel.y=static_cast<float>(static_cast<long double>(state.local_angular_vel.y)*0.5f);
        PcRotateVector3ByMatrix4(state.local_angular_vel,state.matrix,state.angular_vel);
        mRB->SetAngularVelocity(state.angular_vel);
    }
    mNumWheelsOnGround=wheelsOnGround;
}

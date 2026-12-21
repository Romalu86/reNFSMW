#include "Chassis.h"
#include "RigidBody.h"
#include "../PhysicsObject.h"
#include "../../physics/PhysicsInfo.hpp"
#include "../../interfaces/simables/IDamageable.h"
#include "../../../bware/inc/bMath.hpp"
#include <cmath>
#include <new>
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
// Original named members and complete native creation/contact/simulation chain.
class SuspensionTrailer : public Chassis {
public:
    class Tire : public Wheel {
public:
    enum LastRotationSign { WAS_POSITIVE,WAS_ZERO,WAS_NEGATIVE };
    float GetTraction() const; float GetRadius() const; float GetAngularVelocity() const; void SetAngularVelocity(float);
    float GetLoad() const; float GetCurrentSlip() const; float GetLateralSpeed() const;
    Tire(float,int,const Attrib::Gen::tires*,const Attrib::Gen::brakes*);
    ~Tire();
    void BeginFrame(); void EndFrame(float); void UpdateFree(float);
    void UpdateLoaded(float,float,float,float);
private:
    float mRadius,mBrake,mEBrake,mAV,mLoad,mLateralForce,mLongitudeForce,mAppliedTorque,mSlip,mLastTorque;
    int mWheelIndex; float mRoadSpeed; const Attrib::Gen::tires* mSpecs; const Attrib::Gen::brakes* mBrakes;
    int mAxleIndex; bool mSlipping; float mLateralSpeed; LastRotationSign mLastSign;
public:
    void SetBrake(float brake);
public:
    void SetEBrake(float ebrake);
public:
    void ApplyTorque(float torque);
public:
    float GetLateralForce() const;
public:
    float GetLongitudeForce() const;
    };
    SuspensionTrailer(const BehaviorParams&,const SuspensionParams&); ~SuspensionTrailer() ;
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
    void DoWheelForces(State&);
    void DoSimpleAero(State&);
    void ComputeState(float,State&) const;
    BehaviorSpecsPtr<Attrib::Gen::tires> mTireInfo;
    BehaviorSpecsPtr<Attrib::Gen::brakes> mBrakeInfo;
    BehaviorSpecsPtr<Attrib::Gen::chassis> mSuspensionInfo;
    IRigidBody* mRB; IDynamicsEntity* mIDynamicsEntity; ICollisionBody* mRBComplex; IDamageable* mIDamage;
    bool mPowerSliding; unsigned int mNumWheelsOnGround; float mMotionDampingFactor,mSteeringControl,mTimeInAir; bool mDriftPhysics;
    Tire* mTires[4];
};


float SuspensionTrailer::GetWheelAngularVelocity(int index) const
{
    return mTires[index]->GetAngularVelocity();
}


inline float SuspensionTrailer::Tire::GetAngularVelocity() const
{
    return mAV;
}


float SuspensionTrailer::GetWheelRadius(unsigned int index) const
{
    return mTires[index]->GetRadius();
}


inline float SuspensionTrailer::Tire::GetRadius() const
{
    return mRadius;
}


float SuspensionTrailer::GetWheelSlip(unsigned int index) const
{
    return mTires[index]->GetCurrentSlip();
}


inline float SuspensionTrailer::Tire::GetCurrentSlip() const
{
    return mSlip;
}


float SuspensionTrailer::GetWheelSkid(unsigned int index) const
{
    return mTires[index]->GetLateralSpeed();
}


inline float SuspensionTrailer::Tire::GetLateralSpeed() const
{
    return mLateralSpeed;
}


float SuspensionTrailer::GetWheelLoad(unsigned int index) const
{
    return mTires[index]->GetLoad();
}


inline float SuspensionTrailer::Tire::GetLoad() const
{
    return mLoad;
}


const UMath::Vector3& SuspensionTrailer::GetWheelPos(unsigned int index) const
{
    return mTires[index]->GetPosition();
}


const UMath::Vector3& SuspensionTrailer::GetWheelLocalPos(unsigned int index) const
{
    return mTires[index]->GetLocalArm();
}


float SuspensionTrailer::GetCompression(unsigned int index) const
{
    return mTires[index]->GetCompression();
}


const UMath::Vector4& SuspensionTrailer::GetWheelRoadNormal(unsigned int index) const
{
    return mTires[index]->GetNormal();
}


const SimSurface& SuspensionTrailer::GetWheelRoadSurface(unsigned int index) const
{
    return mTires[index]->GetSurface();
}


const UMath::Vector3& SuspensionTrailer::GetWheelVelocity(unsigned int index) const
{
    return mTires[index]->GetVelocity();
}


bool SuspensionTrailer::IsWheelOnGround(unsigned int i) const
{
    return mTires[i]->IsOnGround();
}


float SuspensionTrailer::GetWheelRoadHeight(unsigned int index) const
{
    return mTires[index]->GetNormal().w;
}


unsigned int SuspensionTrailer::GetNumWheels() const
{
    return 4;
}


int SuspensionTrailer::GetNumWheelsOnGround() const
{
    return static_cast<int>(mNumWheelsOnGround);
}


void SuspensionTrailer::ApplyVehicleEntryForces(bool,const UMath::Vector3&,bool)
{

}


void SuspensionTrailer::SetWheelAngularVelocity(int,float)
{

}


float SuspensionTrailer::GetToleratedSlip(unsigned int) const
{
    return 1.0f;
}


float SuspensionTrailer::GetWheelTraction(unsigned int index) const
{
    return mTires[index]->GetTraction();
}


inline float SuspensionTrailer::Tire::GetTraction() const
{
    return mEBrake>0.0f?0.0f:1.0f;
}


float SuspensionTrailer::GetWheelSlipAngle(unsigned int) const
{
    return GetVehicle()->GetSlipAngle();
}


float SuspensionTrailer::GetWheelSteer(unsigned int) const
{
    return 0.0f;
}


float SuspensionTrailer::GetMaxSteering() const
{
    return 0.0f;
}


UMath::Vector3 SuspensionTrailer::GetWheelCenterPos(unsigned int i) const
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


void SuspensionTrailer::MatchSpeed(float speed)
{
    mTires[0]->SetAngularVelocity(speed/mTires[0]->GetRadius());
    mTires[1]->SetAngularVelocity(speed/mTires[1]->GetRadius());
    mTires[2]->SetAngularVelocity(speed/mTires[2]->GetRadius());
    mTires[3]->SetAngularVelocity(speed/mTires[3]->GetRadius());
}


SuspensionTrailer::Tire::Tire(float radius,int index,const Attrib::Gen::tires* specs,const Attrib::Gen::brakes* brakes)
: Wheel(0),mRadius(radius>0.100000001490116119384765625f?radius:0.100000001490116119384765625f),mBrake(0),mEBrake(0),mAV(0),mLoad(0),mLateralForce(0),mLongitudeForce(0),mAppliedTorque(0),mSlip(0),mLastTorque(0),mWheelIndex(index),mRoadSpeed(0),mSpecs(specs),mBrakes(brakes),mAxleIndex(index>>1),mSlipping(false),mLateralSpeed(0),mLastSign(WAS_ZERO)
{}


void SuspensionTrailer::Tire::BeginFrame()
{mAppliedTorque=0.0f;mForce=UMath::Vector3::kZero;mLateralForce=0.0f;mLongitudeForce=0.0f;}


void SuspensionTrailer::Tire::UpdateFree(float dT )
{mLoad=0.0f;mSlip=0.0f;mSlipping=false;if(mEBrake>0.0f || mBrake>0.0f)mAV=0.0f;mLateralForce=0.0f;mLongitudeForce=0.0f;}


void SuspensionTrailer::Tire::SetBrake(float brake)
{mBrake=brake;}


void SuspensionTrailer::Tire::SetEBrake(float ebrake)
{mEBrake=ebrake;}


void SuspensionTrailer::Tire::SetAngularVelocity(float w)
{mAV=w;}


void SuspensionTrailer::Tire::ApplyTorque(float torque)
{mAppliedTorque=static_cast<float>(static_cast<long double>(torque)+mAppliedTorque);}


float SuspensionTrailer::Tire::GetLateralForce() const
{return mLateralForce;}


float SuspensionTrailer::Tire::GetLongitudeForce() const
{return mLongitudeForce;}


void SuspensionTrailer::DoSimpleAero(State& state)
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


void SuspensionTrailer::OnTaskSimulate(float dT)
{
    if(!mRB || !mRBComplex)return;
    State state;
    ComputeState(dT,state);
    mTires[0]->BeginFrame();mTires[1]->BeginFrame();mTires[2]->BeginFrame();mTires[3]->BeginFrame();
    DoSimpleAero(state);DoWheelForces(state);
    for(unsigned int i=0;i<4;++i)mTires[i]->UpdateTime(dT);
    if(GetNumWheelsOnGround())mTimeInAir=0.0f;
    else mTimeInAir=static_cast<float>((dT)+mTimeInAir);
}


void SuspensionTrailer::Reset()
{
    IRigidBody& rigidBody=*GetOwner()->GetRigidBody();
    unsigned int numonground=0;
    for(unsigned int i=0;i<GetNumWheels();++i)
    {
        Tire& wheel=*mTires[i];
        if(wheel.InitPosition(rigidBody,wheel.GetRadius()))
        {
            long double newCompression=static_cast<long double>(GetRideHeight(i))+wheel.GetNormal().w;
            if(newCompression<0.0f)newCompression=0.0f;
            wheel.SetCompression(static_cast<float>(newCompression));
            if(newCompression>0.0f)++numonground;
        }
    }
    mTimeInAir=0.0f;mMotionDampingFactor=0.0f;
    mNumWheelsOnGround=numonground;
}

// Complete original authored destructor; compiler deleting wrapper adds no source body.
SuspensionTrailer::~SuspensionTrailer()
{
    for(int i=0;i<4;++i) delete mTires[i];
}

// Native00690A00 contains only the inherited SimSurface cleanup.
SuspensionTrailer::Tire::~Tire() {}

// Native00690650 is RET4; original own definition014D8258.
void SuspensionTrailer::Tire::EndFrame(float dT ) {}

// Original globals014D839C/014D83A8, native data008F8D80/008F8FC4.
float TrailerCorneringForceTable[7]={0.0f,0.4000000059604645f,0.800000011920929f,
    1.2000000476837158f,1.600000023841858f,1.75f,1.649999976158142f};
Table TrailerCorneringForce(TrailerCorneringForceTable,7,0.0f,0.03333333507180214f);

extern "C" float rsqrt(float);
float VU0_Atan2(float,float);
namespace Dynamics { namespace Articulation { bool IsJoined(const IEntity*); } }
namespace VehicleSystem { extern float ENABLE_ROLL_STOPS_THRESHOLD; }

// Native006906B0..006909F7. The original dT argument has no native read.
void SuspensionTrailer::Tire::UpdateLoaded(float lat_vel,float fwd_vel,float load,float dT )
{
    const volatile float torqueScale=1.3558000326156616f;
    double brakeTorque=static_cast<double>(mBrakes->BRAKES().At(mAxleIndex))*
        torqueScale*4.0f;
    const volatile float ebt=static_cast<float>((mBrakes->EBRAKE())*
        torqueScale*10.0f);
    const float dynamicFriction=mSpecs->DYNAMIC_GRIP().At(mAxleIndex);
    const float staticFriction=mSpecs->STATIC_GRIP().At(mAxleIndex);
    mRoadSpeed=fwd_vel;mLateralSpeed=lat_vel;mLoad=load>0.0f?load:0.0f;
    brakeTorque*=mBrake;
    const volatile float ebrakeTorque=static_cast<float>((ebt)*mEBrake);
    if(fwd_vel>0.0f)brakeTorque=-brakeTorque;
    const double accumulatedBrake=brakeTorque+mAppliedTorque;
    mAppliedTorque=static_cast<float>(accumulatedBrake);
    const float signedEBrake=fwd_vel>0.0f?-(ebrakeTorque):ebrakeTorque;
    mAppliedTorque=static_cast<float>(accumulatedBrake+signedEBrake);
    const float absoluteForward=fwd_vel<0.0f?-fwd_vel:fwd_vel;
    const float slip_angle=VU0_Atan2(lat_vel,absoluteForward);
    mSlip=static_cast<float>((mRadius)*mAV-fwd_vel);
    mLongitudeForce=static_cast<float>((mAppliedTorque)/mRadius);
    const float gripScale=mSpecs->GRIP_SCALE().At(mAxleIndex);
    const float absoluteSlip=slip_angle<0.0f?-slip_angle:slip_angle;
    const float lateral=(TrailerCorneringForce.GetValue(absoluteSlip))*mLoad*gripScale;
    mLateralForce=static_cast<float>(slip_angle>0.0f?-lateral:lateral);
    if(mEBrake>0.5f)
    {
        if(mAxleIndex==1)mLateralForce=static_cast<float>((mLateralForce)*0.75f);
        mSlipping=true;mAV=0.0f;
    }
    else
    {
        if(mAxleIndex==1)mLateralForce=static_cast<float>((mLateralForce)*1.5f);
        mAV=static_cast<float>((fwd_vel)/mRadius);
    }
    const float forceSquared=static_cast<float>((mLongitudeForce)*mLongitudeForce+
        (mLateralForce)*mLateralForce);
    const float temp=rsqrt(forceSquared);
    const float max_force=(staticFriction)*mLoad;
    if(max_force<temp&&temp>0.0010000000474974513f)
    {
        const float ratio=(dynamicFriction)*mLoad/temp;
        mLateralForce=static_cast<float>(ratio*mLateralForce);
        mLongitudeForce=static_cast<float>(ratio*mLongitudeForce);
    }
    if(absoluteForward>1.0f)
        mLongitudeForce=static_cast<float>((mLongitudeForce)-
            std::sin((slip_angle)*6.2831854820251465f)*mLateralForce*0.5f);
    else
    {
        const float absoluteLateral=lat_vel<0.0f?-(lat_vel):lat_vel;
        mLateralForce=static_cast<float>((absoluteLateral<1.0f?absoluteLateral:1.0f)*mLateralForce);
    }
    if(mEBrake>0.0f){mAV=0.0f;mSlip=-fwd_vel;}
}

// Native006B2C00..006B2EF2; sp is unused by the PC constructor.
SuspensionTrailer::SuspensionTrailer(const BehaviorParams& bp,const SuspensionParams& sp )
    : Chassis(bp),mTireInfo(GetOwner(),0),mBrakeInfo(GetOwner(),0),mSuspensionInfo(GetOwner(),0),
      mRB(0),mIDynamicsEntity(0),mRBComplex(0),mPowerSliding(false),
      mNumWheelsOnGround(0),mMotionDampingFactor(0.0f),mSteeringControl(1.100000023841858f),
      mTimeInAir(0.0f),mDriftPhysics(false)
{
    EnableProfile("SuspensionTrailer");
    mRB=GetOwner()->PcQueryInterface<IRigidBody>();
    mRBComplex=GetOwner()->PcQueryInterface<ICollisionBody>();
    mIDynamicsEntity=GetOwner()->PcQueryInterface<IDynamicsEntity>();
    mIDamage=GetOwner()->PcQueryInterface<IDamageable>();
    for(int i=0;i<4;++i)
    {
        const float diameter=Physics::Info::WheelDiameter(mTireInfo,i<2);
        void* memory=Wheel::operator new(sizeof(Tire));
        Tire* tire=0;
        if(memory)
        {
            try { tire=::new(memory) Tire(static_cast<float>(static_cast<long double>(diameter)*0.5f),i,&mTireInfo,&mBrakeInfo); }
            catch(...) { Wheel::operator delete(memory,sizeof(Tire));throw; }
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

// Native0069FE50..0069FED2.
void SuspensionTrailer::OnBehaviorChange(const UCrc32& mechanic)
{
    Chassis::OnBehaviorChange(mechanic);
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<IDynamicsEntity>(&mIDynamicsEntity);
        GetOwner()->PcQueryInterface<ICollisionBody>(&mRBComplex);
        GetOwner()->PcQueryInterface<IRigidBody>(&mRB);
    }
    else if(mechanic.GetValue()==BEHAVIOR_MECHANIC_DAMAGE.GetHash32())
        GetOwner()->PcQueryInterface<IDamageable>(&mIDamage);
}

// Native0069FEE0..0069FFCE, including the original IEntity +8 base adjustment.
#pragma inline_depth(0)
void SuspensionTrailer::ComputeState(float dT,State& state) const
{
    Chassis::ComputeState(dT,state);
    if(mIDynamicsEntity&&!Dynamics::Articulation::IsJoined(static_cast<const Dynamics::IEntity*>(mIDynamicsEntity)))
    {
        state.ebrake_input=0.0f;state.brake_input=0.0f;state.gas_input=0.0f;
        state.cog=UMath::Vector3::kZero;
    }
    else
    {
        const float cg_z=static_cast<float>((mSuspensionInfo.ROLL_CENTER())*0.02539999969303608f);
        const float rearHeight=GetRideHeight(2);
        const float frontHeight=GetRideHeight(0);
        const float height=frontHeight>rearHeight?frontHeight:rearHeight;
        state.cog.x=0.0f;
        state.cog.y=static_cast<float>((cg_z)-(height+state.dimension.y));
        state.cog.z=0.0f;
    }
    mRBComplex->SetCenterOfGravity(state.cog);
}
#pragma inline_depth()

void bBreak();

// Native006B6BF0..006B6C86. The original trivial sp copy is dead in the PC.
Behavior* SuspensionTrailer::Construct(const BehaviorParams& params)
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
    return new SuspensionTrailer(params,sp);
}

// Original global014D9380; native CRT00888670 and storage009382D4.
Behavior::Prototype __SuspensionTrailer(UCrc32("SuspensionTrailer"),&SuspensionTrailer::Construct);

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(SuspensionTrailer)==0x104,"PC SuspensionTrailer allocation geometry");
static_assert(sizeof(SuspensionTrailer::Tire)==0x10C,"PC SuspensionTrailer tire geometry");
#endif

// Native006AD4F0..006ADFDA. Complete four-wheel contact pass; each wheel
// resolves its own force/torque before the common vertical correction.
#pragma inline_depth(0)
void SuspensionTrailer::DoWheelForces(State& state)
{
    const float dT=state.time;
    for(unsigned int i=0;i<4;++i){mTires[i]->SetBrake(state.brake_input);mTires[i]->SetEBrake(state.ebrake_input);}
    const float mass=state.mass;
    const UMath::Vector3& cog=state.cog;
    const UMath::Vector3 rotatedCog={
        static_cast<float>(((cog.z)*state.matrix.v2.x+(cog.x)*state.matrix.v0.x)+(cog.y)*state.matrix.v1.x),
        static_cast<float>(((cog.x)*state.matrix.v0.y+(cog.y)*state.matrix.v1.y)+(cog.z)*state.matrix.v2.y),
        static_cast<float>(((cog.y)*state.matrix.v1.z+(cog.z)*state.matrix.v2.z)+(cog.x)*state.matrix.v0.z)
    };
    unsigned int wheelsOnGround=0;
    float maxDelta=0.0f;
    float shock_specs[2],spring_specs[2],travel_specs[2],rideheight_specs[2],progression[2];
    for(unsigned int i=0;i<2;++i)
    {
        progression[i]=mSuspensionInfo.SPRING_PROGRESSION().At(i);
        shock_specs[i]=static_cast<float>((mSuspensionInfo.SHOCK_STIFFNESS().At(i))*175.12680053710938f);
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
    bool resolve=false;
    for(unsigned int i=0;i<4;++i)
    {
        const unsigned int axle=i>>1;
        Tire& wheel=*mTires[i];
        wheel.UpdatePosition(state.angular_vel,state.linear_vel,state.matrix,rotatedCog,state.time,
            wheel.GetRadius(),true,state.collider,static_cast<float>((state.dimension.y)*2.0f));
        const UMath::Vector4& groundNormal=wheel.GetNormal();
        const UMath::Vector4& forwardNormal=state.matrix.v2;
        UMath::Vector3 lateralNormal={
            static_cast<float>((forwardNormal.z)*groundNormal.y-(forwardNormal.y)*groundNormal.z),
            static_cast<float>((forwardNormal.x)*groundNormal.z-(groundNormal.x)*forwardNormal.z),
            static_cast<float>((groundNormal.x)*forwardNormal.y-(forwardNormal.x)*groundNormal.y)
        };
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
            maxDelta=maxDelta>delta?maxDelta:static_cast<float>(delta);
            newCompression=max_compression;
        }
        if(newCompression>0.0f&&upness>VehicleSystem::ENABLE_ROLL_STOPS_THRESHOLD)
        {
            ++wheelsOnGround;
            const float spring=((newCompression)*progression[axle]+1.0f)*spring_specs[axle]*newCompression;
            const float inverseTime=static_cast<float>(1.0f/dT);
            float damp=((newCompression)-wheel.GetCompression())*inverseTime*shock_specs[axle];
            if(damp>(mass)*mSuspensionInfo.SHOCK_BLOWOUT()*9.8100004196167f)damp=0.0f;
            const float springTotal=(damp+sway_stiffness[i])+spring;
            const float springForce=springTotal>0.0f?static_cast<float>(springTotal):0.0f;
            const UMath::Vector3 verticalForce={
                static_cast<float>((springForce)*state.matrix.v1.x),
                static_cast<float>((springForce)*state.matrix.v1.y),
                static_cast<float>((springForce)*state.matrix.v1.z)
            };
            const float scaledUpness=(upness)*4.0f-3.0f;
            const float loadScale=scaledUpness>0.30000001192092896f?static_cast<float>(scaledUpness):0.30000001192092896f;
            const UMath::Vector3& wp=wheel.GetVelocity();
            const float velocitySquared=static_cast<float>(((wp.z)*wp.z+
                (wp.y)*wp.y)+(wp.x)*wp.x);
            (void)rsqrt(velocitySquared);
            const float lateralVelocity=static_cast<float>(((lateralNormal.y)*wp.y+
                (lateralNormal.x)*wp.x)+(lateralNormal.z)*wp.z);
            const float forwardVelocity=static_cast<float>(((forwardNormal.y)*wp.y+
                (forwardNormal.z)*wp.z)+(forwardNormal.x)*wp.x);
            const float load=static_cast<float>((loadScale)*springForce);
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
            const float horizontalZ=static_cast<float>((driveForce.z)+lateralForce.z);
            const UMath::Vector3 force={
                static_cast<float>((driveX+lateralForce.x)+verticalForce.x),
                static_cast<float>(((driveForce.y)+lateralForce.y)+verticalForce.y),
                static_cast<float>((horizontalZ)+verticalForce.z)
            };
            wheel.SetForce(force);resolve=true;
        }
        else {wheel.SetForce(UMath::Vector3::kZero);wheel.UpdateFree(dT);}
        if(newCompression==0.0f)wheel.IncAirTime(dT);else wheel.SetAirTime(0.0f);
        wheel.SetCompression(newCompression);
    }
    if(resolve)
    {
        const UMath::Vector3 cg={
            static_cast<float>((((cog.x)*state.matrix.v0.x+(cog.y)*state.matrix.v1.x)+(cog.z)*state.matrix.v2.x)+state.matrix.v3.x),
            static_cast<float>((((cog.z)*state.matrix.v2.y+(cog.y)*state.matrix.v1.y)+(cog.x)*state.matrix.v0.y)+state.matrix.v3.y),
            static_cast<float>((((cog.y)*state.matrix.v1.z+(cog.x)*state.matrix.v0.z)+(cog.z)*state.matrix.v2.z)+state.matrix.v3.z)
        };
        for(unsigned int i=0;i<GetNumWheels();++i)
        {
            Tire& wheel=*mTires[i];const UMath::Vector3& arm=wheel.GetLocalArm();
            const float localY=static_cast<float>(((arm.y)+wheel.GetCompression())-rideheight_specs[i>>1]);
            UMath::Vector3 p={
                static_cast<float>((((arm.x)*state.matrix.v0.x+(localY)*state.matrix.v1.x)+(arm.z)*state.matrix.v2.x)+state.matrix.v3.x),
                static_cast<float>((((arm.z)*state.matrix.v2.y+(localY)*state.matrix.v1.y)+(arm.x)*state.matrix.v0.y)+state.matrix.v3.y),
                static_cast<float>((((localY)*state.matrix.v1.z+(arm.x)*state.matrix.v0.z)+(arm.z)*state.matrix.v2.z)+state.matrix.v3.z)
            };
            wheel.SetPosition(p);
            const float rx=(p.x)-cg.x,ry=(p.y)-cg.y,rz=(p.z)-cg.z;
            const UMath::Vector3& force=wheel.GetForce();
            const UMath::Vector3 torque={static_cast<float>(ry*force.z-rz*force.y),
                static_cast<float>(rz*force.x-rx*force.z),static_cast<float>(rx*force.y-ry*force.x)};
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

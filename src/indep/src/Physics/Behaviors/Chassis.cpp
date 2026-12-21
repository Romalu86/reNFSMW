#include "../Behavior.h"
#include "Chassis.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IRigidBody.h"


float Chassis::GetRideHeight(unsigned int idx) const
{
    return mAttributes.RIDE_HEIGHT().At(static_cast<int>(idx>>1))*0.02539999969303608f;
}


float Chassis::GuessCompression(unsigned int id,float downforce) const
{
    float compression=0.0f;
    if(downforce<0.0f) {
        const float stiffness=mAttributes.SPRING_STIFFNESS().At(static_cast<int>(id>>1))*175.12680053710938f;
        compression=(-1.0f/stiffness)*(downforce*0.25f);
    }
    return compression;
}


float Chassis::CalculateUndersteerFactor() const
{
    const float slip1=GetWheelSkid(1);
    const float slip=(GetWheelSkid(0)+slip1)*0.5f;
    const float steer1=GetWheelSteer(1);
    const float steer=(GetWheelSteer(0)+steer1)*0.5f;
    const float speed=GetOwner()->GetRigidBody()->GetSpeed();
    if(GetVehicle()->GetSpeed()>0.0f && speed>1.0f && steer*slip<0.0f) {
        const float magnitude=(slip<0.0f?-slip:slip)/speed;
        return magnitude<1.0f?magnitude:1.0f;
    }
    return 0.0f;
}


float Chassis::CalculateOversteerFactor() const
{
    const float speed=GetOwner()->GetRigidBody()->GetSpeed();
    if(GetVehicle()->GetSpeed()>0.0f && speed>1.0f) {
        const float slip3=GetWheelSkid(3);
        const float slip=(GetWheelSkid(2)+slip3)*0.5f;
        const float magnitude=(slip<0.0f?-slip:slip)/speed;
        return magnitude<1.0f?magnitude:1.0f;
    }
    return 0.0f;
}


void Chassis::OnTaskSimulate(float) {}


float Chassis::GetRenderMotion() const { return mAttributes.RENDER_MOTION(); }


void Chassis::DoTireHeat(const State& state)
{
    if(state.flags & State::IS_STAGING)
    {
        for(unsigned int i=0;i<GetNumWheels();++i)
        {
            if(GetWheelSlip(i)>0.5f)
            {
                const float heated=static_cast<float>(state.time)*0.3333333432674407958984375f+mTireHeat;
                mTireHeat=static_cast<float>(heated);
                mTireHeat=heated<1.0f?static_cast<float>(heated):1.0f;
                return;
            }
        }
    }
    else if(mTireHeat>0.0f)
    {
        const float cooled=static_cast<float>(mTireHeat)-static_cast<float>(state.time)*0.16666667163372039794921875f;
        mTireHeat=static_cast<float>(cooled);
        mTireHeat=cooled>0.0f?static_cast<float>(cooled):0.0f;
    }
}

#include "../../../bware/inc/bMath.hpp"
#include "../../Misc/Table.hpp"

float GripVsSpeed[10]={0.8330000042915344f,0.9580000042915344f,1.0080000162124634f,1.016700029373169f,1.0329999923706055f,1.0329999923706055f,1.0329999923706055f,1.016700029373169f,1.0f,1.0f};
#pragma data_seg(push, ".data$553")
Table GripRangeTable(GripVsSpeed,10,0.0f,1.0f);
#pragma data_seg(pop)

float TractionVsSpeed[10]={0.9089999794960022f,1.0449999570846558f,1.090000033378601f,1.090000033378601f,1.090000033378601f,1.090000033378601f,1.090000033378601f,1.0449999570846558f,1.0f,1.0f};
#pragma data_seg(push, ".data$552")
Table TractionRangeTable(TractionVsSpeed,10,0.0f,1.0f);
#pragma data_seg(pop)

// Real PC bodies; the existing original spellings are provisional native
// associations here, explicitly journaled instead of claimed as PS2 mappings.
float Chassis::ComputeMaxSlip(const State& state) const
{
    const float result = PcClampedRangeFraction(state.speed, 10.0f, 71.0f) + 0.5f;
    if(state.gear==0) return 71.0f;
    return result;
}

float Chassis::ComputeLateralGripScale(const State& state) const
{
    if(state.driver_style==1) return 3.0f;
    float a=PcClampedRangeFraction(state.speed,0.0f,37.99755096435547f);
    return GripRangeTable.GetValue(a)*1.2000000476837158f;
}

float Chassis::ComputeTractionScale(const State& state) const
{
    float result;
    if(state.driver_style==1) result=1.100000023841858f;
    else
    {
        float a=PcClampedRangeFraction(state.speed,0.0f,37.99755096435547f);
        result=static_cast<float>(TractionRangeTable.GetValue(a))*1.100000023841858f;
    }
    if(state.gear==0) return 2.0f;
    return static_cast<float>(result);
}

#include "../../interfaces/simables/ICollisionBody.h"
#include <cmath>

void Chassis::SetCOG(float extra_bias,float extra_ride)
{
    const float front_z=mAttributes.FRONT_AXLE();
    const float rear_z=front_z-mAttributes.WHEEL_BASE();
    IRigidBody* irb=GetOwner()->GetRigidBody();
    const float dim_y=irb->GetDimension().y;
    float fwbias=(extra_bias+mAttributes.FRONT_WEIGHT_BIAS())*0.009999999776482582f;
    if(GetNumWheelsOnGround()==0) fwbias=0.5f;
    const float cg_z=(static_cast<float>(front_z)-rear_z)*fwbias+rear_z;
    const float rollCenter=static_cast<float>(mAttributes.ROLL_CENTER())*0.02539999969303608f;
    const float addedRide=static_cast<float>(extra_ride)*0.02539999969303608f;
    const float rearRide=static_cast<float>(static_cast<float>(mAttributes.RIDE_HEIGHT().Rear)*0.02539999969303608f+addedRide);
    float ride=static_cast<float>(mAttributes.RIDE_HEIGHT().Front)*0.02539999969303608f+addedRide;
    if(!(ride>rearRide)) ride=rearRide;
    UMath::Vector3 cog;
    cog.x=0.0f;
    cog.y=static_cast<float>(rollCenter-(ride+dim_y));
    cog.z=static_cast<float>(cg_z);
    mRBComplex->SetCenterOfGravity(cog);
}

void Chassis::ComputeAckerman(float steering,const State& state,UMath::Vector4* left,UMath::Vector4* right) const
{
    const float wheelbase=mAttributes.WHEEL_BASE();
    const float wheeltrack=mAttributes.TRACK_WIDTH().Front;
    long double steer_inside=static_cast<long double>(steering)*6.2831854820251465f;
    if(steer_inside>3.1415927410125732f) steer_inside-=6.2831854820251465f;
    bool going_right=true;
    if(steer_inside<0.0f){going_right=false;steer_inside=-steer_inside;}
    const float steer_outside=static_cast<float>((static_cast<long double>(wheelbase)*steer_inside)/(steer_inside*wheeltrack+wheelbase));
    const float steer0=going_right?steer_outside:static_cast<float>(-steer_inside);
    const float steer1=going_right?static_cast<float>(steer_inside):-steer_outside;
    UMath::Vector3 r;
    r.z=static_cast<float>(std::cos(static_cast<long double>(steer1)));
    r.y=0.0f;
    r.x=static_cast<float>(std::sin(static_cast<long double>(steer1)));
    PcRotateVector3ByMatrix4(r,state.matrix,r);
    right->x=r.x;right->y=r.y;right->z=r.z;right->w=steer1;
    UMath::Vector3 l;
    l.z=static_cast<float>(std::cos(static_cast<long double>(steer0)));
    l.y=0.0f;
    l.x=static_cast<float>(std::sin(static_cast<long double>(steer0)));
    PcRotateVector3ByMatrix4(l,state.matrix,l);
    left->x=l.x;left->y=l.y;left->z=l.z;left->w=steer0;
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IEngineDamage.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/ISpikeable.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../interfaces/simables/Itransmission.h"
void Chassis::OnBehaviorChange(const UCrc32& mechanic)
{
    const unsigned int key=mechanic.GetValue();
    if(key==BEHAVIOR_MECHANIC_ENGINE.GetHash32())
    {
        GetOwner()->PcQueryInterface(&mTransmission);
        GetOwner()->PcQueryInterface(&mEngine);
        GetOwner()->PcQueryInterface(&mDragTrany);
        GetOwner()->PcQueryInterface(&mEngineDamage);
    }
    else if(key==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface(&mInput);
    }
    else if(key==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface(&mRBComplex);
    }
    else if(key==BEHAVIOR_MECHANIC_DAMAGE.GetHash32())
    {
        ISpikeable* spikeDamage;
        GetOwner()->PcQueryInterface(&spikeDamage);
        mSpikeDamage=spikeDamage;
    }
}

#include "../PhysicsObject.h"
#include "../../interfaces/simables/IEngineDamage.h"
#include "../../interfaces/simables/ISpikeable.h"

Chassis::Chassis(const BehaviorParams& bp)
    : VehicleBehavior(bp,0),ISuspension(bp.fowner),mAttributes(GetOwner(),0),
      mJumpTime(0.0f),mJumpAlititude(0.0f),mTireHeat(0.0f)
{
    GetOwner()->PcQueryInterface<ICollisionBody>(&mRBComplex);
    GetOwner()->PcQueryInterface<IInput>(&mInput);
    GetOwner()->PcQueryInterface<IEngine>(&mEngine);
    GetOwner()->PcQueryInterface<ITransmission>(&mTransmission);
    GetOwner()->PcQueryInterface<IDragTransmission>(&mDragTrany);
    GetOwner()->PcQueryInterface<IEngineDamage>(&mEngineDamage);
    GetOwner()->PcQueryInterface<ISpikeable>(&mSpikeDamage);
}

#include "../../physics/PhysicsInfo.hpp"
#include "../../physics/PhysicsTunings.h"
#include <cmath>

// Four actual adjustable PC floats; original global spellings are unproved.
// Original 0x014A0EF0; PC 008F89D0.
float AeroDropOff=0.5f;
// Original 0x014A0EFC; PC 008F89D4.
float AeroDropOffMin=0.4000000059604645f;
// Original 0x014A0F08; PC 008F89D8.
float OffThrottleDragFactor=2.0f;
// Original 0x014A0F14; PC 008F89DC.
float OffThrottleDragCenterHeight=-0.10000000149011612f;

void Chassis::DoAerodynamics(const State& state,float drag_pct,float aero_pct,float aero_front_z,float aero_rear_z,const Physics::Tunings* tunings)
{
    IRigidBody* irb=GetOwner()->GetRigidBody();
    if(drag_pct>0.0f)
    {
        const long double offThrottle=1.0L-state.gas_input;
        long double drag=(static_cast<long double>(mAttributes.DRAG_COEFFICIENT())*state.speed)*drag_pct;
        drag*=((static_cast<long double>(OffThrottleDragFactor)-1.0f)*offThrottle+1.0f);
        if(tunings)drag*=static_cast<long double>(tunings->Value[Physics::Tunings::AERODYNAMICS])*0.25f+1.0f;
        drag=-drag;
        const float roundedDrag=static_cast<float>(drag);
        UMath::Vector3 drag_vector;
        drag_vector.x=static_cast<float>(drag*state.linear_vel.x);
        drag_vector.y=static_cast<float>(static_cast<long double>(state.linear_vel.y)*roundedDrag);
        drag_vector.z=static_cast<float>(static_cast<long double>(state.linear_vel.z)*roundedDrag);
        UMath::Vector3 drag_center=state.cog;
        if(state.ground_effect>=0.5f)drag_center.y=static_cast<float>(offThrottle*OffThrottleDragCenterHeight+drag_center.y);
        PcTransformPoint3ByMatrix4(drag_center,state.matrix,drag_center);
        irb->ResolveForce(drag_vector,drag_center);
    }
    if(!(aero_pct>0.0f))return;
    float upness=state.matrix.v1.y>0.0f?state.matrix.v1.y:0.0f;
    if(state.ground_effect>=0.5f)upness=1.0f;
    long double movementX=state.matrix.v2.x;
    long double movementY=state.matrix.v2.y;
    long double movementZ=state.matrix.v2.z;
    if(state.speed>9.99999974737875163555e-5f)
    {
        const long double inverseSpeed=1.0L/state.speed;
        const float inverseStored=static_cast<float>(inverseSpeed);
        movementX=static_cast<long double>(state.linear_vel.x)*inverseSpeed;
        movementY=static_cast<long double>(state.linear_vel.y)*inverseStored;
        movementZ=static_cast<long double>(state.linear_vel.z)*inverseStored;
    }
    const long double dot=(movementZ*state.matrix.v2.z+movementY*state.matrix.v2.y)+movementX*state.matrix.v2.x;
    const float positiveDot=dot>0.0f?static_cast<float>(dot):0.0f;
    long double direction=std::pow(static_cast<double>(positiveDot),static_cast<double>(AeroDropOff));
    if(AeroDropOffMin>direction)direction=AeroDropOffMin;
    const float directionStored=static_cast<float>(direction);
    long double downforce=((static_cast<long double>(Physics::Info::AerodynamicDownforce(mAttributes,state.speed))*directionStored)*upness)*aero_pct;
    if(state.ground_effect==0.0f)downforce*=0.800000011920928955078125f;
    if(tunings)downforce*=static_cast<long double>(tunings->Value[Physics::Tunings::AERODYNAMICS])*0.25f+1.0f;
    if(!(downforce>0.0f))return;
    UMath::Vector3 aero_center=state.cog;
    if(state.ground_effect!=0.0f)
        aero_center.z=static_cast<float>((static_cast<long double>(mAttributes.AERO_CG())*0.00999999977648258209228515625f)*(static_cast<long double>(aero_front_z)-aero_rear_z)+aero_rear_z);
    UMath::Vector3 force;
    force.x=0.0f;force.y=static_cast<float>(-downforce);force.z=0.0f;
    PcTransformPoint3ByMatrix4(aero_center,state.matrix,aero_center);
    PcRotateVector3ByMatrix4(force,state.matrix,force);
    irb->ResolveForce(force,aero_center);
}

#include "../../Sim/SimTypes.h"
extern "C" float rsqrt(float);
float VU0_Atan2(float opposite,float adjacent);

void Chassis::ComputeState(float dT,State& state) const
{
    IRigidBody* irb=GetOwner()->GetRigidBody();
    state.time=dT;
    state.flags=0;
    state.collider=irb->GetWCollider();
    state.inertia=mRBComplex->GetInertiaTensor();
    state.dimension=irb->GetDimension();
    irb->GetMatrix4(state.matrix);
    const UMath::Vector3 evaluatedPosition=irb->GetPosition();
    state.matrix.v3.x=evaluatedPosition.x;state.matrix.v3.y=evaluatedPosition.y;state.matrix.v3.z=evaluatedPosition.z;state.matrix.v3.w=1.0f;
    const UMath::Vector3& linear=irb->GetLinearVelocity();
    state.local_vel=linear;
    state.linear_vel=linear;
    irb->ConvertWorldToLocal(state.local_vel,false);
    const UMath::Vector3& angular=irb->GetAngularVelocity();
    state.angular_vel=angular;
    state.local_angular_vel=angular;
    irb->ConvertWorldToLocal(state.local_angular_vel,false);
    const float squared=static_cast<float>((static_cast<float>(state.linear_vel.x)*state.linear_vel.x+static_cast<float>(state.linear_vel.y)*state.linear_vel.y)+static_cast<float>(state.linear_vel.z)*state.linear_vel.z);
    state.speed=rsqrt(squared);
    if(state.local_vel.z<1.0f)state.slipangle=0.0f;
    else state.slipangle=VU0_Atan2(state.local_vel.x,state.local_vel.z);
    const InputControls& controls=mInput->GetControls();
    const float gas=controls.fGas;
    state.gas_input=gas<1.0f?(0.0f>gas?0.0f:gas):1.0f;
    const float brake=controls.fBrake;
    state.brake_input=brake<1.0f?(0.0f>brake?0.0f:brake):1.0f;
    state.ebrake_input=controls.fHandBrake;
    const float steeringInput=controls.fSteering;
    state.steer_input=steeringInput<1.0f?(-1.0f>steeringInput?-1.0f:steeringInput):1.0f;
    state.cog=mRBComplex->GetCenterOfGravity();
    state.ground_effect=static_cast<float>(static_cast<float>(GetNumWheelsOnGround())*0.25f);
    state.mass=irb->GetMass();
    state.driver_style=static_cast<short>(GetVehicle()->GetDriverStyle());
    state.driverClass=static_cast<short>(GetVehicle()->GetDriverClass());
    if(GetVehicle()->IsStaging())state.flags|=State::IS_STAGING;
    state.nos_boost=mEngine?mEngine->GetNOSBoost():1.0f;
    state.gear=mTransmission?static_cast<short>(mTransmission->GetGear()):static_cast<short>(G_NEUTRAL);
    state.shift_boost=mDragTrany?mDragTrany->GetShiftBoost():1.0f;
    if((mEngineDamage && mEngineDamage->IsBlown()) || GetVehicle()->IsDestroyed())
    {
        state.brake_input=1.0f;
        state.gas_input=0.0f;
        state.ebrake_input=1.0f;
    }
    PcRotateVector3ByMatrix4(state.cog,state.matrix,state.world_cog);
    state.blown_tires=0;
    if(mSpikeDamage)
    {
        const unsigned int num_wheels=GetNumWheels();
        for(unsigned int i=0;i<num_wheels;++i)
            if(mSpikeDamage->GetTireDamage(i)==TIRE_DAMAGE_BLOWN)
                state.blown_tires=static_cast<short>(static_cast<unsigned short>(state.blown_tires)|static_cast<unsigned short>(1u<<(i&31u)));
    }
    if(GetVehicle()->IsDestroyed())state.flags|=State::IS_DESTROYED;
}

#pragma inline_depth(0)
Chassis::SleepState Chassis::DoSleep(const State& state)
{
    if(state.flags&State::IS_STAGING)return SS_NONE;
    IRigidBody* irb=GetOwner()->GetRigidBody();
    if(state.speed<0.5f)
    {
        const int grounded=GetNumWheelsOnGround();
        if(static_cast<unsigned int>(grounded)==GetNumWheels()
           && static_cast<float>(state.ebrake_input)+state.brake_input>0.0f
           && state.gas_input==0.0f
           && PcMagnitudeUMathVector3(state.angular_vel)<0.25f
           && !mRBComplex->HasHadCollision())
        {
            if(state.speed<9.9999999747524270788e-7f)mRBComplex->Damp(1.0f);
            else mRBComplex->Damp(static_cast<float>(1.0L-state.speed));
            for(unsigned int i=0;i<GetNumWheels();++i)SetWheelAngularVelocity(static_cast<int>(i),0.0f);
            return SS_ALL;
        }
    }
    if(!(state.speed<1.0f))return SS_NONE;
    const float squared=static_cast<float>((static_cast<float>(state.angular_vel.x)*state.angular_vel.x+static_cast<float>(state.angular_vel.y)*state.angular_vel.y)+static_cast<float>(state.angular_vel.z)*state.angular_vel.z);
    if(!(rsqrt(squared)<0.25f) || !(state.gas_input<=0.0f))return SS_NONE;
    UMath::Vector3 linear=state.local_vel;
    UMath::Vector3 angular=state.local_angular_vel;
    UMath::Vector3 correctionForce=mRBComplex->GetForce();
    UMath::Vector3 torque=mRBComplex->GetTorque();
    irb->ConvertWorldToLocal(correctionForce,false);
    irb->ConvertWorldToLocal(torque,false);
    linear.x=static_cast<float>(static_cast<float>(linear.x)*state.speed);
    angular.y=static_cast<float>(static_cast<float>(angular.y)*state.speed);
    const long double amount=1.0L-state.speed;
    correctionForce.x=static_cast<float>(-(static_cast<float>(correctionForce.x)*amount));
    torque.y=static_cast<float>(-(amount*torque.y));
    PcRotateVector3ByMatrix4(linear,state.matrix,linear);
    PcRotateVector3ByMatrix4(angular,state.matrix,angular);
    PcRotateVector3ByMatrix4(torque,state.matrix,torque);
    PcRotateVector3ByMatrix4(correctionForce,state.matrix,correctionForce);
    irb->Resolve(correctionForce,torque);
    irb->SetLinearVelocity(linear);
    irb->SetAngularVelocity(angular);
    return SS_LATERAL;
}
#pragma inline_depth()

// Original globals014A2474/014A2480; native initializer008884A0.
// Its three serialized points reside at008F8E1C.
bVector2 JumpStabilizationGraph[3]= {
    bVector2(0.0f, 0.0f),
    bVector2(0.4000000059604645f, 0.15000000596046448f),
    bVector2(2.0f, 5.0f)
};
Graph JumpStabilization(JumpStabilizationGraph,3);

// Native006A8F40..006A9390; original own definition014A24A4.
void Chassis::DoJumpStabilizer(const State& state)
{
    if(!mRBComplex) return;
    const int nTouching=GetNumWheelsOnGround();
    bool resolve=false;
    const UMath::Vector4 ground_normal=mRBComplex->GetGroundNormal();
    const float altitude=-ground_normal.w;
    const float ground_alignment=static_cast<float>(
        ((ground_normal.z)*state.matrix.v1.z+
         (ground_normal.y)*state.matrix.v1.y)+
         (ground_normal.x)*state.matrix.v1.x);
    UMath::Vector3 damping_torque=UMath::Vector3::kZero;
    UMath::Vector3 damping_force=UMath::Vector3::kZero;
    if(nTouching==0)
    {
        mJumpTime=static_cast<float>((state.time)+mJumpTime);
        mJumpAlititude=mJumpAlititude>altitude?mJumpAlititude:altitude;
        float accel=3.0f;
        if(mJumpTime>1.0f && ground_alignment>0.9599999785423279f &&
           mJumpAlititude>2.0f && state.linear_vel.y<0.0f && altitude<6.0f)
        {
            const float alt_ratio=static_cast<float>(1.0f-PcClampedRangeFraction(altitude,0.0f,6.0f));
            accel=(PcClampedRangeFraction(state.speed,0.0f,20.0f))*alt_ratio*10.0f+3.0f;
        }
        damping_force.y=static_cast<float>((damping_force.y)-(accel*state.mass));
        resolve=true;
    }
    else
    {
        mJumpTime=0.0f;
        mJumpAlititude=0.0f;
    }
    if(nTouching<2 && state.matrix.v1.y>0.800000011920929f && !mRBComplex->IsInGroundContact())
    {
        const float speed_ratio=PcClampedRangeFraction(state.speed,0.0f,5.0f);
        const float angular_speed=PcMagnitudeUMathVector3(state.local_angular_vel);
        const float damping=static_cast<float>((JumpStabilization.GetValue(angular_speed))*speed_ratio);
        UMath::Vector3 damping_moment;
        PcMultiplyVector3Sequential(reinterpret_cast<const bVector3*>(&state.local_angular_vel),
            reinterpret_cast<const bVector3*>(&state.inertia),reinterpret_cast<bVector3*>(&damping_moment));
        PcScaleUMathVector3(damping_moment,-damping,damping_moment);
        damping_moment.y=0.0f;
        PcRotateVector3ByMatrix4(damping_moment,state.matrix,damping_moment);
        damping_torque.x=static_cast<float>((damping_torque.x)+damping_moment.x);
        damping_torque.y=static_cast<float>((damping_torque.y)+damping_moment.y);
        damping_torque.z=static_cast<float>((damping_moment.z)+damping_torque.z);
        resolve=true;
    }
    if(nTouching==0 && ground_normal.y>0.8999999761581421f && state.matrix.v1.y>0.1f &&
       ground_alignment>0.800000011920929f && altitude>9.999999974752427e-7f)
    {
        const float altitude_ramp=static_cast<float>(1.0f-PcClampedRangeFraction(altitude,0.0f,15.0f));
        const float damping=PcClampedRangeFraction(state.speed,0.0f,5.0f);
        const UMath::Vector3& vRight=reinterpret_cast<const UMath::Vector3&>(state.matrix.v0);
        const UMath::Vector3& vForward=reinterpret_cast<const UMath::Vector3&>(state.matrix.v2);
        const UMath::Vector3& vGround=reinterpret_cast<const UMath::Vector3&>(ground_normal);
        UMath::Vector3 vFlatFwd;
        PcNormalizedCrossUMathVector3(vRight,vGround,vFlatFwd);
        float alignment=((vFlatFwd.z)*vForward.z+
            (vFlatFwd.y)*vForward.y)+(vFlatFwd.x)*vForward.x;
        float dot=static_cast<float>(alignment);
        if(alignment<0.9900000095367432f)
        {
            UMath::Vector3 vMoment;
            PcNormalizedCrossUMathVector3(vFlatFwd,vForward,vMoment);
            const float fMag=static_cast<float>(((dot)-1.0f)*state.mass*altitude_ramp*damping*40.0f);
            PcMultiplyAddUMathVector3(vMoment,fMag,damping_torque,damping_torque);
            resolve=true;
        }
        UMath::Vector3 vFlatRight;
        PcNormalizedCrossUMathVector3(vGround,vForward,vFlatRight);
        alignment=((vFlatRight.z)*vRight.z+
            (vFlatRight.y)*vRight.y)+(vFlatRight.x)*vRight.x;
        dot=static_cast<float>(alignment);
        if(alignment<0.9900000095367432f)
        {
            UMath::Vector3 vMoment;
            PcNormalizedCrossUMathVector3(vFlatRight,vRight,vMoment);
            const float fMag=static_cast<float>(((dot)-1.0f)*state.mass*altitude_ramp*damping*20.0f);
            PcMultiplyAddUMathVector3(vMoment,fMag,damping_torque,damping_torque);
            resolve=true;
        }
    }
    if(resolve)
    {
        IRigidBody* irb=GetOwner()->GetRigidBody();
        irb->Resolve(damping_force,damping_torque);
    }
}

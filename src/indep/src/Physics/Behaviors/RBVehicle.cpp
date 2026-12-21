#include "../../physics/behaviors/rbvehicle.h"
#include "../../Sim/SimTypes.h"
#include "../../generated/attribsys/genericaccessor.h"
#include "../../../bware/inc/bMath.hpp"

// Native0068BD60..0068BEEE. The player branch retains the original
// multiply-by-zero operations, including their nonfinite behavior.
void RBVehicle::ModifyCollision(const SimSurface& other,
    const Dynamics::Collision::Plane& plane,Dynamics::Collision::Moment& myMoment)
{
    RigidBody::ModifyCollision(other,plane,myMoment);
    if(GetOwner()->IsPlayer())
    {
        const UMath::Vector3& forward=GetForwardVector();
        const long double noseProjection=-((static_cast<float>(plane.normal.z)*forward.z+
                                             static_cast<float>(plane.normal.y)*forward.y)+
                                             static_cast<float>(plane.normal.x)*forward.x);
        const float nose_dot=static_cast<float>(noseProjection);
        if(noseProjection>=-1.0L)
        {
            const UMath::Vector3& velocity=GetLinearVelocity();
            const float closing_speed=static_cast<float>(-((static_cast<float>(plane.normal.z)*velocity.z+
                                                            static_cast<float>(plane.normal.y)*velocity.y)+
                                                            static_cast<float>(plane.normal.x)*velocity.x));
            const float closingFraction=PcClampedRangeFraction(closing_speed,0.0f,5.0f);
            const long double damp=static_cast<float>(PcClampedRangeFraction(nose_dot,-1.0f,1.0f))*closingFraction;
            UMath::Vector3 inertia=myMoment.GetInertia();
            inertia.y=static_cast<float>((8.0L*damp+1.0L)*inertia.y);
            myMoment.SetElasticity(static_cast<float>(damp*0.0L));
            myMoment.SetInertia(inertia);
        }
        UMath::Vector3 cog=myMoment.GetCG();
        cog.y=static_cast<float>(static_cast<float>(cog.y)*0.0L);
        myMoment.SetCG(cog);
    }
    else
    {
        UMath::Vector3 cog=myMoment.GetCG();
        cog.y=0.0f;
        myMoment.SetCG(cog);
    }
}

// Native0069ABF0..0069AF06; original RBVehicle.cpp own definition.
#pragma optimize("s", on)
void RBVehicle::ModifyCollision(const RigidBody& other,
    const Dynamics::Collision::Plane& plane,Dynamics::Collision::Moment& myMoment)
{
    RigidBody::ModifyCollision(other,plane,myMoment);
    const SimableType type=other.GetSimableType();
    if(mVehicle->IsAnimating())
        myMoment.MakeImmobile(true,0.0f);
    else if(type==static_cast<SimableType>(1))
    {
        if(GetOwner()->IsPlayer())
        {
            if(mSuspension&&mSuspension->GetNumWheelsOnGround()>2)
            {
                ISuspension* suspension;
                if(other.GetOwner()->PcQueryInterface<ISuspension>(&suspension)&&
                   suspension->GetNumWheelsOnGround()>2)
                {
                    UMath::Vector3 cg=myMoment.GetCG();
                    const UMath::Vector3& position=GetPosition();
                    cg.y=static_cast<float>((static_cast<long double>(plane.point.y)-position.y)-0.125f);
                    myMoment.SetCG(cg);
                }
            }
        }
        else if(mPlayerReactions.IsValid())
        {
            IVehicle* vehicle=other.GetOwner()->PcQueryInterface<IVehicle>();
            if(vehicle)
            {
                const DriverClass driver=vehicle->GetDriverClass();
                if(driver==DRIVER_RACER||driver==DRIVER_HUMAN)
                {
                    const CollisionReactionRecord& reaction=ChooseReaction(plane);
                    myMoment.SetElasticity(PcClampScalarUpperFirst(
                        static_cast<float>(static_cast<long double>(reaction.Elasticity)+myMoment.GetElasticity()),0.0f,1.0f));
                    if(reaction.MassScale>0.0f)
                    {
                        const UMath::Vector3& principal=myMoment.GetInertia();
                        UMath::Vector3 inertia;
                        inertia.x=static_cast<float>(static_cast<long double>(reaction.MassScale)*principal.x);
                        inertia.y=static_cast<float>(static_cast<long double>(reaction.MassScale)*principal.y);
                        inertia.z=static_cast<float>(static_cast<long double>(reaction.MassScale)*principal.z);
                        myMoment.SetInertia(inertia);
                        myMoment.SetMass(static_cast<float>(static_cast<long double>(myMoment.GetMass())*reaction.MassScale));
                    }
                    UMath::Vector3 cg=myMoment.GetCG();
                    cg.y=static_cast<float>(static_cast<long double>(cg.y)+reaction.RollHeight);
                    cg.z=static_cast<float>(static_cast<long double>(cg.z)+reaction.WeightBias);
                    myMoment.SetCG(cg);
                }
            }
        }
    }
    else if(type==static_cast<SimableType>(2)&&!other.IsSleeping())
    {
        bool no_car_effect=false;
        if(other.GetOwner()->GetAttributes()->NO_CAR_EFFECT(no_car_effect,0)&&no_car_effect)
            myMoment.MakeImmobile(true,0.0f);
    }
    if(mCollisionMass>0.000001f&&!myMoment.IsImmobile())
    {
        const long double tensorscale=(myMoment.GetMass()>0.0f?
            1.0L/myMoment.GetMass():0.0L)*mCollisionMass;
        const UMath::Vector3& principal=myMoment.GetInertia();
        UMath::Vector3 inertia;
        inertia.x=static_cast<float>(tensorscale*principal.x);
        inertia.y=static_cast<float>(tensorscale*principal.y);
        inertia.z=static_cast<float>(tensorscale*principal.z);
        myMoment.SetInertia(inertia);
        myMoment.SetMass(mCollisionMass);
    }
    UMath::Vector3 cog;
    cog.x=static_cast<float>(static_cast<long double>(mCollisionCOG.x)+myMoment.GetCG().x);
    cog.y=static_cast<float>(static_cast<long double>(myMoment.GetCG().y)+mCollisionCOG.y);
    cog.z=static_cast<float>(static_cast<long double>(myMoment.GetCG().z)+mCollisionCOG.z);
    myMoment.SetCG(cog);
}
#pragma optimize("", on)


unsigned int RBVehicle::GetNumContactPoints() const
{
    unsigned int result=RigidBody::GetNumContactPoints();
    if(mSuspension) result+=mSuspension->GetNumWheelsOnGround();
    return result;
}


bool RBVehicle::IsInGroundContact() const
{
    if(mSuspension && mSuspension->GetNumWheelsOnGround()!=0) return true;
    return (RigidBody::IsInGroundContact()) ? true : false;
}


bool RBVehicle::CanCollideWith(const RigidBody& other) const
{
    if (!mObjectCollisionsEnabled) return false;
    if (mData->GetStatus(0x100u) && other.mData->GetStatus(0x100u)) return false;
    return true;
}


bool RBVehicle::ShouldSleep() const
{
    if (GetVehicle()->IsAnimating()) return false;
    if (HasHadObjectCollision()) return false;
    if(mSuspension && mSuspension->GetNumWheelsOnGround()!=0 && mDeadOnWheels<2.0f) return false;
    return RigidBody::ShouldSleep();
}


bool RBVehicle::CanCollideWithGround() const
{
    if(!GetOwner()->IsPlayer() && mSuspension) {
        ISuspension* suspension=mSuspension;
        int onGround=suspension->GetNumWheelsOnGround();
        unsigned int wheels=suspension->GetNumWheels();
        if(wheels==static_cast<unsigned int>(onGround) && mSuspension->GetNumWheels()>2 && !HasHadObjectCollision()) return false;
    }
    return RigidBody::CanCollideWithGround();
}


#pragma inline_depth(0)
unsigned int RBVehicle::GetTriggerFlags() const
{
    unsigned int flags=RigidBody::GetTriggerFlags();
    if(!flags) return 0;
    flags|=0x20u;
    flags|=GetOwner()->IsPlayer()?4u:8u;
    if(GetVehicle()->GetDriverClass()==DRIVER_COP) flags|=0x20000u;
    return flags;
}
#pragma inline_depth()


bool RBVehicle::CanCollideWithWorld() const
{
    if(GetVehicle()->GetDriverClass()==DRIVER_TRAFFIC && !HasHadCollision()) {
        const UMath::Vector3& velocity=GetLinearVelocity();
        const float z=velocity.z;
        const float y=velocity.y;
        const float x=velocity.x;
        const float speed2=(x*x+y*y)+z*z;
        if(speed2<4.0f)
        {
            if(mFrame&3u)return false;
        }
        else if(speed2<225.0f)
        {
            if(mFrame&1u)return false;
        }
    }
    if(GetOwner()->IsPlayer()) return true;
    return RigidBody::CanCollideWithWorld();
}


void RBVehicle::OnTaskSimulate(float dT)
{
    RigidBody::OnTaskSimulate(dT);
    ++mFrame;
    if(mInvulnerableState!=INVULNERABLE_NONE && Sim::GetTime()>mLastPenetration+1.0f) {
        mInvulnerableTimer-=dT;
        if(mInvulnerableTimer<=0.0f) { mInvulnerableTimer=0.0f; mInvulnerableState=INVULNERABLE_NONE; }
    }
    if(mSuspension && GetVehicle()->IsDestroyed() && !GetOwner()->IsPlayer()) {
        ISuspension* suspension=mSuspension;
        unsigned int halfWheels=suspension->GetNumWheels()/2;
        if(static_cast<unsigned int>(suspension->GetNumWheelsOnGround())>halfWheels) { mDeadOnWheels+=dT; return; }
    }
    mDeadOnWheels=0.0f;
}


void RBVehicle::OnBeginFrame(float dT)
{
    if(mVehicle->IsStaging() && IsModeling() && !mVehicle->IsAnimating()) {
        UMath::Vector3 position=GetPosition();
        RigidBody::OnBeginFrame(dT);
        UMath::Vector3 angular=GetAngularVelocity();
        UMath::Vector3 linear=GetLinearVelocity();
        ConvertWorldToLocal(linear,false);
        ConvertWorldToLocal(angular,false);
        linear.x=0.0f; linear.z=0.0f; angular.y=0.0f;
        position.y=GetPosition().y;
        ConvertLocalToWorld(linear,false);
        ConvertLocalToWorld(angular,false);
        SetPosition(position);
        SetAngularVelocity(angular);
        SetLinearVelocity(linear);
    } else RigidBody::OnBeginFrame(dT);
}


const CollisionReactionRecord& RBVehicle::ChooseReaction(const Dynamics::Collision::Plane& plane) const
{
    const UMath::Vector3& position=GetPosition();
    UMath::Vector3 relative;
    relative.x=plane.point.x-position.x;
    relative.y=plane.point.y-position.y;
    relative.z=plane.point.z-position.z;
    const UMath::Vector3& forward=GetForwardVector();
    float front=(relative.z*forward.z+relative.y*forward.y)+relative.x*forward.x;
    GetRightVector();
    const UMath::Vector3& direction=GetForwardVector();
    float normal=(direction.z*plane.normal.z+direction.y*plane.normal.y)+direction.x*plane.normal.x;
    if(normal<0.0f) normal=-normal;
    if(front>0.0f) return normal<0.707f ? mPlayerReactions.FRONTSIDE_REACTION() : mPlayerReactions.FRONT_REACTION();
    return normal<0.707f ? mPlayerReactions.REARSIDE_REACTION() : mPlayerReactions.REAR_REACTION();
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ISuspension.h"

void RBVehicle::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
    {
        GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
    }
}

#include "../PhysicsObject.h"
#include "../VehicleBehaviors.h"

// Native006B7D80..006B7E00 contains only member/interface/base destruction.
RBVehicle::~RBVehicle() {}


RBVehicle::RBVehicle(const BehaviorParams& params, const RBComplexParams& bodyParams)
    : RigidBody(params,bodyParams),IRBVehicle(params.fowner),
      mVehicle(0),mSuspension(0),mSpecs(Behavior::GetOwner(),0),
      mDeadOnWheels(0.0f),mFrame(0),mCollisionCOG(UMath::Vector3::kZero),
      mCollisionMass(0.0f),mObjectCollisionsEnabled(true),
      mInvulnerableState(INVULNERABLE_NONE),mInvulnerableTimer(0.0f),mLastPenetration(0.0f),
      mPlayerReactions(static_cast<const Attrib::Collection*>(0),0,0)
{
    Behavior::GetOwner()->PcQueryInterface<IVehicle>(&mVehicle);
    Behavior::GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
    mGeoms=bodyParams.fgeoms?bodyParams.fgeoms->fCollection:0;
}

#include "../VehicleBehaviors.h"
void bBreak();

// Native006B9490..006B9585; the copied parameter object and nonthrowing
// behavior allocation retain the original failure and exception paths.
#pragma inline_depth(1)
Behavior* RBVehicle::Construct(const BehaviorParams& params)
{
    const UCrc32 type=RBComplexParams::TypeName();
    const Sim::Param* p=0;
    if (params.fparams.GetName()==UCrc32(0xA6B47FACu))
    {
        if (params.fparams.GetType()==type)
            p=&params.fparams;
        else
            bBreak();
    }
    const RBComplexParams rp=*static_cast<const RBComplexParams*>(p->GetData());
    return new RBVehicle(params,rp);
}
#pragma inline_depth()

// Original named registration; native static initializer00887FE0..00888011.
Behavior::Prototype __RBVehicle(UCrc32("RBVehicle"),&RBVehicle::Construct);

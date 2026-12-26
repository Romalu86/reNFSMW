#include "../../Identifiers/WorldFlags.hpp"
#include "../../Identifiers/Attributes.hpp"
#include "SimpleRigidBody.h"
#include "RigidBody.h"
#include "../../Sim/OBB.h"
#include "../../../bware/inc/bMath.hpp"
#include <cstring>
#include "../VehicleBehaviors.h"
#include "../PhysicsObject.h"
#include "../../Sim/Simulation.h"
template<> void* ScratchPtr<SimpleRigidBody::Volatile>::mWorkSpace=0;
template<> SimpleRigidBody::Volatile* ScratchPtr<SimpleRigidBody::Volatile>::mPointer[96]={};
template<> SimpleRigidBody::Volatile ScratchPtr<SimpleRigidBody::Volatile>::mRAMBuffer[96]={};
typedef bTList<SimpleRigidBody> SimpleBodyList;
SimpleBodyList TheSimpleBodies;
#pragma bss_seg(push, ".bss$X02")
unsigned int SimpleRigidBody::mCount;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$410")
SimpleRigidBody* SimpleRigidBody::mMaps[96];
#pragma bss_seg()
SimCollisionMap SimpleRigidBody::mCollisionMap[96]={};

ISimable* SimpleRigidBody::GetOwner() const
{
    return Behavior::GetOwner();
}

void SimpleRigidBody::OnDebugDraw()
{

}

void SimpleRigidBody::PlaceObject(const UMath::Matrix4& orientMat,const UMath::Vector3& initPos)
{
    SetPosition(initPos);
    SetOrientation(orientMat);
    SetAngularVelocity(UMath::Vector3::kZero);
    SetLinearVelocity(UMath::Vector3::kZero);
}

void SimpleRigidBody::Resolve(const UMath::Vector3& force,const UMath::Vector3& torque )
{
    ResolveForce(force);
}

void SimpleRigidBody::ResolveForce(const UMath::Vector3& force,const UMath::Vector3& point )
{
    ResolveForce(force);
}

void SimpleRigidBody::ResolveTorque(const UMath::Vector3& torque )
{

}

unsigned int SimpleRigidBody::GetTriggerFlags() const
{
    if(!CanHitTrigger()) return 0;
    const bool player=GetOwner()->IsPlayer();
    unsigned int flags=WORLD_TRIGGER_BODY_ACTIVATED_INT;
    if(GetOwner()->GetSimableType()==static_cast<SimableType>(3)) flags=WORLD_TRIGGER_BODY_OR_EXPLOSION;
    if(GetOwner()->GetSimableType()==static_cast<SimableType>(4)) {
        flags|=WORLD_TRIGGER_HUMAN_ACTIVATED;
        if(!player) flags|=8;
    }
    if(player) flags|=4;
    return flags;
}

IRigidBody* SimpleRigidBody::Get(unsigned int index)
{
    if(index>=96) return 0;
    return mMaps[index];
}

unsigned int SimpleRigidBody::AssignSlot()
{
    for(unsigned int i=0;i<96;++i) if(!mMaps[i]) return i;
    return ~0u;
}

void SimpleRigidBody::RecalcOrientMat(UMath::Matrix4& resultMat4) const
{
    VU0_quattom4(mData->orientation,resultMat4);
}

void SimpleRigidBody::GetForwardVector(UMath::Vector3& vec) const
{
    VU0_ExtractZAxis3FromQuat(mData->orientation,vec);
}

void SimpleRigidBody::GetRightVector(UMath::Vector3& vec) const
{
    VU0_ExtractXAxis3FromQuat(mData->orientation,vec);
}

void SimpleRigidBody::GetUpVector(UMath::Vector3& vec) const
{
    VU0_ExtractYAxis3FromQuat(mData->orientation,vec);
}

void SimpleRigidBody::SetOrientation(const UMath::Matrix4& orientMat)
{
    VU0_m4toquat(orientMat,mData->orientation);
}

void SimpleRigidBody::SetOrientation(const UMath::Vector4& orientation)
{
    mData->orientation=orientation;
}

float SimpleRigidBody::GetScalarVelocity() const
{
    const UMath::Vector3& v=mData->linearVel;
    const float z=v.z;
    const float y=v.y;
    const float& x=v.x;
    return rsqrt(static_cast<const float&>((x*x+y*y)+z*z));
}

void SimpleRigidBody::Accelerate(const UMath::Vector3& acceleration,float step)
{
    Volatile& data=*mData;
    if(data.flags&8) {
        data.linearVel.x=step*acceleration.x+data.linearVel.x;
        data.linearVel.y=step*acceleration.y+data.linearVel.y;
        data.linearVel.z=step*acceleration.z+data.linearVel.z;
    }
}

void SimpleRigidBody::ApplyFriction()
{
    Volatile& data=*mData;
    if(data.flags&4) {
        data.linearVel.x*=0.99f;data.linearVel.y*=0.99f;data.linearVel.z*=0.99f;
        data.angularVel.x*=0.98f;data.angularVel.y*=0.98f;data.angularVel.z*=0.98f;
    }
}

void SimpleRigidBody::SetCanHitTrigger(bool canHit)
{
    if(canHit) mData->flags|=SIMPLE_BODY_CAN_HIT_TRIGGER;
    else mData->flags&=static_cast<unsigned short>(~SIMPLE_BODY_CAN_HIT_TRIGGER_UINT);
}

#pragma inline_depth(0)
void SimpleRigidBody::GetPointVelocity(const UMath::Vector3& worldPt,UMath::Vector3& pv) const
{
    const Volatile& data=*mData;
    const float x=worldPt.x-data.position.x,y=worldPt.y-data.position.y,z=worldPt.z-data.position.z;
    const float vx=z*data.angularVel.y-y*data.angularVel.z;
    const float vy=x*data.angularVel.z-z*data.angularVel.x;
    const float vz=y*data.angularVel.x-x*data.angularVel.y;
    pv.x=vx;pv.y=vy;pv.z=vz;
    pv.x=pv.x+data.linearVel.x;
    pv.y=data.linearVel.y+pv.y;
    pv.z=data.linearVel.z+pv.z;
}
#pragma inline_depth()

void SimpleRigidBody::ConvertLocalToWorld(UMath::Vector3& val,bool translate) const
{
    const Volatile& data=*mData;
    VU0_v3quatrotate(data.orientation,val,val);
    if(translate) {
        val.x=data.position.x+val.x;
        val.y=data.position.y+val.y;
        val.z=data.position.z+val.z;
    }
}

void SimpleRigidBody::ConvertWorldToLocal(UMath::Vector3& val,bool translate) const
{
    const Volatile& data=*mData;
    if(translate) { val.x-=data.position.x;val.y-=data.position.y;val.z-=data.position.z; }
    UMath::Vector4 inverse;
    inverse.x=-data.orientation.x;inverse.y=-data.orientation.y;inverse.z=-data.orientation.z;inverse.w=data.orientation.w;
    VU0_v3quatrotate(inverse,val,val);
}

void SimpleRigidBody::ResolveForce(const UMath::Vector3& force)
{
    if(mData->flags&8) {
        const float inverseMass=1.0f/GetMass();
        UMath::Vector3 acceleration;
        acceleration.x=inverseMass*force.x;acceleration.y=inverseMass*force.y;acceleration.z=inverseMass*force.z;
        Accelerate(acceleration,Sim::GetTimeStep());
    }
}

SimpleRigidBody::~SimpleRigidBody()
{
    bNode::Remove();
    mCollisionMap[mData->index].Clear();
    mMaps[mData->index]=0;
    --mCount;
}

SimpleRigidBody::SimpleRigidBody(const BehaviorParams& params,const RBSimpleParams& initial)
    : Behavior(params,0),IRigidBody(params.fowner),ISimpleBody(params.fowner)
{
    TheSimpleBodies.AddTail(this);
    mData->index=static_cast<unsigned char>(AssignSlot());
    mData->position=initial.finitPos;
    mData->linearVel=initial.finitVel;
    mData->angularVel=initial.finitAngVel;
    mData->radius=initial.finitRadius;
    mData->mass=initial.finitMass;
    mData->flags=0;
    mCollisionMap[mData->index].Clear();
    mMaps[mData->index]=this;
    ++mCount;
    VU0_m4toquat(initial.finitMat,mData->orientation);
}

void SimpleRigidBody::DoIntegration(float timeStep)
{
    Volatile& data=*mData;
    ApplyFriction();
    if (data.flags&8u)
    {
        data.position.x=static_cast<float>(static_cast<float>(timeStep)*data.linearVel.x+data.position.x);
        data.position.y=static_cast<float>(static_cast<float>(timeStep)*data.linearVel.y+data.position.y);
        data.position.z=static_cast<float>(static_cast<float>(timeStep)*data.linearVel.z+data.position.z);
    }
    if (data.flags&SIMPLE_BODY_INTEGRATE_ROTATION)
    {
        const bQuaternion velocity={
            static_cast<float>(static_cast<float>(timeStep)*data.angularVel.x),
            static_cast<float>(static_cast<float>(timeStep)*data.angularVel.y),
            static_cast<float>(static_cast<float>(timeStep)*data.angularVel.z),0.0f};
        const bQuaternion orientation={data.orientation.x,data.orientation.y,data.orientation.z,data.orientation.w};
        bQuaternion derivative;
        PcMultiplyQuaternionsReversed(&orientation,&velocity,&derivative);
        data.orientation.x=static_cast<float>(static_cast<float>(derivative.x)*0.5f+data.orientation.x);
        data.orientation.y=static_cast<float>(static_cast<float>(derivative.y)*0.5f+data.orientation.y);
        data.orientation.z=static_cast<float>(static_cast<float>(derivative.z)*0.5f+data.orientation.z);
        data.orientation.w=static_cast<float>(static_cast<float>(derivative.w)*0.5f+data.orientation.w);
        PcNormalizeUMathVector4(data.orientation,data.orientation);
    }
}

void SimpleRigidBody::Update(float timeStep, void* workspace )
{
    SimpleRigidBody* const head=TheSimpleBodies.GetHead();
    SimpleRigidBody* const end=TheSimpleBodies.EndOfList();
    for (SimpleRigidBody* body=head;body!=end;body=body->GetNext())
        body->DoIntegration(timeStep);
    std::memset(mCollisionMap,0,sizeof(mCollisionMap));
    for (SimpleRigidBody* body=head;body!=end;body=body->GetNext())
    {
        if (body->CanCollideWithRB())
            body->DoRBCollisions(timeStep);
        if (body->CanCollideWithSRB())
            for (SimpleRigidBody* other=body->GetNext();other!=end;other=other->GetNext())
                if (other->CanCollideWithSRB())
                    body->DoSRBCollisions(other);
    }
}

void SimpleRigidBody::DoSRBCollisions(SimpleRigidBody* other)
{
    if (((mData->flags|other->mData->flags)&SIMPLE_BODY_IGNORE_SAME_TYPE)&&other->GetSimableType()==GetSimableType())
        return;
    SimCollisionMap& cmap=mCollisionMap[GetIndex()];
    SimCollisionMap& cmapother=mCollisionMap[other->GetIndex()];
    const UMath::Vector3 posSRB=other->GetPosition();
    const float otherRadiusValue=other->GetRadius();
    const float otherRadius=otherRadiusValue<0.25f?0.25f:otherRadiusValue;
    const float radiusValue=GetRadius();
    const float radius=radiusValue<0.25f?0.25f:radiusValue;
    const UMath::Vector3& pos=GetPosition();
    const long double dx=static_cast<float>(pos.x)-posSRB.x;
    const long double dy=static_cast<float>(pos.y)-posSRB.y;
    const long double dz=static_cast<float>(pos.z)-posSRB.z;
    const long double radiusSum=static_cast<float>(radius)+otherRadius;
    if (!((dz*dz+dy*dy)+dx*dx<radiusSum*radiusSum))
        return;
    if ((mData->flags&SIMPLE_BODY_TEST_ORIENTED_BOX_PAIR)&&(other->mData->flags&SIMPLE_BODY_TEST_ORIENTED_BOX_PAIR))
    {
        OBB obbThis,obbOther;
        UMath::Matrix4 orientThis,orientOther;
        VU0_quattom4(GetOrientation(),orientThis);
        VU0_quattom4(other->GetOrientation(),orientOther);
        const UMath::Vector3& currentPosition=GetPosition();
        UMath::Vector3 dimThis,dimOther;
        dimThis.x=radius;dimThis.y=radius;
        dimThis.z=static_cast<float>(static_cast<float>(GetScalarVelocity())*radius);
        dimOther.x=otherRadius;dimOther.z=otherRadius;dimOther.y=otherRadius;
        const float unusedOtherW=static_cast<float>(static_cast<float>(other->GetScalarVelocity())*dimOther.z);
        (void)unusedOtherW;
        obbThis.Reset(orientThis,currentPosition,dimThis);
        obbOther.Reset(orientOther,posSRB,dimOther);
        if (obbThis.CheckOBBOverlap(&obbOther))
        {
            cmap.SetCollisionWithSRB(other->GetIndex());
            cmapother.SetCollisionWithSRB(GetIndex());
        }
    }
    else
    {
        cmap.SetCollisionWithSRB(other->GetIndex());
        cmapother.SetCollisionWithSRB(GetIndex());
    }
}

extern bTList<RigidBody> TheRigidBodies;

void SimpleRigidBody::DoRBCollisions(float timeStep)
{
    SimCollisionMap& cmap=mCollisionMap[GetIndex()];
    const Volatile& data=*mData;
    Dynamics::Collision::Geometry geometry;
    const float value=GetRadius();
    const float radius=value<0.25f?0.25f:value;
    UMath::Vector3 dimension;
    dimension.x=radius;dimension.y=radius;dimension.z=radius;
    if (data.flags&SIMPLE_BODY_SWEEP_SPHERE)
    {
        const UMath::Vector3& velocity=GetLinearVelocity();
        UMath::Vector3 delta;
        delta.x=static_cast<float>(static_cast<float>(velocity.x)*timeStep);
        delta.y=static_cast<float>(static_cast<float>(velocity.y)*timeStep);
        delta.z=static_cast<float>(static_cast<float>(velocity.z)*timeStep);
        geometry.Set(UMath::Matrix4::kIdentity,GetPosition(),dimension,Dynamics::Collision::Geometry::SPHERE,delta);
    }
    else if (data.flags&SIMPLE_BODY_SWEEP_BOX)
    {
        UMath::Matrix4 orientation;
        VU0_quattom4(GetOrientation(),orientation);
        const UMath::Vector3& velocity=GetLinearVelocity();
        UMath::Vector3 delta;
        delta.x=static_cast<float>(static_cast<float>(velocity.x)*timeStep);
        delta.y=static_cast<float>(static_cast<float>(velocity.y)*timeStep);
        delta.z=static_cast<float>(static_cast<float>(velocity.z)*timeStep);
        geometry.Set(orientation,GetPosition(),dimension,Dynamics::Collision::Geometry::BOX,delta);
    }
    RigidBody* const end=TheRigidBodies.EndOfList();
    for (RigidBody* body=TheRigidBodies.GetHead();body!=end;body=body->GetNext())
    {
        if (!body->IsModeling())
            continue;
        const bool precise=(data.flags&SIMPLE_BODY_PRECISE_COLLISION_MASK)!=0;
        float motionRadius;
        if (precise)
        {
            const UMath::Vector3& otherVelocity=body->GetLinearVelocity();
            const UMath::Vector3& velocity=GetLinearVelocity();
            const float dx=static_cast<float>(velocity.x)-otherVelocity.x;
            const float dy=static_cast<float>(velocity.y)-otherVelocity.y;
            const float dz=static_cast<float>(velocity.z)-otherVelocity.z;
            const float squared=static_cast<float>((dz*dz+dy*dy)+dx*dx);
            motionRadius=static_cast<float>(static_cast<float>(rsqrt(squared))*timeStep);
        }
        else motionRadius=0.0f;
        const UMath::Vector3& otherPosition=body->GetPosition();
        const UMath::Vector3& position=GetPosition();
        const float dz=static_cast<float>(position.z)-otherPosition.z;
        const float dy=static_cast<float>(position.y)-otherPosition.y;
        const float dx=static_cast<float>(position.x)-otherPosition.x;
        const float distanceSquared=static_cast<float>((dx*dx+dy*dy)+dz*dz);
        const float maxDistance=(static_cast<float>(body->GetRadius())+radius)+motionRadius;
        if (!(distanceSquared<maxDistance*maxDistance))
            continue;
        if (precise)
        {
            const UMath::Vector3& velocity=body->GetLinearVelocity();
            UMath::Vector3 delta;
            delta.x=static_cast<float>(static_cast<float>(velocity.x)*timeStep);
            delta.y=static_cast<float>(static_cast<float>(velocity.y)*timeStep);
            delta.z=static_cast<float>(static_cast<float>(velocity.z)*timeStep);
            UMath::Vector3 dimensions;
            body->GetDimension(dimensions);
            const UMath::Vector3& pos=body->GetPosition();
            const UMath::Matrix4& orientation=body->GetMatrix4();
            Dynamics::Collision::Geometry otherGeometry(orientation,pos,dimensions,Dynamics::Collision::Geometry::BOX,delta);
            if (!Dynamics::Collision::Geometry::FindIntersection(&otherGeometry,&geometry,&geometry))
                continue;
        }
        cmap.SetBit(static_cast<unsigned int>(body->GetIndex()));
    }
}

#include "../VehicleBehaviors.h"
void bBreak();

Behavior* SimpleRigidBody::Construct(const BehaviorParams& params)
{
    const Sim::Param* simulationParams = &params.fparams;
    const UCrc32 type = RBSimpleParams::TypeName();
    if (simulationParams->GetName() != UCrc32(WORLD_ATTRIBUTE_KEY_BASE_PARAMETER))
        simulationParams = 0;
    else if (simulationParams->GetType() != type) {
        bBreak();
        simulationParams = 0;
    }
    const RBSimpleParams rp=*static_cast<const RBSimpleParams*>(simulationParams->GetData());
    return new SimpleRigidBody(params,rp);
}

Behavior::Prototype __SimpleRigidBody(UCrc32("SimpleRigidBody"),&SimpleRigidBody::Construct);

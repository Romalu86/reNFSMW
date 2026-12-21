#include <cstring>
#include "../../../bware/inc/bware.hpp"
#include "RigidBody.h"
#include "../../physics/dynamics/aero.h"
#include "../../../bware/inc/bMath.hpp"
#include <cmath>
#include "../../World/WWorldPos.h"
#include "../../World/WCollider.h"
#include "../../Main/EventSequencer.h"
#include "../../Sim/Simulation.h"
#include "../PhysicsObject.h"
#include "../VehicleBehaviors.h"
#include "../../../tools/attribsys/runtime/attribhash.h"
#include "../../../libs/support/utility/UStandard.h"

// Original FDR24/014456CC, all named members and the native48-byte stride.
struct CollisionPacket
{
    UMath::Vector3 lever;
    const Attrib::Collection* bodysurface;
    UMath::Vector3 normal;
    float penetration;
    UMath::Vector3 arm;
    const Attrib::Collection* surface;
    bool operator<(const CollisionPacket& other) const
    { return penetration>other.penetration; }
};
static_assert(sizeof(CollisionPacket)==48,"Native collision packet48");

// Native00689D10..0068A0F5. The original spelling and definition binding
// are unconfirmed. The four-vertex unrolling has the same sequential read/
// write order as this loop, including a complete source copy before each write.
static void TransformVertexArray(const UMath::Vector4* source,const UMath::Matrix4& matrix,
    UMath::Vector4* destination,int count)
{
    for (int index=0;index<count;++index)
    {
        const UMath::Vector4 vertex=source[index];
        destination[index].x=static_cast<float>(
            ((static_cast<long double>(vertex.z)*matrix.v2.x
              +static_cast<long double>(vertex.w)*matrix.v3.x)
              +static_cast<long double>(vertex.x)*matrix.v0.x)
              +static_cast<long double>(vertex.y)*matrix.v1.x);
        destination[index].y=static_cast<float>(
            ((static_cast<long double>(vertex.z)*matrix.v2.y
              +static_cast<long double>(vertex.x)*matrix.v0.y)
              +static_cast<long double>(vertex.w)*matrix.v3.y)
              +static_cast<long double>(vertex.y)*matrix.v1.y);
        destination[index].z=static_cast<float>(
            ((static_cast<long double>(vertex.z)*matrix.v2.z
              +static_cast<long double>(vertex.x)*matrix.v0.z)
              +static_cast<long double>(vertex.w)*matrix.v3.z)
              +static_cast<long double>(vertex.y)*matrix.v1.z);
        destination[index].w=static_cast<float>(
            ((static_cast<long double>(vertex.w)*matrix.v3.w
              +static_cast<long double>(vertex.y)*matrix.v1.w)
              +static_cast<long double>(vertex.z)*matrix.v2.w)
              +static_cast<long double>(vertex.x)*matrix.v0.w);
    }
}

// Original definitions014456E4..01445708; native93B2C8/9382EC and
// scratch tables9383B0/9386C8. The PC body payload has176-byte stride.
template<> void* ScratchPtr<RigidBody::Volatile>::mWorkSpace=0;
template<> RigidBody::Volatile* ScratchPtr<RigidBody::Volatile>::mPointer[64]={};
#pragma bss_seg(".bss$173")
template<> RigidBody::Volatile ScratchPtr<RigidBody::Volatile>::mRAMBuffer[64]={};
#pragma bss_seg()
template<> unsigned int AttributeStructPtr<Attrib::Gen::rigidbodyspecs>::mAttributeClass=
    Attrib::StringToKey("rigidbodyspecs");
#pragma bss_seg(push, ".bss$W28")
bTList<RigidBody> TheRigidBodies;
#pragma bss_seg(pop)

// The original authored Volatile constructor has an empty own body. Its
// Tensor/UVector3 member construction clears only the inertia tensor.
RigidBody::Volatile::Volatile()
{
}

// Native006B59F0..006B5FBE; all interfaces, scratch allocation, geometry,
// broadphase placement and final map registration retain the native order.
RigidBody::RigidBody(const BehaviorParams& bp,const RBComplexParams& params)
    : Behavior(bp,0),IRigidBody(bp.fowner),ICollisionBody(bp.fowner),
      IDynamicsEntity(bp.fowner),CollisionGeometry::IBoundable(bp.fowner),
      mSpecs(Behavior::GetOwner(),0),mInvWorldTensor(UMath::Matrix4::kIdentity),
      mWCollider(0),mGeoms(params.fgeoms),mCollisionMask(params.fCollisionMask),
      mDetachForce(0.0f)
{
    const UMath::Vector4 groundNormal={0.0f,1.0f,0.0f,0.0f};
    const UMath::Vector3 dimension={1.0f,1.0f,1.0f};
    mGroundNormal=groundNormal;
    mDimension=dimension;
    mSimableType=Behavior::GetOwner()->GetSimableType();
    TheRigidBodies.AddTail(this);
    mData->force=UMath::Vector3::kZero;
    mData->torque=UMath::Vector3::kZero;
    mData->index=static_cast<unsigned char>(AssignSlot());
    mData->torque=UMath::Vector3::kZero;
    mData->mass=params.finitMass;
    mData->leversInContact=0;
    mData->position=params.finitPos;
    mData->linearVel=params.factive ? params.finitVel : UMath::Vector3::kZero;
    mData->angularVel=params.factive ? params.finitAngVel : UMath::Vector3::kZero;
    mData->bodyMatrix=UMath::Matrix4::kIdentity;
    mData->inertiaTensor=params.finitMoment;
    mData->status=0;
    mData->statusPrev=0;
    mData->oom=1.0f/mData->mass;
    mData->state=STATE_AWAKE;
    const float radiusSquared=static_cast<float>(
        (static_cast<float>(params.fdimension.x)*params.fdimension.x
         +static_cast<float>(params.fdimension.y)*params.fdimension.y)
         +static_cast<float>(params.fdimension.z)*params.fdimension.z);
    mData->radius=rsqrt(radiusSquared);
    SetOrientation(params.finitMat);
    const float gridRadiusSquared=static_cast<float>(
        (static_cast<float>(params.fdimension.x)*params.fdimension.x
         +static_cast<float>(params.fdimension.y)*params.fdimension.y)
         +static_cast<float>(params.fdimension.z)*params.fdimension.z);
    const float gridRadius=rsqrt(gridRadiusSquared);
    mGrid=RBGrid::Add(mData->index,*this,params.finitPos,gridRadius);
    const UMath::Vector4& cg=mSpecs->CG();
    { const UMath::Vector3 value = {cg.x,cg.y,cg.z}; mCOG = value; }
    mDimension.x=params.fdimension.x<0.001f ? 0.001f : params.fdimension.x;
    mDimension.y=params.fdimension.y<0.001f ? 0.001f : params.fdimension.y;
    mDimension.z=params.fdimension.z<0.001f ? 0.001f : params.fdimension.z;
    if (!params.factive)
        mData->state=STATE_SLEEPING;
    const UMath::Vector4& drag=mSpecs->DRAG();
    if ((static_cast<float>(drag.x)*drag.x
         +static_cast<float>(drag.y)*drag.y)
         +static_cast<float>(drag.z)*drag.z>0.0f)
        mData->SetStatus(0x20u);
    else
        mData->RemoveStatus(0x20u);
    const UMath::Vector4& angularDrag=mSpecs->DRAG_ANGULAR();
    if ((static_cast<float>(angularDrag.x)*angularDrag.x
         +static_cast<float>(angularDrag.y)*angularDrag.y)
         +static_cast<float>(angularDrag.z)*angularDrag.z>0.0f)
        mData->SetStatus(0x800u);
    else
        mData->RemoveStatus(0x800u);
    if (mSimableType==static_cast<SimableType>(1))
        mData->SetStatus(0x40u);
    mWCollider=WCollider::Create(Behavior::GetOwner()->GetWorldID(),
        WCollider::kColliderShape_Cylinder,0x1Cu,mCollisionMask);
    CreateGeometries();
    mMaps[mData->index]=this;
    ++mCount;
    mData->SetStatus(0x200u);
}

// Native006A6E30..006A6FA7, including the two fallback shape choices.
void RigidBody::CreateGeometries()
{
    SimSurface material(mSpecs->BASE_MATERIAL().GetHash32());
    if (mGeoms && mGeoms->fCollection &&
        mGeoms->fCollection->AddTo(this,mGeoms,material,true))
        return;
    if (mSpecs->DEFAULT_COL_BOX()==Attrib::StringKey("SPHERE"))
    {
        float radius=mDimension.y>mDimension.z ? mDimension.y : mDimension.z;
        if (mDimension.x>radius)
            radius=mDimension.x;
        AddCollisionSphere(radius,UMath::Vector3::kZero,material,3u,UCrc32::kNull);
    }
    else
        AddCollisionBox(mDimension,UMath::Vector3::kZero,material,
            UMath::Vector4::kIdentity,7u,UCrc32::kNull);
}


void RigidBody::SetPosition(const UMath::Vector3& value)
{
    mData->position=value;
}


void RigidBody::SetLinearVelocity(const UMath::Vector3& value)
{
    mData->linearVel=value;
}


void RigidBody::SetAngularVelocity(const UMath::Vector3& value)
{
    mData->angularVel=value;
}

// Native shared named status; initial zero in the supplied PC image.
#pragma bss_seg(".bss$413")
bool RigidBody::mOnSP;
#pragma bss_seg()


void RigidBody::Debug()
{

}


void RigidBody::OnTaskSimulate(float dT )
{

}


void RigidBody::OnDebugDraw()
{

}


void RigidBody::SetRadius(float radius)
{
    mData->radius=radius;
}


void RigidBody::AttachedToWorld(bool attached,float force)
{
    if(attached) mData->SetStatus(2u); else mData->RemoveStatus(2u);
    mDetachForce=force;
}


void RigidBody::Detach()
{
    if(mData->GetStatus(2u)) {
        mData->RemoveStatus(2u);
        EventSequencer::IEngine* engine=GetOwner()->GetEventSequencer();
        if(engine) engine->ProcessStimulus(0xC91B90D9u,Sim::GetTime(),0,EventSequencer::QUEUE_ALLOW);
    }
}


void RigidBody::SetInertiaTensor(const UMath::Vector3& tensor)
{
    mData->inertiaTensor=tensor;
}


void RigidBody::SetMass(float newMass)
{
    Volatile& data=*mData;
    if(data.mass!=newMass && newMass>0.0f) {
        float scale=newMass/data.mass;
        data.mass=newMass;
        data.oom=1.0f/newMass;
        data.inertiaTensor.x*=scale; data.inertiaTensor.y*=scale; data.inertiaTensor.z*=scale;
    }
}


float RigidBody::GetOrientToGround() const
{
    const Volatile& data=*mData;
    return (data.bodyMatrix.v1.z*mGroundNormal.z+data.bodyMatrix.v1.y*mGroundNormal.y)+data.bodyMatrix.v1.x*mGroundNormal.x;
}


void RigidBody::DisableTriggering()
{
    mData->SetStatus(1u);
}


bool RigidBody::IsTriggering() const
{
    return !mData->GetStatus(1u);
}


void RigidBody::EnableTriggering()
{
    mData->RemoveStatus(1u);
}


void RigidBody::DisableModeling()
{
    mData->state=STATE_NOMODEL;
}


void RigidBody::EnableModeling()
{
    if(mData->state==STATE_NOMODEL) {
        Volatile& data=*mData;
        data.state=STATE_AWAKE;
        Behavior::GetOwner()->GetWPos().Update(data.position,mGroundNormal,false,0,true);
    }
}


void RigidBody::Resolve(const UMath::Vector3& force,const UMath::Vector3& torque)
{
    Volatile& data=*mData;
    if(data.state!=STATE_NOMODEL) {
        data.SetStatus(0x40u); data.state=STATE_AWAKE; Detach();
        data.force.x+=force.x; data.force.y = static_cast<const volatile float&>(data.force.y) + force.y; data.force.z = static_cast<const volatile float&>(data.force.z) + force.z;
        data.torque.x+=torque.x; data.torque.y = static_cast<const volatile float&>(data.torque.y) + torque.y; data.torque.z = static_cast<const volatile float&>(data.torque.z) + torque.z;
    }
}


void RigidBody::ResolveTorque(const UMath::Vector3& torque)
{
    Volatile& data=*mData;
    if(data.state!=STATE_NOMODEL) {
        data.SetStatus(0x40u); data.state=STATE_AWAKE; Detach();
        data.torque.x = static_cast<const volatile float&>(data.torque.x) + torque.x; data.torque.y = static_cast<const volatile float&>(data.torque.y) + torque.y; data.torque.z = static_cast<const volatile float&>(data.torque.z) + torque.z;
    }
}


void RigidBody::ResolveForce(const UMath::Vector3& force)
{
    Volatile& data=*mData;
    if(data.state!=STATE_NOMODEL) {
        data.SetStatus(0x40u); data.state=STATE_AWAKE; Detach();
        data.force.x = static_cast<const volatile float&>(data.force.x) + force.x; data.force.y = static_cast<const volatile float&>(data.force.y) + force.y; data.force.z = static_cast<const volatile float&>(data.force.z) + force.z;
    }
}


void RigidBody::SetAnimating(bool animating)
{
    if(animating) mData->SetStatus(0x100u); else mData->RemoveStatus(0x100u);
}


bool RigidBody::CanCollideWith(const RigidBody& other) const
{
    if (mData->GetStatus(0x100u) && other.mData->GetStatus(0x100u)) return false;
    return true;
}


bool RigidBody::CanCollideWithGround() const
{
    if (!mSpecs->NO_GROUND_COLLISIONS() && IsAwake()) return true;
    return false;
}


bool RigidBody::IsImmobile() const
{
    if (mSpecs->IMMOBILE_OBJECT_COLLISIONS() || mData->GetStatus(2u)) return true;
    return false;
}


void RigidBody::ModifyCollision(const SimSurface& other ,const Dynamics::Collision::Plane& plane ,Dynamics::Collision::Moment& moment)
{
    moment.SetInertiaScale(reinterpret_cast<const UMath::Vector3&>(mSpecs->WORLD_MOMENT_SCALE()));
}


void RigidBody::ModifyCollision(const RigidBody& other,const Dynamics::Collision::Plane& plane ,Dynamics::Collision::Moment& moment)
{
    Volatile& data=*mData;
    if(!other.IsImmobile()) {
        if(mSpecs->IMMOBILE_OBJECT_COLLISIONS()) moment.MakeImmobile(true,0.0f);
        else if(data.GetStatus(2u)) moment.MakeImmobile(true,mDetachForce);
    }
    moment.SetInertiaScale(reinterpret_cast<const UMath::Vector3&>(mSpecs->OBJ_MOMENT_SCALE()));
    if(mSpecs->OBJ_MOMENT_SCALE().w>0.0f) moment.SetMass(moment.GetMass()*mSpecs->OBJ_MOMENT_SCALE().w);
    if(data.GetStatus(0x80u)) moment.SetFixedCG(true);
}


void RigidBody::UpdateCollider()
{
    float radius=mPrimitives.GetRadius();
    if(!(radius>3.0f)) radius=3.0f;
    const UMath::Vector3& position=mData->position;
    mWCollider->Refresh(position,radius,true);
    Behavior::GetOwner()->GetWPos().Update(position,mGroundNormal,true,mWCollider,true);
}


bool RigidBody::CanCollideWithWorld() const
{
    if(!mData->GetStatus(0x40u)) return false;
    if(mSpecs->NO_WORLD_COLLISIONS()) return false;
    if(IsSleeping()) return false;
    if (mPrimitives.Size()!=0) return true;
    return false;
}


void RigidBody::Accelerate(const UMath::Vector3& acceleration,float dT)
{
    Volatile& data=*mData;
    if(data.state==STATE_AWAKE) {
        data.linearVel.x=dT*acceleration.x+data.linearVel.x;
        data.linearVel.y=dT*acceleration.y+data.linearVel.y;
        data.linearVel.z=dT*acceleration.z+data.linearVel.z;
    }
}


bool RigidBody::CanCollideWithObjects() const
{
    if(!mPrimitives.Size()) return false;
    if(mSpecs->NO_OBJ_COLLISIONS()) return false;
    if (mData->state!=STATE_NOMODEL) return true;
    return false;
}


unsigned int RigidBody::GetTriggerFlags() const
{
    if(mData->GetStatus(1u) || IsSleeping()) return 0;
    return 0x40u;
}


void RigidBody::PushSP(void* workspace )
{
    mOnSP=true;
}


void RigidBody::PopSP()
{
    mOnSP=false;
}


void RigidBody::Damp(float amount)
{
    Volatile& data=*mData;
    float scale=1.0f-amount;
    data.linearVel.x*=scale; data.linearVel.y*=scale; data.linearVel.z*=scale;
    data.angularVel.x*=scale; data.angularVel.y*=scale; data.angularVel.z*=scale;
    data.force.x*=scale; data.force.y*=scale; data.force.z*=scale;
    data.torque.x*=scale; data.torque.y*=scale; data.torque.z*=scale;
}


void RigidBody::Reset()
{
    mWCollider->Clear();
    UpdateCollider();
}


void RigidBody::OnBeginFrame(float dT)
{
    Volatile& data=*mData;
    data.SetStatus(0x400u);
    if(data.state!=STATE_NOMODEL) {
        for(Primitive* collider=mPrimitives.GetHead();collider!=mPrimitives.EndOfList();collider=collider->GetNext()) collider->Prepare(data);
        DoIntegration(dT);
    }
    data.force.x=0.0f; data.force.y=0.0f; data.force.z=0.0f;
    data.torque.x=0.0f; data.torque.y=0.0f; data.torque.z=0.0f;
    if(data.state==STATE_AWAKE) {
        data.statusPrev=data.status;
        if(!data.GetStatus(2u)) data.force.y+=mSpecs->GRAVITY()*data.mass;
    }
}


void RigidBody::OnEndFrame(float dT)
{
    Volatile& data=*mData;
    if(data.state==STATE_AWAKE) {
        UpdateCollider();
        data.RemoveStatus(4u);
        if(!mWCollider->IsEmpty()) DoWorldCollisions(dT);
        DoDrag();
        bool sleep=ShouldSleep();
        data.RemoveStatus(0x400u);
        if(sleep) data.state=STATE_SLEEPING;
    } else {
        Behavior::GetOwner()->GetWPos().Update(data.position,mGroundNormal,true,0,true);
        data.RemoveStatus(0x400u);
    }
}


bool RigidBody::AddCollisionMesh(UCrc32 name,const UMath::Vector4* vertices,unsigned int count,const SimSurface& material,CollisionGeometry::BoundFlags flags ,bool persistent)
{
    return mMeshes.Create(material,vertices,count,name,persistent);
}


bool RigidBody::ShouldSleep() const
{
    const Volatile& data=*mData;
    float linearSquared=(data.linearVel.x*data.linearVel.x+data.linearVel.y*data.linearVel.y)+data.linearVel.z*data.linearVel.z;
    float angularSquared=(data.angularVel.x*data.angularVel.x+data.angularVel.y*data.angularVel.y)+data.angularVel.z*data.angularVel.z;
    float angular=rsqrt(angularSquared);
    float linear=rsqrt(linearSquared);
    if (linear+angular*data.radius<mSpecs->SLEEP_VELOCITY() && GetNumContactPoints()>2) return true;
    return false;
}

#pragma bss_seg(".bss$411")
RigidBody* RigidBody::mMaps[64];
#pragma bss_seg()


IRigidBody* RigidBody::Get(unsigned int index) { if(index>=64) return 0; return mMaps[index]; }


void RigidBody::SetOrientation(const UMath::Matrix4& orientMat)
{
    Volatile& data=*mData;
    UMath::Matrix4ToQuaternion(orientMat,data.orientation);
    data.bodyMatrix=orientMat;
    data.bodyMatrix.v3=UMath::Vector4::kIdentity;
    data.inertiaTensor.GetInverseWorldTensor(data.bodyMatrix,mInvWorldTensor);
}


void RigidBody::SetOrientation(const UMath::Vector4& newOrientation)
{
    Volatile& data=*mData;
    data.orientation=newOrientation;
    UMath::QuaternionToMatrix4(data.orientation,data.bodyMatrix);
    data.inertiaTensor.GetInverseWorldTensor(data.bodyMatrix,mInvWorldTensor);
}


bool RigidBody::DistributeMass()
{
    float total_volume=0.0f;
    mCOG.x=0.0f; mCOG.y=0.0f; mCOG.z=0.0f;
    for (Primitive* primitive=mPrimitives.GetHead();
         primitive!=mPrimitives.EndOfList(); primitive=primitive->GetNext())
    {
        if (primitive->GetFlags() & 2u)
        {
            float volume=((static_cast<float>(primitive->GetDimension().z)
                *primitive->GetDimension().y)*primitive->GetDimension().x)*8.0f;
            mCOG.x=static_cast<float>(volume*primitive->GetOffset().x+mCOG.x);
            mCOG.y=static_cast<float>(volume*primitive->GetOffset().y+mCOG.y);
            mCOG.z=static_cast<float>(volume*primitive->GetOffset().z+mCOG.z);
            total_volume+=volume;
        }
    }
    if (total_volume>0.0f)
    {
        float scaleby=1.0f/total_volume;
        mCOG.x=static_cast<float>(scaleby*mCOG.x);
        mCOG.y=static_cast<float>(scaleby*mCOG.y);
        mCOG.z=static_cast<float>(scaleby*mCOG.z);
        return true;
    }
    return false;
}


void RigidBody::Primitive::Enable(bool enable)
{
    if (enable) mFlags &= ~8u;
    else mFlags |= 8u;
}


void RigidBody::Mesh::Enable(bool enable)
{
    if (enable) mFlags &= ~1u;
    else mFlags |= 1u;
}


bool RigidBody::AddCollisionSphere(float radius,const UMath::Vector3& offset,const SimSurface& material,unsigned int flags,const UCrc32& name)
{
    UMath::Vector3 dimension;
    dimension.x=radius;dimension.y=radius;dimension.z=radius;
    return mPrimitives.Create(dimension,offset,material,static_cast<Dynamics::Collision::Geometry::Shape>(2),UMath::Vector4::kIdentity,flags|0x10u,name);
}

extern "C" float rsqrt(float);


bool RigidBody::PrimList::Create(const UMath::Vector3& dim,const UMath::Vector3& offset,const SimSurface& material,Dynamics::Collision::Geometry::Shape shape,const UMath::Vector4& orient,unsigned int flags,const UCrc32& name)
{
    Primitive* createdPrimitive=new Primitive(dim,offset,material,shape,orient,flags,name);
    if(static_cast<int>(createdPrimitive->GetShape())==2)AddHead(createdPrimitive);
    else AddTail(createdPrimitive);
    const float dimensionSquared=static_cast<float>(((dim.x)*dim.x+(dim.y)*dim.y)+(dim.z)*dim.z);
    const float offsetSquared=static_cast<float>(((offset.x)*offset.x+(offset.y)*offset.y)+(offset.z)*offset.z);
    const float offsetLength=rsqrt(offsetSquared);
    const float r=(rsqrt(dimensionSquared))+offsetLength;
    mRadius=static_cast<float>(static_cast<float>(mRadius)>r?static_cast<float>(mRadius):r);
    ++mSize;
    return true;
}


RigidBody::Mesh::Mesh(const SimSurface& material,const UMath::Vector4* verts,unsigned int count,UCrc32 name,bool persistant)
    : mVerts(0),mNumVertices(static_cast<unsigned short>(count)),mFlags(0),mMaterial(material.GetConstCollection()),mName(name)
{
    if(persistant)mVerts=const_cast<UMath::Vector4*>(verts);
    else
    {
        mVerts=static_cast<UMath::Vector4*>(gFastMem.Alloc(static_cast<unsigned int>(mNumVertices)*16u,"RigidBody::Mesh::Verts"));
        std::memcpy(mVerts,verts,static_cast<unsigned int>(mNumVertices)*16u);
        mFlags|=2u;
    }
}


RigidBody::Mesh::~Mesh()
{
    if(mFlags&2u)gFastMem.Free(mVerts,static_cast<unsigned int>(mNumVertices)*16u,"RigidBody::Mesh::Verts");
}


bool RigidBody::MeshList::Create(const SimSurface& material,const UMath::Vector4* verts,unsigned int count,UCrc32 name,bool persistant)
{
    Mesh* mesh=new Mesh(material,verts,count,name,persistant);
    AddTail(mesh);
    mVertCount+=count;
    ++mSize;
    return true;
}


void RigidBody::PrimList::CalcRadius()
{
    mRadius=0.0f;
    for(Primitive* geom=GetHead();geom!=EndOfList();geom=geom->GetNext())
    {
        const UMath::Vector3& primitiveDimensions=geom->GetDimension();
        const float dimensionSquared=static_cast<float>((static_cast<long double>(primitiveDimensions.x)*primitiveDimensions.x+static_cast<long double>(primitiveDimensions.y)*primitiveDimensions.y)+static_cast<long double>(primitiveDimensions.z)*primitiveDimensions.z);
        const UMath::Vector3& primitiveOffset=geom->GetOffset();
        const float offsetSquared=static_cast<float>((static_cast<long double>(primitiveOffset.x)*primitiveOffset.x+static_cast<long double>(primitiveOffset.y)*primitiveOffset.y)+static_cast<long double>(primitiveOffset.z)*primitiveOffset.z);
        const float offsetLength=rsqrt(offsetSquared);
        const long double r=static_cast<long double>(rsqrt(dimensionSquared))+offsetLength;
        mRadius=static_cast<float>(static_cast<long double>(mRadius)>r?static_cast<long double>(mRadius):r);
    }
}


void RigidBody::EnableCollisionGeometries(UCrc32 name,bool enable)
{
    if(name.GetValue()==UCrc32::kNull.GetValue())return;
    for(Primitive* geom=mPrimitives.GetHead();geom!=mPrimitives.EndOfList();geom=geom->GetNext())
        if(geom->GetName().GetValue()==name.GetValue())geom->Enable(enable);
    for(Mesh* mesh=mMeshes.GetHead();mesh!=mMeshes.EndOfList();mesh=mesh->GetNext())
        if(mesh->GetName().GetValue()==name.GetValue())mesh->Enable(enable);
}

void RigidBody::PlaceObject(const UMath::Matrix4& orientMat, const UMath::Vector3& initPos)
{
    Volatile& currentData = *mData;
    currentData.state = STATE_AWAKE;
    SetRotation(orientMat);
    currentData.RemoveStatus(2u);
    currentData.force.x = currentData.force.y = currentData.force.z = 0.0f;
    currentData.torque.x = currentData.torque.y = currentData.torque.z = 0.0f;
    currentData.linearVel.x = currentData.linearVel.y = currentData.linearVel.z = 0.0f;
    currentData.angularVel.x = currentData.angularVel.y = currentData.angularVel.z = 0.0f;
    currentData.position = initPos;
    currentData.leversInContact = 0;
    if (mSimableType == static_cast<SimableType>(1)) currentData.SetStatus(0x40u);
    else currentData.RemoveStatus(0x40u);
    Volatile& syncedData = *mData;
    syncedData.statusPrev = syncedData.status;
    mWCollider->Clear();
    UpdateCollider();
}

// PC 00699EA0; original named generated padding accessor remains a boundary.
bool RigidBody::AddCollisionBox(const UMath::Vector3& dim,const UMath::Vector3& offset,const SimSurface& material,const UMath::Vector4& orient,unsigned int flags,const UCrc32& name)
{
    const UMath::Vector4& collisionPadding=mSpecs->COLLISION_BOX_PAD();
    UMath::Vector3 result;
    result.x=static_cast<float>((collisionPadding.x)+dim.x);
    result.y=static_cast<float>((collisionPadding.y)+dim.y);
    result.z=static_cast<float>((collisionPadding.z)+dim.z);
    return mPrimitives.Create(result,offset,material,static_cast<Dynamics::Collision::Geometry::Shape>(1),orient,flags,name);
}

// PC 006A6DA0, incoming IBoundable receiver +0x68.
bool RigidBody::AddCollisionPrimitive(UCrc32 name,const UMath::Vector3& dim,float radius,const UMath::Vector3& offset,const SimSurface& material,const UMath::Vector4& orient,CollisionGeometry::BoundFlags boundflags)
{
    bool result=false;
    unsigned int flags=0;
    if(static_cast<unsigned int>(boundflags)&1u) flags=8;
    if(static_cast<unsigned int>(boundflags)&0xEu) {
        if(static_cast<unsigned int>(boundflags)&8u) flags|=4;
        if(static_cast<unsigned int>(boundflags)&2u) flags|=1;
        if(static_cast<unsigned int>(boundflags)&4u) flags|=2;
        if(static_cast<unsigned int>(boundflags)&0x40u)
            result=AddCollisionBox(dim,offset,material,orient,flags,name);
        else if(static_cast<unsigned int>(boundflags)&0x80u)
            result=AddCollisionSphere(radius,offset,material,flags,name);
    }
    return result;
}

#include <new>
#include "../../Sim/SimSubSystem.h"

// Both original callbacks are empty in the PC executable as well as in PS2.
void RigidBody::InitRigidBodySystem() {}
void RigidBody::ShutdownRigidBodySystem() {}
Sim::SubSystem _Physics_System_RigidBody("RigidBody",RigidBody::InitRigidBodySystem,
                                       RigidBody::ShutdownRigidBodySystem);

// Original static array:6912 chars. Native935A48 has sufficient alignment
// for the original108-byte Grid object; no extra fields or storage wrapper.
#pragma bss_seg(".bss$406")
#pragma section(".data$903", read, write)
__declspec(allocate(".data$903")) __declspec(align(4)) static char RBGrid_Memory[6912] = {0};
#pragma bss_seg()

RBGrid* RBGrid::Add(unsigned int index,RigidBody& owner,const UMath::Vector3& position,float radius)
{
    if (index<64) {
        void* addr=RBGrid_Memory+index*sizeof(RBGrid);
        return new(addr) RBGrid(owner,position,radius);
    }
    return 0;
}

void RBGrid::Remove(RBGrid* grid)
{
    grid->~RBGrid();
}

void RigidBody::UpdateGrid(int& overlapx,int& overlapz)
{
    Volatile& data=*mData;
    data.RemoveStatus(12u);
    if(CanCollideWithObjects()) {
        if(!mGrid) mGrid=RBGrid::Add(data.index,*this,data.position,mPrimitives.GetRadius());
        else {
            mGrid->SetPosition(data.position,mPrimitives.GetRadius());
            if(mGrid->GetX().Overlaps()) ++overlapx;
            if(mGrid->GetZ().Overlaps()) ++overlapz;
        }
    } else if(mGrid) {
        RBGrid::Remove(mGrid);
        mGrid=0;
    }
}

namespace Dynamics { namespace Articulation { void Release(Dynamics::IEntity*); void Resolve(); } }
#pragma bss_seg(push, ".bss$W20")
unsigned int RigidBody::mCount;
#pragma bss_seg(pop)

RigidBody::~RigidBody()
{
    if(mGrid) {
        RBGrid::Remove(mGrid);
        mGrid=0;
    }
    unsigned int index=mData->index;
    unsigned int count=mCount-1u;
    mMaps[index]=0;
    mCount=count;
    if(mWCollider) WCollider::Destroy(mWCollider);
    mWCollider=0;
    mMeshes.DeleteAllElements();
    mPrimitives.DeleteAllElements();
    Dynamics::Articulation::Release(this);
    bNode::Remove();
}

unsigned int RigidBody::AssignSlot()
{
    for(unsigned int i=0;i<64;++i) if(!mMaps[i]) return i;
    return 0xFFFFFFFFu;
}

// Complete PC coordinate-conversion bodies; native/name associations remain
// explicitly provisional, with original named mData fields retained.
void RigidBody::ConvertLocalToWorld(UMath::Vector3& val,bool translate) const
{
    PcRotateVector3ByMatrix4(val,mData->bodyMatrix,val);
    if(translate)
    {
        const UMath::Vector3& offset=mData->position;
        val.x=offset.x+val.x;
        val.y=offset.y+val.y;
        val.z=offset.z+val.z;
    }
}

void RigidBody::ConvertWorldToLocal(UMath::Vector3& val,bool translate) const
{
    if(translate)
    {
        val.x=val.x-mData->position.x;
        val.y=val.y-mData->position.y;
        val.z=val.z-mData->position.z;
    }
    UMath::Matrix4 InvBodyMatrix;
    PcTransposeMatrix4(mData->bodyMatrix,InvBodyMatrix);
    PcRotateVector3ByMatrix4(val,InvBodyMatrix,val);
}

void RigidBody::GetPointVelocity(const UMath::Vector3& position,UMath::Vector3& velocity) const
{
    const Volatile* data=mData.operator->();
    UMath::Vector3 rotatedCOG;
    PcRotateVector3ByMatrix4(mCOG,data->bodyMatrix,rotatedCOG);
    const long double cx=static_cast<float>(rotatedCOG.x)+data->position.x;
    const long double cy=static_cast<float>(rotatedCOG.y)+data->position.y;
    const volatile float cz=rotatedCOG.z+data->position.z;
    const volatile float dx=static_cast<float>(static_cast<float>(position.x)-cx);
    const long double dy=static_cast<float>(position.y)-cy;
    const long double dz=static_cast<float>(position.z)-cz;
    const float vx=static_cast<float>(dz*data->angularVel.y-dy*data->angularVel.z);
    const float vy=static_cast<float>(static_cast<float>(dx)*data->angularVel.z-dz*data->angularVel.x);
    const float vz=static_cast<float>(dy*data->angularVel.x-static_cast<float>(dx)*data->angularVel.y);
    velocity.x=vx;velocity.y=vy;velocity.z=vz;
    velocity.x=data->linearVel.x+velocity.x;
    velocity.y=data->linearVel.y+velocity.y;
    velocity.z=data->linearVel.z+velocity.z;
}

#include "../../../bware/inc/bMath.hpp"

#pragma optimize("s", on)
#pragma auto_inline(off)
bool RigidBody::Primitive::SetCollision(const Volatile& data,Dynamics::Collision::Geometry& obb) const
{
    UMath::Vector3 position;
    PcRotateVector3ByMatrix4(mOffset,data.bodyMatrix,position);
    position.x+=data.position.x;
    position.y+=data.position.y;
    position.z+=data.position.z;
    UMath::Vector3 dP;
    dP.x=position.x-mPrevPosition.x;
    dP.y=position.y-mPrevPosition.y;
    dP.z=position.z-mPrevPosition.z;
    if(mShape==Dynamics::Collision::Geometry::SPHERE)
        obb.Set(UMath::Matrix4::kIdentity,position,mDimension,mShape,dP);
    else
    {
        const bQuaternion first={mOrientation.x,mOrientation.y,mOrientation.z,mOrientation.w};
        const bQuaternion second={data.orientation.x,data.orientation.y,data.orientation.z,data.orientation.w};
        bQuaternion product;
        PcMultiplyQuaternionsReversed(&first,&second,&product);
        UMath::Vector4 rot;
        rot.x=product.x;rot.y=product.y;rot.z=product.z;rot.w=product.w;
        UMath::Matrix4 mat;
        VU0_quattom4(rot,mat);
        obb.Set(mat,position,mDimension,mShape,dP);
    }
    return true;
}
#pragma auto_inline(on)
#pragma optimize("", on)

void RigidBody::DoInstanceCollision3d(float dT )
{
    const Volatile& data=*mData;
    WCollisionMgr::WorldCollisionInfo cInfo;
    Dynamics::Collision::Geometry thisGeom;
    const WCollisionInstanceCacheList& instances=mWCollider->GetInstanceList();
    for(Primitive* primitive=mPrimitives.GetHead();primitive!=mPrimitives.EndOfList();primitive=primitive->GetNext())
    {
        const unsigned int flags=primitive->GetFlags();
        if((flags&1u)!=0 && (flags&8u)==0 && primitive->SetCollision(data,thisGeom))
        {
            WCollisionMgr manager(mCollisionMask,3);
            manager.Collide(&thisGeom,&instances,this,primitive);
        }
    }
}

void RigidBody::DoWorldCollisions(float dT)
{
    if(CanCollideWithWorld())
    {
        DoObbCollision(dT);
        DoBarrierCollision(dT);
    }
    if(CanCollideWithGround() && !mWCollider->GetInstanceList().empty())
    {
        if(!mSpecs->INSTANCE_COLLISIONS_3D()) DoInstanceCollision2d(dT);
        else DoInstanceCollision3d(dT);
    }
}

// R25 native list storage binding; original global spelling remains provisional.

void RigidBody::Update(float dT)
{
    int overlapx=0,overlapz=0;
    for(RigidBody* body=TheRigidBodies.GetHead();body!=TheRigidBodies.EndOfList();body=body->GetNext())
    {
        body->OnBeginFrame(dT);
        body->UpdateGrid(overlapx,overlapz);
    }
    SAP::Grid<RigidBody>::SweepZ();
    SAP::Grid<RigidBody>::SweepX();
    SAP::PcForEachOverlap<RigidBody>(overlapx<overlapz,&RigidBody::OnObjectOverlap,dT);
    for(RigidBody* body=TheRigidBodies.GetHead();body!=TheRigidBodies.EndOfList();body=body->GetNext())
        body->OnEndFrame(dT);
    Dynamics::Articulation::Resolve();
}

void RigidBody::OnObjectOverlap(RigidBody& objA,RigidBody& objB,float dT )
{
    const Volatile& dataB=*objB.mData;
    const Volatile& dataA=*objA.mData;
    float comp=(objA.mPrimitives.GetRadius())+objB.mPrimitives.GetRadius();
    comp*=comp;
    if(1.0f>comp) comp=1.0f;
    const float dz=(dataA.position.z)-dataB.position.z;
    const float dy=(dataA.position.y)-dataB.position.y;
    const float dx=(dataA.position.x)-dataB.position.x;
    if((dx*dx+dy*dy)+dz*dz>comp) return;
    if(!objA.CanCollideWith(objB) || !objB.CanCollideWith(objA)) return;
    static_cast<IRigidBody&>(objA).GetOwner();
    static_cast<IRigidBody&>(objB).GetOwner();
    Dynamics::Collision::Geometry geomA,geomB;
    for(Primitive* iter1=objA.mPrimitives.GetHead();iter1!=objA.mPrimitives.EndOfList();iter1=iter1->GetNext())
    {
        const unsigned int flagsA=iter1->GetFlags();
        if(!(flagsA&2u) || (flagsA&8u) || !iter1->SetCollision(dataA,geomA)) continue;
        for(Primitive* iter2=objB.mPrimitives.GetHead();iter2!=objB.mPrimitives.EndOfList();iter2=iter2->GetNext())
        {
            const unsigned int flagsB=iter2->GetFlags();
            if(!(flagsB&2u) || (flagsB&8u) || !iter2->SetCollision(dataB,geomB)) continue;
            if(Dynamics::Collision::Geometry::FindIntersection(&geomA,&geomB,&geomA))
                ResolveObjectCollision(objA,objB,*iter1,*iter2,geomA.GetCollisionNormal(),geomA.GetCollisionPoint(),-geomA.GetOverlap(),geomA.PenetratesOther());
        }
    }
}


void RigidBody::DoDrag()
{
    const Volatile& data=*mData;
    if (data.status&2u)
        return;
    if (data.status&0x800u)
    {
        UMath::Vector3 avel=data.angularVel;
        ConvertWorldToLocal(avel,false);
        UMath::Vector3 cross_section;
        const float squaredX=static_cast<float>(static_cast<float>(mDimension.y)*mDimension.y+static_cast<float>(mDimension.z)*mDimension.z);
        cross_section.x=static_cast<float>((static_cast<float>(rsqrt(squaredX))*mDimension.x)*4.0f);
        const float squaredY=static_cast<float>(static_cast<float>(mDimension.z)*mDimension.z+static_cast<float>(mDimension.x)*mDimension.x);
        cross_section.y=static_cast<float>((static_cast<float>(rsqrt(squaredY))*mDimension.y)*4.0f);
        const float squaredZ=static_cast<float>(static_cast<float>(mDimension.x)*mDimension.x+static_cast<float>(mDimension.y)*mDimension.y);
        cross_section.z=static_cast<float>((static_cast<float>(rsqrt(squaredZ))*mDimension.z)*4.0f);
        const UVector3 coefficient(mSpecs->DRAG_ANGULAR());
        Dynamics::Aero::Drag drag(UVector3(avel),coefficient,UVector3(cross_section),1.225f);
        ConvertLocalToWorld(drag,false);
        ResolveTorque(drag);
    }
    if (data.status&0x20u)
    {
        const float xSquared=static_cast<float>(mDimension.x)*mDimension.x;
        const float ySquared=static_cast<float>(mDimension.y)*mDimension.y;
        const float zSquared=static_cast<float>(static_cast<float>(mDimension.z)*mDimension.z);
        UMath::Vector3 vel=data.linearVel;
        UMath::Vector3 area;
        area.x=static_cast<float>(xSquared*4.0f);
        area.y=static_cast<float>(ySquared*4.0f);
        area.z=static_cast<float>(static_cast<float>(zSquared)*4.0f);
        ConvertWorldToLocal(vel,false);
        const UVector3 coefficient(mSpecs->DRAG());
        Dynamics::Aero::Drag drag(UVector3(vel),coefficient,UVector3(area),1.225f);
        ConvertLocalToWorld(drag,false);
        ResolveForce(drag);
    }
}


void RigidBody::DoIntegration(float timeStep)
{
    Volatile& data=*mData;
    if (data.state!=STATE_AWAKE)
    {
        data.linearVel.x=0.0f;data.linearVel.y=0.0f;data.linearVel.z=0.0f;
        data.angularVel.x=0.0f;data.angularVel.y=0.0f;data.angularVel.z=0.0f;
        return;
    }
    UMath::Vector3 oldCOG;
    PcRotateVector3ByMatrix4(mCOG,data.bodyMatrix,oldCOG);
    const long double linearScale=static_cast<long double>(timeStep)*data.oom;
    data.linearVel.x=static_cast<float>(linearScale*data.force.x+data.linearVel.x);
    data.linearVel.y=static_cast<float>(linearScale*data.force.y+data.linearVel.y);
    data.linearVel.z=static_cast<float>(linearScale*data.force.z+data.linearVel.z);
    data.torque.x=static_cast<float>(static_cast<long double>(timeStep)*data.torque.x);
    data.torque.y=static_cast<float>(static_cast<long double>(timeStep)*data.torque.y);
    data.torque.z=static_cast<float>(static_cast<long double>(timeStep)*data.torque.z);
    data.position.x=static_cast<float>(static_cast<long double>(timeStep)*data.linearVel.x+data.position.x);
    data.position.y=static_cast<float>(static_cast<long double>(timeStep)*data.linearVel.y+data.position.y);
    data.position.z=static_cast<float>(static_cast<long double>(timeStep)*data.linearVel.z+data.position.z);
    PcRotateVector3ByMatrix4(data.torque,mInvWorldTensor,data.torque);
    data.angularVel.x=static_cast<float>(static_cast<long double>(data.angularVel.x)+data.torque.x);
    data.angularVel.y=static_cast<float>(static_cast<long double>(data.torque.y)+data.angularVel.y);
    data.angularVel.z=static_cast<float>(static_cast<long double>(data.torque.z)+data.angularVel.z);
    // Native upper comparison chooses +limit for unordered values.
    data.linearVel.x=data.linearVel.x<300.0f?(-300.0f>data.linearVel.x?-300.0f:data.linearVel.x):300.0f;
    data.linearVel.y=data.linearVel.y<300.0f?(-300.0f>data.linearVel.y?-300.0f:data.linearVel.y):300.0f;
    data.linearVel.z=data.linearVel.z<300.0f?(-300.0f>data.linearVel.z?-300.0f:data.linearVel.z):300.0f;
    data.angularVel.x=data.angularVel.x<30.0f?(-30.0f>data.angularVel.x?-30.0f:data.angularVel.x):30.0f;
    data.angularVel.y=data.angularVel.y<30.0f?(-30.0f>data.angularVel.y?-30.0f:data.angularVel.y):30.0f;
    data.angularVel.z=data.angularVel.z<30.0f?(-30.0f>data.angularVel.z?-30.0f:data.angularVel.z):30.0f;
    const long double wx=data.angularVel.x,wy=data.angularVel.y,wz=data.angularVel.z;
    if ((wx*wx+wy*wy)+wz*wz!=0.0f)
    {
        const bQuaternion velocity={
            static_cast<float>(static_cast<long double>(timeStep)*data.angularVel.x),
            static_cast<float>(static_cast<long double>(timeStep)*data.angularVel.y),
            static_cast<float>(static_cast<long double>(timeStep)*data.angularVel.z),0.0f};
        const bQuaternion orientation={data.orientation.x,data.orientation.y,data.orientation.z,data.orientation.w};
        bQuaternion derivative;
        PcMultiplyQuaternionsReversed(&orientation,&velocity,&derivative);
        const long double nx=static_cast<long double>(derivative.x)*0.5f+data.orientation.x;
        const long double ny=static_cast<long double>(derivative.y)*0.5f+data.orientation.y;
        const float nz=static_cast<float>(static_cast<long double>(derivative.z)*0.5f+data.orientation.z);
        const long double extendedW=static_cast<long double>(derivative.w)*0.5f+data.orientation.w;
        const float nw=static_cast<float>(extendedW);
        const float inverse=static_cast<float>(1.0L/std::sqrt(((extendedW*nw+static_cast<long double>(nz)*nz)+ny*ny)+nx*nx));
        data.orientation.x=static_cast<float>(nx*inverse);
        data.orientation.y=static_cast<float>(ny*inverse);
        data.orientation.z=static_cast<float>(static_cast<long double>(nz)*inverse);
        data.orientation.w=static_cast<float>(static_cast<long double>(nw)*inverse);
        VU0_quattom4(data.orientation,data.bodyMatrix);
    }
    data.inertiaTensor.GetInverseWorldTensor(data.bodyMatrix,mInvWorldTensor);
    UMath::Vector3 newCOG;
    PcRotateVector3ByMatrix4(mCOG,data.bodyMatrix,newCOG);
    const long double dx=static_cast<long double>(oldCOG.x)-newCOG.x;
    const long double dy=static_cast<long double>(oldCOG.y)-newCOG.y;
    const float dz=static_cast<float>(static_cast<long double>(oldCOG.z)-newCOG.z);
    data.position.x=static_cast<float>(dx+data.position.x);
    data.position.y=static_cast<float>(dy+data.position.y);
    data.position.z=static_cast<float>(static_cast<long double>(dz)+data.position.z);
}


void RigidBody::ResolveForce(const UMath::Vector3& force, const UMath::Vector3& point)
{
    Volatile& data=*mData;
    if (data.state==STATE_NOMODEL)
        return;
    data.status|=0x40u;
    data.state=STATE_AWAKE;
    Detach();
    UMath::Vector3 rotatedCOG;
    PcRotateVector3ByMatrix4(mCOG,data.bodyMatrix,rotatedCOG);
    const long double centerX=static_cast<long double>(rotatedCOG.x)+data.position.x;
    const long double centerY=static_cast<long double>(rotatedCOG.y)+data.position.y;
    const volatile float centerZ=static_cast<float>(static_cast<long double>(rotatedCOG.z)+data.position.z);
    const volatile float dx=static_cast<float>(static_cast<long double>(point.x)-centerX);
    const long double dy=static_cast<long double>(point.y)-centerY;
    const long double dz=static_cast<long double>(point.z)-centerZ;
    const volatile float tx=static_cast<float>(dy*force.z-dz*force.y);
    const volatile float ty=static_cast<float>(dz*force.x-static_cast<long double>(dx)*force.z);
    const volatile float tz=static_cast<float>(static_cast<long double>(dx)*force.y-dy*force.x);
    data.torque.x=static_cast<float>(static_cast<long double>(tx)+data.torque.x);
    data.torque.y=static_cast<float>(static_cast<long double>(ty)+data.torque.y);
    data.torque.z=static_cast<float>(static_cast<long double>(tz)+data.torque.z);
    data.force.x=static_cast<float>(static_cast<long double>(force.x)+data.force.x);
    data.force.y=static_cast<float>(static_cast<long double>(data.force.y)+force.y);
    data.force.z=static_cast<float>(static_cast<long double>(data.force.z)+force.z);
}


void RigidBody::ResolveTorque(const UMath::Vector3& force, const UMath::Vector3& point)
{
    Volatile& data=*mData;
    if (data.state==STATE_NOMODEL)
        return;
    data.status|=0x40u;
    data.state=STATE_AWAKE;
    Detach();
    UMath::Vector3 rotatedCOG;
    PcRotateVector3ByMatrix4(mCOG,data.bodyMatrix,rotatedCOG);
    const long double centerX=static_cast<long double>(rotatedCOG.x)+data.position.x;
    const long double centerY=static_cast<long double>(rotatedCOG.y)+data.position.y;
    const volatile float centerZ=static_cast<float>(static_cast<long double>(rotatedCOG.z)+data.position.z);
    const volatile float dx=static_cast<float>(static_cast<long double>(point.x)-centerX);
    const long double dy=static_cast<long double>(point.y)-centerY;
    const long double dz=static_cast<long double>(point.z)-centerZ;
    const volatile float tx=static_cast<float>(dy*force.z-dz*force.y);
    const volatile float ty=static_cast<float>(dz*force.x-static_cast<long double>(dx)*force.z);
    const volatile float tz=static_cast<float>(static_cast<long double>(dx)*force.y-dy*force.x);
    data.torque.x=static_cast<float>(static_cast<long double>(tx)+data.torque.x);
    data.torque.y=static_cast<float>(static_cast<long double>(ty)+data.torque.y);
    data.torque.z=static_cast<float>(static_cast<long double>(tz)+data.torque.z);
}

#include "../VehicleBehaviors.h"
void bBreak();

// Native006B7610..006B7705; the copied parameter object and nonthrowing
// behavior allocation retain the original failure and exception paths.
Behavior* RigidBody::Construct(const BehaviorParams& params)
{
    const Sim::Param* p = &params.fparams;
    const UCrc32 type = RBComplexParams::TypeName();
    if (p->GetName() != UCrc32(0xA6B47FACu))
        p = 0;
    else if (p->GetType() != type) {
        bBreak();
        p = 0;
    }
    const RBComplexParams rp=*static_cast<const RBComplexParams*>(p->GetData());
    return new RigidBody(params,rp);
}

// Original named registration; native static initializer00887E80..00887EB1.
Behavior::Prototype __RigidBody(UCrc32("RigidBody"),&RigidBody::Construct);

#include "../../Generated/Events/ECollision.h"

// Native00699B50..00699CBC. The callback receiver is the collision-handler
// base; C++ performs the real base adjustment for the original override.
bool RigidBody::OnWCollide(const WCollisionMgr::WorldCollisionInfo& cinfo,
    const UMath::Vector3& point,void* context)
{
    Volatile& data=*mData;
    data.SetStatus(4u);
    SimSurface surface(cinfo.fBle.fSurfaceRef);
    UVector3 worldVelocity;
    if (cinfo.fNormal.w>0.0f)
    {
        const float x=static_cast<float>(
            static_cast<long double>(cinfo.fNormal.x)*cinfo.fNormal.w);
        const long double y=static_cast<long double>(cinfo.fNormal.y)*cinfo.fNormal.w;
        const long double z=static_cast<long double>(cinfo.fNormal.z)*cinfo.fNormal.w;
        data.position.x=static_cast<float>(static_cast<long double>(x)+data.position.x);
        data.position.y=static_cast<float>(y+data.position.y);
        data.position.z=static_cast<float>(z+data.position.z);
    }
    Sim::Collision::Info info;
    const UMath::Vector3 normal={cinfo.fNormal.x,cinfo.fNormal.y,cinfo.fNormal.z};
    const Primitive* primitive=static_cast<const Primitive*>(context);
    if (ResolveWorldCollision(normal,point,&info,primitive->GetMaterial(),surface,worldVelocity)>0.0f)
    {
        void* memory=Event::operator new(sizeof(ECollision));
        if (memory)
        {
            try { ::new(memory) ECollision(info); }
            catch (...) { Event::operator delete(memory,sizeof(ECollision)); throw; }
        }
    }
    return true;
}

// Native00699410..006998B3; complete contact, friction, collision-event
// payload and final velocity application, including the unsuccessful exit.
float RigidBody::ResolveWorldCollision(const UMath::Vector3& cn,
    const UMath::Vector3& cp,Sim::Collision::Info* collisionInfo,
    const Attrib::Collection* objSurface,const SimSurface& worldSurface,
    const UVector3& worldVel)
{
    Volatile& data=*mData;
    Dynamics::Collision::Moment moment(static_cast<const Dynamics::IEntity*>(this));
    Dynamics::Collision::Plane plane;
    const float& staticFriction=mSpecs->WALL_FRICTION(0);
    const float& firstFriction=mSpecs->WALL_FRICTION(0);
    const float& secondFriction=mSpecs->WALL_FRICTION(1);
    plane.friction.mUk=secondFriction<firstFriction ? secondFriction : firstFriction;
    plane.friction.mUs=staticFriction;
    plane.normal=cn;
    plane.point=cp;
    plane.friction*=worldSurface.WORLD_FRICTION();
    const UMath::Vector4& elasticity=mSpecs->WALL_ELASTICITY();
    const float normalX=((cn.z)*data.bodyMatrix.v0.z
        +(cn.y)*data.bodyMatrix.v0.y)
        +(cn.x)*data.bodyMatrix.v0.x;
    const float normalY=((cn.z)*data.bodyMatrix.v1.z
        +(cn.y)*data.bodyMatrix.v1.y)
        +(cn.x)*data.bodyMatrix.v1.x;
    const volatile float normalZ=static_cast<float>(((cn.z)*data.bodyMatrix.v2.z
        +(cn.y)*data.bodyMatrix.v2.y)
        +(cn.x)*data.bodyMatrix.v2.x);
    const volatile float elasticX=static_cast<float>(normalX*elasticity.x);
    const float elasticY=normalY*elasticity.y;
    const float elasticZ=(normalZ)*elasticity.z;
    const float elasticSquare=static_cast<float>((elasticZ*elasticZ+elasticY*elasticY)
        +(elasticX)*elasticX);
    moment.SetElasticity(rsqrt(elasticSquare));
    ModifyCollision(worldSurface,plane,moment);
    const UVector3& linear=moment.GetLinearVelocity();
    moment.SetLinearVelocity(UVector3(
        static_cast<float>((linear.x)-worldVel.x),
        static_cast<float>((linear.y)-worldVel.y),
        static_cast<float>((linear.z)-worldVel.z)));
    if (!moment.React(plane,16))
        return 0.0f;
    const UVector3& response=moment.GetForce();
    const float forceSquare=static_cast<float>(
        ((response.x)*response.x
         +(response.y)*response.y)
         +(response.z)*response.z);
    const float force=rsqrt(forceSquare);
    if (collisionInfo)
    {
        collisionInfo->normal=cn;
        collisionInfo->position=cp;
        collisionInfo->objA=GetOwner()->GetInstanceHandle();
        collisionInfo->objAVel=data.linearVel;
        collisionInfo->objAsurface=objSurface;
        collisionInfo->type=Sim::Collision::Info::WORLD;
        collisionInfo->objBsurface=worldSurface.GetConstCollection();
        collisionInfo->sliding=moment.GetFrictionState()==Dynamics::Collision::Friction::Dynamic;
        collisionInfo->slidingVel=moment.GetSlidingVelocity();
        collisionInfo->closingVel=moment.GetClosingVelocity();
        collisionInfo->force=force;
        const float inverseMass=moment.GetMass()>0.0f ?
            1.0f/moment.GetMass() : 0.0f;
        collisionInfo->impulseB=0.0f;
        collisionInfo->impulseA=static_cast<float>(inverseMass*force);
        collisionInfo->armA.x=cp.x-data.position.x;
        collisionInfo->armA.y=cp.y-data.position.y;
        collisionInfo->armA.z=cp.z-data.position.z;
        ConvertWorldToLocal(collisionInfo->armA,false);
    }
    data.angularVel=moment.GetAngularVelocity();
    const UVector3& correctedLinear=moment.GetLinearVelocity();
    data.linearVel.x=static_cast<float>((correctedLinear.x)+worldVel.x);
    data.linearVel.y=static_cast<float>((correctedLinear.y)+worldVel.y);
    data.linearVel.z=static_cast<float>((correctedLinear.z)+worldVel.z);
    return force;
}

void RigidBody::Primitive::Prepare(const Volatile& data)
{
    PcRotateVector3ByMatrix4(mOffset,data.bodyMatrix,mPrevPosition);
    mPrevPosition.x=static_cast<float>(static_cast<long double>(data.position.x)+mPrevPosition.x);
    mPrevPosition.y=static_cast<float>(static_cast<long double>(mPrevPosition.y)+data.position.y);
    mPrevPosition.z=static_cast<float>(static_cast<long double>(mPrevPosition.z)+data.position.z);
}

void RigidBody::DoBarrierCollision(float dT)
{
    if(mWCollider->GetBarrierList().empty())
        return;
    const Volatile& data=*mData;
    WCollisionMgr::WorldCollisionInfo cInfo;
    Dynamics::Collision::Geometry thisGeom;
    const WCollisionBarrierList& barrierList=mWCollider->GetBarrierList();
    if(mPrimitives.Size()>1)
    {
        UMath::Vector3 dVdT;
        dVdT.x=static_cast<float>((data.linearVel.x)*dT);
        dVdT.y=static_cast<float>((data.linearVel.y)*dT);
        dVdT.z=static_cast<float>((data.linearVel.z)*dT);
        const float radius=mPrimitives.GetRadius();
        const UMath::Vector3 dim={radius,radius,radius};
        thisGeom.Set(data.bodyMatrix,data.position,dim,
                     Dynamics::Collision::Geometry::SPHERE,dVdT);
        if(!WCollisionMgr(mCollisionMask,3).Collide(&thisGeom,&barrierList,0,0,false))
            return;
    }
    for(Primitive* collider=mPrimitives.GetHead();collider!=mPrimitives.EndOfList();
        collider=collider->GetNext())
    {
        const unsigned int flags=collider->GetFlags();
        if((flags&1u) && !(flags&8u) && collider->SetCollision(data,thisGeom))
        {
            const bool force_single_sided=(collider->GetFlags()&0x10u)!=0;
            WCollisionMgr(mCollisionMask,3).Collide(&thisGeom,&barrierList,
                                                   this,collider,force_single_sided);
        }
    }
}

void RigidBody::DoObbCollision(float dT)
{
    if(mWCollider->GetObbList().empty())
        return;
    Volatile& data=*mData;
    WCollisionMgr::WorldCollisionInfo cInfo;
    Dynamics::Collision::Geometry thisGeom,otherGeom;
    const WCollisionObjectList& objects=mWCollider->GetObbList();
    for(WCollisionObjectList::const_iterator it=objects.begin();it!=objects.end();++it)
    {
        UMath::Vector3 objectVel;
        WSurface surface;
        WCollisionMgr(mCollisionMask,3).BuildGeomFromWorldObb(**it,dT,otherGeom,
                                                           objectVel,surface);
        for(Primitive* collider=mPrimitives.GetHead();collider!=mPrimitives.EndOfList();
            collider=collider->GetNext())
        {
            const unsigned int flags=collider->GetFlags();
            if(!(flags&1u) || (flags&8u) || !collider->SetCollision(data,thisGeom))
                continue;
            if(!Dynamics::Collision::Geometry::FindIntersection(&thisGeom,&otherGeom,&thisGeom))
                continue;
            const float overlap=-thisGeom.GetOverlap();
            Sim::Collision::Info collisionInfo;
            collisionInfo.objA=GetOwner()->GetInstanceHandle();
            data.status|=8u;
            const UMath::Vector3& normal=thisGeom.GetCollisionNormal();
            data.position.x=static_cast<float>(static_cast<long double>(normal.x)*overlap+data.position.x);
            data.position.y=static_cast<float>(static_cast<long double>(normal.y)*overlap+data.position.y);
            data.position.z=static_cast<float>(static_cast<long double>(normal.z)*overlap+data.position.z);
            const bool resolved=ResolveWorldOBBCollision(normal,thisGeom.GetCollisionPoint(),
                &collisionInfo,&otherGeom,objectVel,SimSurface(collider->GetMaterial()),
                SimSurface::kNull);
            if(resolved)
            {
                data.status|=4u;
                void* memory=Event::operator new(sizeof(ECollision));
                if(memory)
                {
                    try { ::new(memory) ECollision(collisionInfo); }
                    catch(...) { Event::operator delete(memory,sizeof(ECollision));throw; }
                }
            }
        }
    }
}

bool RigidBody::ResolveWorldOBBCollision(const UMath::Vector3& cn,const UMath::Vector3& cp,
    Sim::Collision::Info* collisionInfo,const Dynamics::Collision::Geometry* otherGeom,
    const UMath::Vector3& linearVel,const SimSurface& rbsurface,const SimSurface& obbsurface)
{
    Volatile& data=*mData;
    Dynamics::Collision::Moment moA(static_cast<const Dynamics::IEntity*>(this));
    const UMath::Vector3& dimension=otherGeom->GetDimension();
    const float x=(dimension.x)*2.0f;
    const float y=(dimension.y)*2.0f;
    const float z=(dimension.z)*2.0f;
    const volatile float x2=static_cast<float>(x*x);
    const float y2=y*y,z2=z*z;
    const volatile float inertiaX=static_cast<float>((z2+y2)*0.083333335816860198974609375f);
    const volatile float inertiaY=static_cast<float>((z2+x2)*0.083333335816860198974609375f);
    UVector3 inertia;
    inertia.x=static_cast<float>((inertiaX)*1000000.0f);
    inertia.y=static_cast<float>((inertiaY)*1000000.0f);
    inertia.z=static_cast<float>(((y2+x2)*0.083333335816860198974609375f)*1000000.0f);
    UVector3 cg,angularVel;
    Dynamics::Collision::Moment moB(otherGeom->GetOrientation(),1000000.0f,inertia,cg,
                                    linearVel,angularVel,otherGeom->GetPosition());
    Dynamics::Collision::Plane plane;
    const float& us=mSpecs->OBJ_FRICTION(0);
    const float& secondFriction=mSpecs->OBJ_FRICTION(1);
    const float& firstFriction=mSpecs->OBJ_FRICTION(0);
    plane.friction.mUk=firstFriction<secondFriction ? firstFriction : secondFriction;
    plane.friction.mUs=us;
    plane.normal=cn;
    plane.point=cp;
    plane.friction*=obbsurface.WORLD_FRICTION();
    const UMath::Vector4& e=mSpecs->WALL_ELASTICITY();
    const float fx=((plane.normal.z)*data.bodyMatrix.v0.z+
                          (plane.normal.y)*data.bodyMatrix.v0.y)+
                          (plane.normal.x)*data.bodyMatrix.v0.x;
    const float fy=((plane.normal.z)*data.bodyMatrix.v1.z+
                          (plane.normal.y)*data.bodyMatrix.v1.y)+
                          (plane.normal.x)*data.bodyMatrix.v1.x;
    const volatile float fz=static_cast<float>(((plane.normal.z)*data.bodyMatrix.v2.z+
                                       (plane.normal.y)*data.bodyMatrix.v2.y)+
                                       (plane.normal.x)*data.bodyMatrix.v2.x);
    const volatile float elasticX=static_cast<float>(fx*e.x);
    const float elasticY=fy*e.y,elasticZ=(fz)*e.z;
    const float elasticSquare=static_cast<float>((elasticZ*elasticZ+elasticY*elasticY)+
                                                (elasticX)*elasticX);
    moA.SetElasticity(rsqrt(elasticSquare));
    ModifyCollision(obbsurface,plane,moA);
    moA.MakeImmobile(false,0.0f);
    moB.MakeImmobile(true,0.0f);
    if(!moA.React(moB,plane,32))
        return false;
    const UVector3& response=moA.GetForce();
    const float force=rsqrt(static_cast<float>(((response.x)*response.x+
                                               (response.y)*response.y)+
                                               (response.z)*response.z));
    collisionInfo->objAVel=data.linearVel;
    collisionInfo->objBVel=linearVel;
    collisionInfo->objAsurface=rbsurface.GetConstCollection();
    collisionInfo->objA=GetOwner()->GetInstanceHandle();
    collisionInfo->type=Sim::Collision::Info::WORLD;
    collisionInfo->objBsurface=obbsurface.GetConstCollection();
    collisionInfo->normal=cn;
    collisionInfo->position=cp;
    collisionInfo->sliding=moA.GetFrictionState()==Dynamics::Collision::Friction::Dynamic;
    collisionInfo->slidingVel=moA.GetSlidingVelocity();
    collisionInfo->closingVel=moA.GetClosingVelocity();
    collisionInfo->force=force;
    const float inverseMass=moA.GetMass()>0.0f ? 1.0f/moA.GetMass() : 0.0f;
    collisionInfo->impulseB=0.0f;
    collisionInfo->impulseA=static_cast<float>(inverseMass*force);
    collisionInfo->armA.x=cp.x-data.position.x;
    collisionInfo->armA.y=cp.y-data.position.y;
    collisionInfo->armA.z=cp.z-data.position.z;
    ConvertWorldToLocal(collisionInfo->armA,false);
    data.angularVel=moA.GetAngularVelocity();
    data.linearVel=moA.GetLinearVelocity();
    data.state=STATE_AWAKE;
    return true;
}

bool RigidBody::Separate(RigidBody& objA,bool objAImmobile,RigidBody& objB,bool objBImmobile,
    const UMath::Vector3& normal,UMath::Vector3& point,float overlap,bool APenetratesB)
{
    if(overlap<=0.000001f)
        return false;
    Volatile& dataA=*objA.mData;
    Volatile& dataB=*objB.mData;
    UMath::Vector3 deltaA,deltaB;
    float deltaBz;
    if(objAImmobile!=objBImmobile)
    {
        const float moveA=objBImmobile ? 1.0f : 0.0f;
        const float moveB=objBImmobile ? 0.0f : 1.0f;
        const float scaleA=(overlap)*moveA;
        deltaA.x=static_cast<float>(scaleA*normal.x);
        deltaA.y=static_cast<float>(scaleA*normal.y);
        deltaA.z=static_cast<float>(scaleA*normal.z);
        const float scaleB=((moveB)*overlap)*-1.0f;
        deltaB.x=static_cast<float>(scaleB*normal.x);
        deltaB.y=static_cast<float>(scaleB*normal.y);
        deltaBz=scaleB*normal.z;
    }
    else
    {
        if(objAImmobile)
            return false;
        const float normal_speedA=static_cast<float>(-((
            (dataA.linearVel.z)*normal.z+
            (dataA.linearVel.y)*normal.y)+
            (normal.x)*dataA.linearVel.x));
        const float normal_speedB=((dataB.linearVel.z)*normal.z+
                                         (dataB.linearVel.y)*normal.y)+
                                         (dataB.linearVel.x)*normal.x;
        const float closingspeed=static_cast<float>(normal_speedB+normal_speedA);
        const float speedMagnitude=closingspeed<0.0f ? -(closingspeed) : closingspeed;
        if(speedMagnitude>0.000001f && objA.mSimableType==objB.mSimableType &&
           objA.mSimableType==static_cast<SimableType>(2))
        {
            const float t=(overlap)/closingspeed;
            const float xA=static_cast<float>(normal_speedA*t);
            const float xB=static_cast<float>(static_cast<float>(normal_speedB)*t);
            const float inverseOverlap=1.0f/overlap;
            const float roundedInverseOverlap=static_cast<float>(inverseOverlap);
            float moveA;
            float moveB;
            if(closingspeed>0.0f)
            {
                moveA=inverseOverlap*xA;
                moveB=static_cast<float>((roundedInverseOverlap)*xB);
            }
            else
            {
                moveA=inverseOverlap*xB;
                moveB=static_cast<float>((roundedInverseOverlap)*xA);
            }
            if(moveA>1.0f)
            {
                moveA=1.0f;moveB=0.0f;
            }
            else if(moveB>1.0f)
            {
                moveA=0.0f;moveB=1.0f;
            }
            const float scaleA=static_cast<float>(moveA*overlap);
            PcScaleUMathVector3(normal,scaleA,deltaA);
            const float scaleB=static_cast<float>(((moveB)*overlap)*-1.0f);
            PcScaleUMathVector3(normal,scaleB,deltaB);
            deltaBz=deltaB.z;
        }
        else
        {
            const float moveB=static_cast<float>(dataA.mass)/
                                    (static_cast<float>(dataB.mass)+dataA.mass);
            const float scaleA=(1.0f-moveB)*overlap;
            deltaA.x=static_cast<float>(scaleA*normal.x);
            deltaA.y=static_cast<float>(scaleA*normal.y);
            deltaA.z=static_cast<float>(scaleA*normal.z);
            const float scaleB=(moveB*overlap)*-1.0f;
            deltaB.x=static_cast<float>(scaleB*normal.x);
            deltaB.y=static_cast<float>(scaleB*normal.y);
            deltaBz=scaleB*normal.z;
        }
    }
    dataA.position.x=static_cast<float>((deltaA.x)+dataA.position.x);
    dataA.position.y=static_cast<float>((deltaA.y)+dataA.position.y);
    dataA.position.z=static_cast<float>((deltaA.z)+dataA.position.z);
    dataB.position.x=static_cast<float>((deltaB.x)+dataB.position.x);
    dataB.position.y=static_cast<float>((deltaB.y)+dataB.position.y);
    dataB.position.z=static_cast<float>(deltaBz+dataB.position.z);
    if(APenetratesB)
    {
        point.x=static_cast<float>((deltaA.x)+point.x);
        point.y=static_cast<float>((deltaA.y)+point.y);
        point.z=static_cast<float>((deltaA.z)+point.z);
    }
    else
    {
        point.x=static_cast<float>((deltaB.x)+point.x);
        point.y=static_cast<float>((deltaB.y)+point.y);
        point.z=static_cast<float>(deltaBz+point.z);
    }
    return true;
}

bool RigidBody::ResolveObjectCollision(RigidBody& objA,RigidBody& objB,
    const Primitive& colliderA,const Primitive& colliderB,const UMath::Vector3& collisionNormal,
    const UMath::Vector3& collisionPoint,float overlap,bool APenetratesB)
{
    const bool shouldresolve=objA.DoPenetration(objB);
    if(!objB.DoPenetration(objA) || !shouldresolve)
        return false;
    Volatile& dataA=*objA.mData;
    Volatile& dataB=*objB.mData;
    Dynamics::Collision::Moment moA(static_cast<const Dynamics::IEntity*>(&objA));
    Dynamics::Collision::Moment moB(static_cast<const Dynamics::IEntity*>(&objB));
    dataA.status|=8u;
    dataB.status|=8u;
    const float& staticA=objA.mSpecs->OBJ_FRICTION(0);
    const float& staticB=objB.mSpecs->OBJ_FRICTION(0);
    const float us=rsqrt(static_cast<float>(static_cast<long double>(staticB)*staticA));
    const float& dynamicA=objA.mSpecs->OBJ_FRICTION(1);
    const float& dynamicB=objB.mSpecs->OBJ_FRICTION(1);
    const long double uk=rsqrt(static_cast<float>(static_cast<long double>(dynamicB)*dynamicA));
    Dynamics::Collision::Plane plane;
    plane.friction.mUk=static_cast<float>(us<uk ? us : uk);
    plane.friction.mUs=us;
    plane.normal=collisionNormal;
    plane.point=collisionPoint;
    const UMath::Vector4& elasticityA=objA.mSpecs->OBJ_ELASTICITY();
    const long double normalAX=(static_cast<long double>(plane.normal.z)*dataA.bodyMatrix.v0.z+
                                static_cast<long double>(plane.normal.y)*dataA.bodyMatrix.v0.y)+
                                static_cast<long double>(plane.normal.x)*dataA.bodyMatrix.v0.x;
    const long double normalAY=(static_cast<long double>(plane.normal.z)*dataA.bodyMatrix.v1.z+
                                static_cast<long double>(plane.normal.y)*dataA.bodyMatrix.v1.y)+
                                static_cast<long double>(plane.normal.x)*dataA.bodyMatrix.v1.x;
    const float normalAZ=static_cast<float>((static_cast<long double>(plane.normal.z)*dataA.bodyMatrix.v2.z+
                                            static_cast<long double>(plane.normal.y)*dataA.bodyMatrix.v2.y)+
                                            static_cast<long double>(plane.normal.x)*dataA.bodyMatrix.v2.x);
    const float elasticAX=static_cast<float>(normalAX*elasticityA.x);
    const long double elasticAY=normalAY*elasticityA.y,elasticAZ=static_cast<long double>(normalAZ)*elasticityA.z;
    const float elasticSquareA=static_cast<float>((static_cast<long double>(elasticAX)*elasticAX+
                                                   elasticAZ*elasticAZ)+elasticAY*elasticAY);
    moA.SetElasticity(rsqrt(elasticSquareA));
    const UMath::Vector4& elasticityB=objB.mSpecs->OBJ_ELASTICITY();
    const long double normalBX=(static_cast<long double>(plane.normal.z)*dataB.bodyMatrix.v0.z+
                                static_cast<long double>(plane.normal.y)*dataB.bodyMatrix.v0.y)+
                                static_cast<long double>(plane.normal.x)*dataB.bodyMatrix.v0.x;
    const long double normalBY=(static_cast<long double>(plane.normal.z)*dataB.bodyMatrix.v1.z+
                                static_cast<long double>(plane.normal.y)*dataB.bodyMatrix.v1.y)+
                                static_cast<long double>(plane.normal.x)*dataB.bodyMatrix.v1.x;
    const float normalBZ=static_cast<float>((static_cast<long double>(plane.normal.z)*dataB.bodyMatrix.v2.z+
                                            static_cast<long double>(plane.normal.y)*dataB.bodyMatrix.v2.y)+
                                            static_cast<long double>(plane.normal.x)*dataB.bodyMatrix.v2.x);
    const float elasticBX=static_cast<float>(normalBX*elasticityB.x);
    const long double elasticBY=normalBY*elasticityB.y,elasticBZ=static_cast<long double>(normalBZ)*elasticityB.z;
    const float elasticSquareB=static_cast<float>((static_cast<long double>(elasticBX)*elasticBX+
                                                   elasticBZ*elasticBZ)+elasticBY*elasticBY);
    moB.SetElasticity(rsqrt(elasticSquareB));
    objA.ModifyCollision(objB,plane,moA);
    objB.ModifyCollision(objA,plane,moB);
    if(moA.IsImmobile() && moB.IsImmobile())
    {
        if(moA.GetBreakingForce()>0.0f)
            moA.MakeImmobile(false,0.0f);
        if(moB.GetBreakingForce()>0.0f)
            moB.MakeImmobile(false,0.0f);
    }
    if(!Separate(objA,moA.IsImmobile(),objB,moB.IsImmobile(),plane.normal,plane.point,
                 overlap,APenetratesB))
        return false;
    moA.SetPosition(dataA.position);
    moB.SetPosition(dataB.position);
    if(!moA.React(moB,plane,32))
        return false;
    Sim::Collision::Info collisionInfo;
    const float force=moA.GetForce().Magnitude();
    collisionInfo.normal=collisionNormal;
    collisionInfo.position=collisionPoint;
    collisionInfo.type=Sim::Collision::Info::OBJECT;
    collisionInfo.sliding=moA.GetFrictionState()==Dynamics::Collision::Friction::Dynamic ||
                          moB.GetFrictionState()==Dynamics::Collision::Friction::Dynamic;
    collisionInfo.force=force;
    collisionInfo.slidingVel=moA.GetSlidingVelocity();
    collisionInfo.closingVel=moA.GetClosingVelocity();
    collisionInfo.objAVel=dataA.linearVel;
    collisionInfo.objBVel=dataB.linearVel;
    if(!moA.IsImmobile())
    {
        dataA.angularVel=moA.GetAngularVelocity();
        dataA.linearVel=moA.GetLinearVelocity();
        dataA.status|=0x40u;
        dataA.state=STATE_AWAKE;
        collisionInfo.impulseA=static_cast<float>(static_cast<long double>(moA.GetOOMass())*force);
    }
    else
    {
        collisionInfo.objAImmobile=-1;
        collisionInfo.impulseA=static_cast<float>(static_cast<long double>(moB.GetOOMass())*force);
    }
    if(!moB.IsImmobile())
    {
        dataB.angularVel=moB.GetAngularVelocity();
        dataB.linearVel=moB.GetLinearVelocity();
        dataB.status|=0x40u;
        dataB.state=STATE_AWAKE;
        collisionInfo.impulseB=static_cast<float>(static_cast<long double>(moB.GetOOMass())*force);
    }
    else
    {
        collisionInfo.objBImmobile=-1;
        collisionInfo.impulseB=static_cast<float>(static_cast<long double>(moA.GetOOMass())*force);
    }
    UMath::Matrix4 aInvMat,bInvMat;
    PcTransposeMatrix4(dataA.bodyMatrix,aInvMat);
    PcTransposeMatrix4(dataB.bodyMatrix,bInvMat);
    collisionInfo.objA=objA.GetOwner()->GetInstanceHandle();
    collisionInfo.armA.x=collisionPoint.x-dataA.position.x;
    collisionInfo.armA.y=collisionPoint.y-dataA.position.y;
    collisionInfo.armA.z=collisionPoint.z-dataA.position.z;
    collisionInfo.objAsurface=colliderA.GetMaterial();
    PcRotateVector3ByMatrix4(collisionInfo.armA,aInvMat,collisionInfo.armA);
    collisionInfo.objB=objB.GetOwner()->GetInstanceHandle();
    collisionInfo.armB.x=collisionPoint.x-dataB.position.x;
    collisionInfo.armB.y=collisionPoint.y-dataB.position.y;
    collisionInfo.armB.z=collisionPoint.z-dataB.position.z;
    collisionInfo.objBsurface=colliderB.GetMaterial();
    PcRotateVector3ByMatrix4(collisionInfo.armB,bInvMat,collisionInfo.armB);
    collisionInfo.objADetached=!collisionInfo.objAImmobile && (dataA.status&2u)!=0;
    collisionInfo.objBDetached=!collisionInfo.objBImmobile && (dataB.status&2u)!=0;
    void* memory=Event::operator new(sizeof(ECollision));
    if(memory)
    {
        try { ::new(memory) ECollision(collisionInfo); }
        catch(...) { Event::operator delete(memory,sizeof(ECollision));throw; }
    }
    if(collisionInfo.objADetached)
        objA.Detach();
    if(collisionInfo.objBDetached)
        objB.Detach();
    return true;
}

// Native00697CE0..006981E9. Contacts are considered in order and the first
// successful ground impulse ends this call, after its event and velocity stores.
void RigidBody::ResolveGroundCollision(const CollisionPacket* bcp,int numContacts)
{
    Volatile& data=*mData;
    const float staticFriction=mSpecs->GROUND_FRICTION(0);
    const float& firstFriction=mSpecs->GROUND_FRICTION(0);
    const float& secondFriction=mSpecs->GROUND_FRICTION(1);
    const Dynamics::Collision::Friction obj_friction(
        secondFriction<firstFriction ? secondFriction : firstFriction,staticFriction);
    Dynamics::Collision::Plane plane;
    for (int loop=0;loop<numContacts;++loop)
    {
        Dynamics::Collision::Moment mo(static_cast<const Dynamics::IEntity*>(this));
        SimSurface surface(bcp[loop].surface);
        plane.point.x=bcp[loop].lever.x+data.position.x;
        plane.point.y=bcp[loop].lever.y+data.position.y;
        plane.point.z=bcp[loop].lever.z+data.position.z;
        plane.friction=obj_friction;
        plane.normal=bcp[loop].normal;
        plane.friction*=surface.GROUND_FRICTION();
        const UMath::Vector4& elasticity=mSpecs->GROUND_ELASTICITY();
        const long double normalX=
            (static_cast<long double>(plane.normal.y)*data.bodyMatrix.v0.y
             +static_cast<long double>(plane.normal.z)*data.bodyMatrix.v0.z)
             +static_cast<long double>(plane.normal.x)*data.bodyMatrix.v0.x;
        const long double normalY=
            (static_cast<long double>(plane.normal.z)*data.bodyMatrix.v1.z
             +static_cast<long double>(plane.normal.y)*data.bodyMatrix.v1.y)
             +static_cast<long double>(plane.normal.x)*data.bodyMatrix.v1.x;
        const float normalZ=static_cast<float>(
            (static_cast<long double>(plane.normal.y)*data.bodyMatrix.v2.y
             +static_cast<long double>(plane.normal.z)*data.bodyMatrix.v2.z)
             +static_cast<long double>(plane.normal.x)*data.bodyMatrix.v2.x);
        const float elasticX=static_cast<float>(normalX*elasticity.x);
        const long double elasticY=normalY*elasticity.y;
        const long double elasticZ=static_cast<long double>(normalZ)*elasticity.z;
        const float elasticSquared=static_cast<float>((elasticZ*elasticZ+elasticY*elasticY)
            +static_cast<long double>(elasticX)*elasticX);
        mo.SetElasticity(rsqrt(elasticSquared));
        mo.SetInertiaScale(reinterpret_cast<const UMath::Vector3&>(mSpecs->GROUND_MOMENT_SCALE()));
        if (!mo.React(plane,16))
            continue;
        Sim::Collision::Info collisionInfo;
        const UVector3& response=mo.GetForce();
        const float force=rsqrt(static_cast<float>(
            (static_cast<long double>(response.x)*response.x
             +static_cast<long double>(response.y)*response.y)
             +static_cast<long double>(response.z)*response.z));
        collisionInfo.normal=plane.normal;
        collisionInfo.position=plane.point;
        collisionInfo.objA=GetOwner()->GetInstanceHandle();
        collisionInfo.objAVel=data.linearVel;
        collisionInfo.objAsurface=bcp[loop].bodysurface;
        collisionInfo.type=Sim::Collision::Info::GROUND;
        collisionInfo.objBsurface=surface.GetConstCollection();
        collisionInfo.sliding=mo.GetFrictionState()==Dynamics::Collision::Friction::Dynamic;
        collisionInfo.slidingVel=mo.GetSlidingVelocity();
        collisionInfo.closingVel=mo.GetClosingVelocity();
        collisionInfo.force=force;
        const long double inverseMass=mo.GetMass()>0.0f ? 1.0L/mo.GetMass() : 0.0L;
        collisionInfo.impulseA=static_cast<float>(inverseMass*force);
        collisionInfo.impulseB=0.0f;
        collisionInfo.armA=bcp[loop].arm;
        void* memory=Event::operator new(sizeof(ECollision));
        if (memory)
        {
            try { ::new(memory) ECollision(collisionInfo); }
            catch (...) { Event::operator delete(memory,sizeof(ECollision));throw; }
        }
        data.angularVel=mo.GetAngularVelocity();
        data.linearVel=mo.GetLinearVelocity();
        return;
    }
}

// Native006BA510..006BAC9C. Original local spelling "diagnols" and its
// eight native vectors at008AD6F8 are retained.
void RigidBody::DoInstanceCollision2d(float dT)
{
    Volatile& data=*mData;
    data.leversInContact=0;
    UMath::Vector4 deepest_ground_penetration=UMath::Vector4::kZero;
    const float speedXZ=rsqrt(static_cast<float>(
        (data.linearVel.x)*data.linearVel.x
        +(data.linearVel.z)*data.linearVel.z));
    UMath::Vector3 world_cog;
    PcRotateVector3ByMatrix4(mCOG,data.bodyMatrix,world_cog);
    WWorldPos world_pos=GetOwner()->GetWPos();
    UMath::Vector4 world_normal=mGroundNormal;
    unsigned int counter=0;
    CollisionPacket collision_packets[16];
    const float y_extent_x=(mDimension.x)*data.bodyMatrix.v0.y;
    const float y_extent_y=(mDimension.y)*data.bodyMatrix.v1.y;
    const float y_extent_z=(mDimension.z)*data.bodyMatrix.v2.y;
    const float max_tolerance=rsqrt(static_cast<float>(
        (y_extent_z*y_extent_z+y_extent_y*y_extent_y)+y_extent_x*y_extent_x));
    const float top=data.position.y+max_tolerance;
    static const UMath::Vector4 diagnols[8]={
        {-1.0f,-1.0f,1.0f,1.0f},{1.0f,-1.0f,1.0f,1.0f},
        {1.0f,-1.0f,-1.0f,1.0f},{-1.0f,-1.0f,-1.0f,1.0f},
        {-1.0f,1.0f,1.0f,1.0f},{1.0f,1.0f,1.0f,1.0f},
        {1.0f,1.0f,-1.0f,1.0f},{-1.0f,1.0f,-1.0f,1.0f}};
    for (Primitive* prim=mPrimitives.GetHead();prim!=mPrimitives.EndOfList();prim=prim->GetNext())
    {
        if (!prim->IsEnabled() || (prim->GetFlags()&4u)==0
            || prim->GetShape()!=Dynamics::Collision::Geometry::BOX)
            continue;
        const Attrib::Collection* bodysurface=prim->GetMaterial();
        UMath::Matrix4 ortho_scaled_matrix;
        VU0_quattom4(prim->GetOrientation(),ortho_scaled_matrix);
        const UMath::Vector3& dimension=prim->GetDimension();
        ortho_scaled_matrix.v0.x*=dimension.x;
        ortho_scaled_matrix.v0.y*=dimension.x;
        ortho_scaled_matrix.v0.z*=dimension.x;
        const UMath::Vector3& offset=prim->GetOffset();
        ortho_scaled_matrix.v3.x=offset.x;
        ortho_scaled_matrix.v3.y=offset.y;
        ortho_scaled_matrix.v3.z=offset.z;
        ortho_scaled_matrix.v3.w=1.0f;
        ortho_scaled_matrix.v1.x*=dimension.y;
        ortho_scaled_matrix.v1.y*=dimension.y;
        ortho_scaled_matrix.v1.z*=dimension.y;
        ortho_scaled_matrix.v2.x*=dimension.z;
        ortho_scaled_matrix.v2.y*=dimension.z;
        ortho_scaled_matrix.v2.z*=dimension.z;
        UMath::Matrix4 world_scaled_matrix;
        VU0_MATRIX4_mult(ortho_scaled_matrix,data.bodyMatrix,world_scaled_matrix);
        UMath::Vector4 world_arms[8];
        TransformVertexArray(diagnols,world_scaled_matrix,world_arms,8);
        for (int loop=0;loop<8 && counter<16;++loop)
        {
            const UMath::Vector3 world_point={data.position.x+world_arms[loop].x,
                world_arms[loop].y+data.position.y,data.position.z+world_arms[loop].z};
            float tolerance=-
                (((((world_arms[loop].x)-world_cog.x)*data.angularVel.z
                    +data.linearVel.y)
                  -((world_arms[loop].z)-world_cog.z)*data.angularVel.x)*dT);
            if (!(tolerance>0.0f))
                tolerance=0.0f;
            tolerance=(tolerance+(speedXZ)*dT)+max_tolerance;
            const float topDistance=top-world_point.y;
            if (!(tolerance<topDistance))
                tolerance=topDistance;
            if (0.25f>tolerance)
                tolerance=0.25f;
            world_pos.SetTolerance(static_cast<float>(tolerance));
            world_pos.Update(world_point,world_normal,true,mWCollider,true);
            if (!world_pos.OnValidFace() || world_normal.w<=1.0e-6f)
                continue;
            if (world_normal.w>deepest_ground_penetration.w)
                deepest_ground_penetration=world_normal;
            CollisionPacket& bcp=collision_packets[counter];
            PcTransformPoint3ByMatrix4(reinterpret_cast<const UMath::Vector3&>(diagnols[loop]),
                ortho_scaled_matrix,bcp.arm);
            { const UMath::Vector3 value = {world_arms[loop].x,world_arms[loop].y,world_arms[loop].z}; bcp.lever = value; }
            { const UMath::Vector3 value = {world_normal.x,world_normal.y,world_normal.z}; bcp.normal = value; }
            bcp.penetration=world_normal.w;
            bcp.bodysurface=bodysurface;
            bcp.surface=world_pos.GetSurface();
            ++counter;
        }
    }
    for (Mesh* mesh=mMeshes.GetHead();mesh!=mMeshes.EndOfList() && counter<16;mesh=mesh->GetNext())
    {
        if (!mesh->IsEnabled())
            continue;
        const unsigned int limit=mesh->GetNumVertices();
        const Attrib::Collection* bodysurface=mesh->GetMaterial();
        UMath::Vector4 world_arms[16];
        TransformVertexArray(mesh->GetOrtho(),data.bodyMatrix,world_arms,static_cast<int>(limit));
        for (unsigned int loop=0;loop<limit && counter<16;++loop)
        {
            const UMath::Vector4& arm=mesh->GetOrtho(loop);
            const UMath::Vector3 world_point={data.position.x+world_arms[loop].x,
                world_arms[loop].y+data.position.y,data.position.z+world_arms[loop].z};
            float tolerance=-
                (((((world_arms[loop].x)-world_cog.x)*data.angularVel.z
                    +data.linearVel.y)
                  -((world_arms[loop].z)-world_cog.z)*data.angularVel.x)*dT);
            if (!(tolerance>0.0f))
                tolerance=0.0f;
            tolerance=(tolerance+(speedXZ)*dT)+max_tolerance;
            const float topDistance=top-world_point.y;
            if (!(tolerance<topDistance))
                tolerance=topDistance;
            if (0.25f>tolerance)
                tolerance=0.25f;
            world_pos.SetTolerance(static_cast<float>(tolerance));
            world_pos.Update(world_point,world_normal,true,mWCollider,true);
            if (!world_pos.OnValidFace() || world_normal.w<=1.0e-6f)
                continue;
            if (world_normal.w>deepest_ground_penetration.w)
                deepest_ground_penetration=world_normal;
            CollisionPacket& bcp=collision_packets[counter];
            { const UMath::Vector3 value = {world_arms[loop].x,world_arms[loop].y,world_arms[loop].z}; bcp.lever = value; }
            { const UMath::Vector3 value = {world_normal.x,world_normal.y,world_normal.z}; bcp.normal = value; }
            bcp.penetration=world_normal.w;
            { const UMath::Vector3 value = {arm.x,arm.y,arm.z}; bcp.arm = value; }
            bcp.surface=world_pos.GetSurface();
            bcp.bodysurface=bodysurface;
            ++counter;
        }
    }
    if (counter)
    {
        data.leversInContact=static_cast<signed char>(counter);
        if (counter>1)
            UTL::Std::NativeSort(collision_packets,collision_packets+counter,
                static_cast<int>(counter),std::less<CollisionPacket>());
        ResolveGroundCollision(collision_packets,static_cast<int>(counter<16 ? counter : 16));
        if (deepest_ground_penetration.w>0.0f)
        {
            data.position.x=static_cast<float>((deepest_ground_penetration.x)
                *deepest_ground_penetration.w+data.position.x);
            data.position.y=static_cast<float>((deepest_ground_penetration.y)
                *deepest_ground_penetration.w+data.position.y);
            data.position.z=static_cast<float>((deepest_ground_penetration.z)
                *deepest_ground_penetration.w+data.position.z);
        }
    }
}

static_assert(__alignof(RBGrid) == 4, "Preserve source alignment");

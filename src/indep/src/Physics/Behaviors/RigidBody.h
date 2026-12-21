#pragma once
#include "../Behavior.h"
#include "../Bounds.h"
#include "../../Sim/SimSurface.h"
#include "../../../libs/support/utility/FastMem.h"
#include "../Dynamics.h"
#include "../../physics/dynamics/collision.h"
#include "../../physics/dynamics/inertia.h"
#include "../../Main/ScratchPtr.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../world/WCollisionMgr.h"
#include "../../Debug/Debugable.h"
#include "../../../bware/inc/bList.hpp"
#include "../../../libs/support/miscellaneous/SAP.h"
#include "../../generated/attribsys/classes/rigidbodyspecs.h"
class RBGrid;
struct RBComplexParams;
struct CollisionPacket;
namespace Sim { namespace Collision { struct Info; } }
class IDynamicsEntity : public UTL::COM::IUnknown, public Dynamics::IEntity {
public:
    static void* _IHandle();
protected:
    IDynamicsEntity(UTL::COM::Object*);
    virtual ~IDynamicsEntity();
private:
    IDynamicsEntity(const IDynamicsEntity&);
    IDynamicsEntity& operator=(const IDynamicsEntity&);
};
// Original inheritance and named storage; the native constructor addresses
// the 0x130-byte PC object and the 0xB0-byte scratch payload.
class RigidBody : public Behavior, public IRigidBody, public ICollisionBody,
    public IDynamicsEntity, protected WCollisionMgr::ICollisionHandler,
#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
    public CollisionGeometry::IBoundable, public bTNode<RigidBody>, public Debugable {
#else
    public bTNode<RigidBody>, public CollisionGeometry::IBoundable, public Debugable {
#endif
public:
    RigidBody(const BehaviorParams&,const RBComplexParams&);
    virtual ~RigidBody();
    static Behavior* Construct(const BehaviorParams&);
    static IRigidBody* Get(unsigned int);
    static void Update(float);
    static void InitRigidBodySystem();
    static void ShutdownRigidBodySystem();
    enum State { STATE_AWAKE=0,STATE_SLEEPING=1,STATE_NOMODEL=2 };
    class Volatile {
    public:
        Volatile();
        void SetStatus(unsigned int);
        void RemoveStatus(unsigned int);
        bool GetStatus(unsigned int) const;
        void Validate() const;
        UMath::Vector4 orientation;
        UMath::Vector3 position;
        unsigned short status,statusPrev;
        UMath::Vector3 linearVel;
        float mass;
        UMath::Vector3 angularVel;
        float oom;
        Dynamics::Inertia::Tensor inertiaTensor;
        float unused1;
        UMath::Vector3 force;
        signed char leversInContact;
        unsigned char state,index;
        char unused2;
        UMath::Vector3 torque;
        float radius;
        UMath::Matrix4 bodyMatrix;
    };
    class Mesh : public bTNode<Mesh> {
    public:
        static void* operator new(std::size_t) noexcept;
        static void operator delete(void*,std::size_t);
        Mesh(const SimSurface&,const UMath::Vector4*,unsigned int,UCrc32,bool);
        ~Mesh();
        void Enable(bool);
        const Attrib::Collection* GetMaterial() const { return mMaterial; }
        unsigned int GetNumVertices() const { return mNumVertices; }
        const UMath::Vector4& GetOrtho(unsigned int index) const { return mVerts[index]; }
        const UMath::Vector4* GetOrtho() const { return mVerts; }
        UCrc32 GetName() const;
        bool IsEnabled() const { return (mFlags&1u)==0; }
    private:
        UMath::Vector4* mVerts;
        const unsigned short mNumVertices;
        unsigned short mFlags;
        const Attrib::Collection* mMaterial;
        UCrc32 mName;
    };
    class MeshList : public bTList<Mesh> {
    public:
        MeshList();
        ~MeshList();
        bool Create(const SimSurface&,const UMath::Vector4*,unsigned int,UCrc32,bool);
        unsigned int Size() const;
        unsigned int VertCount() const;
    private:
        unsigned int mSize,mVertCount;
    };
    class Primitive : public bTNode<Primitive> {
    public:
        static void* operator new(std::size_t) noexcept;
        static void operator delete(void*,std::size_t);
        Primitive(const UMath::Vector3&,const UMath::Vector3&,const SimSurface&,
            Dynamics::Collision::Geometry::Shape,const UMath::Vector4&,unsigned int,const UCrc32&);
        
        void Enable(bool);
        void Prepare(const Volatile&);
        bool SetCollision(const Volatile&,Dynamics::Collision::Geometry&) const;
        bool IsEnabled() const { return (mFlags&8u)==0; }
        const UCrc32& GetName() const;
        const Attrib::Collection* GetMaterial() const { return mMaterial; }
        const UMath::Vector4& GetOrientation() const { return mOrientation; }
        const UMath::Vector3& GetDimension() const;
        const UMath::Vector3& GetOffset() const;
        Dynamics::Collision::Geometry::Shape GetShape() const;
        unsigned int GetFlags() const;
    private:
        const UMath::Vector4 mOrientation;
        const UMath::Vector3 mDimension;
        const Dynamics::Collision::Geometry::Shape mShape;
        const UMath::Vector3 mOffset;
        const UCrc32 mName;
        UMath::Vector3 mPrevPosition;
        unsigned int mFlags;
        const Attrib::Collection* mMaterial;
    };
    class PrimList : public bTList<Primitive> {
    public:
        PrimList();
        ~PrimList();
        float GetRadius() const;
        unsigned int Size() const;
        void CalcRadius();
        bool Create(const UMath::Vector3&,const UMath::Vector3&,const SimSurface&,
            Dynamics::Collision::Geometry::Shape,const UMath::Vector4&,unsigned int,const UCrc32&);
    private:
        float mRadius;
        unsigned int mSize;
    };
    virtual void SetOrientation(const UMath::Vector4&);
    virtual void SetOrientation(const UMath::Matrix4&);
    virtual void SetCenterOfGravity(const UMath::Vector3& cg);
    virtual const UMath::Vector3& GetCenterOfGravity() const;
    virtual const UMath::Vector4& GetGroundNormal() const;
    virtual float GetGravity() const;
    virtual const CollisionGeometry::Bounds* GetGeometryNode() const;
    virtual ISimable* GetOwner() const;
    virtual bool IsSimple() const;
    virtual SimableType GetSimableType() const;
    virtual const WCollider* GetWCollider() const;
    virtual UMath::Vector3 GetDimension() const;
    virtual void GetDimension(UMath::Vector3& dim) const;
    void GetPointVelocity(const UMath::Vector3& position, UMath::Vector3& velocity) const ;
    virtual bool IsModeling() const;
    virtual bool IsSleeping() const;
    virtual const UMath::Vector3& GetWorldMomentScale() const;
    virtual const UMath::Vector3& GetGroundMomentScale() const;
    virtual bool HasHadCollision() const;
    virtual bool HasHadWorldCollision() const;
    virtual bool HasHadObjectCollision() const;
    virtual bool IsAttachedToWorld() const;
    virtual bool IsAnchored() const;
    virtual void SetAnchored(bool anchored);
    virtual const UMath::Vector3& GetInertiaTensor() const;
    virtual bool IsInGroundContact() const;
    virtual unsigned int GetNumContactPoints() const;
    virtual void SetForce(const UMath::Vector3& force);
    virtual const UMath::Vector3& GetForce() const;
    virtual const UMath::Vector3& GetTorque() const;
    virtual void SetTorque(const UMath::Vector3& torque);
    virtual const UMath::Vector3& GetRightVector() const;
    virtual const UMath::Vector3& GetUpVector() const;
    virtual const UMath::Vector3& GetForwardVector() const;
    virtual const UMath::Matrix4& GetMatrix4() const;
    virtual const UMath::Matrix4& GetRotation() const;
    virtual void SetRotation(const UMath::Matrix4& mat);
    virtual const UMath::Vector3& GetPrincipalInertia() const;
    virtual int GetIndex() const;
    virtual float GetRadius() const;
    virtual float GetMass() const;
    virtual float GetOOMass() const;
    virtual const UMath::Vector3& GetPosition() const;
    virtual const UMath::Vector3& GetLinearVelocity() const;
    virtual const UMath::Vector3& GetAngularVelocity() const;
    virtual float GetSpeed() const;
    virtual float GetSpeedXZ() const;
    virtual void GetRightVector(UMath::Vector3& vec) const;
    virtual void GetUpVector(UMath::Vector3& vec) const;
    virtual void GetForwardVector(UMath::Vector3& vec) const;
    virtual void GetMatrix4(UMath::Matrix4& mat) const;
    virtual void ModifyXPos(float offset);
    virtual void ModifyYPos(float offset);
    virtual void ModifyZPos(float offset);
    virtual const UMath::Vector4& GetOrientation() const;
    virtual void SetPosition(const UMath::Vector3& value);
    virtual void SetLinearVelocity(const UMath::Vector3& value);
    virtual void SetAngularVelocity(const UMath::Vector3& value);
    void PlaceObject(const UMath::Matrix4&,const UMath::Vector3&) ;
    void ConvertLocalToWorld(UMath::Vector3&,bool) const ;
    void ConvertWorldToLocal(UMath::Vector3&,bool) const ;
    void Debug() ;
    void OnTaskSimulate(float) ;
    virtual void OnDebugDraw();
    void SetRadius(float) ;
    void AttachedToWorld(bool,float) ;
    void Detach();
    void SetInertiaTensor(const UMath::Vector3&) ;
    void SetMass(float) ;
    float GetOrientToGround() const ;
    void DisableTriggering() ;
    bool IsTriggering() const ;
    void EnableTriggering() ;
    void DisableModeling() ;
    void EnableModeling() ;
    void Resolve(const UMath::Vector3&,const UMath::Vector3&) ;
    void ResolveTorque(const UMath::Vector3&) ;
    void ResolveForce(const UMath::Vector3&) ;
    void ResolveTorque(const UMath::Vector3&,const UMath::Vector3&) ;
    void ResolveForce(const UMath::Vector3&,const UMath::Vector3&) ;
    void SetAnimating(bool) ;
    bool IsImmobile() const ;
    void UpdateCollider();
    void Accelerate(const UMath::Vector3&,float) ;
    unsigned int GetTriggerFlags() const ;
    static unsigned int GetCount();
    static void PushSP(void*);
    static void PopSP();
    void Damp(float) ;
    void Reset() ;
    bool AddCollisionPrimitive(UCrc32,const UMath::Vector3&,float,const UMath::Vector3&,const SimSurface&,const UMath::Vector4&,CollisionGeometry::BoundFlags) ;
    bool AddCollisionMesh(UCrc32,const UMath::Vector4*,unsigned int,const SimSurface&,CollisionGeometry::BoundFlags,bool) ;
    bool IsAwake() const;
    bool DistributeMass() ;
    void EnableCollisionGeometries(UCrc32,bool) ;
    bool AddCollisionSphere(float,const UMath::Vector3&,const SimSurface&,unsigned int,const UCrc32&);
protected:
    bool AddCollisionBox(const UMath::Vector3&,const UMath::Vector3&,const SimSurface&,const UMath::Vector4&,unsigned int,const UCrc32&);
    virtual void OnBeginFrame(float);
    virtual void OnEndFrame(float);
    virtual void ModifyCollision(const RigidBody&,const Dynamics::Collision::Plane&,Dynamics::Collision::Moment&);
    virtual void ModifyCollision(const SimSurface&,const Dynamics::Collision::Plane&,Dynamics::Collision::Moment&);
public:
    virtual bool DoPenetration(const RigidBody&);
protected:
    virtual bool ShouldSleep() const;
    virtual float ResolveWorldCollision(const UMath::Vector3&,const UMath::Vector3&,
        Sim::Collision::Info*,const Attrib::Collection*,const SimSurface&,const UVector3&);
    virtual bool CanCollideWith(const RigidBody&) const;
    virtual bool CanCollideWithWorld() const;
    virtual bool CanCollideWithGround() const;
    virtual bool CanCollideWithObjects() const;
    bool OnWCollide(const WCollisionMgr::WorldCollisionInfo&,
        const UMath::Vector3&,void*) ;
private:
    void CreateGeometries();
    static void OnObjectOverlap(RigidBody& objA,RigidBody& objB,float dT);
    static bool ResolveObjectCollision(RigidBody& objA,RigidBody& objB,const Primitive& colliderA,const Primitive& colliderB,const UMath::Vector3& collisionNormal,const UMath::Vector3& collisionPoint,float overlap,bool APenetratesB);
    static bool Separate(RigidBody& objA,bool objAImmobile,RigidBody& objB,bool objBImmobile,
        const UMath::Vector3& normal,UMath::Vector3& point,float overlap,bool APenetratesB);
    bool ResolveWorldOBBCollision(const UMath::Vector3& cn,const UMath::Vector3& cp,
        Sim::Collision::Info* collisionInfo,const Dynamics::Collision::Geometry* otherGeom,
        const UMath::Vector3& linearVel,const SimSurface& rbsurface,const SimSurface& obbsurface);
    static unsigned int AssignSlot();
    void UpdateGrid(int&,int&);
    void DoIntegration(float);
    void DoWorldCollisions(float);
    void DoObbCollision(float);
    void DoBarrierCollision(float);
    void DoInstanceCollision2d(float);
    void ResolveGroundCollision(const CollisionPacket* bcp,int numContacts);
    void DoInstanceCollision3d(float);
    void DoDrag();
    friend class RBVehicle;
    ScratchPtr<Volatile> mData;
    BehaviorSpecsPtr<Attrib::Gen::rigidbodyspecs> mSpecs;
    UMath::Matrix4 mInvWorldTensor;
    UMath::Vector4 mGroundNormal;
    UMath::Vector3 mDimension;
    WCollider* mWCollider;
    UMath::Vector3 mCOG;
    const CollisionGeometry::Bounds* mGeoms;
    RBGrid* mGrid;
    unsigned int mCollisionMask;
    SimableType mSimableType;
    float mDetachForce;
    PrimList mPrimitives;
    MeshList mMeshes;
    static RigidBody* mMaps[64];
    static unsigned int mCount;
    static bool mOnSP;
};


inline void RigidBody::SetCenterOfGravity(const UMath::Vector3& cg)
{
    mCOG=cg;
}


inline const UMath::Vector3& RigidBody::GetCenterOfGravity() const
{
    return mCOG;
}


inline const UMath::Vector4& RigidBody::GetGroundNormal() const
{
    return mGroundNormal;
}


inline float RigidBody::GetGravity() const
{
    return mSpecs->GRAVITY();
}


inline const CollisionGeometry::Bounds* RigidBody::GetGeometryNode() const
{
    return mGeoms;
}


inline ISimable* RigidBody::GetOwner() const
{
    return Behavior::GetOwner();
}


inline bool RigidBody::IsSimple() const
{
    return false;
}


inline SimableType RigidBody::GetSimableType() const
{
    return mSimableType;
}


inline const WCollider* RigidBody::GetWCollider() const
{
    return mWCollider;
}


inline UMath::Vector3 RigidBody::GetDimension() const
{
    return mDimension;
}


inline void RigidBody::GetDimension(UMath::Vector3& dim) const
{
    dim=mDimension;
}


inline bool RigidBody::DoPenetration(const RigidBody&)
{
    return true;
}


inline bool RigidBody::IsModeling() const
{
    return mData->state!=STATE_NOMODEL;
}


inline bool RigidBody::IsSleeping() const
{
    return mData->state==STATE_SLEEPING;
}


inline const UMath::Vector3& RigidBody::GetWorldMomentScale() const
{
    return reinterpret_cast<const UMath::Vector3&>(mSpecs->WORLD_MOMENT_SCALE());
}


inline const UMath::Vector3& RigidBody::GetGroundMomentScale() const
{
    return reinterpret_cast<const UMath::Vector3&>(mSpecs->GROUND_MOMENT_SCALE());
}


inline bool RigidBody::HasHadCollision() const
{
    return static_cast<bool>((mData->status&12u));
}


inline bool RigidBody::HasHadWorldCollision() const
{
    return static_cast<bool>(mData->status&4u);
}


inline bool RigidBody::HasHadObjectCollision() const
{
    return static_cast<bool>(mData->status&8u);
}


inline bool RigidBody::IsAttachedToWorld() const
{
    return static_cast<bool>(mData->status&2u);
}


inline bool RigidBody::IsAnchored() const
{
    return static_cast<bool>(mData->status&128u);
}


inline void RigidBody::SetAnchored(bool anchored)
{
    if(anchored) mData->status|=128u; else mData->status&=static_cast<unsigned short>(~128u);
}


inline const UMath::Vector3& RigidBody::GetInertiaTensor() const
{
    return mData->inertiaTensor;
}


inline bool RigidBody::IsInGroundContact() const
{
    return static_cast<bool>(mData->leversInContact);
}


inline unsigned int RigidBody::GetNumContactPoints() const
{
    return mData->leversInContact;
}


inline void RigidBody::SetForce(const UMath::Vector3& force)
{
    mData->force=force;
}


inline const UMath::Vector3& RigidBody::GetForce() const
{
    return mData->force;
}


inline const UMath::Vector3& RigidBody::GetTorque() const
{
    return mData->torque;
}


inline void RigidBody::SetTorque(const UMath::Vector3& torque)
{
    mData->torque=torque;
}


inline const UMath::Vector3& RigidBody::GetRightVector() const
{
    return reinterpret_cast<const UMath::Vector3&>(mData->bodyMatrix.v0);
}


inline const UMath::Vector3& RigidBody::GetUpVector() const
{
    return reinterpret_cast<const UMath::Vector3&>(mData->bodyMatrix.v1);
}


inline const UMath::Vector3& RigidBody::GetForwardVector() const
{
    return reinterpret_cast<const UMath::Vector3&>(mData->bodyMatrix.v2);
}


inline const UMath::Matrix4& RigidBody::GetMatrix4() const
{
    return mData->bodyMatrix;
}


inline const UMath::Matrix4& RigidBody::GetRotation() const
{
    return mData->bodyMatrix;
}


inline void RigidBody::SetRotation(const UMath::Matrix4& mat)
{
    UMath::Vector4 q;
    UMath::Matrix4ToQuaternion(mat,q);
    SetOrientation(q);
    mData->bodyMatrix=mat;
}


inline const UMath::Vector3& RigidBody::GetPrincipalInertia() const
{
    return mData->inertiaTensor;
}


inline int RigidBody::GetIndex() const
{
    return mData->index;
}


inline float RigidBody::GetRadius() const
{
    return mData->radius;
}


inline float RigidBody::GetMass() const
{
    return mData->mass;
}


inline float RigidBody::GetOOMass() const
{
    return mData->oom;
}


inline const UMath::Vector3& RigidBody::GetPosition() const
{
    return mData->position;
}


inline const UMath::Vector3& RigidBody::GetLinearVelocity() const
{
    return mData->linearVel;
}


inline const UMath::Vector3& RigidBody::GetAngularVelocity() const
{
    return mData->angularVel;
}


inline float RigidBody::GetSpeed() const
{
    const UMath::Vector3& v=mData->linearVel;
    const float z=v.z;
    const float y=v.y;
    const float& x=v.x;
    return rsqrt(static_cast<const float&>((x*x+y*y)+z*z));
}


inline float RigidBody::GetSpeedXZ() const
{
    const UMath::Vector3& v=mData->linearVel;
    const float z=v.z;
    const float& x=v.x;
    return rsqrt(static_cast<const float&>(x*x+z*z));
}


inline void RigidBody::GetRightVector(UMath::Vector3& vec) const
{
    vec=reinterpret_cast<const UMath::Vector3&>(mData->bodyMatrix.v0);
}


inline void RigidBody::GetUpVector(UMath::Vector3& vec) const
{
    vec=reinterpret_cast<const UMath::Vector3&>(mData->bodyMatrix.v1);
}


inline void RigidBody::GetForwardVector(UMath::Vector3& vec) const
{
    vec=reinterpret_cast<const UMath::Vector3&>(mData->bodyMatrix.v2);
}


inline void RigidBody::GetMatrix4(UMath::Matrix4& mat) const
{
    mat=mData->bodyMatrix;
}


inline void RigidBody::ModifyXPos(float offset)
{
    mData->position.x=offset+mData->position.x;
}


inline void RigidBody::ModifyYPos(float offset)
{
    mData->position.y=offset+mData->position.y;
}


inline void RigidBody::ModifyZPos(float offset)
{
    mData->position.z=offset+mData->position.z;
}


inline const UMath::Vector4& RigidBody::GetOrientation() const
{
    return mData->orientation;
}


inline void RigidBody::Volatile::SetStatus(unsigned int flags)
{
    status|=static_cast<unsigned short>(flags);
}


inline void RigidBody::Volatile::RemoveStatus(unsigned int flags)
{
    status&=static_cast<unsigned short>(~flags);
}


inline bool RigidBody::Volatile::GetStatus(unsigned int flags) const
{
    return (status&flags)!=0;
}


inline bool RigidBody::IsAwake() const
{
    return mData->state==STATE_AWAKE;
}


inline float RigidBody::PrimList::GetRadius() const
{
    return mRadius;
}


inline unsigned int RigidBody::PrimList::Size() const
{
    return mSize;
}


inline void* IDynamicsEntity::_IHandle() { return reinterpret_cast<void*>(&IDynamicsEntity::_IHandle); }


inline IDynamicsEntity::IDynamicsEntity(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IDynamicsEntity::~IDynamicsEntity() {}


inline unsigned int RigidBody::Primitive::GetFlags() const { return mFlags; }


inline const UMath::Vector3& RigidBody::Primitive::GetDimension() const { return mDimension; }


inline const UMath::Vector3& RigidBody::Primitive::GetOffset() const { return mOffset; }


inline const UCrc32& RigidBody::Primitive::GetName() const { return mName; }


inline UCrc32 RigidBody::Mesh::GetName() const { return mName; }


inline void* RigidBody::Primitive::operator new(std::size_t size) noexcept { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }

// Native006B0B95..006B0BA9: the primitive has no authored destruction,
// and the original allocation macro frees its actual 76-byte object.
inline void RigidBody::Primitive::operator delete(void* memory,std::size_t size)
{
    if(memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0);
}


inline RigidBody::Primitive::Primitive(const UMath::Vector3& dim,const UMath::Vector3& offset,const SimSurface& material,Dynamics::Collision::Geometry::Shape shape,const UMath::Vector4& orient,unsigned int flags,const UCrc32& name)
    : mOrientation(orient),mDimension(dim),mShape(shape),mOffset(offset),mName(name),mPrevPosition(UMath::Vector3::kZero),mFlags(flags),mMaterial(material.GetConstCollection()) {}


inline Dynamics::Collision::Geometry::Shape RigidBody::Primitive::GetShape() const { return mShape; }

static_assert(sizeof(RigidBody::Primitive)==0x4C,"Native PC primitive size");

static_assert(sizeof(RigidBody::Mesh)==0x18,"Native PC mesh size");


inline void* RigidBody::Mesh::operator new(std::size_t size) noexcept { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }


inline void RigidBody::Mesh::operator delete(void* mem,std::size_t size) { if(mem)gFastMem.Free(mem,static_cast<unsigned int>(size),0); }


inline RigidBody::PrimList::PrimList() : mRadius(0.0f),mSize(0) {}


inline RigidBody::MeshList::MeshList() : mSize(0),mVertCount(0) {}


inline RigidBody::MeshList::~MeshList() {}


inline RigidBody::PrimList::~PrimList() {}

// Original complete108-byte derived class; private authored lifecycle at
// original RigidBody.h lines639/642, distinct from implicit SAP cleanup.
class RBGrid : public SAP::Grid<RigidBody>
{
public:
    static RBGrid* Add(unsigned int,RigidBody&,const UMath::Vector3&,float);
    static void Remove(RBGrid*);
private:
    RBGrid(RigidBody& owner,const UMath::Vector3& position,float radius)
        :SAP::Grid<RigidBody>(owner,position,radius) {}
    ~RBGrid() {}
};

inline unsigned int RigidBody::GetCount() { return mCount; }

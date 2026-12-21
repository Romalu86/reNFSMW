#pragma once
#include "../Behavior.h"
#include "../../Sim/SimTypes.h"
#include "../../Main/ScratchPtr.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/ISimpleBody.h"
#include "../../Debug/Debugable.h"
#include "../../../bware/inc/bList.hpp"
#include "../../../libs/support/utility/UVector.h"
struct RBSimpleParams;
// Original named members and inheritance; aggregate historical base/ScratchPtr ABI is partial.
class SimpleRigidBody : public Behavior,public IRigidBody,public ISimpleBody,public bTNode<SimpleRigidBody>,public Debugable {
    // Analysis compatibility access for the original owning list. This does not
    // claim original friend text or change protected destructor/ABI/body credit.
    friend class bTList<SimpleRigidBody>;
public:
    struct Volatile {
        
        UMath::Vector4 orientation;
        UMath::Vector3 position;
        unsigned char unused,index;
        unsigned short flags;
        UMath::Vector3 linearVel;
        float radius;
        UMath::Vector3 angularVel;
        float mass;
    };
    static Behavior* Construct(const BehaviorParams&);
    static IRigidBody* Get(unsigned int);
    static unsigned int GetCount();
    static unsigned int AssignSlot();
    static void Update(float,void*);
    void ChangeTimer(int);
    void SetCanHitTrigger(bool);
    void SetFlags(unsigned int);
    void ClearFlags(unsigned int);
    bool CheckAllFlags(unsigned int) const;
    bool CheckAnyFlags(unsigned int) const;
    ISimable* GetOwner() const ;
    void RecalcOrientMat(UMath::Matrix4&) const;
    float GetScalarVelocity() const;
    void OnTaskSimulate(float) ;
    void Reset() ;
    void ModifyFlags(unsigned int,unsigned int) ;
    bool CanCollideWithSRB() const ;
    bool CanCollideWithRB() const ;
    bool CanHitTrigger() const ;
    const SimCollisionMap* GetCollisionMap() const ;
    SimCollisionMap* GetCollisionMap() ;
    virtual void OnDebugDraw();
    bool IsSimple() const ;
    SimableType GetSimableType() const ;
    int GetIndex() const ;
    float GetRadius() const ;
    float GetMass() const ;
    float GetOOMass() const ;
    const UMath::Vector3& GetPosition() const ;
    const UMath::Vector3& GetLinearVelocity() const ;
    const UMath::Vector3& GetAngularVelocity() const ;
    float GetSpeed() const ;
    float GetSpeedXZ() const ;
    void GetForwardVector(UMath::Vector3&) const ;
    void GetRightVector(UMath::Vector3&) const ;
    void GetUpVector(UMath::Vector3&) const ;
    unsigned int GetTriggerFlags() const ;
    const WCollider* GetWCollider() const ;
    void SetPosition(const UMath::Vector3&) ;
    void SetLinearVelocity(const UMath::Vector3&) ;
    void SetAngularVelocity(const UMath::Vector3&) ;
    void SetRadius(float) ;
    void SetMass(float) ;
    void SetOrientation(const UMath::Vector4&) ;
    void SetOrientation(const UMath::Matrix4&) ;
    void ModifyXPos(float) ;
    void ModifyYPos(float) ;
    void ModifyZPos(float) ;
    void Resolve(const UMath::Vector3&,const UMath::Vector3&) ;
    void ResolveForce(const UMath::Vector3&) ;
    void ResolveForce(const UMath::Vector3&,const UMath::Vector3&) ;
    void ResolveTorque(const UMath::Vector3&) ;
    void ResolveTorque(const UMath::Vector3&,const UMath::Vector3&) ;
    void GetMatrix4(UMath::Matrix4&) const ;
    const UMath::Vector4& GetOrientation() const ;
    void GetDimension(UMath::Vector3&) const ;
    UMath::Vector3 GetDimension() const ;
    virtual bool HasHadCollision() const;
    void PlaceObject(const UMath::Matrix4&,const UMath::Vector3&) ;
    void Accelerate(const UMath::Vector3&,float) ;
    void GetPointVelocity(const UMath::Vector3&,UMath::Vector3&) const ;
    void ConvertLocalToWorld(UMath::Vector3&,bool) const ;
    void ConvertWorldToLocal(UMath::Vector3&,bool) const ;
    void Debug() ;
protected:
    void ApplyFriction();
    SimpleRigidBody(const BehaviorParams&,const RBSimpleParams&);
    ~SimpleRigidBody() ;
private:
    void DoIntegration(float);
    void DoRBCollisions(float);
    void DoSRBCollisions(SimpleRigidBody*);
    static SimCollisionMap mCollisionMap[96];
    static SimpleRigidBody* mMaps[96];
    static unsigned int mCount;
    ScratchPtr<Volatile> mData;
};
static_assert(sizeof(SimpleRigidBody::Volatile)==64,"PC named volatile payload");


inline void SimpleRigidBody::OnTaskSimulate(float step )
{

}


inline void SimpleRigidBody::Reset()
{

}


inline bool SimpleRigidBody::IsSimple() const
{
    return true;
}


inline SimableType SimpleRigidBody::GetSimableType() const
{
    return GetOwner()->GetSimableType();
}


inline const WCollider* SimpleRigidBody::GetWCollider() const
{
    return 0;
}


inline void SimpleRigidBody::ResolveTorque(const UMath::Vector3& force ,const UMath::Vector3& point )
{

}


inline bool SimpleRigidBody::HasHadCollision() const
{
    return false;
}


inline void SimpleRigidBody::Debug()
{

}


inline void SimpleRigidBody::ModifyFlags(unsigned int remove,unsigned int add)
{
    mData->flags&=static_cast<unsigned short>(~remove);
    mData->flags|=static_cast<unsigned short>(add);
}


inline bool SimpleRigidBody::CanCollideWithSRB() const
{
    return (mData->flags&1)==0;
}


inline bool SimpleRigidBody::CanCollideWithRB() const
{
    return (mData->flags&2)==0;
}


inline bool SimpleRigidBody::CanHitTrigger() const
{
    return (mData->flags&0x100)!=0;
}


inline const SimCollisionMap* SimpleRigidBody::GetCollisionMap() const
{
    return &mCollisionMap[mData->index];
}


inline SimCollisionMap* SimpleRigidBody::GetCollisionMap()
{
    return &mCollisionMap[mData->index];
}


inline int SimpleRigidBody::GetIndex() const
{
    return mData->index;
}


inline float SimpleRigidBody::GetRadius() const
{
    return mData->radius;
}


inline float SimpleRigidBody::GetMass() const
{
    return mData->mass;
}


inline float SimpleRigidBody::GetOOMass() const
{
    return 1.0f/mData->mass;
}


inline const UMath::Vector3& SimpleRigidBody::GetPosition() const
{
    return mData->position;
}


inline const UMath::Vector3& SimpleRigidBody::GetLinearVelocity() const
{
    return mData->linearVel;
}


inline const UMath::Vector3& SimpleRigidBody::GetAngularVelocity() const
{
    return mData->angularVel;
}


inline float SimpleRigidBody::GetSpeed() const
{
    const UMath::Vector3& v=GetLinearVelocity();
    const float z=v.z;
    const float y=v.y;
    const float& x=v.x;
    return rsqrt(static_cast<const float&>((x*x+y*y)+z*z));
}


inline float SimpleRigidBody::GetSpeedXZ() const
{
    const UMath::Vector3& v=GetLinearVelocity();
    const float z=v.z;
    const float& x=v.x;
    return rsqrt(static_cast<const float&>(x*x+z*z));
}


inline void SimpleRigidBody::SetPosition(const UMath::Vector3& value)
{
    mData->position=value;
}


inline void SimpleRigidBody::SetLinearVelocity(const UMath::Vector3& value)
{
    mData->linearVel=value;
}


inline void SimpleRigidBody::SetAngularVelocity(const UMath::Vector3& value)
{
    mData->angularVel=value;
}


inline void SimpleRigidBody::SetRadius(float value)
{
    mData->radius=value;
}


inline void SimpleRigidBody::SetMass(float value)
{
    mData->mass=value;
}


inline void SimpleRigidBody::ModifyXPos(float value)
{
    mData->position.x=value+mData->position.x;
}


inline void SimpleRigidBody::ModifyYPos(float value)
{
    mData->position.y=value+mData->position.y;
}


inline void SimpleRigidBody::ModifyZPos(float value)
{
    mData->position.z=value+mData->position.z;
}


inline const UMath::Vector4& SimpleRigidBody::GetOrientation() const
{
    return mData->orientation;
}


inline void SimpleRigidBody::GetDimension(UMath::Vector3& dimension) const
{
    const float radius=mData->radius;
    dimension.z=radius;dimension.y=radius;dimension.x=radius;
}


inline UMath::Vector3 SimpleRigidBody::GetDimension() const
{
    const float radius=mData->radius;
    UMath::Vector3 result;result.z=radius;result.y=radius;result.x=radius;
    return result;
}


inline void SimpleRigidBody::GetMatrix4(UMath::Matrix4& mat) const
{
    RecalcOrientMat(mat);
}


inline bool SimpleRigidBody::CheckAnyFlags(unsigned int flags) const
{
    return (mData->flags&flags)!=0;
}


inline unsigned int SimpleRigidBody::GetCount() { return mCount; }

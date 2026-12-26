#pragma once
#include "../../Identifiers/WorldFlags.hpp"
#include "../Behavior.h"
#include "../../Sim/SimTypes.h"
#include "../../Main/ScratchPtr.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/ISimpleBody.h"
#include "../../Debug/Debugable.h"
#include "../../../bware/inc/bList.hpp"
#include "../../../libs/support/utility/UVector.h"
struct RBSimpleParams;

class SimpleRigidBody : public Behavior,public IRigidBody,public ISimpleBody,public bTNode<SimpleRigidBody>,public Debugable {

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
    static Behavior* Construct(const BehaviorParams& params);
    static IRigidBody* Get(unsigned int index);
    static unsigned int GetCount();
    static unsigned int AssignSlot();
    static void Update(float timeStep,void* workspace);
    void ChangeTimer(int timerId);
    void SetCanHitTrigger(bool canHit);
    void SetFlags(unsigned int flagsToSet);
    void ClearFlags(unsigned int flagsToClear);
    bool CheckAllFlags(unsigned int flagsToCheck) const;
    bool CheckAnyFlags(unsigned int flagsToCheck) const;
    ISimable* GetOwner() const ;
    void RecalcOrientMat(UMath::Matrix4& resultMat4) const;
    float GetScalarVelocity() const;
    void OnTaskSimulate(float dT) ;
    void Reset() ;
    void ModifyFlags(unsigned int uRemove,unsigned int uAdd) ;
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
    void GetForwardVector(UMath::Vector3& vec) const ;
    void GetRightVector(UMath::Vector3& vec) const ;
    void GetUpVector(UMath::Vector3& vec) const ;
    unsigned int GetTriggerFlags() const ;
    const WCollider* GetWCollider() const ;
    void SetPosition(const UMath::Vector3& pos) ;
    void SetLinearVelocity(const UMath::Vector3& vel) ;
    void SetAngularVelocity(const UMath::Vector3& vel) ;
    void SetRadius(float radius) ;
    void SetMass(float mass) ;
    void SetOrientation(const UMath::Vector4& orientation) ;
    void SetOrientation(const UMath::Matrix4& orientMat) ;
    void ModifyXPos(float offset) ;
    void ModifyYPos(float offset) ;
    void ModifyZPos(float offset) ;
    void Resolve(const UMath::Vector3& force,const UMath::Vector3& torque) ;
    void ResolveForce(const UMath::Vector3& force) ;
    void ResolveForce(const UMath::Vector3& force,const UMath::Vector3& point) ;
    void ResolveTorque(const UMath::Vector3& torque) ;
    void ResolveTorque(const UMath::Vector3& f,const UMath::Vector3& p) ;
    void GetMatrix4(UMath::Matrix4& mat) const ;
    const UMath::Vector4& GetOrientation() const ;
    void GetDimension(UMath::Vector3& dim) const ;
    UMath::Vector3 GetDimension() const ;
    virtual bool HasHadCollision() const;
    void PlaceObject(const UMath::Matrix4& orientMat,const UMath::Vector3& initPos) ;
    void Accelerate(const UMath::Vector3& acceleration,float step) ;
    void GetPointVelocity(const UMath::Vector3& worldPt,UMath::Vector3& pv) const ;
    void ConvertLocalToWorld(UMath::Vector3& val,bool translate) const ;
    void ConvertWorldToLocal(UMath::Vector3& val,bool translate) const ;
    void Debug() ;
protected:
    void ApplyFriction();
    SimpleRigidBody(const BehaviorParams& bp,const RBSimpleParams& params);
    ~SimpleRigidBody() ;
private:
    void DoIntegration(float dT);
    void DoRBCollisions(float dT);
    void DoSRBCollisions(SimpleRigidBody* other);
    static SimCollisionMap mCollisionMap[96];
    static SimpleRigidBody* mMaps[96];
    static unsigned int mCount;
    ScratchPtr<Volatile> mData;
};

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

inline void SimpleRigidBody::ModifyFlags(unsigned int uRemove,unsigned int uAdd)
{
    mData->flags&=static_cast<unsigned short>(~uRemove);
    mData->flags|=static_cast<unsigned short>(uAdd);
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
    return (mData->flags&SIMPLE_BODY_CAN_HIT_TRIGGER)!=0;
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

inline void SimpleRigidBody::ModifyXPos(float offset)
{
    mData->position.x=offset+mData->position.x;
}

inline void SimpleRigidBody::ModifyYPos(float offset)
{
    mData->position.y=offset+mData->position.y;
}

inline void SimpleRigidBody::ModifyZPos(float offset)
{
    mData->position.z=offset+mData->position.z;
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

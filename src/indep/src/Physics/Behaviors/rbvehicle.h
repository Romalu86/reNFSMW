#pragma once
#include "../../Physics/behaviors/RigidBody.h"
#include "../../interfaces/simables/IRBVehicle.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../Sim/Simulation.h"
struct RBComplexParams;

class RBVehicle : public RigidBody,public IRBVehicle {
public:
    RBVehicle(const BehaviorParams& bp,const RBComplexParams& params);
    ~RBVehicle() ;
    static Behavior* Construct(const BehaviorParams& params);
    unsigned int GetTriggerFlags() const ;
    void PlaceObject(const UMath::Matrix4& orientMat,const UMath::Vector3& initPos) ;
    bool IsInGroundContact() const ;
    unsigned int GetNumContactPoints() const ;
    void SetCollisionMass(float mass) ;
    void SetCollisionCOG(const UMath::Vector3& cog) ;
    void SetPlayerReactions(const Attrib::Gen::collisionreactions& reactions) ;
    const Attrib::Gen::collisionreactions& GetPlayerReactions() const ;
    void EnableObjectCollisions(bool enable) ;
protected:
    void ModifyCollision(const RigidBody& other,const Dynamics::Collision::Plane& plane,Dynamics::Collision::Moment& myMoment) ;
    void ModifyCollision(const SimSurface& other,const Dynamics::Collision::Plane& plane,Dynamics::Collision::Moment& myMoment) ;
    bool ShouldSleep() const ;
    bool CanCollideWithWorld() const ;
    bool CanCollideWith(const RigidBody& other) const ;
    bool CanCollideWithGround() const ;
    void OnBeginFrame(float dT) ;
    void SetInvulnerability(eInvulnerablitiy state,float timeValue) ;
    eInvulnerablitiy GetInvulnerability() const ;
    bool DoPenetration(const RigidBody& other) ;
    void OnTaskSimulate(float dT) ;
    void OnBehaviorChange(const UCrc32& mechanic) ;
    IVehicle* GetVehicle() const;
private:
    const CollisionReactionRecord& ChooseReaction(const Dynamics::Collision::Plane& plane) const;
    IVehicle* mVehicle;
    ISuspension* mSuspension;
    BehaviorSpecsPtr<Attrib::Gen::rigidbodyspecs> mSpecs;
    float mDeadOnWheels;
    CollisionGeometry::Collection* mGeoms;
    unsigned int mFrame;
    UMath::Vector3 mCollisionCOG;
    float mCollisionMass;
    bool mObjectCollisionsEnabled;
    eInvulnerablitiy mInvulnerableState;
    float mInvulnerableTimer,mLastPenetration;
    Attrib::Gen::collisionreactions mPlayerReactions;
};

inline void RBVehicle::SetCollisionMass(float mass)
{
    mCollisionMass=mass;
}

inline void RBVehicle::SetCollisionCOG(const UMath::Vector3& cog)
{
    mCollisionCOG=cog;
}

inline const Attrib::Gen::collisionreactions& RBVehicle::GetPlayerReactions() const
{
    return mPlayerReactions;
}

inline void RBVehicle::EnableObjectCollisions(bool enable)
{
    mObjectCollisionsEnabled=enable;
}

inline void RBVehicle::SetInvulnerability(eInvulnerablitiy state,float time)
{
    mInvulnerableState=state;
    mInvulnerableTimer=time;
}

inline eInvulnerablitiy RBVehicle::GetInvulnerability() const
{
    return mInvulnerableState;
}

inline bool RBVehicle::DoPenetration(const RigidBody& other )
{
    if(mInvulnerableState!=INVULNERABLE_NONE) { mLastPenetration=Sim::GetTime(); return false; }
    return true;
}

inline void RBVehicle::SetPlayerReactions(const Attrib::Gen::collisionreactions& reactions)
{
    mPlayerReactions=reactions;
}

inline IVehicle* RBVehicle::GetVehicle() const
{
    return mVehicle;
}

inline void RBVehicle::PlaceObject(const UMath::Matrix4& orientMat,const UMath::Vector3& initPos)
{
    RigidBody::PlaceObject(orientMat,initPos);
    mDeadOnWheels=0.0f;
}

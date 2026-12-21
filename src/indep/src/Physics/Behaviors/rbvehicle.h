#pragma once
#include "../../Physics/behaviors/RigidBody.h"
#include "../../interfaces/simables/IRBVehicle.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../Sim/Simulation.h"
struct RBComplexParams;
// Original named members; complete inherited/base ABI remains partial.
class RBVehicle : public RigidBody,public IRBVehicle {
public:
    RBVehicle(const BehaviorParams&,const RBComplexParams&);
    ~RBVehicle() ;
    static Behavior* Construct(const BehaviorParams&);
    unsigned int GetTriggerFlags() const ;
    void PlaceObject(const UMath::Matrix4&,const UMath::Vector3&) ;
    bool IsInGroundContact() const ;
    unsigned int GetNumContactPoints() const ;
    void SetCollisionMass(float) ;
    void SetCollisionCOG(const UMath::Vector3&) ;
    void SetPlayerReactions(const Attrib::Gen::collisionreactions&) ;
    const Attrib::Gen::collisionreactions& GetPlayerReactions() const ;
    void EnableObjectCollisions(bool) ;
protected:
    void ModifyCollision(const RigidBody&,const Dynamics::Collision::Plane&,Dynamics::Collision::Moment&) ;
    void ModifyCollision(const SimSurface&,const Dynamics::Collision::Plane&,Dynamics::Collision::Moment&) ;
    bool ShouldSleep() const ;
    bool CanCollideWithWorld() const ;
    bool CanCollideWith(const RigidBody&) const ;
    bool CanCollideWithGround() const ;
    void OnBeginFrame(float) ;
    void SetInvulnerability(eInvulnerablitiy,float) ;
    eInvulnerablitiy GetInvulnerability() const ;
    bool DoPenetration(const RigidBody&) ;
    void OnTaskSimulate(float) ;
    void OnBehaviorChange(const UCrc32&) ;
    IVehicle* GetVehicle() const;
private:
    const CollisionReactionRecord& ChooseReaction(const Dynamics::Collision::Plane&) const;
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

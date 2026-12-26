#pragma once
#include "../VehicleBehaviors.h"
#include "../../interfaces/simables/IDamageable.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/IRenderable.h"
#include "../../Main/EventSequencer.h"
#include "../../world/Damagezones.h"
#include "../../generated/attribsys/classes/damagespecs.h"
#include "../../../libs/support/utility/UStandard.h"
struct DamageParams;

class DamageVehicle : public VehicleBehavior, public IDamageable,
    public Sim::Collision::IListener, public IDamageableVehicle,
    protected EventSequencer::IContext {
    friend class DamageHeli;
    friend class DamageRacer;
public:
    static Behavior* Construct(const BehaviorParams& params);
protected:
    DamageVehicle(const BehaviorParams& bp,const DamageParams& sp);
    ~DamageVehicle() ;
    void OnBehaviorChange(const UCrc32& mechanic) ;
    void OnTaskSimulate(float dT) ;
    void Reset() ;
    bool SetDynamicData(const EventSequencer::System* system,EventDynamicData* data) ;
    void OnCollision(const Sim::Collision::Info& collision) ;
    bool IsLightDamaged(VehicleFX::ID idx) const ;
    void DamageLight(VehicleFX::ID idx,bool b) ;
    float GetHealth() const ;
    DamageZone::Info GetZoneDamage() const ;
    void SetInShock(float scale) ;
    void SetShockForce(float f) ;
    float InShock() const ;
    void ResetDamage() ;
    bool IsDestroyed() const ;
    void Destroy() ;
    virtual void OnImpact(const UMath::Vector3& arm,const UMath::Vector3& normal,float force,float closingSpeed,const SimSurface& mysurface,ISimable* iother);
    virtual bool CanDamageVisuals() const;
private:
    void ResetParts();

    const DamageScaleRecord& PcDamageScale(DamageZone::ID zone) const;
    float mShockTimer;
    int fTempInvincibilityTimer;
    BehaviorSpecsPtr<Attrib::Gen::damagespecs> mSpecs;
    float mOffScreenTimer,mDamageTotal;
    ICollisionBody* mIRBComplex;
    IRigidBody* mRB;
    IRenderable* mRenderable;
    DamageZone::Info mZoneDamage;
    UMath::Vector3 mLastImpactSpeed;
    UTL::Std::list<UCrc32,_type_list> mBrokenParts;
    unsigned int mLightDamage;
};

inline bool DamageVehicle::IsLightDamaged(VehicleFX::ID idx) const
{
    if(IsDestroyed()) return true;
    return (mLightDamage&static_cast<unsigned int>(idx))!=0;
}

inline DamageZone::Info DamageVehicle::GetZoneDamage() const
{
    return mZoneDamage;
}

inline bool DamageVehicle::CanDamageVisuals() const
{
    return true;
}

inline void DamageVehicle::DamageLight(VehicleFX::ID idx,bool damaged)
{
    if(CanDamageVisuals()) {
        if(damaged) mLightDamage|=static_cast<unsigned int>(idx);
        else mLightDamage&=~static_cast<unsigned int>(idx);
    }
}

#include "../../../bware/inc/bMath.hpp"
inline float DamageVehicle::GetHealth() const
{
    return bMath::Maximum(0.0f,bMath::Minimum(1.0f-mDamageTotal,1.0f));
}

inline float DamageVehicle::InShock() const
{
    return mShockTimer;
}

inline bool DamageVehicle::IsDestroyed() const
{
    return mDamageTotal>=1.0f;
}

#include "../../interfaces/simables/ISimable.h"
#include "../PhysicsObject.h"
#include "../../Sim/Simulation.h"

inline DamageVehicle::DamageVehicle(const BehaviorParams& bp,const DamageParams& dp )
    : VehicleBehavior(bp,2),IDamageable(bp.fowner),IDamageableVehicle(bp.fowner),
      EventSequencer::IContext(this),mShockTimer(0.0f),mSpecs(GetOwner(),0),
      mDamageTotal(0.0f),mZoneDamage(),mLastImpactSpeed(UMath::Vector3::kZero),
      mBrokenParts(),mLightDamage(0)
{
    GetOwner()->PcQueryInterface(&mIRBComplex);
    GetOwner()->PcQueryInterface(&mRB);
    GetOwner()->PcQueryInterface(&mRenderable);
    Sim::Collision::AddListener(this,GetOwner(),"DamageVehicle");
}

#include "../../interfaces/simables/ISpikeable.h"
#include "../../interfaces/simables/ISuspension.h"

class ISuspension;
class DamageRacer : public DamageVehicle, public ISpikeable {
public:
    static Behavior* Construct(const BehaviorParams& params);
    void OnTaskSimulate(float dT) ;
    void OnBehaviorChange(const UCrc32& mechanic) ;
    void ResetDamage() ;
    eTireDamage GetTireDamage(unsigned int wheelId) const ;
    void Puncture(unsigned int wheelId) ;
    unsigned int GetNumBlowouts() const ;
    bool IsLightDamaged(VehicleFX::ID idx) const ;
    DamageZone::Info GetZoneDamage() const ;
protected:
    DamageRacer(const BehaviorParams& bp,const DamageParams& dp);
    ~DamageRacer() ;
    bool CanDamageVisuals() const ;
private:
    ISuspension* mSuspension;
    float mBlowOutTimes[4];
    unsigned char mDamage[4];
};

inline DamageRacer::DamageRacer(const BehaviorParams& bp,const DamageParams& dp)
    : DamageVehicle(bp,dp),ISpikeable(bp.fowner)
{
    mSuspension=GetOwner()->PcQueryInterface<ISuspension>();
    for(unsigned int i=0;i<4;++i) mBlowOutTimes[i]=0.0f;
    for(unsigned int i=0;i<4;++i) mDamage[i]=0;
}

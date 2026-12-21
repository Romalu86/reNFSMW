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
// Original named bases/storage, including the native twelve-byte broken-parts
// list. The native factory allocates0xB8; target MSVC ABI remains unverified.
class DamageVehicle : public VehicleBehavior, public IDamageable,
    public Sim::Collision::IListener, public IDamageableVehicle,
    protected EventSequencer::IContext {
    friend class DamageHeli;
    friend class DamageRacer;
public:
    static Behavior* Construct(const BehaviorParams&);
protected:
    DamageVehicle(const BehaviorParams&,const DamageParams&);
    ~DamageVehicle() ;
    void OnBehaviorChange(const UCrc32&) ;
    void OnTaskSimulate(float) ;
    void Reset() ;
    bool SetDynamicData(const EventSequencer::System*,EventDynamicData*) ;
    void OnCollision(const Sim::Collision::Info&) ;
    bool IsLightDamaged(VehicleFX::ID) const ;
    void DamageLight(VehicleFX::ID,bool) ;
    float GetHealth() const ;
    DamageZone::Info GetZoneDamage() const ;
    void SetInShock(float) ;
    void SetShockForce(float) ;
    float InShock() const ;
    void ResetDamage() ;
    bool IsDestroyed() const ;
    void Destroy() ;
    virtual void OnImpact(const UMath::Vector3&,const UMath::Vector3&,float,float,const SimSurface&,ISimable*);
    virtual bool CanDamageVisuals() const;
private:
    void ResetParts();
    // Complete PC68CAB0 boundary; original name/const spelling is provisional.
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


inline bool DamageVehicle::IsLightDamaged(VehicleFX::ID id) const
{
    if(IsDestroyed()) return true;
    return (mLightDamage&static_cast<unsigned int>(id))!=0;
}


inline DamageZone::Info DamageVehicle::GetZoneDamage() const
{
    return mZoneDamage;
}


inline bool DamageVehicle::CanDamageVisuals() const
{
    return true;
}


inline void DamageVehicle::DamageLight(VehicleFX::ID id,bool damaged)
{
    if(CanDamageVisuals()) {
        if(damaged) mLightDamage|=static_cast<unsigned int>(id);
        else mLightDamage&=~static_cast<unsigned int>(id);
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
    static Behavior* Construct(const BehaviorParams&);
    void OnTaskSimulate(float) ;
    void OnBehaviorChange(const UCrc32&) ;
    void ResetDamage() ;
    eTireDamage GetTireDamage(unsigned int) const ;
    void Puncture(unsigned int) ;
    unsigned int GetNumBlowouts() const ;
    bool IsLightDamaged(VehicleFX::ID) const ;
    DamageZone::Info GetZoneDamage() const ;
protected:
    DamageRacer(const BehaviorParams&,const DamageParams&);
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

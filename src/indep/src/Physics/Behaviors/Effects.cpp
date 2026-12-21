#include "../Behavior.h"
#include "../PhysicsObject.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IAI.h"
#include "../../Sim/SimTypes.h"
#include "../../Sim/SimEffect.h"
#include "../../Sim/SimSurface.h"
#include "../../misc/mwattribusertypes.h"
// Original collision declarations in this proven source consumer.
// IListener is reused from the existing IAI.h consumer declaration.
namespace Sim { namespace Collision {
void AddListener(IListener*, HSIMABLE, const char*);
void AddListener(IListener*, const UTL::COM::IUnknown*, const char*);
void RemoveListener(IListener*, const UTL::COM::IUnknown*);
void RemoveListener(IListener*);
} }
namespace VehicleSystem { extern float ENABLE_ROLL_STOPS_THRESHOLD; }

class EffectLookup
{
public:
    EffectLookup() : mEffect(), mSourceKey(0), mDataKey(0), mSurfaceKey(0),
        mMinSpeed(0.0f), mMaxSpeed(0.0f) {}
    float GetMinSpeed() const { return mMinSpeed; }
    float GetMaxSpeed() const { return mMaxSpeed; }
    const Attrib::Collection* GetEffect() const { return mEffect.GetCollection(); }
    void Init(const SimSurface& surface, const Attrib::Instance& source, unsigned int dataKey);
private:
    const EffectLinkageRecord* Find(unsigned int surfaceKey, const Attrib::Attribute& list) const;
    Attrib::RefSpec mEffect;
    unsigned int mSourceKey;
    unsigned int mDataKey;
    unsigned int mSurfaceKey;
    float mMinSpeed;
    float mMaxSpeed;
};

const EffectLinkageRecord* EffectLookup::Find(unsigned int surfacekey, const Attrib::Attribute& list) const
{
    for (unsigned int index = 0; index < list.GetLength(); ++index)
    {
        const EffectLinkageRecord& record = list.Get<EffectLinkageRecord>(index);
        if (record.mSurface.mCollectionKey == surfacekey)
            return &record;
    }
    return 0;
}

void EffectLookup::Init(const SimSurface& surface, const Attrib::Instance& source,
    unsigned int dataKey)
{
    if (source.GetCollection() == mSourceKey && dataKey == mDataKey
        && surface.GetCollection() == mSurfaceKey)
        return;
    mSourceKey = source.GetCollection();
    mSurfaceKey = surface.GetCollection();
    mDataKey = dataKey;
    mEffect.Clean();
    mEffect = Attrib::RefSpec();
    mMinSpeed = 0.0f;
    mMaxSpeed = 0.0f;
    Attrib::Attribute list = source.Get(dataKey);
    if (!list.IsValid())
        return;
    SimSurface current(surface);
    const EffectLinkageRecord* record = Find(0xEEC2271Au, list);
    if (record)
    {
        mEffect = record->mEffect;
        mMinSpeed = record->mMinSpeed;
        mMaxSpeed = record->mMaxSpeed;
    }
    while (current.mCollection != SimSurface::kNull.mCollection)
    {
        record = Find(current.GetCollection(), list);
        if (record)
        {
            mEffect = record->mEffect;
            mMinSpeed = record->mMinSpeed;
            mMaxSpeed = record->mMaxSpeed;
            break;
        }
        current = current.GetParentSurface();
    }
}

// Original class and named members. Native allocation geometry is recorded in
// R25; modern compiled legacy COM/container ABI remains unverified.
class Effects : public Behavior, public Sim::Collision::IListener
{
public:
    virtual void OnTaskSimulate(float dT);
    virtual void Reset();
    virtual void OnBehaviorChange(const UCrc32& mechanic);
    virtual void OnCollision(const COLLISION_INFO& info);
protected:
    explicit Effects(const BehaviorParams& params);
    virtual ~Effects();
    bool DoHit(const SimSurface&, float, const UMath::Vector3&, const UMath::Vector3&,
        const UMath::Vector3&, unsigned int, HSIMABLE);
    bool DoScrape(const SimSurface&, const UMath::Vector3&, const UMath::Vector3&,
        const UMath::Vector3&, unsigned int, HSIMABLE);
    virtual void OnHitWorld(const SimSurface&, float, const UMath::Vector3&,
        const UMath::Vector3&, const UMath::Vector3&);
    virtual void OnScrapeWorld(const SimSurface&, const UMath::Vector3&,
        const UMath::Vector3&, const UMath::Vector3&);
    virtual void OnHitObject(const SimSurface&, float, const UMath::Vector3&,
        const UMath::Vector3&, const UMath::Vector3&, HSIMABLE);
    virtual void OnScrapeObject(const SimSurface&, const UMath::Vector3&,
        const UMath::Vector3&, const UMath::Vector3&, HSIMABLE);
    virtual void OnHitGround(const SimSurface&, float, const UMath::Vector3&,
        const UMath::Vector3&, const UMath::Vector3&);
    virtual void OnScrapeGround(const SimSurface&, const UMath::Vector3&,
        const UMath::Vector3&, const UMath::Vector3&);
    virtual void OnPause();
private:
    ICollisionBody* mIRBComplex;
    EffectLookup mHitEffects;
    EffectLookup mScrapeEffects;
    Sim::Effect mScrape;
    float mScrapeTimeOut;
};

Effects::Effects(const BehaviorParams& bp)
    : Behavior(bp, 0), mIRBComplex(0),
      mScrape(static_cast<ISimable*>(bp.fowner)->GetWorldID(),
          static_cast<ISimable*>(bp.fowner)->GetAttributes().mCollection),
      mScrapeTimeOut(0.0f)
{
    Sim::Collision::AddListener(this, GetOwner(), "Effects");
}
Effects::~Effects() { Sim::Collision::RemoveListener(this); }
void Effects::Reset() { mScrape.Stop(); }
void Effects::OnPause() { mScrape.Stop(); }
void Effects::OnTaskSimulate(float dT)
{
    if (!mScrape.IsPaused())
    {
        mScrapeTimeOut -= dT;
        if (mScrapeTimeOut < 0.0f)
            mScrape.Pause(true);
    }
}

void Effects::OnCollision(const COLLISION_INFO& info)
{
    if (IsPaused())
        return;
    if (info.type == Sim::Collision::Info::WORLD)
    {
        OnHitWorld(SimSurface(info.objBsurface), info.impulseA,
            info.position, info.closingVel, info.normal);
        OnScrapeWorld(SimSurface(info.objBsurface),
            info.position, info.slidingVel, info.normal);
    }
    if (info.type == Sim::Collision::Info::OBJECT)
    {
        UMath::Vector3 normal = info.normal;
        SimSurface surface(info.objBsurface);
        float impulse = info.impulseA;
        HSIMABLE other = info.objB;
        if (other == GetOwner()->GetInstanceHandle())
        {
            normal.x *= -1.0f;
            normal.y *= -1.0f;
            normal.z *= -1.0f;
            surface = SimSurface(info.objAsurface);
            impulse = info.impulseB;
            other = info.objA;
        }
        OnHitObject(surface, impulse, info.position, info.closingVel, normal, other);
        OnScrapeObject(surface, info.position, info.slidingVel, normal, other);
    }
    if (info.type == Sim::Collision::Info::GROUND)
    {
        OnHitGround(SimSurface(info.objBsurface), info.impulseA,
            info.position, info.closingVel, info.normal);
        OnScrapeGround(SimSurface(info.objBsurface),
            info.position, info.slidingVel, info.normal);
    }
}

void Effects::OnScrapeWorld(const SimSurface& othersurface, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal)
{
    DoScrape(othersurface, position, velocity, normal, 0x7100960Cu, 0);
}

void Effects::OnHitWorld(const SimSurface& othersurface, float impulse, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal)
{
    DoHit(othersurface, impulse, position, velocity, normal, 0xE3167336u, 0);
}

void Effects::OnScrapeObject(const SimSurface& othersurface, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal, HSIMABLE hother)
{
    DoScrape(othersurface, position, velocity, normal, 0xDACB1C11u, hother);
}

void Effects::OnHitObject(const SimSurface& othersurface, float impulse, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal, HSIMABLE hother)
{
    DoHit(othersurface, impulse, position, velocity, normal, 0x18915735u, hother);
}

void Effects::OnScrapeGround(const SimSurface& othersurface, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal)
{
    DoScrape(othersurface, position, velocity, normal, 0xDB823931u, 0);
}

void Effects::OnHitGround(const SimSurface& othersurface, float impulse, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal)
{
    DoHit(othersurface, impulse, position, velocity, normal, 0xD9C6CDFDu, 0);
}

class EffectsVehicle : public Effects
{
public:
    static Behavior* Construct(const BehaviorParams&);
    explicit EffectsVehicle(const BehaviorParams& params);
};
EffectsVehicle::EffectsVehicle(const BehaviorParams& params) : Effects(params) {}
class EffectsCar : public EffectsVehicle
{
public:
    typedef EffectsVehicle Base;
    static Behavior* Construct(const BehaviorParams&);
    explicit EffectsCar(const BehaviorParams&);
    virtual void OnBehaviorChange(const UCrc32&);
    virtual void OnHitGround(const SimSurface&, float, const UMath::Vector3&,
        const UMath::Vector3&, const UMath::Vector3&);
    virtual void OnScrapeGround(const SimSurface&, const UMath::Vector3&,
        const UMath::Vector3&, const UMath::Vector3&);
private:
    ISuspension* mSuspension;
};
class EffectsPlayer : public EffectsCar
{
public:
    typedef EffectsCar Base;
    static Behavior* Construct(const BehaviorParams&);
    explicit EffectsPlayer(const BehaviorParams& params);
};
EffectsPlayer::EffectsPlayer(const BehaviorParams& params) : EffectsCar(params) {}
class EffectsSmackable : public Effects
{
public:
    static Behavior* Construct(const BehaviorParams&);
    explicit EffectsSmackable(const BehaviorParams& params);
    virtual void OnCollision(const COLLISION_INFO&);
};
EffectsSmackable::EffectsSmackable(const BehaviorParams& params) : Effects(params) {}
class EffectsFragment : public Effects
{
public:
    static Behavior* Construct(const BehaviorParams&);
    explicit EffectsFragment(const BehaviorParams& params);
};
EffectsFragment::EffectsFragment(const BehaviorParams& params) : Effects(params) {}
static_assert(sizeof(Effects)==0xEC,"PC collision-effects object extent");
static_assert(sizeof(EffectsCar)==0xF0,"PC car collision-effects object extent");
static_assert(sizeof(EffectsSmackable)==0xEC,"PC smackable collision-effects object extent");

void EffectsCar::OnHitGround(const SimSurface& othersurface, float impulse,
    const UMath::Vector3& position, const UMath::Vector3& velocity,
    const UMath::Vector3& normal)
{
    if (mSuspension && mSuspension->GetNumWheelsOnGround() > 2)
    {
        IRigidBody* body = GetOwner()->GetRigidBody();
        UMath::Vector3 forward, up, dimensions;
        body->GetForwardVector(forward);
        body->GetUpVector(up);
        body->GetDimension(dimensions);
        if ((up.y * normal.y + up.x * normal.x) + up.z * normal.z
            > VehicleSystem::ENABLE_ROLL_STOPS_THRESHOLD)
        {
            UMath::Vector3 point = body->GetPosition();
            point.x = up.x * -dimensions.y + point.x;
            point.y = up.y * -dimensions.y + point.y;
            point.z = up.z * -dimensions.y + point.z;
            const float rear = dimensions.z * -0.75f;
            point.x = forward.x * rear + point.x;
            point.y = forward.y * rear + point.y;
            point.z = forward.z * rear + point.z;
            const float impact = -((velocity.y * normal.y + velocity.z * normal.z)
                + velocity.x * normal.x);
            DoHit(othersurface, impact, point, velocity, normal, 0x31047EBCu, 0);
            return;
        }
    }
    Effects::OnHitGround(othersurface, impulse, position, velocity, normal);
}

void EffectsCar::OnScrapeGround(const SimSurface& othersurface,
    const UMath::Vector3& position, const UMath::Vector3& velocity,
    const UMath::Vector3& normal)
{
    if (mSuspension && mSuspension->GetNumWheelsOnGround() > 2)
    {
        IRigidBody* body = GetOwner()->GetRigidBody();
        UMath::Vector3 forward, up, dimensions;
        body->GetForwardVector(forward);
        body->GetUpVector(up);
        body->GetDimension(dimensions);
        if ((up.y * normal.y + up.z * normal.z) + up.x * normal.x
            > VehicleSystem::ENABLE_ROLL_STOPS_THRESHOLD)
        {
            UMath::Vector3 point = body->GetPosition();
            point.x = up.x * -dimensions.y + point.x;
            point.y = up.y * -dimensions.y + point.y;
            point.z = up.z * -dimensions.y + point.z;
            const float rear = dimensions.z * -0.75f;
            point.x = forward.x * rear + point.x;
            point.y = forward.y * rear + point.y;
            point.z = forward.z * rear + point.z;
            DoScrape(othersurface, point, velocity, normal, 0xFC03AD6Au, 0);
            return;
        }
    }
    Effects::OnScrapeGround(othersurface, position, velocity, normal);
}

EffectsCar::EffectsCar(const BehaviorParams& params) : EffectsVehicle(params)
{
    GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
}

#include <new>

Behavior* EffectsVehicle::Construct(const BehaviorParams& params)
{
    return new EffectsVehicle(params);
}

Behavior* EffectsCar::Construct(const BehaviorParams& params)
{
    return new EffectsCar(params);
}

Behavior* EffectsPlayer::Construct(const BehaviorParams& params)
{
    return new EffectsPlayer(params);
}

Behavior* EffectsSmackable::Construct(const BehaviorParams& params)
{
    return new EffectsSmackable(params);
}

Behavior* EffectsFragment::Construct(const BehaviorParams& params)
{
    return new EffectsFragment(params);
}

// Collision effect selection and execution. All interfaces retain their typed
// COM query and virtual-call contracts.
extern "C" float rsqrt(float);
#include "../../../bware/inc/bMath.hpp"

void Effects::OnBehaviorChange(const UCrc32& mechanic)
{
    if (mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
        mIRBComplex=GetOwner()->PcQueryInterface<ICollisionBody>();
}

void EffectsCar::OnBehaviorChange(const UCrc32& mechanic)
{
    if (mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
        mSuspension=GetOwner()->PcQueryInterface<ISuspension>();
    Effects::OnBehaviorChange(mechanic);
}

bool Effects::DoScrape(const SimSurface& surface,const UMath::Vector3& position,
    const UMath::Vector3& velocity,const UMath::Vector3& normal,
    unsigned int key,HSIMABLE actee)
{
    const float speedSquared=(velocity.x*velocity.x+velocity.y*velocity.y)+velocity.z*velocity.z;
    if (!(rsqrt(speedSquared)>1.0f)) return false;
    const float speed=rsqrt((velocity.y*velocity.y+velocity.z*velocity.z)+velocity.x*velocity.x);
    mScrapeEffects.Init(surface,GetOwner()->GetAttributes(),key);
    const Attrib::Collection* effect=mScrapeEffects.GetEffect();
    const float minimum=mScrapeEffects.GetMinSpeed();
    const float maximum=mScrapeEffects.GetMaxSpeed();
    if (effect && !(speed<minimum) && !(maximum<=minimum)) {
        const float strength=PcClampScalarUpperFirst((speed-minimum)/(maximum-minimum),0.1f,1.0f);
        const UMath::Vector3 magnitude={normal.x*strength,normal.y*strength,normal.z*strength};
        unsigned int acteeWorldID=0;
        if (actee) {
            ISimable* other=ISimable::FindInstance(actee);
            if (other) acteeWorldID=other->GetWorldID();
        }
        mScrape.Set(effect,position,magnitude,surface.mCollection,acteeWorldID!=0,0);
        mScrape.Pause(false);
        mScrapeTimeOut=0.2f;
        return true;
    }
    mScrape.Pause(true);
    return false;
}

bool Effects::DoHit(const SimSurface& surface,float force,const UMath::Vector3& position,
    const UMath::Vector3& velocity,const UMath::Vector3& normal,
    unsigned int key,HSIMABLE actee)
{
    const float speedSquared=(velocity.x*velocity.x+velocity.y*velocity.y)+velocity.z*velocity.z;
    if (!(speedSquared>1.0f)) return false;
    mHitEffects.Init(surface,GetOwner()->GetAttributes(),key);
    const Attrib::Collection* effect=mHitEffects.GetEffect();
    if (!effect) return false;
    const float strength=PcClampedRangeFraction(force,mHitEffects.GetMinSpeed(),mHitEffects.GetMaxSpeed());
    if (strength<=0.0f) return false;
    unsigned int acteeWorldID=0;
    if (actee) {
        ISimable* other=ISimable::FindInstance(actee);
        if (other) acteeWorldID=other->GetWorldID();
    }
    const UMath::Vector3 magnitude={normal.x*strength,normal.y*strength,normal.z*strength};
    const Attrib::Collection* participant=GetOwner()->GetAttributes().GetConstCollection();
    const unsigned int worldID=GetOwner()->GetWorldID();
    Sim::Effect::Fire(effect,position,magnitude,worldID,participant,surface.mCollection,acteeWorldID);
    return true;
}

void EffectsSmackable::OnCollision(const COLLISION_INFO& info)
{
    bool played=false;
    const HSIMABLE owner=GetOwner()->GetInstanceHandle();
    if (info.objADetached && info.objA==owner) {
        SimSurface surface(info.objBsurface);
        const float speed=rsqrt((info.closingVel.x*info.closingVel.x+
            info.closingVel.y*info.closingVel.y)+info.closingVel.z*info.closingVel.z);
        played=DoHit(surface,speed,info.position,info.closingVel,info.normal,0xD177BDAAu,info.objB);
    }
    else if (info.objBDetached && info.objB==owner) {
        SimSurface surface(info.objAsurface);
        played=DoHit(surface,PcMagnitudeUMathVector3(info.closingVel),info.position,
            info.closingVel,info.normal,0xD177BDAAu,info.objA);
    }
    if (!played) Effects::OnCollision(info);
}

Behavior::Prototype __EffectsVehicle(UCrc32("EffectsVehicle"),&EffectsVehicle::Construct);
Behavior::Prototype __EffectsCar(UCrc32("EffectsCar"),&EffectsCar::Construct);
Behavior::Prototype __EffectsPlayer(UCrc32("EffectsPlayer"),&EffectsPlayer::Construct);
Behavior::Prototype __EffectsSmackable(UCrc32("EffectsSmackable"),&EffectsSmackable::Construct);
Behavior::Prototype __EffectsFragment(UCrc32("EffectsFragment"),&EffectsFragment::Construct);

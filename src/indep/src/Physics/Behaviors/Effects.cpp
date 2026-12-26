#include "../../Identifiers/Attributes.hpp"
#include "../../Identifiers/Gameplay.hpp"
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

namespace Sim { namespace Collision {
void AddListener(IListener* listener, HSIMABLE object, const char* debugName);
void AddListener(IListener* listener, const UTL::COM::IUnknown* object, const char* debugName);
void RemoveListener(IListener* listener, const UTL::COM::IUnknown* object);
void RemoveListener(IListener* listener);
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
    const EffectLinkageRecord* record = Find(ATTR_COLLECTION_DEFAULT_COLLECTION, list);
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

class Effects : public Behavior, public Sim::Collision::IListener
{
public:
    virtual void OnTaskSimulate(float dT);
    virtual void Reset();
    virtual void OnBehaviorChange(const UCrc32& mechanic);
    virtual void OnCollision(const COLLISION_INFO& cinfo);
protected:
    explicit Effects(const BehaviorParams& params);
    virtual ~Effects();
    bool DoHit(const SimSurface& othersurface, float impact, const UMath::Vector3& position, const UMath::Vector3& velocity,
        const UMath::Vector3& normal, unsigned int actionkey, HSIMABLE hother);
    bool DoScrape(const SimSurface& othersurface, const UMath::Vector3& position, const UMath::Vector3& velocity,
        const UMath::Vector3& normal, unsigned int actionkey, HSIMABLE hother);
    virtual void OnHitWorld(const SimSurface& othersurface, float impulse, const UMath::Vector3& position,
        const UMath::Vector3& velocity, const UMath::Vector3& normal);
    virtual void OnScrapeWorld(const SimSurface& othersurface, const UMath::Vector3& position,
        const UMath::Vector3& velocity, const UMath::Vector3& normal);
    virtual void OnHitObject(const SimSurface& othersurface, float impulse, const UMath::Vector3& position,
        const UMath::Vector3& velocity, const UMath::Vector3& normal, HSIMABLE hother);
    virtual void OnScrapeObject(const SimSurface& othersurface, const UMath::Vector3& position,
        const UMath::Vector3& velocity, const UMath::Vector3& normal, HSIMABLE hother);
    virtual void OnHitGround(const SimSurface& othersurface, float impulse, const UMath::Vector3& position,
        const UMath::Vector3& velocity, const UMath::Vector3& normal);
    virtual void OnScrapeGround(const SimSurface& othersurface, const UMath::Vector3& position,
        const UMath::Vector3& velocity, const UMath::Vector3& normal);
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

void Effects::OnCollision(const COLLISION_INFO& cinfo)
{
    if (IsPaused())
        return;
    if (cinfo.type == Sim::Collision::Info::WORLD)
    {
        OnHitWorld(SimSurface(cinfo.objBsurface), cinfo.impulseA,
            cinfo.position, cinfo.closingVel, cinfo.normal);
        OnScrapeWorld(SimSurface(cinfo.objBsurface),
            cinfo.position, cinfo.slidingVel, cinfo.normal);
    }
    if (cinfo.type == Sim::Collision::Info::OBJECT)
    {
        UMath::Vector3 normal = cinfo.normal;
        SimSurface surface(cinfo.objBsurface);
        float impulse = cinfo.impulseA;
        HSIMABLE other = cinfo.objB;
        if (other == GetOwner()->GetInstanceHandle())
        {
            normal.x *= -1.0f;
            normal.y *= -1.0f;
            normal.z *= -1.0f;
            surface = SimSurface(cinfo.objAsurface);
            impulse = cinfo.impulseB;
            other = cinfo.objA;
        }
        OnHitObject(surface, impulse, cinfo.position, cinfo.closingVel, normal, other);
        OnScrapeObject(surface, cinfo.position, cinfo.slidingVel, normal, other);
    }
    if (cinfo.type == Sim::Collision::Info::GROUND)
    {
        OnHitGround(SimSurface(cinfo.objBsurface), cinfo.impulseA,
            cinfo.position, cinfo.closingVel, cinfo.normal);
        OnScrapeGround(SimSurface(cinfo.objBsurface),
            cinfo.position, cinfo.slidingVel, cinfo.normal);
    }
}

void Effects::OnScrapeWorld(const SimSurface& othersurface, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal)
{
    DoScrape(othersurface, position, velocity, normal, COLLISION_EFFECT_KEY_ON_SCRAPE_WORLD, 0);
}

void Effects::OnHitWorld(const SimSurface& othersurface, float impulse, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal)
{
    DoHit(othersurface, impulse, position, velocity, normal, COLLISION_EFFECT_KEY_ON_HIT_WORLD, 0);
}

void Effects::OnScrapeObject(const SimSurface& othersurface, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal, HSIMABLE hother)
{
    DoScrape(othersurface, position, velocity, normal, COLLISION_EFFECT_KEY_ON_SCRAPE_OBJECT, hother);
}

void Effects::OnHitObject(const SimSurface& othersurface, float impulse, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal, HSIMABLE hother)
{
    DoHit(othersurface, impulse, position, velocity, normal, COLLISION_EFFECT_KEY_ON_HIT_OBJECT, hother);
}

void Effects::OnScrapeGround(const SimSurface& othersurface, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal)
{
    DoScrape(othersurface, position, velocity, normal, COLLISION_EFFECT_KEY_ON_SCRAPE_GROUND, 0);
}

void Effects::OnHitGround(const SimSurface& othersurface, float impulse, const UMath::Vector3& position, const UMath::Vector3& velocity, const UMath::Vector3& normal)
{
    DoHit(othersurface, impulse, position, velocity, normal, COLLISION_EFFECT_KEY_ON_HIT_GROUND, 0);
}

class EffectsVehicle : public Effects
{
public:
    static Behavior* Construct(const BehaviorParams& params);
    explicit EffectsVehicle(const BehaviorParams& params);
};
EffectsVehicle::EffectsVehicle(const BehaviorParams& params) : Effects(params) {}
class EffectsCar : public EffectsVehicle
{
public:
    typedef EffectsVehicle Base;
    static Behavior* Construct(const BehaviorParams& params);
    explicit EffectsCar(const BehaviorParams& bp);
    virtual void OnBehaviorChange(const UCrc32& mechanic);
    virtual void OnHitGround(const SimSurface& othersurface, float impulse, const UMath::Vector3& position,
        const UMath::Vector3& velocity, const UMath::Vector3& normal);
    virtual void OnScrapeGround(const SimSurface& othersurface, const UMath::Vector3& position,
        const UMath::Vector3& velocity, const UMath::Vector3& normal);
private:
    ISuspension* mSuspension;
};
class EffectsPlayer : public EffectsCar
{
public:
    typedef EffectsCar Base;
    static Behavior* Construct(const BehaviorParams& params);
    explicit EffectsPlayer(const BehaviorParams& params);
};
EffectsPlayer::EffectsPlayer(const BehaviorParams& params) : EffectsCar(params) {}
class EffectsSmackable : public Effects
{
public:
    static Behavior* Construct(const BehaviorParams& params);
    explicit EffectsSmackable(const BehaviorParams& params);
    virtual void OnCollision(const COLLISION_INFO& cinfo);
};
EffectsSmackable::EffectsSmackable(const BehaviorParams& params) : Effects(params) {}
class EffectsFragment : public Effects
{
public:
    static Behavior* Construct(const BehaviorParams& params);
    explicit EffectsFragment(const BehaviorParams& params);
};
EffectsFragment::EffectsFragment(const BehaviorParams& params) : Effects(params) {}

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
            DoHit(othersurface, impact, point, velocity, normal, COLLISION_EFFECT_KEY_ON_BOTTOM_OUT, 0);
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
            DoScrape(othersurface, point, velocity, normal, COLLISION_EFFECT_KEY_ON_BOTTOM_SCRAPE, 0);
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

extern "C" float rsqrt(float x);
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

bool Effects::DoScrape(const SimSurface& othersurface,const UMath::Vector3& position,
    const UMath::Vector3& velocity,const UMath::Vector3& normal,
    unsigned int actionkey,HSIMABLE hother)
{
    const float speedSquared=(velocity.x*velocity.x+velocity.y*velocity.y)+velocity.z*velocity.z;
    if (!(rsqrt(speedSquared)>1.0f)) return false;
    const float speed=rsqrt((velocity.y*velocity.y+velocity.z*velocity.z)+velocity.x*velocity.x);
    mScrapeEffects.Init(othersurface,GetOwner()->GetAttributes(),actionkey);
    const Attrib::Collection* effect=mScrapeEffects.GetEffect();
    const float minimum=mScrapeEffects.GetMinSpeed();
    const float maximum=mScrapeEffects.GetMaxSpeed();
    if (effect && !(speed<minimum) && !(maximum<=minimum)) {
        const float strength=PcClampScalarUpperFirst((speed-minimum)/(maximum-minimum),0.1f,1.0f);
        const UMath::Vector3 magnitude={normal.x*strength,normal.y*strength,normal.z*strength};
        unsigned int acteeWorldID=0;
        if (hother) {
            ISimable* other=ISimable::FindInstance(hother);
            if (other) acteeWorldID=other->GetWorldID();
        }
        mScrape.Set(effect,position,magnitude,othersurface.mCollection,acteeWorldID!=0,0);
        mScrape.Pause(false);
        mScrapeTimeOut=0.2f;
        return true;
    }
    mScrape.Pause(true);
    return false;
}

bool Effects::DoHit(const SimSurface& othersurface,float impact,const UMath::Vector3& position,
    const UMath::Vector3& velocity,const UMath::Vector3& normal,
    unsigned int actionkey,HSIMABLE hother)
{
    const float speedSquared=(velocity.x*velocity.x+velocity.y*velocity.y)+velocity.z*velocity.z;
    if (!(speedSquared>1.0f)) return false;
    mHitEffects.Init(othersurface,GetOwner()->GetAttributes(),actionkey);
    const Attrib::Collection* effect=mHitEffects.GetEffect();
    if (!effect) return false;
    const float strength=PcClampedRangeFraction(impact,mHitEffects.GetMinSpeed(),mHitEffects.GetMaxSpeed());
    if (strength<=0.0f) return false;
    unsigned int acteeWorldID=0;
    if (hother) {
        ISimable* other=ISimable::FindInstance(hother);
        if (other) acteeWorldID=other->GetWorldID();
    }
    const UMath::Vector3 magnitude={normal.x*strength,normal.y*strength,normal.z*strength};
    const Attrib::Collection* participant=GetOwner()->GetAttributes().GetConstCollection();
    const unsigned int worldID=GetOwner()->GetWorldID();
    Sim::Effect::Fire(effect,position,magnitude,worldID,participant,othersurface.mCollection,acteeWorldID);
    return true;
}

void EffectsSmackable::OnCollision(const COLLISION_INFO& cinfo)
{
    bool played=false;
    const HSIMABLE owner=GetOwner()->GetInstanceHandle();
    if (cinfo.objADetached && cinfo.objA==owner) {
        SimSurface surface(cinfo.objBsurface);
        const float speed=rsqrt((cinfo.closingVel.x*cinfo.closingVel.x+
            cinfo.closingVel.y*cinfo.closingVel.y)+cinfo.closingVel.z*cinfo.closingVel.z);
        played=DoHit(surface,speed,cinfo.position,cinfo.closingVel,cinfo.normal,COLLISION_EFFECT_KEY_ON_DETACHED,cinfo.objB);
    }
    else if (cinfo.objBDetached && cinfo.objB==owner) {
        SimSurface surface(cinfo.objAsurface);
        played=DoHit(surface,PcMagnitudeUMathVector3(cinfo.closingVel),cinfo.position,
            cinfo.closingVel,cinfo.normal,COLLISION_EFFECT_KEY_ON_DETACHED,cinfo.objA);
    }
    if (!played) Effects::OnCollision(cinfo);
}

Behavior::Prototype __EffectsVehicle(UCrc32("EffectsVehicle"),&EffectsVehicle::Construct);
Behavior::Prototype __EffectsCar(UCrc32("EffectsCar"),&EffectsCar::Construct);
Behavior::Prototype __EffectsPlayer(UCrc32("EffectsPlayer"),&EffectsPlayer::Construct);
Behavior::Prototype __EffectsSmackable(UCrc32("EffectsSmackable"),&EffectsSmackable::Construct);
Behavior::Prototype __EffectsFragment(UCrc32("EffectsFragment"),&EffectsFragment::Construct);

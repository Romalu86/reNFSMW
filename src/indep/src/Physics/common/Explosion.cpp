#include "../../Identifiers/WorldFlags.hpp"
#include "../../Identifiers/Attributes.hpp"
#include "../../Identifiers/Gameplay.hpp"
#include "../PhysicsObject.h"
#include "../VehicleBehaviors.h"
#include "../dynamics/collision.h"
#include "../../interfaces/simables/IExplosion.h"
#include "../../interfaces/simables/IExplodeable.h"
#include "../../interfaces/simables/ISimpleBody.h"
#include "../../interfaces/simables/IRenderable.h"
#include "../../interfaces/simmodels/IModel.h"
#include "../../Sim/Simulation.h"
#include "../../World/WWorldPos.h"

struct ExplosionParams : Sim::Param
{
    ExplosionParams(float expansionSpeed,float startRadius,float radius,const UMath::Vector3& position,HMODEL source,bool effectSource,bool damage,unsigned int targets)
        : Sim::Param(TypeName(),UCrc32(WORLD_ATTRIBUTE_KEY_BASE_PARAMETER),this),fPosition(position),fExpansionSpeed(expansionSpeed),fRadius(radius),fStartRadius(startRadius),fSource(source),fEffectSource(effectSource),fDamage(damage),fTargets(targets) {}
    static UCrc32 TypeName() { static UCrc32 type("ExplosionParams");return type; }
    const UMath::Vector3& fPosition;
    float fExpansionSpeed,fRadius,fStartRadius;
    HMODEL fSource;
    bool fEffectSource,fDamage;
    unsigned int fTargets;
};

class Explosion : public PhysicsObject, public IExplosion
{
public:
    static ISimable* Construct(Sim::Param params);
    HSIMABLE GetSource() const  { return reinterpret_cast<HSIMABLE>(mSource); }
    float GetExpansionSpeed() const  { return mExpansionSpeed; }
    float GetMaximumRadius() const  { return mExpansionRadius; }
    float GetRadius() const
    {
        const IRigidBody* body=GetRigidBody();
        return body ? body->GetRadius() : 0.0f;
    }
    const UMath::Vector3& GetOrigin() const  { return GetPosition(); }
    bool HasDamage() const  { return mDamages; }
    unsigned int GetTargets() const  { return mTargets; }
    void SetCausality(HCAUSE from,float time)  { mCausality=from; mCauseTime=time; }
    HCAUSE GetCausality() const  { return mCausality; }
    float GetCausalityTime() const  { return mCauseTime; }
    IModel* GetModel()  { return 0; }
    const IModel* GetModel() const  { return 0; }
    Explosion(const ExplosionParams& ep,Sim::Param param);

    void OnTaskSimulate(float dT) ;
    void OnBehaviorChange(const UCrc32& mechanic) ;
private:
    void TestCollisions(float dT);
    void OnCollide(IRigidBody* other,float dT,float radius,const Dynamics::Collision::Geometry& explosion_sphere);
    float mExpansionSpeed,mExpansionRadius;
    HMODEL mSource;
    ISimpleBody* mIRBSimple;
    bool mEffectSource;
    HCAUSE mCausality;
    float mCauseTime;
    bool mDamages;
    unsigned int mTargets;
};

PhysicsObject::PhysicsObject(const char* className,const char* collectionName,
                             SimableType type,HSIMABLE owner,unsigned int worldID)
    : Sim::Object(13),ISimable(this),IBody(this),IAttachable(this),
      mWPos(new WWorldPos(0.025f)),mObjType(type),mOwner(owner),
      mAttributes(Attrib::FindCollectionWithDefault(Attrib::StringToKey(className),
                  Attrib::StringToKey(collectionName)),0,0),
      mRigidBody(0),mEntity(0),mPlayer(0),mBodyService(0),
      mWorldID(reinterpret_cast<unsigned int>(GetInstanceHandle())|WORLD_ID_BIT_PHYSICS_OBJECT),
      mAttachments(new Sim::Attachments(this))
{
    if(worldID) mWorldID=worldID;
    mSimulateTask=AddTask(UCrc32("Physics"),1.0f,0.0f,static_cast<Sim::TaskMode>(0));
    Sim::Collision::AddParticipant(GetInstanceHandle());
}

Explosion::Explosion(const ExplosionParams& ep,Sim::Param param)
    : PhysicsObject("explosion","default",SIMABLE_EXPLOSION,0,0),IExplosion(this),
      mExpansionSpeed(ep.fExpansionSpeed),mExpansionRadius(ep.fRadius),mSource(ep.fSource),
      mIRBSimple(0),mEffectSource(ep.fEffectSource),mCausality(0),
      mCauseTime(0.0f),mDamages(ep.fDamage),mTargets(ep.fTargets)
{
    const float radius=ep.fStartRadius>0.01f?ep.fStartRadius:0.01f;
    const UCrc32 body("SimpleRigidBody");
    const UCrc32 mechanic(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32());
    const RBSimpleParams parameters(ep.fPosition,UMath::Vector3::kZero,UMath::Vector3::kZero,
                                    UMath::Matrix4::kIdentity,radius,1.0f);
    LoadBehavior(mechanic,body,parameters);
    if(mSource)
    {
        IModel* model=IModel::FindInstance(mSource);
        if(model)
        {
            mCausality=model->GetCausality();
            mCauseTime=model->GetCausalityTime();
        }
    }
}

void Explosion::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic==UCrc32(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()))
    {
        mIRBSimple=static_cast<ISimable*>(this)->PcQueryInterface<ISimpleBody>();
        if(mIRBSimple) mIRBSimple->ModifyFlags(0,SIMPLE_BODY_EXPLOSION_FLAGS);
    }
    PhysicsObject::OnBehaviorChange(mechanic);
}

void Explosion::OnCollide(IRigidBody* body,float dt,float radius,const Dynamics::Collision::Geometry& explosion_sphere)
{
    IExplodeable* target=body->PcQueryInterface<IExplodeable>();
    if(!target) return;
    const float reach=body->GetRadius()+radius;
    const UMath::Vector3& center=body->GetPosition();
    const UMath::Vector3& origin=explosion_sphere.GetPosition();
    const long double x=static_cast<long double>(center.x)-origin.x;
    const long double y=static_cast<long double>(center.y)-origin.y;
    const long double z=static_cast<long double>(center.z)-origin.z;
    if(!(static_cast<long double>(reach)*reach>x*x+y*y+z*z)) return;
    const UMath::Vector3 dimensions=body->GetDimension();
    UMath::Matrix4 orientation;
    body->GetMatrix4(orientation);
    using Dynamics::Collision::Geometry;
    Geometry box(orientation,body->GetPosition(),dimensions,Geometry::BOX,UMath::Vector3::kZero);
    if(Geometry::FindIntersection(&box,&explosion_sphere,&box))
        target->OnExplosion(box.GetCollisionNormal(),box.GetCollisionPoint(),dt,this);
}

void Explosion::TestCollisions(float dt)
{
    if(!mIRBSimple) return;
    const SimCollisionMap* map=static_cast<const ISimpleBody*>(mIRBSimple)->GetCollisionMap();
    if(!map || !map->CollisionWithAny()) return;
    IRigidBody* body=GetRigidBody();
    const float radius=body->GetRadius();
    const UMath::Vector3 size={radius,radius,radius};
    using Dynamics::Collision::Geometry;
    const Geometry sphere(UMath::Matrix4::kIdentity,body->GetPosition(),size,Geometry::SPHERE,UMath::Vector3::kZero);
    for(int i=0;i<160;++i)
    {
        if(!map->CollisionWithOrderedBody(i)) continue;
        IRigidBody* other=map->GetOrderedBody(i);
        if(!other) continue;
        if(!mEffectSource)
        {
            IRenderable* renderable=other->PcQueryInterface<IRenderable>();
            if(renderable && renderable->GetModelHandle()==mSource) continue;
        }
        OnCollide(other,dt,radius,sphere);
    }
}

void Explosion::OnTaskSimulate(float dt)
{
    IRigidBody* body=GetRigidBody();
    TestCollisions(dt);
    const long double radius=body->GetRadius()+static_cast<long double>(dt)*mExpansionSpeed;
    if(radius>mExpansionRadius) Kill();
    else body->SetRadius(static_cast<float>(radius));
}

void bBreak();

ISimable* Explosion::Construct(Sim::Param params)
{
    const UCrc32 type=ExplosionParams::TypeName();
    const Sim::Param* payload=0;
    if(params.GetName()==UCrc32(WORLD_ATTRIBUTE_KEY_BASE_PARAMETER))
    {
        if(params.GetType()==type) payload=&params;
        else bBreak();
    }
    const ExplosionParams ep=*static_cast<const ExplosionParams*>(payload->GetData());
    if(!Sim::CanSpawnSimpleRigidBody(ep.fPosition,true)) return 0;
    return new Explosion(ep,params);
}

ISimable::Prototype _Explosion(UCrc32("Explosion"),&Explosion::Construct);

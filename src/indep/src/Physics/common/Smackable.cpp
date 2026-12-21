#include "../PhysicsObject.h"
#include "../VehicleBehaviors.h"
#include "../../../tools/attribsys/runtime/attribhash.h"
#include "../behaviors/RigidBody.h"
#include "../../interfaces/simables/IDisposable.h"
#include "../../interfaces/simables/IRenderable.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simables/IExplodeable.h"
#include "../../interfaces/simables/IExplosion.h"
#include "../../world/Damagezones.h"
#include "../../interfaces/simables/ISimpleBody.h"
#include "../../Main/EventDynamicData.h"
#include "../../generated/attribsys/classes/smackable.h"
#include "../../world/WCollisionMgr.h"
#include "../../World/WWorldPos.h"
#include "../../Sim/Simulation.h"
#include "../../interfaces/simmodels/IModel.h"
#include "../../interfaces/simmodels/ISceneryModel.h"
#include "../../interfaces/simmodels/ITriggerableModel.h"
#include "../../Sim/SimActivity.h"
#include "../../physics/Smackable.h"
#include "../../interfaces/simmodels/IPlaceableScenery.h"

// Original CPP-local classes and storage, raw PS2 FDR23 013A74E8/013B3950.
// Native constructor/destructor and allocating callers establish the complete
// named PC members. Target-compiler layout remains guarded below.
class Smackable : public PhysicsObject, public IDisposable, public IRenderable,
    public Sim::Collision::IListener, public UTL::Collections::Listable<Smackable,160>,
    public IExplodeable, public EventSequencer::IContext
{
public:
    class Manager;
    static ISimable* Construct(Sim::Param params);
    static bool TrySimplify();
    static bool SimplifySort(const Smackable* lhs,const Smackable* rhs);
    Smackable(const UMath::Matrix4&,const Attrib::Gen::smackable&,
        const CollisionGeometry::Bounds*,bool,IModel*,bool,bool);
    virtual ~Smackable();
    static void* operator new(std::size_t) noexcept;
    static void operator delete(void*,std::size_t);
    bool Simplify();
    void OnCollision(const Sim::Collision::Info&) ;
    bool IsRequired() const ;
    virtual void HidePart(const UCrc32&);
    virtual void ShowPart(const UCrc32&);
    virtual bool IsPartVisible(const UCrc32&) const;
    bool InView() const ;
    bool IsRenderable() const ;
    float DistanceToView() const ;
    HMODEL GetModelHandle() const ;
    IModel* GetModel() ;
    const IModel* GetModel() const ;
    EventSequencer::IEngine* GetEventSequencer() ;
    bool SetDynamicData(const EventSequencer::System*,EventDynamicData*) ;
    bool OnExplosion(const UMath::Vector3&,const UMath::Vector3&,float,IExplosion*) ;
    bool OnTask(HSIMTASK,float) ;
    void OnTaskSimulate(float) ;
    void Kill() ;
    void OnBehaviorChange(const UCrc32&) ;
    void OnDetached(IAttachable*) ;
    bool Dropout();
    bool ProcessDropout(float);
    void ProcessDeath(float);
    void ProcessOffWorld(float);
    void Manage(float);
    bool ValidateWorld();
    bool ShouldDie();
    bool CanRetrigger() const;
private:
    void CalcSimplificationWeight();
    void DoImpactStimulus(unsigned int,float);
    void OnImpact(float,float,Sim::Collision::Info::CollisionType,ISimable*);
    Attrib::Gen::smackable mAttributes;
    float mSimplifyWeight,mAge,mLife,mDropTimer,mDropOutTimerMax,mOffWorldTimer,mAutoSimplify;
    bool mVirgin;
    IModel* mModel;
    const CollisionGeometry::Bounds* mGeometry;
    HSIMTASK mManageTask;
    bool mDroppingOut,mPersistant;
    ICollisionBody* mCollisionBody;
    ISimpleBody* mSimpleBody;
    UMath::Vector3 mLastImpactSpeed;
    BehaviorSpecsPtr<Attrib::Gen::rigidbodyspecs> mRBSpecs;
    UMath::Vector4 mLastCollisionPosition;
    static UCrc32 CYLINDER,TUBE,CONE,SPHERE;
    static float ManagementRate;
};

// Original nested manager013A74DC: Activity, Singleton and one task handle.
class Smackable::Manager : public Sim::Activity,
    public UTL::Collections::Singleton<Smackable::Manager>
{
public:
    explicit Manager(float rate);
    ~Manager() ;
protected:
    bool OnTask(HSIMTASK htask,float dT) ;
private:
    HSIMTASK mSortTask;
};
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Smackable::Manager)==0x4C,"Native Smackable manager allocation");
#endif

// Original named declarations from Articulation.cpp; zero implementation credit.
namespace Dynamics { namespace Articulation {
bool IsJoined(const IEntity*);
bool IsJoined(const IEntity*,const IEntity*);
} }
struct RBComplexParams;
class RBSmackable : public RigidBody
{
public:
    RBSmackable(const BehaviorParams&,const RBComplexParams&);
    static Behavior* Construct(const BehaviorParams& parms);
    virtual ~RBSmackable();
    void OnTaskSimulate(float) ;
protected:
    bool ShouldSleep() const ;
    bool CanCollideWith(const RigidBody&) const ;
    bool CanCollideWithGround() const ;
    bool CanCollideWithWorld() const ;
private:
    BehaviorSpecsPtr<Attrib::Gen::rigidbodyspecs> mSpecs;
    unsigned int mFrame;
};


static float GetDropTimer(const Attrib::Gen::smackable& attributes)
{
    const float result=attributes.DROPOUT(0);
    if(!(result<=0.0f) && !(attributes.DROPOUT(1)<=0.0f))return result;
    return 0.0f;
}


bool Smackable::SetDynamicData(const EventSequencer::System* system ,EventDynamicData* data)
{
    data->fPosition=mLastCollisionPosition;
    return true;
}


bool Smackable::InView() const { return mModel?mModel->InView():false; }


bool Smackable::IsRenderable() const { return (mModel!=0) ? true : false; }


float Smackable::DistanceToView() const { return mModel?mModel->DistanceToView():0.0f; }


bool Smackable::IsRequired() const { return false; }


void Smackable::HidePart(const UCrc32&) {}


void Smackable::ShowPart(const UCrc32&) {}


bool Smackable::IsPartVisible(const UCrc32&) const { return true; }


IModel* Smackable::GetModel() { return mModel; }


const IModel* Smackable::GetModel() const { return mModel; }


EventSequencer::IEngine* Smackable::GetEventSequencer() { return mModel?mModel->GetEventSequencer():0; }


HMODEL Smackable::GetModelHandle() const { return mModel?mModel->GetInstanceHandle():0; }


bool Smackable::Dropout()
{
    if(mCollisionBody && !(mDropOutTimerMax<=0.0f) && !mCollisionBody->IsAttachedToWorld())
    {
        mCollisionBody->DisableModeling();
        mCollisionBody->DisableTriggering();
        mDropTimer=mDropOutTimerMax;
        return true;
    }
    return false;
}


bool Smackable::ValidateWorld()
{
    const UMath::Vector3& point=GetPosition();
    WWorldPos& world=GetWPos();
    world.FindClosestFace(point,true);
    if(!world.OnValidFace())return false;
    IRigidBody* rb=GetRigidBody();
    const float height=world.HeightAtPoint(point);
    return static_cast<bool>(!((rb->GetRadius())+point.y<height));
}


bool Smackable::ShouldDie()
{
    if(!mDroppingOut && mCollisionBody)
    {
        if(mCollisionBody->IsSleeping() && !mCollisionBody->HasHadObjectCollision())return true;
        if(mCollisionBody && !mCollisionBody->IsModeling())return true;
    }
    return false;
}


bool Smackable::CanRetrigger() const
{ if (mCollisionBody && GetWPos().OnValidFace() && mCollisionBody->IsSleeping()) return true;
    return false; }


bool Smackable::ProcessDropout(float dT)
{
    if(mDropOutTimerMax>0.0f && mDropTimer>0.0f)
    {
        IRigidBody* rb=GetRigidBody();
        mDropTimer=static_cast<float>((mDropTimer)-dT);
        rb->ModifyYPos(static_cast<float>(-((dT)*mAttributes.DROPOUT(1))));
        if(mDropTimer<=0.0f){Kill();mDropTimer=0.0f;}
        return true;
    }
    return false;
}


void Smackable::ProcessOffWorld(float dT)
{
    if(!mAttributes.ALLOW_OFF_WORLD())
    {
        if(!ValidateWorld())
        {
            const float elapsed=(dT)+mOffWorldTimer;
            mOffWorldTimer=static_cast<float>(elapsed);
            if(!(elapsed<1.0f))
            {
                if(mModel && !mPersistant){mModel->ReleaseModel();mModel=0;}
                Kill();
            }
        }
        else mOffWorldTimer=0.0f;
    }
}


void Smackable::CalcSimplificationWeight()
{
    if(!mCollisionBody || mPersistant)mSimplifyWeight=-1.0f;
    const float dist=Sim::DistanceToCamera(GetPosition());
    const float radius=GetRigidBody()->GetRadius();
    const float baseweight=static_cast<float>(mAttributes.CAN_SIMPLIFY());
    const bool inView=InView();
    float weight=baseweight;
    if(!inView)weight+=weight;
    mSimplifyWeight=static_cast<float>((weight+dist)/radius);
}


void Smackable::OnTaskSimulate(float dT)
{
    const float age=(dT)+mAge;
    mAge=static_cast<float>(age);
    if(mCollisionBody && mAutoSimplify>0.0f && age>mAutoSimplify)Simplify();
    mDroppingOut=ProcessDropout(dT);
    IRigidBody* irb=GetRigidBody();
    if(mSimpleBody)
    {
        UMath::Vector3 gravity;
        gravity.x=0.0f;
        gravity.y=mRBSpecs->GRAVITY();
        gravity.z=0.0f;
        const float collisionMass=irb->GetMass();
        UMath::Vector3 c;
        c.x=static_cast<float>((gravity.x)*collisionMass);
        c.y=static_cast<float>((gravity.y)*collisionMass);
        c.z=static_cast<float>(collisionMass*gravity.z);
        irb->ResolveForce(c);
    }
}


void Smackable::Manage(float dT)
{ ProcessDeath(dT);ProcessOffWorld(dT);CalcSimplificationWeight(); }


#pragma optimize("y", off)
#pragma auto_inline(off)
bool Smackable::OnTask(HSIMTASK htask,float dT)
{
    if(htask==mManageTask){Manage(dT);return true;}
    return PhysicsObject::OnTask(htask,dT);
}
#pragma auto_inline(on)
#pragma optimize("", on)


void Smackable::OnDetached(IAttachable* pOther)
{
    if(UTL::COM::Comparator(mModel)(pOther))
    {
        mModel=0;
        if(!IsDirty())Kill();
    }
    PhysicsObject::OnDetached(pOther);
}


void Smackable::Kill()
{
    if(mManageTask){RemoveTask(mManageTask);mManageTask=0;}
    if(mModel && !mPersistant){mModel->ReleaseModel();mModel=0;}
    if(mCollisionBody){mCollisionBody->DisableModeling();mCollisionBody->DisableTriggering();}
    if(mSimpleBody)mSimpleBody->ModifyFlags(0x308u,0);
    PhysicsObject::Kill();
}


bool RBSmackable::ShouldSleep() const
{
    if(Dynamics::Articulation::IsJoined(static_cast<const Dynamics::IEntity*>(this)))return false;
    return RigidBody::ShouldSleep();
}


void RBSmackable::OnTaskSimulate(float dT)
{ RigidBody::OnTaskSimulate(dT);++mFrame; }


bool RBSmackable::CanCollideWith(const RigidBody& other) const
{
    if(Dynamics::Articulation::IsJoined(static_cast<const Dynamics::IEntity*>(this),static_cast<const Dynamics::IEntity*>(&other)))return false;
    return RigidBody::CanCollideWith(other);
}


bool RBSmackable::CanCollideWithGround() const
{
    if(IsAttachedToWorld())return false;
    return RigidBody::CanCollideWithGround();
}


bool RBSmackable::CanCollideWithWorld() const
{
    if(IsAttachedToWorld())return false;
    if(!HasHadCollision())
    {
        const UMath::Vector3& velocity=GetLinearVelocity();
        const float z=velocity.z;
        const float y=velocity.y;
        const float x=velocity.x;
        const float speed2=(x*x+y*y)+z*z;
        if(speed2<4.0f)
        {
            if(mFrame&3u)return false;
        }
        else if(speed2<225.0f)
        {
            if(mFrame&1u)return false;
        }
    }
    return RigidBody::CanCollideWithWorld();
}

extern "C" float rsqrt(float);


void Smackable::DoImpactStimulus(unsigned int systemid,float intensity)
{
    const float time=Sim::GetTime();
    EventSequencer::IEngine* iev=GetEventSequencer();
    if(!iev)return;
    EventSequencer::System* system=iev->FindSystem(systemid);
    if(!system)return;
    const float upper=intensity<1.0f?intensity:1.0f;
    const float clamped=0.0f>upper?0.0f:upper;
    const unsigned int currentCount=static_cast<unsigned int>(static_cast<long double>(clamped)*6.0f)+1u;
    for(unsigned int i=0;i<currentCount;++i)
        system->ProcessStimulus(DamageZone::GetImpactStimulus(i).GetValue(),time,this,EventSequencer::QUEUE_ALLOW);
}


void Smackable::OnImpact(float acceleration,float speed,Sim::Collision::Info::CollisionType type,ISimable* iother)
{
    Sim::GetTime();
    if(!GetEventSequencer())return;
    switch(type)
    {
    case Sim::Collision::Info::GROUND:
        DoImpactStimulus(0x2BF74E61u,static_cast<float>(static_cast<float>(speed)*0.100000001490116119384765625f));
        break;
    case Sim::Collision::Info::WORLD:
        DoImpactStimulus(0x7EBE81C0u,static_cast<float>(static_cast<float>(speed)*0.02236986346542835235595703125f));
        break;
    case Sim::Collision::Info::OBJECT:
        if(iother)
        {
            const float intensity=static_cast<float>(static_cast<float>(acceleration)*0.02236986346542835235595703125f);
            DoImpactStimulus(0xD59062C8u,intensity);
            if(iother->IsPlayer())DoImpactStimulus(0x2F698829u,intensity);
            if(static_cast<int>(iother->GetSimableType())==1)DoImpactStimulus(0x80B88C1Du,intensity);
        }
        break;
    default:break;
    }
}


void Smackable::OnCollision(const Sim::Collision::Info& cinfo)
{
    if(!GetEventSequencer())return;
    const float currentSpeed=rsqrt(static_cast<float>(((cinfo.closingVel.x)*cinfo.closingVel.x+(cinfo.closingVel.y)*cinfo.closingVel.y)+(cinfo.closingVel.z)*cinfo.closingVel.z));
    const float result=static_cast<float>(currentSpeed);
    if(currentSpeed<1.0f)return;
    const UMath::Vector3 currentPosition=cinfo.position;
    mLastCollisionPosition.x=currentPosition.x;
    mLastCollisionPosition.y=currentPosition.y;
    mLastCollisionPosition.z=currentPosition.z;
    const HSIMABLE handle=ISimable::GetInstanceHandle();
    mLastCollisionPosition.w=1.0f;
    if(cinfo.objA==handle)
    {
        mLastImpactSpeed.x=cinfo.objAVel.x;
        mLastImpactSpeed.y=cinfo.objAVel.y;
        mLastImpactSpeed.z=cinfo.objAVel.z;
        const Sim::Collision::Info::CollisionType currentType=cinfo.Type();
        const float impact_acceleration=cinfo.impulseA;
        ISimable* otherSimable=ISimable::FindInstance(cinfo.objB);
        OnImpact(impact_acceleration,result,currentType,otherSimable);
    }
    else if(cinfo.objB==handle)
    {
        mLastImpactSpeed.x=cinfo.objBVel.x;
        mLastImpactSpeed.y=cinfo.objBVel.y;
        mLastImpactSpeed.z=cinfo.objBVel.z;
        const Sim::Collision::Info::CollisionType currentType=cinfo.Type();
        const float impact_acceleration=cinfo.impulseB;
        ISimable* otherSimable=ISimable::FindInstance(cinfo.objA);
        OnImpact(impact_acceleration,result,currentType,otherSimable);
    }
}


bool Smackable::OnExplosion(const UMath::Vector3& normal,const UMath::Vector3& position,float dT,IExplosion* explosion)
{
    if(!(explosion->GetTargets()&1u))return false;
    IRigidBody* irb=GetRigidBody();
    const float factor=mAttributes.ExplosionEffect();
    if(factor<=0.0f)return false;
    const float targetspeed=static_cast<float>((explosion->GetExpansionSpeed())*factor);
    UMath::Vector3 point_velocity;
    irb->GetPointVelocity(position,point_velocity);
    const float along=((point_velocity.z)*normal.z+(point_velocity.x)*normal.x)+(point_velocity.y)*normal.y;
    if(along<targetspeed)
    {
        const float deltaspeed=(targetspeed)-along;
        UMath::Vector3 impactvel;
        impactvel.x=static_cast<float>(deltaspeed*normal.x);
        impactvel.y=static_cast<float>(deltaspeed*normal.y);
        impactvel.z=static_cast<float>(deltaspeed*normal.z);
        const float scaleby=(irb->GetMass())/dT;
        UMath::Vector3 force;
        force.x=static_cast<float>((impactvel.x)*scaleby);
        force.y=static_cast<float>((impactvel.y)*scaleby);
        force.z=static_cast<float>((impactvel.z)*scaleby);
        irb->ResolveForce(force,position);
    }
    EventSequencer::IEngine* sequencer=GetEventSequencer();
    if(sequencer)
    {
        sequencer->ProcessStimulus(0xAB556D39u,Sim::GetTime(),0,EventSequencer::QUEUE_ALLOW);
        if(explosion->HasDamage())
            sequencer->ProcessStimulus(0xFFCD8A63u,Sim::GetTime(),0,EventSequencer::QUEUE_ALLOW);
    }
    if(!GetCausality() && explosion->GetCausality())
    {
        ICause* cause=ICause::FindInstance(explosion->GetCausality());
        if(cause)cause->OnCausedExplosion(explosion,this);
    }
    return true;
}

// Original static013A7254, native zero-initialized92616C.
static unsigned int Smackable_RigidCount=0;


RBSmackable::RBSmackable(const BehaviorParams& parms,const RBComplexParams& rp)
    : RigidBody(parms,rp),mSpecs(this,0),mFrame(0)
{ ++Smackable_RigidCount; }


RBSmackable::~RBSmackable() { --Smackable_RigidCount; }

// Original declarations; native call/storage mapping is retained in the R23 audit.
namespace Sim { bool CanSpawnSimpleRigidBody(const UMath::Vector3&,bool); }
extern Attrib::StringKey BEHAVIOR_MECHANIC_RIGIDBODY;


bool Smackable::Simplify()
{
    if (!mCollisionBody) return false;
    if (mPersistant) return false;
    if (!Sim::CanSpawnSimpleRigidBody(GetPosition(),true)) return false;
    IRigidBody* irb=GetRigidBody();
    const UMath::Vector3 position=irb->GetPosition();
    const UMath::Vector3 velocity=irb->GetLinearVelocity();
    const UMath::Vector3 angular=irb->GetAngularVelocity();
    const float radius=irb->GetRadius();
    const float mass=irb->GetMass();
    const UMath::Matrix4 matrix=mCollisionBody->GetMatrix4();
    const UCrc32 name("SimpleRigidBody");
    const UCrc32 mechanic(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32());
    const RBSimpleParams currentParams(position,velocity,angular,matrix,radius,mass);
    LoadBehavior(mechanic,name,currentParams);
    return true;
}


void* Smackable::operator new(std::size_t size) noexcept { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }


void Smackable::operator delete(void* mem,std::size_t size) { if(mem)gFastMem.Free(mem,static_cast<unsigned int>(size),0); }

// Native00670A30..00670B5F. Expiration, restoration and trigger paths preserve
// the original ordering; the life timer is reset only when ShouldDie is false.
void Smackable::ProcessDeath(float dT)
{
    if(!ShouldDie())
    {
        mLife=0.125f;
        return;
    }
    if(mLife>0.0f)
    {
        mLife=static_cast<float>((mLife)-dT);
        return;
    }
    if(Dropout()) return;
    if(mModel && CanRetrigger())
    {
        if(mVirgin && mCollisionBody && mCollisionBody->IsAttachedToWorld())
        {
            ISceneryModel* scenery;
            if(mModel->PcQueryInterface(&scenery))
            {
                scenery->RestoreScene();
                mModel=0;
            }
        }
        else
        {
            ITriggerableModel* trigger;
            if(mModel->PcQueryInterface(&trigger))
            {
                UMath::Matrix4 mat;
                GetTransform(mat);
                trigger->PlaceTrigger(mat,true);
                Detach(mModel);
                mModel=0;
            }
        }
    }
    else if(mModel && !mPersistant)
    {
        mModel->ReleaseModel();
        mModel=0;
    }
    Kill();
}

// Native00684DF0..00684F0F; original own definition013AE9B8.
void Smackable::OnBehaviorChange(const UCrc32& mechanic)
{
    PhysicsObject::OnBehaviorChange(mechanic);
    if(mechanic.GetValue()!=BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()) return;
    mCollisionBody=static_cast<ISimable*>(this)->PcQueryInterface<ICollisionBody>();
    if(mCollisionBody)
    {
        const float detach=mAttributes.DETACH_FORCE();
        if(mVirgin && detach!=0.0f)
            mCollisionBody->AttachedToWorld(true,detach>0.0f?detach:0.0f);
        const CollisionGeometry::Bounds* cog=mGeometry->GetChild(UCrc32(0x28B0BB8Du));
        if(cog)
        {
            UMath::Vector3 cog_position;
            cog->GetPosition(cog_position);
            mCollisionBody->SetCenterOfGravity(cog_position);
        }
        else
            mCollisionBody->DistributeMass();
    }
    mSimpleBody=static_cast<ISimable*>(this)->PcQueryInterface<ISimpleBody>();
    if(mSimpleBody)
    {
        mSimpleBody->ModifyFlags(0,0x20Bu);
        ReleaseBehavior(UCrc32(BEHAVIOR_MECHANIC_EFFECTS.GetHash32()));
    }
}

// Native00686DE0..00686FAC. Named members and bases then unwind normally.
Smackable::~Smackable()
{
    DetachEntity();
    DetachAll();
    if(mManageTask)
    {
        RemoveTask(mManageTask);
        mManageTask=0;
    }
    if(mModel)
    {
        PhysicsObject::Detach(mModel);
        mModel=0;
    }
    ReleaseBehavior(UCrc32(BEHAVIOR_MECHANIC_EFFECTS.GetHash32()));
    ReleaseBehavior(UCrc32(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()));
    Sim::Collision::RemoveListener(this);
}

// Native006709E0..00670A1F; unordered weights fall through to handle ordering.
bool Smackable::SimplifySort(const Smackable* lhs,const Smackable* rhs)
{
    if(lhs->mSimplifyWeight>rhs->mSimplifyWeight) return true;
    if(lhs->mSimplifyWeight<rhs->mSimplifyWeight) return false;
    return reinterpret_cast<unsigned int>(lhs->ISimable::GetInstanceHandle())<
           reinterpret_cast<unsigned int>(rhs->ISimable::GetInstanceHandle());
}

// Native00684DB0..00684DEB; the end pointer is reloaded after each failed attempt.
bool Smackable::TrySimplify()
{
    for(Smackable** iter=UTL::Collections::Listable<Smackable,160>::GetList().begin();
        iter!=UTL::Collections::Listable<Smackable,160>::GetList().end();++iter)
        if((*iter)->Simplify()) return true;
    return false;
}

// Native00670B90..00670C37; original WorldUpdate schedule and caller-supplied rate.
Smackable::Manager::Manager(float rate) : Sim::Activity(0)
{
    mSortTask=AddTask(UCrc32("WorldUpdate"),rate,0.0f,static_cast<Sim::TaskMode>(0));
}

// Native00670C70..00670CE4; Singleton then Activity destruct automatically.
Smackable::Manager::~Manager()
{
    RemoveTask(mSortTask);
}

// Native00685000..00685047. Shared NativeSort is the same complete old-MSVC
// algorithm family, including rotations, median partition and heap fallback.
bool Smackable::Manager::OnTask(HSIMTASK htask,float dT )
{
    if(htask!=mSortTask) return false;
    UTL::Collections::Listable<Smackable,160>::List& list=UTL::Collections::Listable<Smackable,160>::GetList();
    UTL::Std::NativeSort(list.begin(),list.end(),static_cast<int>(list.size()),Smackable::SimplifySort);
    if(Smackable_RigidCount>20) Smackable::TrySimplify();
    return true;
}

// Native00688660..00688E91. The original Box inertia constructor and typed
// Bounds decompression remain their real inline source boundaries.
Smackable::Smackable(const UMath::Matrix4& matrix,
    const Attrib::Gen::smackable& attributes,const CollisionGeometry::Bounds* geoms,
    bool virginspawn,IModel* scenery,bool simple_physics,bool is_persistant)
    : PhysicsObject(attributes,static_cast<SimableType>(2),scenery->GetWorldID(),10),
      IDisposable(this),IRenderable(this),IExplodeable(this),EventSequencer::IContext(this),
      mAttributes(attributes),mSimplifyWeight(0.0f),mAge(0.0f),mLife(0.125f),
      mDropTimer(0.0f),mDropOutTimerMax(GetDropTimer(mAttributes)),mOffWorldTimer(0.0f),
      mAutoSimplify(attributes.AUTO_SIMPLIFY()),mVirgin(virginspawn),mModel(scenery),
      mGeometry(geoms),mManageTask(0),mDroppingOut(false),mPersistant(is_persistant),
      mCollisionBody(0),mSimpleBody(0),mLastImpactSpeed(UMath::Vector3::kZero),
      mRBSpecs(static_cast<ISimable*>(this),0),mLastCollisionPosition(UMath::Vector4::kZero)
{
    UMath::Vector3 dimension;
    geoms->GetHalfDimensions(dimension);
    dimension.x=dimension.x>0.025f?dimension.x:0.025f;
    dimension.y=dimension.y>0.025f?dimension.y:0.025f;
    dimension.z=dimension.z>0.025f?dimension.z:0.025f;
    const float radius=rsqrt(static_cast<float>(
        ((dimension.z)*dimension.z+
         (dimension.y)*dimension.y)+
        (dimension.x)*dimension.x));
    const float mass=mAttributes.MASS();
    Dynamics::Inertia::Box inertia(mass,dimension.x*2.0f,dimension.y*2.0f,dimension.z*2.0f);
    inertia.x=static_cast<float>((inertia.x)*2.0f);
    inertia.y=static_cast<float>((inertia.y)*2.0f);
    inertia.z=static_cast<float>((inertia.z)*2.0f);
    UMath::Vector3 moment;
    if(mAttributes.MOMENT(moment))
    {
        if(moment.x>0.0f) inertia.x=static_cast<float>((inertia.x)*moment.x);
        if(moment.y>0.0f) inertia.y=static_cast<float>((inertia.y)*moment.y);
        if(moment.z>0.0f) inertia.z=static_cast<float>((inertia.z)*moment.z);
    }
    const bool active=!virginspawn || mPersistant;
    if(simple_physics)
    {
        const UCrc32 smack_class("SimpleRigidBody");
        const UCrc32 mechanic(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32());
        const RBSimpleParams rbparams(reinterpret_cast<const UMath::Vector3&>(matrix.v3),UMath::Vector3::kZero,
            UMath::Vector3::kZero,matrix,radius,mass);
        LoadBehavior(mechanic,smack_class,rbparams);
    }
    else
    {
        const RBComplexParams rbparams(reinterpret_cast<const UMath::Vector3&>(matrix.v3),UMath::Vector3::kZero,
            UMath::Vector3::kZero,matrix,mass,inertia,dimension,geoms,active,0);
        const UCrc32 smack_class(mPersistant?"RigidBody":"RBSmackable");
        const UCrc32 mechanic(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32());
        LoadBehavior(mechanic,smack_class,rbparams);
        const UCrc32 name("EffectsSmackable");
        const UCrc32 effects(BEHAVIOR_MECHANIC_EFFECTS.GetHash32());
        LoadBehavior(effects,name,Sim::Param());
    }
    for(unsigned int i=0;i<mAttributes.Num_BEHAVIORS();++i)
    {
        const Attrib::StringKey& behavior=mAttributes.BEHAVIORS(i);
        if(behavior.IsValid() && behavior.GetString()[0])
        {
            const UCrc32 name(behavior.GetHash32());
            LoadBehavior(name,name,Sim::Param());
        }
    }
    PhysicsObject::Attach(scenery);
    mManageTask=AddTask(UCrc32("Physics"),0.1f,0.0f,static_cast<Sim::TaskMode>(0));
    CalcSimplificationWeight();
    const Attrib::StringKey& sequencer=mAttributes.EventSequencer();
    if(sequencer.IsValid() && sequencer.GetString()[0])
        Sim::Collision::AddListener(this,ISimable::GetInstanceHandle(),"Smackable");
}

void bBreak();

// Native006895A0..0068981A. Parameter mismatch retains the original break/null
// path; accepted payloads are copied before the model and spawn-budget calls.
ISimable* Smackable::Construct(Sim::Param params)
{
    const UCrc32 type=SmackableParams::TypeName();
    const Sim::Param* p=0;
    if(params.GetName().GetValue()==0xA6B47FACu)
    {
        if(params.GetType().GetValue()==type.GetValue()) p=&params;
        else bBreak();
    }
    const SmackableParams sp=*static_cast<const SmackableParams*>(p->GetData());
    if(!sp.fScenery) return 0;
    Attrib::Gen::smackable attributes(sp.fScenery->GetAttributes());
    if(!attributes.IsValid()) return 0;
    const bool is_persistant=sp.fScenery->PcQueryInterface<IPlaceableScenery>()!=0;
    const bool simple_physics=attributes.SimplePhysics() || sp.fSimplePhysics;
    if(!simple_physics && !is_persistant && Smackable_RigidCount>=20 && !TrySimplify())
        return 0;
    sp.fScenery->GetWorldID();
    const CollisionGeometry::Bounds* geoms=sp.fScenery->GetCollisionGeometry();
    if(!geoms || attributes.MASS()<=0.000001f) return 0;
    const UMath::Matrix4 matrix=sp.fMatrix;
    if(simple_physics)
    {
        if(!Sim::CanSpawnSimpleRigidBody(reinterpret_cast<const UMath::Vector3&>(matrix.v3),false)) return 0;
    }
    else if(!Sim::CanSpawnRigidBody(reinterpret_cast<const UMath::Vector3&>(matrix.v3),false)) return 0;
    if(!Manager::Exists() && !new Manager(0.1f)) return 0;
    return new Smackable(matrix,attributes,geoms,sp.fVirginSpawn,
        sp.fScenery,simple_physics,is_persistant);
}

// Native0067F600..0067F6F5; the complete native 0x148 object uses the existing
// RigidBody, attribute specification and frame members, without synthetic data.
Behavior* RBSmackable::Construct(const BehaviorParams& parms)
{
    const Sim::Param* p = &parms.fparams;
    const UCrc32 type = RBComplexParams::TypeName();
    if (p->GetName() != UCrc32(0xA6B47FACu))
        p = 0;
    else if (p->GetType() != type) {
        bBreak();
        p = 0;
    }
    const RBComplexParams rp=*static_cast<const RBComplexParams*>(p->GetData());
    return new RBSmackable(parms,rp);
}

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Smackable)==0x14C,"Native Smackable allocation");
static_assert(sizeof(RBSmackable)==0x148,"Native RBSmackable allocation");
#endif

// Original globals013A7548/013B3968; native CRT initializers00887890/008878D0
// register the actual construction entry points in their existing factories.
ISimable::Prototype _Smackable(UCrc32("Smackable"),&Smackable::Construct);
Behavior::Prototype __RBSmackable(UCrc32("RBSmackable"),&RBSmackable::Construct);

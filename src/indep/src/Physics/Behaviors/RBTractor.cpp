#include "../../physics/behaviors/rbvehicle.h"
#include "../../interfaces/simables/IArticulatedVehicle.h"
#include "../../interfaces/simactivities/IVehicleCache.h"
#include "../../interfaces/IAttachable.h"

class IInput;

// Original CPP-local classes. Native named RBVehicle194 / RBTractor1D0
// geometry includes the proved PC-only IVehicleCache dispatch declaration.
class RBTractor : public RBVehicle, public IArticulatedVehicle, public IVehicleCache
{
public:
    const char* PcGetVehicleCacheName() const ;
    static Behavior* Construct(const BehaviorParams&);
protected:
    RBTractor(const BehaviorParams&,const RBComplexParams&);
    ~RBTractor() ;
    void SetInvulnerability(eInvulnerablitiy,float) ;
    IVehicle* GetTrailer() const ;
    void SetHitch(bool) ;
    bool Pose() ;
    bool IsHitched() const ;
    bool OnTask(HSIMTASK,float) ;
    void OnBehaviorChange(const UCrc32&) ;
    void PlaceObject(const UMath::Matrix4&,const UMath::Vector3&) ;
    bool CanCollideWith(const RigidBody&) const ;
    void OnOwnerDetached(IAttachable*) ;
    eVehicleCacheResult OnQueryVehicleCache(const IVehicle*,const IVehicleCache*) const ;
    void OnRemovedVehicleCache(IVehicle*) ;
    void ModifyCollision(const RigidBody&,const Dynamics::Collision::Plane&,Dynamics::Collision::Moment&) ;
private:
    void UpdateTrailer(float);
    IVehicle* mTrailer;
    IInput* mIInput;
    HSIMTASK mTrailerTask;
    bool mHitched;
    UMath::Vector3 m5thWheel,mTrailer5thWheel;
    float mDetachTimer;
};

class RBTrailer : public RBVehicle
{
public:
    static Behavior* Construct(const BehaviorParams&);
protected:
    RBTrailer(const BehaviorParams&,const RBComplexParams&);
    ~RBTrailer() ;
    void ModifyCollision(const RigidBody&,const Dynamics::Collision::Plane&,Dynamics::Collision::Moment&) ;
};

// PC 006B7F30, native IArticulatedVehicle receiver.
IVehicle* RBTractor::GetTrailer() const
{
    return mTrailer;
}

// PC 006B7F40, native IArticulatedVehicle receiver.
bool RBTractor::IsHitched() const
{
    return mHitched;
}

// PC 0068BFE0, native IVehicleCache receiver.
eVehicleCacheResult RBTractor::OnQueryVehicleCache(const IVehicle* removethis,const IVehicleCache* whosasking ) const
{
    if (UTL::COM::Comparator(mTrailer)(removethis)) return VCR_WANT;
    return VCR_DONTCARE;
}

// PC 0068C010, native IVehicleCache receiver.
void RBTractor::OnRemovedVehicleCache(IVehicle* ivehicle)
{
    if(UTL::COM::Comparator(mTrailer)(ivehicle)) mTrailer=0;
}

// PC 0069B3D0; the base predicate is inlined in the native body.
bool RBTractor::CanCollideWith(const RigidBody& other) const
{
    if(mTrailer && mHitched && UTL::COM::Comparator(mTrailer)(static_cast<const IRigidBody*>(&other))) return false;
    return RBVehicle::CanCollideWith(other);
}

// PC 0069B330; original base dependency remains a named call.
void RBTractor::ModifyCollision(const RigidBody& other,const Dynamics::Collision::Plane& plane,Dynamics::Collision::Moment& myMoment)
{
    RBVehicle::ModifyCollision(other,plane,myMoment);
    if(other.IsImmobile()) myMoment.MakeImmobile(false,0.0f);
}

// PC 0069B630, native ITaskable receiver.
bool RBTractor::OnTask(HSIMTASK htask,float dT)
{
    if(htask==mTrailerTask) {
        if(mTrailer && mTrailer->IsActive()) UpdateTrailer(dT);
        return true;
    }
    return Sim::Object::OnTask(htask,dT);
}

// PC 006A77D0, native IRigidBody receiver.
void RBTractor::PlaceObject(const UMath::Matrix4& orientMat,const UMath::Vector3& initPos)
{
    RBVehicle::PlaceObject(orientMat,initPos);
    if(mTrailer) {
        SetHitch(true);
        Pose();
    }
}

// PC 006B8300; original base constructor is a declaration dependency.
RBTrailer::RBTrailer(const BehaviorParams& bp,const RBComplexParams& params)
    : RBVehicle(bp,params)
{
}

// PC 0069B670; this is a distinct original RBTrailer method.
void RBTrailer::ModifyCollision(const RigidBody& other,const Dynamics::Collision::Plane& plane,Dynamics::Collision::Moment& myMoment)
{
    RBVehicle::ModifyCollision(other,plane,myMoment);
    if(other.IsImmobile()) myMoment.MakeImmobile(false,0.0f);
}

void RBTractor::OnOwnerDetached(IAttachable* pOther)
{
    if(mTrailer&&pOther&&UTL::COM::Comparator(mTrailer)(pOther))
    {
        mTrailer->GetSimable()->Kill();
        mTrailer=0;
    }
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IINput.h"
void RBTractor::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    }
    RBVehicle::OnBehaviorChange(mechanic);
}

#include "../PVehicle.h"
#include "../PhysicsObject.h"
#include "../../Main/Event.h"
#include "../../generated/attribsys/classes/pvehicle.h"
namespace Dynamics { namespace Articulation { void Release(Dynamics::IEntity*); } }
// Original local declaration, matching Generated/Events/EJointDetached.cpp.
class EJointDetached : public Event {
public:
    struct StaticData : public Event::StaticData { HSIMABLE__* fhObject; };
    EJointDetached(HSIMABLE__* phObject);
    virtual ~EJointDetached();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhObject;
};


void RBTractor::SetHitch(bool hitched)
{
    if (hitched)
    {
        if (mTrailer&&!mHitched)
        {
            CollisionGeometry::IBoundable* other;
            mTrailer->PcQueryInterface(&other);
            if (other)
            {
                const UCrc32 name5thwheel("5THWHEEL");
                (void)CollisionGeometry::Lookup(UCrc32(GetVehicle()->GetVehicleAttributes().MODEL().GetHash32()));
                (void)CollisionGeometry::Lookup(UCrc32(mTrailer->GetVehicleAttributes().MODEL().GetHash32()));
                mHitched=CollisionGeometry::CreateJoint(this,name5thwheel,other,name5thwheel,&m5thWheel,&mTrailer5thWheel,0);
                if (mHitched)
                    Pose();
            }
        }
        if (!mTrailerTask)
            mTrailerTask=AddTask(UCrc32("Physics"),0.1f,0.0f,static_cast<Sim::TaskMode>(0));
    }
    else
    {
        if (mHitched&&mTrailer)
        {
            IInput* input;
            mTrailer->PcQueryInterface(&input);
            if (input)
            {
                input->SetControlBrake(0.0f);
                input->SetControlHandBrake(0.0f);
            }
            Dynamics::Articulation::Release(static_cast<Dynamics::IEntity*>(this));
            mHitched=false;
            new EJointDetached(static_cast<IRigidBody*>(this)->GetOwner()->GetInstanceHandle());
            new EJointDetached(mTrailer->GetSimable()->GetInstanceHandle());
        }
        if (mTrailerTask)
        {
            RemoveTask(mTrailerTask);
            mTrailerTask=0;
        }
    }
}


void RBTractor::UpdateTrailer(float dT)
{
    if (mIInput)
    {
        IInput* input;
        mTrailer->PcQueryInterface(&input);
        if (input)
        {
            if (mHitched)
            {
                const float brake=mIInput->GetControls().fBrake;
                const float ebrake=mIInput->GetControls().fHandBrake;
                input->SetControlBrake(brake);
                input->SetControlHandBrake(ebrake);
            }
            else
            {
                input->SetControlBrake(0.0f);
                input->SetControlHandBrake(0.0f);
            }
        }
    }
    if (!mHitched)
        return;
    if (static_cast<ICollisionBody*>(this)->GetUpVector().y<0.75f)
        SetHitch(false);
    ICollisionBody* other;
    mTrailer->PcQueryInterface(&other);
    if (other)
    {
        if (other->GetUpVector().y<0.75f)
            SetHitch(false);
        const UMath::Vector3& ownUp=static_cast<ICollisionBody*>(this)->GetUpVector();
        const UMath::Vector3& trailerUp=other->GetUpVector();
        const float result=((trailerUp.z)*ownUp.z+(trailerUp.y)*ownUp.y)+(trailerUp.x)*ownUp.x;
        if (result<0.8f)
            SetHitch(false);
    }
    ISuspension* trailerSuspension;
    mTrailer->PcQueryInterface(&trailerSuspension);
    if (trailerSuspension)
    {
        ISuspension* suspension=static_cast<IRigidBody*>(this)->GetOwner()->PcQueryInterface<ISuspension>();
        if (suspension)
        {
            if (trailerSuspension->GetNumWheelsOnGround()>=2&&suspension->GetNumWheelsOnGround()>=2)
                mDetachTimer=0.0f;
            else
                mDetachTimer=static_cast<float>((dT)+mDetachTimer);
            if (mDetachTimer>2.0f)
                SetHitch(false);
        }
    }
}


RBTractor::RBTractor(const BehaviorParams& bp, const RBComplexParams& params)
    : RBVehicle(bp,params),IArticulatedVehicle(bp.fowner),IVehicleCache(this),
      mTrailer(0),mIInput(0),mTrailerTask(0),mHitched(false),
      m5thWheel(UMath::Vector3::kZero),mTrailer5thWheel(UMath::Vector3::kZero)
{
    mIInput=Behavior::GetOwner()->PcQueryInterface<IInput>();
    const unsigned int trailerKey=GetVehicle()->GetVehicleAttributes().Trailer().mCollectionKey;
    if (trailerKey)
    {
        const UMath::Vector3 dir=RigidBody::GetForwardVector();
        const UMath::Vector3 pos=RigidBody::GetPosition();
        VehicleParams trailerParams(this,DRIVER_NONE,trailerKey,dir,pos,0,0,0);
        ISimable* isim=ISimable::CreateInstance(UCrc32("PVehicle"),trailerParams);
        if (isim)
        {
            mTrailer=isim->PcQueryInterface<IVehicle>();
            if (mTrailer)
            {
                Behavior::GetOwner()->Attach(mTrailer);
                SetHitch(true);
            }
            else
                isim->Kill();
        }
    }
}


// Native006B7F50..006B7F56; installed IVehicleCache table008AC9B0, entry+4.
const char* RBTractor::PcGetVehicleCacheName() const
{
    return "RBTractor";
}

#include "../VehicleBehaviors.h"
void bBreak();

// Native006B95C0..006B96B5; the copied parameter object and nonthrowing
// behavior allocation retain the original failure and exception paths.
#pragma inline_depth(1)
Behavior* RBTractor::Construct(const BehaviorParams& params)
{
    const UCrc32 type=RBComplexParams::TypeName();
    const Sim::Param* p=0;
    if (params.fparams.GetName()==UCrc32(0xA6B47FACu))
    {
        if (params.fparams.GetType()==type)
            p=&params.fparams;
        else
            bBreak();
    }
    const RBComplexParams rp=*static_cast<const RBComplexParams*>(p->GetData());
    return new RBTractor(params,rp);
}
#pragma inline_depth()

// Original named registration; native static initializer00888020..00888051.
Behavior::Prototype __RBTractor(UCrc32("RBTractor"),&RBTractor::Construct);

#include "../VehicleBehaviors.h"
void bBreak();

// Native006B8440..006B8535; the copied parameter object and nonthrowing
// behavior allocation retain the original failure and exception paths.
#pragma inline_depth(1)
Behavior* RBTrailer::Construct(const BehaviorParams& params)
{
    const UCrc32 type=RBComplexParams::TypeName();
    const Sim::Param* p=0;
    if (params.fparams.GetName()==UCrc32(0xA6B47FACu))
    {
        if (params.fparams.GetType()==type)
            p=&params.fparams;
        else
            bBreak();
    }
    const RBComplexParams rp=*static_cast<const RBComplexParams*>(p->GetData());
    return new RBTrailer(params,rp);
}
#pragma inline_depth()

// Original named registration; native static initializer00888060..00888091.
Behavior::Prototype __RBTrailer(UCrc32("RBTrailer"),&RBTrailer::Construct);

// Native006B7E00..006B7F29; original own destructor0147CA40.
RBTractor::~RBTractor()
{
    if(mHitched) {
        Dynamics::Articulation::Release(static_cast<Dynamics::IEntity*>(this));
        mHitched=false;
    }
    if(mTrailer) mTrailer->GetSimable()->Kill();
    if(mTrailerTask) {
        RemoveTask(mTrailerTask);
        mTrailerTask=0;
    }
}

// Native006B83F0..006B8436: only vtable restoration and actual base cleanup.
// Automatic wrapper, no additional authored function credit.
RBTrailer::~RBTrailer() {}

// Native006B7FE0..006B802C uses the IRBVehicle subobject as receiver.
void RBTractor::SetInvulnerability(eInvulnerablitiy state,float time)
{
    if(mTrailer && IsHitched()) {
        IRBVehicle* trailerBody;
        mTrailer->PcQueryInterface<IRBVehicle>(&trailerBody);
        if(trailerBody) trailerBody->SetInvulnerability(state,time);
    }
    RBVehicle::SetInvulnerability(state,time);
}

// Native0068C080..0068C163 uses the IArticulatedVehicle subobject.
bool RBTractor::Pose()
{
    if(!mTrailer || !mHitched) return false;
    mDetachTimer=0.0f;
    UMath::Vector3 initialVec;
    static_cast<IRigidBody*>(this)->GetForwardVector(initialVec);
    UMath::Matrix4 mat;
    static_cast<IRigidBody*>(this)->GetMatrix4(mat);
    UMath::Vector3 resetPos;
    resetPos.x=static_cast<float>((m5thWheel.x)-mTrailer5thWheel.x);
    resetPos.y=static_cast<float>((m5thWheel.y)-mTrailer5thWheel.y);
    resetPos.z=static_cast<float>((m5thWheel.z)-mTrailer5thWheel.z);
    UMath::Vector3 rotated;
    PcRotateVector3ByMatrix4(resetPos,mat,rotated);
    resetPos=rotated;
    const UMath::Vector3& position=static_cast<IRigidBody*>(this)->GetPosition();
    resetPos.x=static_cast<float>((resetPos.x)+position.x);
    resetPos.y=static_cast<float>((resetPos.y)+position.y);
    resetPos.z=static_cast<float>((resetPos.z)+position.z);
    return mTrailer->SetVehicleOnGround(resetPos,initialVec);
}

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(RBTractor)==0x1D0,"native RBTractor allocation");
static_assert(sizeof(RBTrailer)==0x194,"native RBTrailer allocation");
#endif

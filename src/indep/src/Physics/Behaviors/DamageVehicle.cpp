#include "../Behavior.h"
#include "../Behaviors/DamageVehicle.h"
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"
#include "../../Sim/Simulation.h"
#include "../../Sim/SimSurface.h"

class EVehicleDestroyed : public Event
{
public:
    // Original nested type record 0x01237EA4.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
    };
    EVehicleDestroyed(HSIMABLE__* phSimable);
    virtual ~EVehicleDestroyed();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
};


bool DamageVehicle::SetDynamicData(const EventSequencer::System* system ,EventDynamicData* data)
{
    UMath::Vector4 velocity;
    velocity.x=mLastImpactSpeed.x;
    velocity.y=mLastImpactSpeed.y;
    velocity.z=mLastImpactSpeed.z;
    velocity.w=1.0f;
    data->fVelocity=velocity;
    return true;
}


void DamageVehicle::OnTaskSimulate(float dT)
{
    if(mShockTimer>0.0f && mSpecs->SHOCK_TIME()>0.0f) {
        float recover=dT/mSpecs->SHOCK_TIME();
        if(recover<mShockTimer) { mShockTimer-=recover; return; }
    }
    mShockTimer=0.0f;
}


void DamageVehicle::Reset()
{
    mShockTimer=0.0f;
}


void DamageVehicle::SetShockForce(float f)
{
    if(f>0.0f && mSpecs->SHOCK_FORCE()>0.0f) {
        ISimable* owner=GetOwner();
        float mass=owner->GetRigidBody()->GetMass();
        float inverseForce=1.0f/mSpecs->SHOCK_FORCE();
        SetInShock(inverseForce*(f/mass));
    }
}


void DamageVehicle::SetInShock(float scale)
{
    if(mSpecs->SHOCK_TIME()>0.0f && scale>0.2f) {
        float result=mShockTimer;
        if(!(result>scale)) result=scale;
        mShockTimer=result<1.0f ? result : 1.0f;
    }
}


void DamageVehicle::Destroy()
{
    if(mDamageTotal<1.0f) {
        if(CanDamageVisuals()) {
            mZoneDamage.Set(DamageZone::DZ_FRONT,6u);
            mZoneDamage.Set(DamageZone::DZ_REAR,6u);
            mZoneDamage.Set(DamageZone::DZ_LEFT,6u);
            mZoneDamage.Set(DamageZone::DZ_RIGHT,6u);
            mZoneDamage.Set(DamageZone::DZ_LFRONT,6u);
            mZoneDamage.Set(DamageZone::DZ_RFRONT,6u);
            mZoneDamage.Set(DamageZone::DZ_LREAR,6u);
            mZoneDamage.Set(DamageZone::DZ_RREAR,6u);
            mZoneDamage.Set(DamageZone::DZ_TOP,6u);
            mZoneDamage.Set(DamageZone::DZ_BOTTOM,6u);
        }
        mDamageTotal=1.0f;
        new EVehicleDestroyed(GetOwner()->GetInstanceHandle());
    }
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IRenderable.h"
#include "../../interfaces/simables/IRigidBody.h"
void DamageVehicle::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<ICollisionBody>(&mIRBComplex);
        GetOwner()->PcQueryInterface<IRigidBody>(&mRB);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_DRAW.GetHash32())
    {
        GetOwner()->PcQueryInterface<IRenderable>(&mRenderable);
    }
}

#include "../PhysicsObject.h"



#include "../../../libs/support/utility/UVector.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IEngineDamage.h"
#include "../../interfaces/simables/IArticulatedVehicle.h"


void DamageVehicle::ResetParts()
{
    const IRenderable* renderable = GetOwner()->PcQueryInterface<IRenderable>();
    if (renderable)
    {
        IModel* model = const_cast<IModel*>(renderable->GetModel());
        if (model)
            model->ReleaseChildModels();
    }
}


void DamageVehicle::ResetDamage()
{
    ResetParts();
    mLightDamage=0;
    mZoneDamage.Value=0;
    mShockTimer=0.0f;
    mDamageTotal=0.0f;
    EventSequencer::IEngine* sequencer=GetOwner()->GetEventSequencer();
    if (sequencer)
        sequencer->ProcessStimulus(0x98C52567u,Sim::GetTime(),this,EventSequencer::QUEUE_ALLOW);
    IEngineDamage* engineDamage;
    GetOwner()->PcQueryInterface(&engineDamage);
    if (engineDamage)
        engineDamage->Repair();
    IArticulatedVehicle* articulation;
    GetOwner()->PcQueryInterface(&articulation);
    if (articulation)
    {
        IVehicle* trailer=articulation->GetTrailer();
        if (trailer)
        {
            IDamageable* damage;
            trailer->PcQueryInterface(&damage);
            if (damage)
                damage->ResetDamage();
        }
    }
}


#pragma optimize("y", off)
void DamageVehicle::OnCollision(const Sim::Collision::Info& collision)
{
    const float vx=collision.closingVel.x;
    const float vy=collision.closingVel.y;
    const float vz=collision.closingVel.z;
    const float squared=static_cast<float>((vx*vx+vy*vy)+vz*vz);
    const float speedExtended=rsqrt(squared);
    const float closingSpeed=static_cast<float>(speedExtended);
    if (speedExtended<1.0f)
        return;
    const float massExtended=GetOwner()->GetRigidBody()->GetMass();
    const float mass=static_cast<float>(massExtended);
    float impulse=static_cast<float>(massExtended*collision.impulseA);
    if (collision.Type()==Sim::Collision::Info::OBJECT)
    {
        SetShockForce(collision.force);
        const float value=collision.objB==GetOwner()->GetInstanceHandle()
            ?static_cast<float>(mass)*collision.impulseB
            :static_cast<float>(impulse);
        impulse=static_cast<float>(value+value);
    }
    if (collision.objA==GetOwner()->GetInstanceHandle())
    {
        UMath::Vector3 normal=collision.normal;
        mLastImpactSpeed=collision.objAVel;
        (void)PcMagnitudeUMathVector3(collision.objAVel);
        SimSurface surface(collision.objAsurface);
        ISimable* other=ISimable::FindInstance(collision.objB);
        OnImpact(collision.armA,normal,impulse,closingSpeed,surface,other);
    }
    else if (collision.objB==GetOwner()->GetInstanceHandle())
    {
        UMath::Vector3 normal;
        normal.x=static_cast<float>(static_cast<float>(collision.normal.x)*-1.0f);
        normal.y=static_cast<float>(static_cast<float>(collision.normal.y)*-1.0f);
        normal.z=static_cast<float>(static_cast<float>(collision.normal.z)*-1.0f);
        mLastImpactSpeed=collision.objBVel;
        (void)PcMagnitudeUMathVector3(collision.objBVel);
        SimSurface surface(collision.objBsurface);
        ISimable* other=ISimable::FindInstance(collision.objA);
        OnImpact(collision.armB,normal,impulse,closingSpeed,surface,other);
    }
}
#pragma optimize("", on)

#include "../../generated/attribsys/classes/smackable.h"
#include <cstdint>
#include <cstring>
// Native zero-filled .data virtual tail at938674. The original spelling and
// source placement remain provisional (R26_AUDIO_T0273).
DamageScaleRecord gPcDefaultDamageScale={0.0f,0.0f};


const DamageScaleRecord& DamageVehicle::PcDamageScale(DamageZone::ID zone) const
{
    switch (zone)
    {
    case DamageZone::DZ_FRONT: return mSpecs->DZ_FRONT();
    case DamageZone::DZ_REAR: return mSpecs->DZ_REAR();
    case DamageZone::DZ_LEFT: return mSpecs->DZ_LEFT();
    case DamageZone::DZ_RIGHT: return mSpecs->DZ_RIGHT();
    case DamageZone::DZ_LFRONT: return mSpecs->DZ_LFRONT();
    case DamageZone::DZ_RFRONT: return mSpecs->DZ_RFRONT();
    case DamageZone::DZ_LREAR: return mSpecs->DZ_LREAR();
    case DamageZone::DZ_RREAR: return mSpecs->DZ_RREAR();
    case DamageZone::DZ_TOP: return mSpecs->DZ_TOP();
    case DamageZone::DZ_BOTTOM: return mSpecs->DZ_BOTTOM();
    default: return gPcDefaultDamageScale;
    }
}


void DamageVehicle::OnImpact(const UMath::Vector3& point, const UMath::Vector3& normal, float force, float closingSpeed , const SimSurface& surface , ISimable* other)
{
    const float suppressDistance=mSpecs->SUPPRESS_DIST();
    if (suppressDistance>0.0f&&Sim::DistanceToCamera(mRB->GetPosition())>suppressDistance)
        return;
    if (other&&static_cast<int>(other->GetSimableType())==2)
    {
        Attrib::Gen::smackable specs(other->GetAttributes());
        if (specs.NO_CAR_EFFECT())
            return;
    }
    const float thresholdExtended=static_cast<float>(mSpecs->FORCE())*1000.0f;
    const float threshold=static_cast<float>(thresholdExtended);
    if (!(thresholdExtended>0.0f))
        return;
    const UMath::Vector3 dimension=mRB->GetDimension();
    UMath::Vector3 localNormal=normal;
    mRB->ConvertWorldToLocal(localNormal,false);
    DamageZone::ID zone;
    const float halfZ=static_cast<float>(dimension.z)*0.5f;
    if (halfZ<point.z)
    {
        const float halfX=static_cast<float>(dimension.x)*0.5f;
        if (halfX<point.x&&localNormal.x<-0.8f) zone=DamageZone::DZ_RFRONT;
        else if (-halfX>point.x&&localNormal.x>0.8f) zone=DamageZone::DZ_LFRONT;
        else zone=DamageZone::DZ_FRONT;
    }
    else if (-halfZ>point.z)
    {
        const float halfX=static_cast<float>(dimension.x)*0.5f;
        if (halfX<point.x&&localNormal.x<-0.8f) zone=DamageZone::DZ_RREAR;
        else if (-halfX>point.x&&localNormal.x>0.8f) zone=DamageZone::DZ_LREAR;
        else zone=DamageZone::DZ_REAR;
    }
    else
    {
        const float halfY=static_cast<float>(dimension.y)*0.5f;
        if (halfY<point.y&&localNormal.y<-0.8f) zone=DamageZone::DZ_TOP;
        else if (-halfY>point.y&&localNormal.y>0.8f) zone=DamageZone::DZ_BOTTOM;
        else zone=point.x>0.0f?DamageZone::DZ_RIGHT:DamageZone::DZ_LEFT;
    }
    const DamageScaleRecord& scale=PcDamageScale(zone);
    const float visualScale=scale.VisualScale;
    const float ratioExtended=static_cast<float>(force)/threshold;
    const float hitPointScale=scale.HitPointScale;
    const float ratio=static_cast<float>(ratioExtended);
    const float levelExtended=ratioExtended*visualScale;
    const int level=static_cast<int>(levelExtended);
    const int impactCount=level<6?level:6;
    const int damageLevel=level<2?level:2;
    const float hitPoints=mSpecs->HIT_POINTS();
    if (hitPoints>0.0f&&mDamageTotal<1.0f)
    {
        const float inverseHitPoints=1.0f/hitPoints;
        const float damage=static_cast<float>((static_cast<float>(ratio)*inverseHitPoints)*hitPointScale);
        const float minimumDamage=inverseHitPoints*mSpecs->HP_THRESHOLD();
        if (damage>minimumDamage)
        {
            const float total=static_cast<float>(damage)+mDamageTotal;
            mDamageTotal=static_cast<float>(total);
            if (total>1.0f)
                new EVehicleDestroyed(Behavior::GetOwner()->GetInstanceHandle());
        }
    }
    const float time=Sim::GetTime();
    EventSequencer::IEngine* sequencer=Behavior::GetOwner()->GetEventSequencer();
    EventSequencer::System* zoneSystem=0;
    if (sequencer)
    {
        zoneSystem=sequencer->FindSystem(DamageZone::GetSystemName(zone).GetHash32());
        if (zoneSystem)
        {
            zoneSystem->ProcessStimulus(0x1EA131B8u,time,this,EventSequencer::QUEUE_ALLOW);
            IVehicle* vehicle;
            if (other&&other->PcQueryInterface(&vehicle))
            {
                zoneSystem->ProcessStimulus(0x1E3A3751u,time,this,EventSequencer::QUEUE_ALLOW);
                if (vehicle->GetDriverClass()==DRIVER_COP)
                    zoneSystem->ProcessStimulus(0xE8D20C6Bu,time,this,EventSequencer::QUEUE_ALLOW);
                if (other->IsPlayer())
                    zoneSystem->ProcessStimulus(0xB13E6C7Eu,time,this,EventSequencer::QUEUE_ALLOW);
            }
            for (int i=0;i<impactCount;++i)
                zoneSystem->ProcessStimulus(DamageZone::GetImpactStimulus(static_cast<unsigned int>(i)).GetValue(),time,this,EventSequencer::QUEUE_ALLOW);
        }
    }
    if (damageLevel>0&&CanDamageVisuals())
    {
        const unsigned int oldLevel=mZoneDamage.Get(zone);
        if (oldLevel<6u&&damageLevel>static_cast<int>(oldLevel))
        {
            if (zoneSystem)
                for (int i=static_cast<int>(oldLevel);i<damageLevel;++i)
                    zoneSystem->ProcessStimulus(DamageZone::GetDamageStimulus(static_cast<unsigned int>(i)).GetValue(),time,this,EventSequencer::QUEUE_ALLOW);
            mZoneDamage.Set(zone,static_cast<unsigned int>(damageLevel));
        }
    }
}

// Native006B87D0..006B8907. Member/base destruction follows in reverse order.
DamageVehicle::~DamageVehicle()
{
    Sim::Collision::RemoveListener(this);
    ResetParts();
}

void bBreak();

// Native006BACC0..006BAD56. The trivial dp copy is dead in the PC emission:
// the complete DamageVehicle constructor never reads the parameter.
Behavior* DamageVehicle::Construct(const BehaviorParams& params)
{
    const Sim::Param* p = &params.fparams;
    const UCrc32 type = DamageParams::TypeName();
    if (p->GetName() != UCrc32(0xA6B47FACu))
        p = 0;
    else if (p->GetType() != type) {
        bBreak();
        p = 0;
    }
    const DamageParams dp=*static_cast<const DamageParams*>(p->GetData());
    return new DamageVehicle(params,dp);
}

// Original global0148A060; native CRT00888260..00888291.
Behavior::Prototype __DamageVehicle(UCrc32("DamageVehicle"),&DamageVehicle::Construct);

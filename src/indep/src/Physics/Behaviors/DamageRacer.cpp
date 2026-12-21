#include "../Behavior.h"
#include "../Behaviors/DamageVehicle.h"
#include "../../interfaces/simables/ISpikeable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../physics/PhysicsInfo.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../Main/Event.h"

class ETirePunctured : public Event
{
public:
    // Original nested type record 0x01235CCC.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        unsigned int fIndex;
    };
    ETirePunctured(HSIMABLE__* phSimable, unsigned int pIndex);
    virtual ~ETirePunctured();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    unsigned int fIndex;
};
class ETireBlown : public Event
{
public:
    // Original nested type record 0x01235348.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        unsigned int fIndex;
    };
    ETireBlown(HSIMABLE__* phSimable, unsigned int pIndex);
    virtual ~ETireBlown();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    unsigned int fIndex;
};



eTireDamage DamageRacer::GetTireDamage(unsigned int wheelId) const
{
    if(wheelId>=4) return TIRE_DAMAGE_NONE;
    return static_cast<eTireDamage>(mDamage[wheelId]);
}


unsigned int DamageRacer::GetNumBlowouts() const
{
    unsigned int count=0;
    for(unsigned int i=0;i<4;++i) if(mDamage[i]==TIRE_DAMAGE_BLOWN) ++count;
    return count;
}


bool DamageRacer::IsLightDamaged(VehicleFX::ID id) const
{
    if(!CanDamageVisuals()) return false;
    return DamageVehicle::IsLightDamaged(id);
}


DamageZone::Info DamageRacer::GetZoneDamage() const
{
    if(!CanDamageVisuals()) return DamageZone::Info();
    return DamageVehicle::GetZoneDamage();
}


bool DamageRacer::CanDamageVisuals() const
{
    if(FEDatabase && !FEDatabase->GetGameplaySettings()->Damage) return false;
    return DamageVehicle::CanDamageVisuals();
}


void DamageRacer::ResetDamage()
{
    DamageVehicle::ResetDamage();
    memset(mBlowOutTimes,0,sizeof(mBlowOutTimes));
    memset(mDamage,0,sizeof(mDamage));
}


void DamageRacer::Puncture(unsigned int wheelId)
{
    if(wheelId<4 && mDamage[wheelId]==TIRE_DAMAGE_NONE) {
        mDamage[wheelId]=TIRE_DAMAGE_PUNCTURED;
        if(Physics::Info::HasRunflatTires(GetVehicle()->GetVehicleAttributes()))
            mBlowOutTimes[wheelId]=180.0f;
        else
            mBlowOutTimes[wheelId]=0.5f;
        new ETirePunctured(GetOwner()->GetInstanceHandle(),wheelId);
    }
}


void DamageRacer::OnTaskSimulate(float dT)
{
    if(mSuspension) {
        for(unsigned int i=0;i<4;++i) {
            if(mDamage[i]==TIRE_DAMAGE_PUNCTURED && mBlowOutTimes[i]>0.0f && (mBlowOutTimes[i]-=dT)<0.0f) {
                mDamage[i]=TIRE_DAMAGE_BLOWN;
                mBlowOutTimes[i]=0.0f;
                new ETireBlown(GetOwner()->GetInstanceHandle(),i);
            }
        }
    }
    if(mShockTimer>0.0f && mSpecs->SHOCK_TIME()>0.0f) {
        float recover=dT/mSpecs->SHOCK_TIME();
        if(recover<mShockTimer) { mShockTimer-=recover; return; }
    }
    mShockTimer=0.0f;
}

// Complete original authored destructor; compiler deleting wrapper adds no source body.
DamageRacer::~DamageRacer()
{}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ISuspension.h"

void DamageRacer::OnBehaviorChange(const UCrc32& mechanic)
{
    DamageVehicle::OnBehaviorChange(mechanic);
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
    {
        GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
    }
}

#include "../PhysicsObject.h"


void bBreak();

// Native006BAD60..006BADF6; typed parameter copy is eliminated by the PC
// compiler because neither this constructor nor its base reads dp.
Behavior* DamageRacer::Construct(const BehaviorParams& params)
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
    return new DamageRacer(params,dp);
}

// Original global01490480; native CRT008882A0..008882D1.
Behavior::Prototype __DamageRacer(UCrc32("DamageRacer"),&DamageRacer::Construct);

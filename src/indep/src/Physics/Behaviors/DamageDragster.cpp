#include "../Behaviors/DamageVehicle.h"
#include "../../interfaces/simables/ISpikeable.h"


class DamageDragster : public DamageRacer {
public:
    static Behavior* Construct(const BehaviorParams&);
    ~DamageDragster() ;
    void OnCollision(const Sim::Collision::Info&) ;
protected:
    DamageDragster(const BehaviorParams&,const DamageParams&);
private:
    void CheckTotaling(const Sim::Collision::Info&);
};


void DamageDragster::OnCollision(const Sim::Collision::Info& cinfo)
{
    DamageVehicle::OnCollision(cinfo);
    CheckTotaling(cinfo);
}

DamageDragster::DamageDragster(const BehaviorParams& bp,const DamageParams& sp)
    : DamageRacer(bp,sp) {}

#include "../../Sim/SimTypes.h"
#include "../../interfaces/simables/IVehicle.h"

void DamageDragster::CheckTotaling(const Sim::Collision::Info& info)
{
    if(info.type==Sim::Collision::Info::GROUND||IsDestroyed()||GetVehicle()->IsAnimating()) return;
    const UMath::Vector3* velocity;
    const HSIMABLE owner=GetOwner()->GetInstanceHandle();
    if(info.objA==owner)
    {
        if(info.objAImmobile) return;
        velocity=&info.objAVel;
    }
    else
    {
        if(info.objB!=owner||info.objBImmobile) return;
        velocity=&info.objBVel;
    }
    const float speed=PcMagnitudeUMathVector3(*velocity);
    if(speed>0.0f&&speed>44.702999114990234f
        &&static_cast<float>(speed)-GetOwner()->GetRigidBody()->GetSpeed()>17.881200790405273f)
        Destroy();
}

// Native006B9CF0 tail-jumps to the real DamageRacer destructor.
DamageDragster::~DamageDragster() {}

void bBreak();

// Native006BAE00..006BAE96; the original trivial dp copy has no PC loads.
Behavior* DamageDragster::Construct(const BehaviorParams& params)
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
    return new DamageDragster(params,dp);
}

// Original global01492C58; native CRT008882E0..00888311.
Behavior::Prototype __DamageDragster(UCrc32("DamageDragster"),&DamageDragster::Construct);

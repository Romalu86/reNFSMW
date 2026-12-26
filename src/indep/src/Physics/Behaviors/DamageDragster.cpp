#include "../../Identifiers/Attributes.hpp"
#include "../Behaviors/DamageVehicle.h"
#include "../../interfaces/simables/ISpikeable.h"

class DamageDragster : public DamageRacer {
public:
    static Behavior* Construct(const BehaviorParams& params);
    ~DamageDragster() ;
    void OnCollision(const Sim::Collision::Info& cinfo) ;
protected:
    DamageDragster(const BehaviorParams& bp,const DamageParams& sp);
private:
    void CheckTotaling(const Sim::Collision::Info& cinfo);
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

void DamageDragster::CheckTotaling(const Sim::Collision::Info& cinfo)
{
    if(cinfo.type==Sim::Collision::Info::GROUND||IsDestroyed()||GetVehicle()->IsAnimating()) return;
    const UMath::Vector3* velocity;
    const HSIMABLE owner=GetOwner()->GetInstanceHandle();
    if(cinfo.objA==owner)
    {
        if(cinfo.objAImmobile) return;
        velocity=&cinfo.objAVel;
    }
    else
    {
        if(cinfo.objB!=owner||cinfo.objBImmobile) return;
        velocity=&cinfo.objBVel;
    }
    const float speed=PcMagnitudeUMathVector3(*velocity);
    if(speed>0.0f&&speed>44.702999114990234f
        &&static_cast<float>(speed)-GetOwner()->GetRigidBody()->GetSpeed()>17.881200790405273f)
        Destroy();
}

DamageDragster::~DamageDragster() {}

void bBreak();

Behavior* DamageDragster::Construct(const BehaviorParams& params)
{
    const Sim::Param* simulationParams = &params.fparams;
    const UCrc32 type = DamageParams::TypeName();
    if (simulationParams->GetName() != UCrc32(WORLD_ATTRIBUTE_KEY_BASE_PARAMETER))
        simulationParams = 0;
    else if (simulationParams->GetType() != type) {
        bBreak();
        simulationParams = 0;
    }
    const DamageParams dp=*static_cast<const DamageParams*>(simulationParams->GetData());
    return new DamageDragster(params,dp);
}

Behavior::Prototype __DamageDragster(UCrc32("DamageDragster"),&DamageDragster::Construct);

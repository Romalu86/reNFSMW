#include "../Behaviors/DamageVehicle.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simactivities/INIS.h"
class DamageCopCar : public DamageVehicle {
public:
    static Behavior* Construct(const BehaviorParams&);
    bool OnTask(HSIMTASK,float) ;
    void ResetDamage() ;
protected:
    DamageCopCar(const BehaviorParams&,const DamageParams&);
    ~DamageCopCar() ;
    void OnImpact(const UMath::Vector3&,const UMath::Vector3&,float,float,const SimSurface&,ISimable*) ;
private:
    void CheckUpright(float);
    float mFlippedOver;
    HSIMTASK mThinkTask;
};


void DamageCopCar::ResetDamage()
{
    DamageVehicle::ResetDamage();
    mFlippedOver=0.0f;
}


DamageCopCar::DamageCopCar(const BehaviorParams& bp,const DamageParams& dp) : DamageVehicle(bp,dp)
{
    mFlippedOver=0.0f;
    mThinkTask=AddTask(UCrc32("Physics"),0.100000001490116119384765625f,0.0f,Sim::TASK_FRAME_VARIABLE);
}


DamageCopCar::~DamageCopCar() { RemoveTask(mThinkTask); }


bool DamageCopCar::OnTask(HSIMTASK htask,float dT)
{
    if(htask==mThinkTask)
    {
        if(!IsDestroyed() && !GetVehicle()->IsAnimating() && !INIS::Exists() && !IsPaused())CheckUpright(dT);
        return true;
    }
    return Sim::Object::OnTask(htask,dT);
}

#include "RigidBody.h"

void DamageCopCar::OnImpact(const UMath::Vector3& position,const UMath::Vector3& velocity,
    float force,float impulse,const SimSurface& surface,ISimable* other)
{
    if(other&&static_cast<int>(other->GetSimableType())==2)
    {
        IDynamicsEntity* entity=other->PcQueryInterface<IDynamicsEntity>();
        if(entity&&(entity->IsImmobile()||entity->GetMass()>2000.0f))
            DamageVehicle::OnImpact(position,velocity,force,impulse,surface,other);
        return;
    }
    DamageVehicle::OnImpact(position,velocity,force,impulse,surface,other);
}

#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/ICause.h"
#include "../../interfaces/simmodels/IModel.h"

// Native006B18E0..006B1A15; original own scope01495088.
void DamageCopCar::CheckUpright(float dT)
{
    bool flippedover=false;
    ISuspension* suspension;
    GetOwner()->PcQueryInterface(&suspension);
    if(!suspension)return;
    ICollisionBody* body;
    GetOwner()->PcQueryInterface(&body);
    if(!body||!body->IsModeling())return;
    if(static_cast<unsigned int>(suspension->GetNumWheelsOnGround())!=suspension->GetNumWheels())
    {
        const UMath::Vector3& up=body->GetUpVector();
        const UMath::Vector4& normal=body->GetGroundNormal();
        const float dot=((normal.z)*up.z+
                               (normal.y)*up.y)+
                               (up.x)*normal.x;
        if(dot<0.5f&&up.y<0.5f)
        {
            mFlippedOver=static_cast<float>((dT)+mFlippedOver);
            flippedover=true;
        }
        else mFlippedOver=0.0f;
    }
    else mFlippedOver=0.0f;
    if(mFlippedOver>6.0f)Destroy();
    if(flippedover)
    {
        ICause* cause=ICause::FindInstance(GetOwner()->GetModel()->GetCausality());
        if(cause&&PcCompareCOMIdentity(cause,IVehicle::First(VEHICLE_PLAYERS)))Destroy();
    }
}

void bBreak();

// Native006BAF40..006BAFD6; all constructors in this chain ignore dp.
Behavior* DamageCopCar::Construct(const BehaviorParams& params)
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
    return new DamageCopCar(params,dp);
}

// Original global0149444C; native CRT00888360..00888391.
Behavior::Prototype __DamageCopCar(UCrc32("DamageCopCar"),&DamageCopCar::Construct);

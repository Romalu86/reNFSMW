#include "../../Identifiers/Attributes.hpp"
#include "../../physics/behaviors/rbvehicle.h"

class RBCop : public RBVehicle {
public:
    static Behavior* Construct(const BehaviorParams& params);
protected:
    RBCop(const BehaviorParams& bp,const RBComplexParams& params);
    ~RBCop() ;
    void ModifyCollision(const RigidBody& other,const Dynamics::Collision::Plane& plane,Dynamics::Collision::Moment& myMoment) ;
    void ModifyCollision(const SimSurface& other,const Dynamics::Collision::Plane& plane,Dynamics::Collision::Moment& myMoment) ;
};

RBCop::RBCop(const BehaviorParams& bp,const RBComplexParams& params)
    : RBVehicle(bp,params) {}

RBCop::~RBCop() {}

void RBCop::ModifyCollision(const RigidBody& other,const Dynamics::Collision::Plane& plane,Dynamics::Collision::Moment& myMoment)
{
    RBVehicle::ModifyCollision(other,plane,myMoment);
}

void RBCop::ModifyCollision(const SimSurface& other,const Dynamics::Collision::Plane& plane,Dynamics::Collision::Moment& myMoment)
{
    RBVehicle::ModifyCollision(other,plane,myMoment);
}

#include "../VehicleBehaviors.h"
void bBreak();

#pragma inline_depth(1)
Behavior* RBCop::Construct(const BehaviorParams& params)
{
    const UCrc32 type=RBComplexParams::TypeName();
    const Sim::Param* simulationParams=0;
    if (params.fparams.GetName()==UCrc32(WORLD_ATTRIBUTE_KEY_BASE_PARAMETER))
    {
        if (params.fparams.GetType()==type)
            simulationParams=&params.fparams;
        else
            bBreak();
    }
    const RBComplexParams rp=*static_cast<const RBComplexParams*>(simulationParams->GetData());
    return new RBCop(params,rp);
}
#pragma inline_depth()

Behavior::Prototype __RBCop(UCrc32("RBCop"),&RBCop::Construct);

#include "../../world/RaceParameters.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../Gameplay/GRaceStatus.h"
#include <cmath>

class RBRemote : public RBVehicle
{
public:
    static Behavior* Construct(const BehaviorParams& params);
protected:
    RBRemote(const BehaviorParams& bp,const RBComplexParams& params)
        : RBVehicle(bp,params) {}
    bool CanCollideWith(const RigidBody& other) const;
    void SetInvulnerability(eInvulnerablitiy state,float timeValue) {}
    eInvulnerablitiy GetInvulnerability() const { return INVULNERABLE_NONE; }
};

Behavior* RBRemote::Construct(const BehaviorParams& params)
{
    const UCrc32 type=RBComplexParams::TypeName();
    const Sim::Param* simulationParams=0;
    if(params.fparams.GetName()==UCrc32(WORLD_ATTRIBUTE_KEY_BASE_PARAMETER)) {
        if(params.fparams.GetType()==type)
            simulationParams=&params.fparams;
        else
            bBreak();
    }
    if(!simulationParams) return 0;
    const RBComplexParams rp=*static_cast<const RBComplexParams*>(simulationParams->GetData());
    return new RBRemote(params,rp);
}

inline float GRacerInfo::GetPctLapComplete() const
{
    return mPctLapComplete;
}

bool RBRemote::CanCollideWith(const RigidBody& other) const
{
    ISimable* simable=other.GetOwner();
    if(simable && simable->GetSimableType()==SIMABLE_VEHICLE) {
        if(TheRaceParameters.nMaxCops>0) return true;
        if(!FEDatabase->GetOnlineSettings()->CollisionDetection) return false;
        GRacerInfo* self=GRaceStatus::Get().GetRacerInfo(RigidBody::GetOwner());
        if(self) {
            GRacerInfo* racer=GRaceStatus::Get().GetRacerInfo(simable);
            if(racer) {
                const double a=self->GetPctLapComplete()*static_cast<double>(0.01f)+self->GetLapsCompleted();
                const double b=racer->GetPctLapComplete()*static_cast<double>(0.01f)+racer->GetLapsCompleted();
                if(std::fabs(static_cast<float>(a-b))>0.5f) return false;
            }
        }
    }
    return RBVehicle::CanCollideWith(other);
}

#pragma bss_seg(push, ".bss$NET")
Behavior::Prototype __RBRemote(UCrc32("RBRemote"),&RBRemote::Construct);
#pragma bss_seg(pop)

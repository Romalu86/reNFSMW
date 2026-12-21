#include "../../physics/behaviors/rbvehicle.h"

// Original CPP-local class; no added storage or complete allocation ABI claim.
class RBCop : public RBVehicle {
public:
    static Behavior* Construct(const BehaviorParams& bp);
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

// Native006B96C0..006B97B5; the copied parameter object and nonthrowing
// behavior allocation retain the original failure and exception paths.
#pragma inline_depth(1)
Behavior* RBCop::Construct(const BehaviorParams& params)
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
    return new RBCop(params,rp);
}
#pragma inline_depth()

// Original named registration; native static initializer008880A0..008880D1.
Behavior::Prototype __RBCop(UCrc32("RBCop"),&RBCop::Construct);

#include "../../world/RaceParameters.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../Gameplay/GRaceStatus.h"
#include <cmath>

// PC 006B8650 and 006B97F0. The remote body has no additional storage.
class RBRemote : public RBVehicle
{
public:
    static Behavior* Construct(const BehaviorParams& params);
protected:
    RBRemote(const BehaviorParams& bp,const RBComplexParams& params)
        : RBVehicle(bp,params) {}
    bool CanCollideWith(const RigidBody& other) const;
    void SetInvulnerability(eInvulnerablitiy,float) {}
    eInvulnerablitiy GetInvulnerability() const { return INVULNERABLE_NONE; }
};

Behavior* RBRemote::Construct(const BehaviorParams& params)
{
    const UCrc32 type=RBComplexParams::TypeName();
    const Sim::Param* p=0;
    if(params.fparams.GetName()==UCrc32(0xA6B47FACu)) {
        if(params.fparams.GetType()==type)
            p=&params.fparams;
        else
            bBreak();
    }
    if(!p) return 0;
    const RBComplexParams rp=*static_cast<const RBComplexParams*>(p->GetData());
    return new RBRemote(params,rp);
}

inline float GRacerInfo::GetPctLapComplete() const
{
    return mPctLapComplete;
}

// PC 0069B740. With cops enabled the collision rule precedes the
// per-session option. Otherwise ignore racers over half a lap apart.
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

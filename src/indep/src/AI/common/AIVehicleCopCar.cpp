#include "../AIVehicleCopCar.h"

// Original authored lifecycle; native base boundaries remain original declarations.
AIVehicleCopCar::AIVehicleCopCar(const BehaviorParams& bp)
    : AIVehiclePursuit(bp),mLOSAngleFront(-0.3f),mPerpHiddenFromMe(false)
{}

AIVehicleCopCar::~AIVehicleCopCar() {}

#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simactivities/ICopMgr.h"

void AIVehicleCopCar::WatchForPerps()
{
    if(GetInPursuit()) return;
    for(IVehicle* const* it=IVehicle::GetList(VEHICLE_PLAYERS).begin();
        it!=IVehicle::GetList(VEHICLE_PLAYERS).end();++it)
        if(CheckForPursuit(*it)) return;
    if(!ICopMgr::Exists() || !ICopMgr::Get()->CanPursueRacers()) return;
    for(IVehicle* const* it=IVehicle::GetList(VEHICLE_RACERS).begin();
        it!=IVehicle::GetList(VEHICLE_RACERS).end();++it) {
        IVehicle* vehicle=*it;
        const DriverClass driver=vehicle->GetDriverClass();
        if(driver!=DRIVER_HUMAN && driver!=DRIVER_REMOTE && CheckForPursuit(vehicle)) return;
    }
}

#include "../AITarget.h"
#include "../../interfaces/simables/IRigidBody.h"

bool AIVehicleCopCar::IsTetheredToTarget(UTL::COM::IUnknown* object)
{
    if(!GetTarget()->IsValid()) return false;
    ISimable* target=GetTarget()->GetSimable();
    if(target && object && PcCompareCOMIdentity(target,object)) return false;
    if(!GetInPursuit()) return false;
    if(GetSimable()->GetRigidBody()->GetSpeedXZ()<22.351499557495117f) return false;
    if(GetTarget()->GetDistTo()>50.0f) return false;
    UMath::Vector3 forwardVector;
    GetSimable()->GetRigidBody()->GetForwardVector(forwardVector);
    const UMath::Vector3& direction=GetTarget()->GetDirTo();
    const float dot=((forwardVector.z)*direction.z+(forwardVector.y)*direction.y)+(forwardVector.x)*direction.x;
    return dot<-0.20000000298023224f;
}

// Complete native vehicle behavior chain; current typed code/data owners only.
#include "../VehicleBehaviorBindings.hpp"

Behavior* AIVehicleCopCar::Construct(const BehaviorParams& bp) { return new AIVehicleCopCar(bp); }
Behavior::Prototype __AIVehicleCopCar(UCrc32("AIVehicleCopCar"),&AIVehicleCopCar::Construct);

bool AIVehicleCopCar::CanSeeTarget(AITarget* target)
{
    bool isperphidden=false;
    ISimable* targetSimable=target->GetSimable();
    IPerpetrator* iperp=targetSimable?targetSimable->PcQueryInterface<IPerpetrator>():0;
    if (iperp && iperp->IsHiddenFromCars())
    {
        isperphidden=true;
        if (mPerpHiddenFromMe) return false;
    }
    mPerpHiddenFromMe=false;
    IPursuit* ipursuit=GetPursuit();
    float frontDist=150.0f,rearDist=50.0f;
    if (ipursuit && iperp)
    {
        Attrib::Gen::pursuitlevels* pursuitLevels=iperp->GetPursuitLevelAttrib();
        if (pursuitLevels)
        {
            const float distance=pursuitLevels->frontLOSdistance();
            const float rear=pursuitLevels->rearLOSdistance();
            if (!(distance<0.0f)) { frontDist=distance;rearDist=rear; }
        }
    }
    const UMath::Vector3 targetPosition=target->GetPosition();
    UMath::Vector3 forwardVector;
    GetOwner()->GetRigidBody()->GetForwardVector(forwardVector);
    const UMath::Vector3 position=GetOwner()->GetRigidBody()->GetPosition();
    UMath::Vector3 dirToTarget;
    PcSubtractUMathVector3(targetPosition,position,dirToTarget);
    PcNormalizeUMathVector3Threshold(dirToTarget,dirToTarget);
    const float dx=position.x-targetPosition.x;
    const float dy=position.y-targetPosition.y;
    const float dz=position.z-targetPosition.z;
    const float distance=rsqrt((dz*dz+dy*dy)+dx*dx);
    bool isoutofsight=distance>=frontDist;
    if (!isoutofsight && distance>=rearDist)
    {
        const long double dot=(static_cast<long double>(forwardVector.z)*dirToTarget.z+static_cast<long double>(forwardVector.y)*dirToTarget.y)+static_cast<long double>(forwardVector.x)*dirToTarget.x;
        isoutofsight=dot<=mLOSAngleFront;
    }
    if (!isoutofsight && (!ipursuit || ipursuit->PursuitMeterCanShowBusted()))
    {
        UMath::Vector4 posToDest[2]={
            {position.x,position.y+0.5f,position.z,1.0f},
            {targetPosition.x,targetPosition.y+0.5f,targetPosition.z,1.0f}};
        WCollisionMgr::WorldCollisionInfo cInfo;
        WCollisionMgr world(0,3);
        if (!world.CheckHitWorld(posToDest,cInfo,3)) return true;
    }
    if (isperphidden) mPerpHiddenFromMe=true;
    return false;
}

#include "../../Sim/Simulation.h"

bool AIVehicleCopCar::CheckForPursuit(IVehicle* vehicle)
{
    ISimable* targetSimable=vehicle->GetSimable();
    IPerpetrator* perpetrator=vehicle->PcQueryInterface<IPerpetrator>();
    if (!perpetrator) return false;
    AITarget candidate(GetSimable());
    candidate.Aquire(targetSimable);
    if (!CanSeeTarget(&candidate)) return false;
    IVehicleAI* vehicleAI=vehicle->PcQueryInterface<IVehicleAI>();
    const float trafficHitTime=perpetrator->GetLastTrafficHitTime();
    const bool recentTrafficCollision=trafficHitTime>0.0f && Sim::GetTime()-trafficHitTime<1.0f;
    const bool call911=perpetrator->Get911CallTime()>0.0f;
    const bool pursued=vehicleAI && vehicleAI->GetPursuit();
    const int heat=static_cast<int>(perpetrator->GetHeat());
    if (!pursued && !call911 && !recentTrafficCollision && heat<4 && vehicle->GetSpeed()<29.056772232055664f)
        return false;
    GetTarget()->Aquire(targetSimable);
    return true;
}

void AIVehicleCopCar::Update(float dT)
{
    const bool emulated=GetVehicle()->GetPhysicsMode()==PHYSICS_MODE_EMULATED;
    if (GetVehicle()->IsOffWorld())
    {
        if (!emulated) EnableSimplePhysics();
    }
    else if (emulated)
    {
        UMath::Vector3 forward;
        GetSimable()->GetRigidBody()->GetForwardVector(forward);
        UMath::Vector3 position=GetSimable()->GetRigidBody()->GetPosition();
        position.y+=1.5f;
        if (!GetVehicle()->SetVehicleOnGround(position,forward))
            GetVehicle()->SetVehicleOnGround(position,forward);
        DisableSimplePhysics();
    }
    AIVehiclePursuit::Update(dT);
    UpdateSpawnTimer(dT);
    UpdateReverseOverride(dT);
    if (mTarget->IsValid()) mDrivableToTargetPos=!WorldCollision(GetPosition(),mTarget->GetPosition());
    UpdateRoadNavInfo();
    if (GetGoal()) GetGoal()->Update(dT);
    WatchForPerps();
}

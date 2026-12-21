#include "ECollision.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICause.h"
#include "../../Sim/Simulation.h"

// Native00637D30..00637E6C; original ECollision.cpp destructor scope.
#pragma optimize("w", on)
ECollision::~ECollision()
{
    ISimable* bodyA=ISimable::FindInstance(fInfo.objA);
    if(!bodyA)
        return;
    ISimable* bodyB=0;
    if(fInfo.type==Sim::Collision::Info::OBJECT)
        bodyB=ISimable::FindInstance(fInfo.objB);
    Sim::Collision::Info cinfo=fInfo;
    Sim::Collision::Respond(cinfo);
    if(cinfo.type!=Sim::Collision::Info::OBJECT || !bodyB)
        return;

    const HCAUSE hcauseA=bodyA->GetCausality();
    const HCAUSE hcauseB=bodyB->GetCausality();
    ISimable* causer;
    ISimable* causee;
    HCAUSE hrootcause;
    if (!hcauseA)
    {
        if(!hcauseB)
            return;
        causer=bodyB;
        causee=bodyA;
        hrootcause=hcauseB;
    }
    else
    {
        if(hcauseB)
            return;
        causer=bodyA;
        causee=bodyB;
        hrootcause=hcauseA;
    }
    if(causer && causee)
    {
        ICause* irootcause=ICause::FindInstance(hrootcause);
        if(irootcause)
            irootcause->OnCausedCollision(cinfo,causer,causee);
    }
}
#pragma optimize("", on)


const char* ECollision::GetEventName() const { return "ECollision"; }


ECollision::ECollision(Sim::Collision::Info pInfo)
    : Event(144),fInfo(pInfo)
{
}

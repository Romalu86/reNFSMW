#pragma once
#include "../../../bware/inc/bMath.hpp"
#include "../../world/Damagezones.h"
class IVehiclePartDamageBehaviour
{
public:
    
    virtual ~IVehiclePartDamageBehaviour() {}
    virtual void Init()=0;
    virtual void Reset()=0;
    virtual void Update(bMatrix4*)=0;
    virtual void Pose(bMatrix4*)=0;
    virtual void DamageVehicle(const DamageZone::Info&)=0;
    virtual bMatrix4* GetPartMatrix(unsigned int)=0;
    virtual bool IsPartHidden(unsigned int)=0;
    virtual void HidePart(unsigned int)=0;
    virtual void UnitTest()=0;
};

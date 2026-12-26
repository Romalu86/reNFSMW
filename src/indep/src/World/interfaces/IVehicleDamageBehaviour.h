#pragma once
#include "../../../bware/inc/bMath.hpp"
#include "../../world/Damagezones.h"
class IVehiclePartDamageBehaviour
{
public:

    virtual ~IVehiclePartDamageBehaviour() {}
    virtual void Init()=0;
    virtual void Reset()=0;
    virtual void Update(bMatrix4* matrix)=0;
    virtual void Pose(bMatrix4* matrix)=0;
    virtual void DamageVehicle(const DamageZone::Info& damageInfo)=0;
    virtual bMatrix4* GetPartMatrix(unsigned int slotId)=0;
    virtual bool IsPartHidden(unsigned int slotId)=0;
    virtual void HidePart(unsigned int partKey)=0;
    virtual void UnitTest()=0;
};

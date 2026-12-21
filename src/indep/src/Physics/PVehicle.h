#pragma once
#include "../Sim/SimTypes.h"
class IVehicleCache;
class FECustomizationRecord;
namespace Physics { namespace Info { struct Performance; } }

// Original VehicleParams type and owning header. Complete native constructor in PVehicle.cpp (R26).
struct VehicleParams : Sim::Param
{
    DriverClass carClass;
    unsigned int carType;
    const UMath::Vector3& initialVec;
    const UMath::Vector3& initialPos;
    const FECustomizationRecord* customization;
    IVehicleCache* VehicleCache;
    const Physics::Info::Performance* matched;
    unsigned int Flags;
    VehicleParams(IVehicleCache*,DriverClass,unsigned int,const UMath::Vector3&,const UMath::Vector3&,unsigned int,const FECustomizationRecord*,const Physics::Info::Performance*);
    static UCrc32 TypeName();
};

// PC 004040F0; original named local value and exact string literal.
inline UCrc32 VehicleParams::TypeName()
{
    static UCrc32 value("VehicleParams");
    return value;
}

#pragma once
#include "../Sim/SimTypes.h"
class IVehicleCache;
class FECustomizationRecord;
namespace Physics { namespace Info { struct Performance; } }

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
    VehicleParams(IVehicleCache* cache,DriverClass driver,unsigned int type,const UMath::Vector3& vector,const UMath::Vector3& position,unsigned int flags,const FECustomizationRecord* customizationRecord,const Physics::Info::Performance* performance);
    static UCrc32 TypeName();
};

inline UCrc32 VehicleParams::TypeName()
{
    static UCrc32 value("VehicleParams");
    return value;
}

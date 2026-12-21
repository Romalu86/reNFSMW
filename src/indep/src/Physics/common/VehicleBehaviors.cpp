
#include "../VehicleBehaviors.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"

VehicleBehavior::VehicleBehavior(const BehaviorParams& bp,unsigned int num_interfaces)
    : Behavior(bp,num_interfaces),mVehicle(0)
{
    GetOwner()->PcQueryInterface<IVehicle>(&mVehicle);
}

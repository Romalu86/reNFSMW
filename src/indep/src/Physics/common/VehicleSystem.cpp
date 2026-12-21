#include "../../Sim/SimSubSystem.h"

namespace VehicleSystem {

// Original ELF _13VehicleSystem$ENABLE_ROLL_STOPS_THRESHOLD; native8F8760.
float ENABLE_ROLL_STOPS_THRESHOLD=0.20000000298023224f;

// Original global013B7D90, PS2 storage0061C790; native008F876C.
float PAD_DEAD_ZONE=0.05000000074505806f;

// Native006717E0 is RET. The callback identity is independently established by
// the VehicleSystem registry and original own procedure013BAB38.
void Init()
{
}

// Native0066A5E0 is RET; original own procedure013BABB0.
void Shutdown()
{
}

}

// Original global013B7E2C; native initialized storage8F88FC and CRT887910.
Sim::SubSystem _Physics_System_VehicleSystem(
    "VehicleSystem", &VehicleSystem::Init, &VehicleSystem::Shutdown);

#include "../../Sim/SimSubSystem.h"

namespace VehicleSystem {

float ENABLE_ROLL_STOPS_THRESHOLD=0.20000000298023224f;

float PAD_DEAD_ZONE=0.05000000074505806f;

void Init()
{
}

void Shutdown()
{
}

}

Sim::SubSystem _Physics_System_VehicleSystem(
    "VehicleSystem", &VehicleSystem::Init, &VehicleSystem::Shutdown);

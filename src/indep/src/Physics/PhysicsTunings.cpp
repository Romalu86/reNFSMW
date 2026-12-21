#include "PhysicsTunings.h"

namespace Physics {
// Original static identifier/type: PS2 23:0143F5DC, seven float[2] rows.
// PC 008A9350..008A9388. Both callers retain the unchecked path index.
static const float TuningLimits[7][2] = {
    {-1.0f,1.0f},{-1.0f,1.0f},{-1.0f,1.0f},{-1.0f,1.0f},
    {-1.0f,1.0f},{-1.0f,1.0f},{-1.0f,1.0f}
};

// PC 0066CA10..0066CA1C; own PS2 LowerLimit record 013F2A28.
float Tunings::LowerLimit(Path path) { return TuningLimits[path][0]; }

// PC 0066CA20..0066CA2C; own PS2 UpperLimit record 013F2AA0.
float Tunings::UpperLimit(Path path) { return TuningLimits[path][1]; }
}

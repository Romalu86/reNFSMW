#include <cstring>
#pragma once
namespace Physics {
struct Tunings
{
    enum Path { STEERING, HANDLING, BRAKES, RIDEHEIGHT, AERODYNAMICS, NOS, INDUCTION, MAX_TUNINGS };
    static float LowerLimit(Path path);
    static float UpperLimit(Path path);
    Tunings();
    void Default();
    float Value[7];
};
}

inline Physics::Tunings::Tunings() { Default(); }

inline void Physics::Tunings::Default() { std::memset(this, 0, sizeof(*this)); }

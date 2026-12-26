#include "../../Identifiers/MathValues.hpp"
#include "../../Identifiers/EngineLimits.hpp"
#include "../SimRandom.h"

SimRandom::SimRandom() : randSeed(123456789u) {}

SimRandom::~SimRandom() {}

void SimRandom::Reset()
{
    fastRandom=SIM_RANDOM_INITIAL_SEED;
    randtemp=0;
    numRandCalls=0;
    const int iterations=static_cast<int>(randSeed%50u);
    for (int i=0;i<iterations;++i) SimRandom_Generate();
}

int SimRandom::SimRandom_Generate()
{
    ++numRandCalls;
    randtemp=randSeed*fastRandom;
    fastRandom=randtemp&SIM_RANDOM_STATE_MASK;
    return (randtemp>>8)&SIM_RANDOM_SAMPLE_MASK_UINT;
}

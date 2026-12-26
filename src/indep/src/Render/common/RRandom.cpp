#include "../../Identifiers/MathValues.hpp"
#include "../../Identifiers/EngineLimits.hpp"
#include "../Common/RRandom.h"

unsigned int RRandom::fastRandom=SIM_RANDOM_INITIAL_SEED;
unsigned int RRandom::randSeed=1u;

void RRandom::StartUp(unsigned int seeder)
{
    unsigned int count=seeder%500u;
    randSeed=123456789u;
    fastRandom=987654321u;
    while(count) {
        fastRandom=(fastRandom*randSeed)&SIM_RANDOM_STATE_MASK;
        --count;
    }
}

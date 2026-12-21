#include "../SimRandom.h"


SimRandom::SimRandom() : randSeed(123456789u) {}


SimRandom::~SimRandom() {}


void SimRandom::Reset()
{
    fastRandom=0xF874AF01u;
    randtemp=0;
    numRandCalls=0;
    const int iterations=static_cast<int>(randSeed%50u);
    for (int i=0;i<iterations;++i) SimRandom_Generate();
}


int SimRandom::SimRandom_Generate()
{
    ++numRandCalls;
    randtemp=randSeed*fastRandom;
    fastRandom=randtemp&0xFFFFu;
    return (randtemp>>8)&0xFFFFu;
}

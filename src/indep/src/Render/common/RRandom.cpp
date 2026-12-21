#include "../Common/RRandom.h"

// Original static members; native initialized words00901ACC/00901AD0.
unsigned int RRandom::fastRandom=0xF874AF01u;
unsigned int RRandom::randSeed=1u;

// Native006E7980..006E79C5. Wraparound multiplication and low16 storage are intentional.
void RRandom::StartUp(unsigned int seed)
{
    unsigned int count=seed%500u;
    randSeed=123456789u;
    fastRandom=987654321u;
    while(count) {
        fastRandom=(fastRandom*randSeed)&0xFFFFu;
        --count;
    }
}

#pragma once

// Complete original PC payload: four unsigned 32-bit words at 0,4,8,12.
// Seed-only construction is intentional: PC does not initialize the other words.
class SimRandom {
    friend struct CopManagerBindings;
    friend struct SpawnManagerBindings;
public:
    SimRandom();
    ~SimRandom();
    void SetSeed(unsigned int);
    void Reset();
    float _SimRandom_Float();
    float _SimRandom_FloatRange(float);
    int _SimRandom_IntRange(int);
    int _SimRandom_32Bit();
    int GetNumCalls();
private:
    int SimRandom_Generate();
    unsigned int fastRandom;
    unsigned int randtemp;
    unsigned int randSeed;
    unsigned int numRandCalls;
};


inline float SimRandom::_SimRandom_Float()
{
    return static_cast<float>(SimRandom_Generate())*(1.0f/65536.0f);
}


inline float SimRandom::_SimRandom_FloatRange(float range)
{
    return (SimRandom_Generate()*range)*(1.0f/65536.0f);
}


inline int SimRandom::_SimRandom_IntRange(int range)
{
    return (range*SimRandom_Generate())>>16;
}

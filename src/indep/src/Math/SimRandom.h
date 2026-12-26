#pragma once

class SimRandom {
    friend struct CopManagerBindings;
    friend struct SpawnManagerBindings;
public:
    SimRandom();
    ~SimRandom();
    void SetSeed(unsigned int seed);
    void Reset();
    float _SimRandom_Float();
    float _SimRandom_FloatRange(float range);
    int _SimRandom_IntRange(int range);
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

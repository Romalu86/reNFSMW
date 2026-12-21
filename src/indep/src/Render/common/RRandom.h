#pragma once

class EFireRandomTrigger;
class ERandomEventList;
class RRandom
{
public:
    static void StartUp(unsigned int seed);
private:
    // Shared native owners; the friends preserve existing complete inline callers.
    // The friend syntax is a source integration choice, not a recovered source-text claim.
    friend class EFireRandomTrigger;
    friend class ERandomEventList;
    static unsigned int fastRandom;
    static unsigned int randSeed;
};

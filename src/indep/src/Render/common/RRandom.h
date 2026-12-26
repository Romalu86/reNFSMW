#pragma once

class EFireRandomTrigger;
class ERandomEventList;
class RRandom
{
public:
    static void StartUp(unsigned int seeder);
private:

    friend class EFireRandomTrigger;
    friend class ERandomEventList;
    static unsigned int fastRandom;
    static unsigned int randSeed;
};

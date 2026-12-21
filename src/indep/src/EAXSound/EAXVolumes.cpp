#include "../misc/mwattribusertypes.h"


int GetRoadNoiseTransitionVol(FXROADNOISE_TRANSITION ID)
{
    switch (static_cast<int>(ID)) {
    case 0: case 1: return 12000;
    case 2: return 24500;
    default: return 32767;
    }
}

// Original RoadNoiseVolumes[9], native data at 008EE65C.
int RoadNoiseVolumes[9] = {15000, 24000, 32000, 24000, 24000, 12000, 19000, 32500, 32500};

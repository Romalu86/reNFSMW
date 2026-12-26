#pragma once
#include "attribsys.h"

enum eDRIVE_BY_TYPE;

struct CollisionStream {
    Attrib::RefSpec StreamMoment;
    unsigned char Threshold;
};
struct UpgradeSpecs {
    Attrib::RefSpec Item;
    unsigned char Level;
};

enum eCURVETYPE
{
    LINEAR=0, PARABOLIC=1, INV_PARABOLIC=2, SINUSOID=3, POWER=4, EQ_PWR_SQ=5
};

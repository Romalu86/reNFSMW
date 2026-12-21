#pragma once
#include "attribsys.h"

// Original 32-bit enum type. Platform-specific enumerator coverage remains pending.
enum eDRIVE_BY_TYPE;

// PC copy routines 00633940 and 00633B30 copy RefSpec plus one byte.
struct CollisionStream {
    Attrib::RefSpec StreamMoment;
    unsigned char Threshold;
};
struct UpgradeSpecs {
    Attrib::RefSpec Item;
    unsigned char Level;
};
static_assert(sizeof(CollisionStream) == 16, "PC CollisionStream");
static_assert(sizeof(UpgradeSpecs) == 16, "PC UpgradeSpecs");

enum eCURVETYPE
{
    LINEAR=0, PARABOLIC=1, INV_PARABOLIC=2, SINUSOID=3, POWER=4, EQ_PWR_SQ=5
};

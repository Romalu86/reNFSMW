#pragma once
#include "attribsys.h"

// PC 00633BD0 copies Goal at +0 and RefSpec Reaction at +4.
struct AICollisionReactionRecord {
    unsigned int Goal;
    Attrib::RefSpec Reaction;
};
static_assert(sizeof(AICollisionReactionRecord) == 16, "PC AICollisionReactionRecord");

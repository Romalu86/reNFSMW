#pragma once

#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"

// Existing temporary SDK identity. Native initialization88D9F0 calls the same
// mutex constructor7EC196 (clear28) as the proven RealSystem provider. Buddy
// connect79E3AA calls Create7EC1A7; disconnect790F81 calls Destroy7EC1B2;
// update78C652/78C66C uses Lock7EC1BD/Unlock7EC1C8. Reuse that exact provider.
// The original spelling of this particular owning global remains unconfirmed.
typedef RealSystem::Mutex PCMutexBoundary;

extern PCMutexBoundary pcBuddyMutex;

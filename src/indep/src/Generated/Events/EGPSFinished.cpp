#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;

class WTrigger;
struct HSIMABLE__;
struct HMODEL__;
class GRuntimeInstance;
class IPlayer;
class GRacerInfo;
class GMarker;
class GMilestone;
namespace CARP { struct Trigger; struct CollisionObject; }
namespace Physics { struct Tunings; }
namespace UTL { namespace COM { class IUnknown; } }

#pragma optimize("w", on)
EGPSFinished::EGPSFinished()
    : Event(16)
{
}
#pragma optimize("", on)

EGPSFinished::~EGPSFinished()
{
}

const char* EGPSFinished::GetEventName() const
{
    return "EGPSFinished";
}

void EGPSFinished_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EGPSFinished) + 15U) & ~15U;
    if (memory)
        ::new (memory) EGPSFinished();
}

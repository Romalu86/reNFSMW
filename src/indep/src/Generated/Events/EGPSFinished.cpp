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

// Declaration names: PS2 type record 0x01201D60.


// PC 0x006222E0; PS2 procedure 0x01201D90.
#pragma optimize("w", on)
EGPSFinished::EGPSFinished()
    : Event(16)
{
}
#pragma optimize("", on)

// PC 0x006222F0; PS2 procedure 0x01201E98.
EGPSFinished::~EGPSFinished()
{
}

// PC 0x00622300; PS2 procedure 0x01201F1C.
const char* EGPSFinished::GetEventName() const
{
    return "EGPSFinished";
}


// PC 0x0062CEA0; PS2 procedure 0x01201F94.
void EGPSFinished_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EGPSFinished) + 15U) & ~15U;
    if (memory)
        ::new (memory) EGPSFinished();
}

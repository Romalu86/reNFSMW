#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../frontend/fenginterfaces/FEngInterface.hpp"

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

// Declaration names: PS2 type record 0x01221CC8.
class ERaceSheetOff : public Event
{
public:
    // Original nested type record 0x01221CBC.
    struct StaticData : public Event::StaticData
    {
    };
    ERaceSheetOff();
    virtual ~ERaceSheetOff();
    virtual const char* GetEventName() const;
};

// PC00624300..0062434E.
#pragma optimize("w", on)
ERaceSheetOff::~ERaceSheetOff()
{
    cFEng::Get()->QueuePackagePop(0);
}
#pragma optimize("", on)

// PC 0x006242F0; PS2 procedure 0x01221CF8.
ERaceSheetOff::ERaceSheetOff()
    : Event(16)
{
}

// PC 0x00624350; PS2 procedure 0x01221F2C.
const char* ERaceSheetOff::GetEventName() const
{
    return "ERaceSheetOff";
}


// PC 0x0062FF80; PS2 procedure 0x01221FA4.
void ERaceSheetOff_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ERaceSheetOff) + 15U) & ~15U;
    if (memory)
        ::new (memory) ERaceSheetOff();
}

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

class ERaceSheetOff : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ERaceSheetOff();
    virtual ~ERaceSheetOff();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
ERaceSheetOff::~ERaceSheetOff()
{
    cFEng::Get()->QueuePackagePop(0);
}
#pragma optimize("", on)

ERaceSheetOff::ERaceSheetOff()
    : Event(16)
{
}

const char* ERaceSheetOff::GetEventName() const
{
    return "ERaceSheetOff";
}

void ERaceSheetOff_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ERaceSheetOff) + 15U) & ~15U;
    if (memory)
        ::new (memory) ERaceSheetOff();
}

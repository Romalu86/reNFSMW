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

class EWorldMapOff : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EWorldMapOff();
    virtual ~EWorldMapOff();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EWorldMapOff::~EWorldMapOff()
{
    if(cFEng::Get()->IsPackagePushed("WorldMapMain.fng"))
        cFEng::Get()->QueuePackagePop(0);
}
#pragma optimize("", on)

EWorldMapOff::EWorldMapOff()
    : Event(16)
{
}

const char* EWorldMapOff::GetEventName() const
{
    return "EWorldMapOff";
}

void EWorldMapOff_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EWorldMapOff) + 15U) & ~15U;
    if (memory)
        ::new (memory) EWorldMapOff();
}

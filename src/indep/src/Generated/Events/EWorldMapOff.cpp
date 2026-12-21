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

// Declaration names: PS2 type record 0x0123983C.
class EWorldMapOff : public Event
{
public:
    // Original nested type record 0x01239830.
    struct StaticData : public Event::StaticData
    {
    };
    EWorldMapOff();
    virtual ~EWorldMapOff();
    virtual const char* GetEventName() const;
};

// PC00625A50..00625AB2.
#pragma optimize("w", on)
EWorldMapOff::~EWorldMapOff()
{
    if(cFEng::Get()->IsPackagePushed("WorldMapMain.fng"))
        cFEng::Get()->QueuePackagePop(0);
}
#pragma optimize("", on)

// PC 0x00625A40; PS2 procedure 0x0123986C.
EWorldMapOff::EWorldMapOff()
    : Event(16)
{
}

// PC 0x00625AC0; PS2 procedure 0x01239B54.
const char* EWorldMapOff::GetEventName() const
{
    return "EWorldMapOff";
}


// PC 0x00632310; PS2 procedure 0x01239BCC.
void EWorldMapOff_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EWorldMapOff) + 15U) & ~15U;
    if (memory)
        ::new (memory) EWorldMapOff();
}

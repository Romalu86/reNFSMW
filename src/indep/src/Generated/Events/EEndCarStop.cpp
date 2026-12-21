#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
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

// Declaration names: PS2 type record 0x011FB6B8.
class EEndCarStop : public Event
{
public:
    // Original nested type record 0x011FB6AC.
    struct StaticData : public Event::StaticData
    {
        int fDontRetestInput;
    };
    EEndCarStop(int pDontRetestInput, unsigned int phSimable);
    virtual ~EEndCarStop();
    virtual const char* GetEventName() const;
private:
    int fDontRetestInput;
    unsigned int fhSimable;
};

// PC 0x006219B0; PS2 procedure 0x011FB6E8.
#pragma optimize("w", on)
EEndCarStop::EEndCarStop(int pDontRetestInput, unsigned int phSimable)
    : Event(16),
      fDontRetestInput(pDontRetestInput),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

// PC 0x006219D0; PS2 procedure 0x011FBBB0.
const char* EEndCarStop::GetEventName() const
{
    return "EEndCarStop";
}

// PC 0x006219E0; PS2 procedure 0x011FBD3C.
void EEndCarStop_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062C180; PS2 procedure 0x011FBC28.
void EEndCarStop_MakeEvent_Callback(const void* staticData)
{
    const EEndCarStop::StaticData* data = static_cast<const EEndCarStop::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEndCarStop) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEndCarStop(data->fDontRetestInput, gEventDynamicData.fhSimable);
}

// PC 0x0062C1C0; PS2 procedure 0x011FBCA0.
int EEndCarStop_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) EEndCarStop(static_cast<int>(lua_tonumber(L, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// R26 complete event executor; actual native destructor 00638200..00638286.
EEndCarStop::~EEndCarStop()
{
    ISimable* isimable = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (isimable) {
        IVehicle* vehicle;
        isimable->PcQueryInterface<IVehicle>(&vehicle);
        if (vehicle)
            vehicle->ForceStopOff(3);
    }
}

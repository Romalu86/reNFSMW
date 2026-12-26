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

class EEndCarStop : public Event
{
public:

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

#pragma optimize("w", on)
EEndCarStop::EEndCarStop(int pDontRetestInput, unsigned int phSimable)
    : Event(16),
      fDontRetestInput(pDontRetestInput),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EEndCarStop::GetEventName() const
{
    return "EEndCarStop";
}

void EEndCarStop_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EEndCarStop_MakeEvent_Callback(const void* staticData)
{
    const EEndCarStop::StaticData* data = static_cast<const EEndCarStop::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEndCarStop) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEndCarStop(data->fDontRetestInput, gEventDynamicData.fhSimable);
}

int EEndCarStop_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) EEndCarStop(static_cast<int>(lua_tonumber(luaState, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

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

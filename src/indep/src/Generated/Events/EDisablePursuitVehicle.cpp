#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IAI.h"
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

class EDisablePursuitVehicle : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EDisablePursuitVehicle(unsigned int phSimable);
    virtual ~EDisablePursuitVehicle();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

#pragma optimize("w", on)
EDisablePursuitVehicle::EDisablePursuitVehicle(unsigned int phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EDisablePursuitVehicle::GetEventName() const
{
    return "EDisablePursuitVehicle";
}

void EDisablePursuitVehicle_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EDisablePursuitVehicle_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDisablePursuitVehicle) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDisablePursuitVehicle(gEventDynamicData.fhSimable);
}

int EDisablePursuitVehicle_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EDisablePursuitVehicle) + 15U) & ~15U;
        if (memory)
            ::new (memory) EDisablePursuitVehicle(gEventDynamicData.fhSimable);
    }
    return 0;
}

EDisablePursuitVehicle::~EDisablePursuitVehicle()
{
    ISimable* isimable = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (isimable) {
        IPursuitAI* pursuit;
        isimable->PcQueryInterface<IPursuitAI>(&pursuit);
        if (pursuit)
            pursuit->StartRoadBlock();
    }
}

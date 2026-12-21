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

// Declaration names: PS2 type record 0x011F8F10.
class EDisablePursuitVehicle : public Event
{
public:
    // Original nested type record 0x011F8F04.
    struct StaticData : public Event::StaticData
    {
    };
    EDisablePursuitVehicle(unsigned int phSimable);
    virtual ~EDisablePursuitVehicle();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

// PC 0x00621530; PS2 procedure 0x011F8F40.
#pragma optimize("w", on)
EDisablePursuitVehicle::EDisablePursuitVehicle(unsigned int phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

// PC 0x00621550; PS2 procedure 0x011F942C.
const char* EDisablePursuitVehicle::GetEventName() const
{
    return "EDisablePursuitVehicle";
}

// PC 0x00621560; PS2 procedure 0x011F95B8.
void EDisablePursuitVehicle_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062BBB0; PS2 procedure 0x011F94A4.
void EDisablePursuitVehicle_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDisablePursuitVehicle) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDisablePursuitVehicle(gEventDynamicData.fhSimable);
}

// PC 0x0062BBE0; PS2 procedure 0x011F951C.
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

// R26 complete event executor; actual native destructor 00637FB0..00638034.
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

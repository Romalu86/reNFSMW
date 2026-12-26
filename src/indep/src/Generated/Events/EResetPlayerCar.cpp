#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IResetable.h"
extern "C" {
#include <lua.h>
}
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

class EResetPlayerCar : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EResetPlayerCar();
    virtual ~EResetPlayerCar();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EResetPlayerCar::EResetPlayerCar()
    : Event(16)
{
}
#pragma optimize("", on)

const char* EResetPlayerCar::GetEventName() const
{
    return "EResetPlayerCar";
}

void EResetPlayerCar_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EResetPlayerCar_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EResetPlayerCar) + 15U) & ~15U;
    if (memory)
        ::new (memory) EResetPlayerCar();
}

int EResetPlayerCar_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EResetPlayerCar) + 15U) & ~15U;
        if (memory)
            ::new (memory) EResetPlayerCar();
    }
    return 0;
}

EResetPlayerCar::~EResetPlayerCar()
{
    IVehicle* ivehicle = IVehicle::First(VEHICLE_PLAYERS);
    if (ivehicle) {
        IResetable* reset = ivehicle->PcQueryInterface<IResetable>();
        if (reset)
            reset->ResetVehicle(false);
    }
}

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

// Declaration names: PS2 type record 0x01225640.
class EResetPlayerCar : public Event
{
public:
    // Original nested type record 0x01225634.
    struct StaticData : public Event::StaticData
    {
    };
    EResetPlayerCar();
    virtual ~EResetPlayerCar();
    virtual const char* GetEventName() const;
};

// PC 0x006248F0; PS2 procedure 0x01225670.
#pragma optimize("w", on)
EResetPlayerCar::EResetPlayerCar()
    : Event(16)
{
}
#pragma optimize("", on)

// PC 0x00624900; PS2 procedure 0x01225934.
const char* EResetPlayerCar::GetEventName() const
{
    return "EResetPlayerCar";
}

// PC 0x00624910; PS2 procedure 0x01225AC0.
void EResetPlayerCar_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00630510; PS2 procedure 0x012259AC.
void EResetPlayerCar_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EResetPlayerCar) + 15U) & ~15U;
    if (memory)
        ::new (memory) EResetPlayerCar();
}

// PC 0x00630540; PS2 procedure 0x01225A24.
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

// R26 complete event executor; native 00641E20..00641E8F.
EResetPlayerCar::~EResetPlayerCar()
{
    IVehicle* ivehicle = IVehicle::First(VEHICLE_PLAYERS);
    if (ivehicle) {
        IResetable* reset = ivehicle->PcQueryInterface<IResetable>();
        if (reset)
            reset->ResetVehicle(false);
    }
}

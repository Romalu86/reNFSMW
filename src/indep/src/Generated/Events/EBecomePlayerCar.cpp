#include "../../Sim/Simulation.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simables/IRBVehicle.h"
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

// Declaration names: PS2 type record 0x011F1B54.
class EBecomePlayerCar : public Event
{
public:
    // Original nested type record 0x011F1B48.
    struct StaticData : public Event::StaticData
    {
    };
    EBecomePlayerCar();
    virtual ~EBecomePlayerCar();
    virtual const char* GetEventName() const;
};

// PC 0x00620A50; PS2 procedure 0x011F1B84.
#pragma optimize("w", on)
EBecomePlayerCar::EBecomePlayerCar()
    : Event(16)
{
}
#pragma optimize("", on)

// PC 0x00620A60; PS2 procedure 0x011F1F74.
const char* EBecomePlayerCar::GetEventName() const
{
    return "EBecomePlayerCar";
}

// PC 0x00620A70; PS2 procedure 0x011F2100.
void EBecomePlayerCar_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062AE00; PS2 procedure 0x011F1FEC.
void EBecomePlayerCar_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EBecomePlayerCar) + 15U) & ~15U;
    if (memory)
        ::new (memory) EBecomePlayerCar();
}

// PC 0x0062AE30; PS2 procedure 0x011F2064.
int EBecomePlayerCar_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EBecomePlayerCar) + 15U) & ~15U;
        if (memory)
            ::new (memory) EBecomePlayerCar();
    }
    return 0;
}

// R26 complete event executor; native 00640250..0064033F.
EBecomePlayerCar::~EBecomePlayerCar()
{
    if (Sim::GetUserMode() == Sim::USER_SINGLE) {
        ISimable* simable = IPlayer::First(PLAYER_LOCAL)->GetSimable();
        if (simable) {
            IHumanAI* human = simable->PcQueryInterface<IHumanAI>();
            if (human) {
                IRBVehicle* body = simable->PcQueryInterface<IRBVehicle>();
                if (body && human->GetAiControl()) {
                    human->SetAiControl(false);
                    body->EnableObjectCollisions(true);
                    body->SetInvulnerability(INVULNERABLE_FROM_CONTROL_SWITCH, 1.0f);
                }
            }
        }
    }
}

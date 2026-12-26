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

class EBecomePlayerCar : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EBecomePlayerCar();
    virtual ~EBecomePlayerCar();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EBecomePlayerCar::EBecomePlayerCar()
    : Event(16)
{
}
#pragma optimize("", on)

const char* EBecomePlayerCar::GetEventName() const
{
    return "EBecomePlayerCar";
}

void EBecomePlayerCar_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EBecomePlayerCar_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EBecomePlayerCar) + 15U) & ~15U;
    if (memory)
        ::new (memory) EBecomePlayerCar();
}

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

#include "../../Sim/Simulation.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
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

class EBecomeAiCar : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EBecomeAiCar();
    virtual ~EBecomeAiCar();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EBecomeAiCar::EBecomeAiCar()
    : Event(16)
{
}
#pragma optimize("", on)

const char* EBecomeAiCar::GetEventName() const
{
    return "EBecomeAiCar";
}

void EBecomeAiCar_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EBecomeAiCar_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EBecomeAiCar) + 15U) & ~15U;
    if (memory)
        ::new (memory) EBecomeAiCar();
}

int EBecomeAiCar_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EBecomeAiCar) + 15U) & ~15U;
        if (memory)
            ::new (memory) EBecomeAiCar();
    }
    return 0;
}

EBecomeAiCar::~EBecomeAiCar()
{
    if (Sim::GetUserMode() == Sim::USER_SINGLE) {
        ISimable* simable = IPlayer::First(PLAYER_LOCAL)->GetSimable();
        if (simable) {
            IVehicle* vehicle = simable->PcQueryInterface<IVehicle>();
            if (vehicle) {
                IHumanAI* human = simable->PcQueryInterface<IHumanAI>();
                if (human) {
                    IRBVehicle* body = simable->PcQueryInterface<IRBVehicle>();
                    if (body && !human->GetAiControl()) {
                        human->SetAiControl(true);
                        IVehicleAI* ai_vehicle = vehicle->GetAIVehiclePtr();
                        if (ai_vehicle)
                            ai_vehicle->ResetDriveToNav(SELECT_CURRENT_LANE);
                        body->EnableObjectCollisions(false);
                    }
                }
            }
        }
    }
}

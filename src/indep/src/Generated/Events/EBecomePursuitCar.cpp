#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simentities/IPlayer.h"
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

class EBecomePursuitCar : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EBecomePursuitCar(unsigned int phSimable);
    virtual ~EBecomePursuitCar();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

#pragma optimize("w", on)
EBecomePursuitCar::EBecomePursuitCar(unsigned int phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EBecomePursuitCar::GetEventName() const
{
    return "EBecomePursuitCar";
}

void EBecomePursuitCar_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EBecomePursuitCar_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EBecomePursuitCar) + 15U) & ~15U;
    if (memory)
        ::new (memory) EBecomePursuitCar(gEventDynamicData.fhSimable);
}

int EBecomePursuitCar_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EBecomePursuitCar) + 15U) & ~15U;
        if (memory)
            ::new (memory) EBecomePursuitCar(gEventDynamicData.fhSimable);
    }
    return 0;
}

EBecomePursuitCar::~EBecomePursuitCar()
{
    ISimable* isimable = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (isimable) {
        IPursuitAI* pursuit;
        isimable->PcQueryInterface(&pursuit);
        if (pursuit) {
            pursuit->EndPursuit();
            ISimable* simable = IPlayer::First(PLAYER_LOCAL)->GetSimable();
            pursuit->StartPursuit(0, simable);
        }
    }
}

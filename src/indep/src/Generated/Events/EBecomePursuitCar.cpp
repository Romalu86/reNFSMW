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

// Declaration names: PS2 type record 0x011F25E0.
class EBecomePursuitCar : public Event
{
public:
    // Original nested type record 0x011F25D4.
    struct StaticData : public Event::StaticData
    {
    };
    EBecomePursuitCar(unsigned int phSimable);
    virtual ~EBecomePursuitCar();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

// PC 0x00620C80; PS2 procedure 0x011F2610.
#pragma optimize("w", on)
EBecomePursuitCar::EBecomePursuitCar(unsigned int phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

// PC 0x00620CA0; PS2 procedure 0x011F2B14.
const char* EBecomePursuitCar::GetEventName() const
{
    return "EBecomePursuitCar";
}

// PC 0x00620CB0; PS2 procedure 0x011F2CA0.
void EBecomePursuitCar_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062AE70; PS2 procedure 0x011F2B8C.
void EBecomePursuitCar_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EBecomePursuitCar) + 15U) & ~15U;
    if (memory)
        ::new (memory) EBecomePursuitCar(gEventDynamicData.fhSimable);
}

// PC 0x0062AEA0; PS2 procedure 0x011F2C04.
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

// R26 complete event executor; native 00640340..00640402.
EBecomePursuitCar::~EBecomePursuitCar()
{
    ISimable* isimable = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (isimable) {
        IPursuitAI* pursuit;
        isimable->PcQueryInterface(&pursuit);
        if (pursuit) {
            pursuit->EndPursuit();
            ISimable* target = IPlayer::First(PLAYER_LOCAL)->GetSimable();
            pursuit->StartPursuit(0, target);
        }
    }
}

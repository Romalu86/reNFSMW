#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IDamageable.h"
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

class EDestroyVehicle : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EDestroyVehicle(unsigned int phSimable);
    virtual ~EDestroyVehicle();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

#pragma optimize("w", on)
EDestroyVehicle::EDestroyVehicle(unsigned int phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EDestroyVehicle::GetEventName() const
{
    return "EDestroyVehicle";
}

void EDestroyVehicle_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EDestroyVehicle_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDestroyVehicle) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDestroyVehicle(gEventDynamicData.fhSimable);
}

int EDestroyVehicle_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EDestroyVehicle) + 15U) & ~15U;
        if (memory)
            ::new (memory) EDestroyVehicle(gEventDynamicData.fhSimable);
    }
    return 0;
}

EDestroyVehicle::~EDestroyVehicle()
{
    ISimable* iowner = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (iowner) {
        IDamageable* damage;
        iowner->PcQueryInterface<IDamageable>(&damage);
        if (damage)
            damage->Destroy();
    }
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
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

class ENISReattach : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fRepairDamage;
    };
    ENISReattach(int pRepairDamage, unsigned int phSimable);
    virtual ~ENISReattach();
    virtual const char* GetEventName() const;
private:
    int fRepairDamage;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ENISReattach::ENISReattach(int pRepairDamage, unsigned int phSimable)
    : Event(16),
      fRepairDamage(pRepairDamage),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* ENISReattach::GetEventName() const
{
    return "ENISReattach";
}

void ENISReattach_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISReattach_MakeEvent_Callback(const void* staticData)
{
    const ENISReattach::StaticData* data = static_cast<const ENISReattach::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISReattach) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISReattach(data->fRepairDamage, gEventDynamicData.fhSimable);
}

int ENISReattach_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) ENISReattach(static_cast<int>(lua_tonumber(luaState, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

void ResetCarAnimState(IVehicle* vehicle);

ENISReattach::~ENISReattach()
{
    ISimable* isimable = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (isimable) {
        IVehicle* vehicle;
        isimable->PcQueryInterface<IVehicle>(&vehicle);
        if (vehicle) {
            vehicle->SetAnimating(true);
            ResetCarAnimState(vehicle);
            if (fRepairDamage) {
                IDamageable* damage;
                vehicle->PcQueryInterface<IDamageable>(&damage);
                if (damage)
                    damage->ResetDamage();
            }
        }
    }
}

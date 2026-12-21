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

// Declaration names: PS2 type record 0x0121286C.
class ENISReattach : public Event
{
public:
    // Original nested type record 0x01212860.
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

// PC 0x00623470; PS2 procedure 0x0121289C.
#pragma optimize("w", on)
ENISReattach::ENISReattach(int pRepairDamage, unsigned int phSimable)
    : Event(16),
      fRepairDamage(pRepairDamage),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

// PC 0x00623490; PS2 procedure 0x01212EF0.
const char* ENISReattach::GetEventName() const
{
    return "ENISReattach";
}

// PC 0x006234A0; PS2 procedure 0x0121307C.
void ENISReattach_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062E920; PS2 procedure 0x01212F68.
void ENISReattach_MakeEvent_Callback(const void* staticData)
{
    const ENISReattach::StaticData* data = static_cast<const ENISReattach::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISReattach) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISReattach(data->fRepairDamage, gEventDynamicData.fhSimable);
}

// PC 0x0062E960; PS2 procedure 0x01212FE0.
int ENISReattach_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) ENISReattach(static_cast<int>(lua_tonumber(L, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Existing native call boundaries; declarations add no definition credit.
void ResetCarAnimState(IVehicle* vehicle);

// R26 complete event executor; native 0063A320..0063A3EF.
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

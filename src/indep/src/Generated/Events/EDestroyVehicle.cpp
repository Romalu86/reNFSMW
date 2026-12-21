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

// Declaration names: PS2 type record 0x011F8820.
class EDestroyVehicle : public Event
{
public:
    // Original nested type record 0x011F8814.
    struct StaticData : public Event::StaticData
    {
    };
    EDestroyVehicle(unsigned int phSimable);
    virtual ~EDestroyVehicle();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

// PC 0x006214F0; PS2 procedure 0x011F8850.
#pragma optimize("w", on)
EDestroyVehicle::EDestroyVehicle(unsigned int phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

// PC 0x00621510; PS2 procedure 0x011F8D00.
const char* EDestroyVehicle::GetEventName() const
{
    return "EDestroyVehicle";
}

// PC 0x00621520; PS2 procedure 0x011F8E8C.
void EDestroyVehicle_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062BB40; PS2 procedure 0x011F8D78.
void EDestroyVehicle_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDestroyVehicle) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDestroyVehicle(gEventDynamicData.fhSimable);
}

// PC 0x0062BB70; PS2 procedure 0x011F8DF0.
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

// R26 complete event executor; actual native destructor 00637F20..00637FA4.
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

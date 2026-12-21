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

// Declaration names: PS2 type record 0x0122A164.
class EShockObject : public Event
{
public:
    // Original nested type record 0x0122A158.
    struct StaticData : public Event::StaticData
    {
        float fAmount;
    };
    EShockObject(float pAmount, unsigned int phSimable);
    virtual ~EShockObject();
    virtual const char* GetEventName() const;
private:
    float fAmount;
    unsigned int fhSimable;
};

// PC 0x00624F10; PS2 procedure 0x0122A194.
#pragma optimize("w", on)
EShockObject::EShockObject(float pAmount, unsigned int phSimable)
    : Event(16),
      fAmount(pAmount),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

// PC 0x00624F30; PS2 procedure 0x0122A644.
const char* EShockObject::GetEventName() const
{
    return "EShockObject";
}

// PC 0x00624F40; PS2 procedure 0x0122A7D0.
void EShockObject_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00630E40; PS2 procedure 0x0122A6BC.
void EShockObject_MakeEvent_Callback(const void* staticData)
{
    const EShockObject::StaticData* data = static_cast<const EShockObject::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EShockObject) + 15U) & ~15U;
    if (memory)
        ::new (memory) EShockObject(data->fAmount, gEventDynamicData.fhSimable);
}

// PC 0x00630E80; PS2 procedure 0x0122A734.
int EShockObject_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        struct Number
        {
            double value;
            explicit Number(lua_Number number) : value(number) {}
            operator float() const { return static_cast<float>(value); }
        };
        struct EventHandle
        {
            unsigned int value;
            explicit EventHandle(unsigned int handle) : value(handle) {}
            operator unsigned int() const { return value; }
        };
        new (gCreationPoint) EShockObject(Number(lua_tonumber(L, 1)), EventHandle(gEventDynamicData.fhSimable));
    }
    return 0;
}

// R26 complete event executor; native 0063B000..0063B088.
EShockObject::~EShockObject()
{
    ISimable* iowner = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (iowner) {
        IDamageable* damage;
        iowner->PcQueryInterface<IDamageable>(&damage);
        if (damage)
            damage->SetInShock(fAmount);
    }
}

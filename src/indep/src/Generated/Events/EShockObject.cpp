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

class EShockObject : public Event
{
public:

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

#pragma optimize("w", on)
EShockObject::EShockObject(float pAmount, unsigned int phSimable)
    : Event(16),
      fAmount(pAmount),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EShockObject::GetEventName() const
{
    return "EShockObject";
}

void EShockObject_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EShockObject_MakeEvent_Callback(const void* staticData)
{
    const EShockObject::StaticData* data = static_cast<const EShockObject::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EShockObject) + 15U) & ~15U;
    if (memory)
        ::new (memory) EShockObject(data->fAmount, gEventDynamicData.fhSimable);
}

int EShockObject_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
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
        new (gCreationPoint) EShockObject(Number(lua_tonumber(luaState, 1)), EventHandle(gEventDynamicData.fhSimable));
    }
    return 0;
}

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

#include "../../interfaces/simables/IDamageable.h"
#include "../../interfaces/simables/ISimable.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include "../../Main/Event.h"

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

class ENISCarDamageReset : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ENISCarDamageReset(unsigned int phSimable);
    virtual ~ENISCarDamageReset();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ENISCarDamageReset::~ENISCarDamageReset()
{
}
#pragma optimize("", on)

const char* ENISCarDamageReset::GetEventName() const
{
    return "ENISCarDamageReset";
}

void ENISCarDamageReset_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISCarDamageReset_MakeEvent_Callback(const void* staticData )
{
    new (static_cast<int>(sizeof(ENISCarDamageReset))) ENISCarDamageReset(gEventDynamicData.fhSimable);
}

int ENISCarDamageReset_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        new (static_cast<int>(sizeof(ENISCarDamageReset))) ENISCarDamageReset(gEventDynamicData.fhSimable);
    }
    return 0;
}

ENISCarDamageReset::ENISCarDamageReset(unsigned int phSimable)
    : Event(16), fhSimable(phSimable)
{
    IDamageable* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<IDamageable>(&control))
                control->ResetDamage();
    }
}

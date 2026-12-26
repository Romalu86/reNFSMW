#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../world/WTrigger.h"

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

class EDisableTrigger : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        CARP::Trigger* fTrigger;
    };
    EDisableTrigger(CARP::Trigger* pTrigger);
    virtual ~EDisableTrigger();
    virtual const char* GetEventName() const;
private:
    CARP::Trigger* fTrigger;
};

#pragma optimize("w", on)
EDisableTrigger::~EDisableTrigger()
{
    if(fTrigger) static_cast<WTrigger*>(fTrigger)->Disable();
}
#pragma optimize("", on)

EDisableTrigger::EDisableTrigger(CARP::Trigger* pTrigger)
    : Event(16),
      fTrigger(pTrigger)
{
}

const char* EDisableTrigger::GetEventName() const
{
    return "EDisableTrigger";
}

void EDisableTrigger_MakeEvent_Callback(const void* staticData)
{
    const EDisableTrigger::StaticData* data = static_cast<const EDisableTrigger::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDisableTrigger) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDisableTrigger(data->fTrigger);
}

int EDisableTrigger_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) EDisableTrigger(reinterpret_cast<CARP::Trigger*>(const_cast<char*>(lua_tostring(luaState, 1))));
    }
    return 0;
}

void EDisableTrigger_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EDisableTrigger::StaticData* data = static_cast<EDisableTrigger::StaticData*>(staticData);
    new (&data->fTrigger) CARP::TagReference(context);
}

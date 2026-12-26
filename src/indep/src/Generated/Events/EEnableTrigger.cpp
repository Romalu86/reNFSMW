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

class EEnableTrigger : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        CARP::Trigger* fTrigger;
    };
    EEnableTrigger(CARP::Trigger* pTrigger);
    virtual ~EEnableTrigger();
    virtual const char* GetEventName() const;
private:
    CARP::Trigger* fTrigger;
};

#pragma optimize("w", on)
EEnableTrigger::~EEnableTrigger()
{
    if(fTrigger) static_cast<WTrigger*>(fTrigger)->Enable();
}
#pragma optimize("", on)

EEnableTrigger::EEnableTrigger(CARP::Trigger* pTrigger)
    : Event(16),
      fTrigger(pTrigger)
{
}

const char* EEnableTrigger::GetEventName() const
{
    return "EEnableTrigger";
}

void EEnableTrigger_MakeEvent_Callback(const void* staticData)
{
    const EEnableTrigger::StaticData* data = static_cast<const EEnableTrigger::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEnableTrigger) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEnableTrigger(data->fTrigger);
}

int EEnableTrigger_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) EEnableTrigger(reinterpret_cast<CARP::Trigger*>(const_cast<char*>(lua_tostring(luaState, 1))));
    }
    return 0;
}

void EEnableTrigger_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EEnableTrigger::StaticData* data = static_cast<EEnableTrigger::StaticData*>(staticData);
    new (&data->fTrigger) CARP::TagReference(context);
}

#include "../../ecstasy/Emittersystem.h"
extern "C" {
#include <lua.h>
}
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

class ENISStopEffects : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ENISStopEffects();
    virtual ~ENISStopEffects();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
ENISStopEffects::~ENISStopEffects()
{
}
#pragma optimize("", on)

const char* ENISStopEffects::GetEventName() const
{
    return "ENISStopEffects";
}

void ENISStopEffects_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISStopEffects_MakeEvent_Callback(const void* staticData )
{
    new (static_cast<int>(sizeof(ENISStopEffects))) ENISStopEffects();
}

int ENISStopEffects_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        new (static_cast<int>(sizeof(ENISStopEffects))) ENISStopEffects();
    }
    return 0;
}

ENISStopEffects::ENISStopEffects()
    : Event(16)
{
    gEmitterSystem.KillEverything();
    gEmitterSystem.RefreshWorldEffects();
}

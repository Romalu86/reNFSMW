extern "C" {
#include <lua.h>
}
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

class E911Call : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    E911Call();
    virtual ~E911Call();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
E911Call::E911Call()
    : Event(16)
{
}
#pragma optimize("", on)

E911Call::~E911Call()
{
}

const char* E911Call::GetEventName() const
{
    return "E911Call";
}

void E911Call_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void E911Call_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(E911Call) + 15U) & ~15U;
    if (memory)
        ::new (memory) E911Call();
}

int E911Call_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(E911Call) + 15U) & ~15U;
        if (memory)
            ::new (memory) E911Call();
    }
    return 0;
}

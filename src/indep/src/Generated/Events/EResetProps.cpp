extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
void World_RestoreProps();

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

class EResetProps : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EResetProps();
    virtual ~EResetProps();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EResetProps::~EResetProps()
{
    World_RestoreProps();
}
#pragma optimize("", on)

EResetProps::EResetProps()
    : Event(16)
{
}

const char* EResetProps::GetEventName() const
{
    return "EResetProps";
}

void EResetProps_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EResetProps_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EResetProps) + 15U) & ~15U;
    if (memory)
        ::new (memory) EResetProps();
}

int EResetProps_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EResetProps) + 15U) & ~15U;
        if (memory)
            ::new (memory) EResetProps();
    }
    return 0;
}

extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../speech/SoundAI.h"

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

class EJumpToStrategyFlow : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EJumpToStrategyFlow();
    virtual ~EJumpToStrategyFlow();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EJumpToStrategyFlow::~EJumpToStrategyFlow()
{
    if(SoundAI::Get()) SoundAI::Get()->SetFocus(SoundAI::kStrategyFlow);
}
#pragma optimize("", on)

EJumpToStrategyFlow::EJumpToStrategyFlow()
    : Event(16)
{
}

const char* EJumpToStrategyFlow::GetEventName() const
{
    return "EJumpToStrategyFlow";
}

void EJumpToStrategyFlow_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EJumpToStrategyFlow_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EJumpToStrategyFlow) + 15U) & ~15U;
    if (memory)
        ::new (memory) EJumpToStrategyFlow();
}

int EJumpToStrategyFlow_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EJumpToStrategyFlow) + 15U) & ~15U;
        if (memory)
            ::new (memory) EJumpToStrategyFlow();
    }
    return 0;
}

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

// Declaration names: PS2 type record 0x01204CF4.
class EJumpToStrategyFlow : public Event
{
public:
    // Original nested type record 0x01204CE8.
    struct StaticData : public Event::StaticData
    {
    };
    EJumpToStrategyFlow();
    virtual ~EJumpToStrategyFlow();
    virtual const char* GetEventName() const;
};

// PC0062D290..0062D2B0.
#pragma optimize("w", on)
EJumpToStrategyFlow::~EJumpToStrategyFlow()
{
    if(SoundAI::Get()) SoundAI::Get()->SetFocus(SoundAI::kStrategyFlow);
}
#pragma optimize("", on)

// PC 0x00622510; PS2 procedure 0x01204D24.
EJumpToStrategyFlow::EJumpToStrategyFlow()
    : Event(16)
{
}

// PC 0x00622520; PS2 procedure 0x01204FDC.
const char* EJumpToStrategyFlow::GetEventName() const
{
    return "EJumpToStrategyFlow";
}

// PC 0x00622530; PS2 procedure 0x01205168.
void EJumpToStrategyFlow_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062D2B0; PS2 procedure 0x01205054.
void EJumpToStrategyFlow_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EJumpToStrategyFlow) + 15U) & ~15U;
    if (memory)
        ::new (memory) EJumpToStrategyFlow();
}

// PC 0x0062D2E0; PS2 procedure 0x012050CC.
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

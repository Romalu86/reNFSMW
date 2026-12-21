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

// Declaration names: PS2 type record 0x011E4D8C.
class E911Call : public Event
{
public:
    // Original nested type record 0x011E4D80.
    struct StaticData : public Event::StaticData
    {
    };
    E911Call();
    virtual ~E911Call();
    virtual const char* GetEventName() const;
};

// PC 0x0061FF20; PS2 procedure 0x011E4DBC.
#pragma optimize("w", on)
E911Call::E911Call()
    : Event(16)
{
}
#pragma optimize("", on)

// PC 0x0061FF30; PS2 procedure 0x011E4EC4.
E911Call::~E911Call()
{
}

// PC 0x0061FF40; PS2 procedure 0x011E4F48.
const char* E911Call::GetEventName() const
{
    return "E911Call";
}

// PC 0x0061FF50; PS2 procedure 0x011E50D4.
void E911Call_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062A490; PS2 procedure 0x011E4FC0.
void E911Call_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(E911Call) + 15U) & ~15U;
    if (memory)
        ::new (memory) E911Call();
}

// PC 0x0062A4C0; PS2 procedure 0x011E5038.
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

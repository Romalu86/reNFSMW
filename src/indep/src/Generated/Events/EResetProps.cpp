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

// Declaration names: PS2 type record 0x01225B74.
class EResetProps : public Event
{
public:
    // Original nested type record 0x01225B68.
    struct StaticData : public Event::StaticData
    {
    };
    EResetProps();
    virtual ~EResetProps();
    virtual const char* GetEventName() const;
};

// PC 00624930; independently original named external dependency.
#pragma optimize("w", on)
EResetProps::~EResetProps()
{
    World_RestoreProps();
}
#pragma optimize("", on)

// PC 0x00624920; PS2 procedure 0x01225BA4.
EResetProps::EResetProps()
    : Event(16)
{
}

// PC 0x00624980; PS2 procedure 0x01225D30.
const char* EResetProps::GetEventName() const
{
    return "EResetProps";
}

// PC 0x00624990; PS2 procedure 0x01225EBC.
void EResetProps_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x006305B0; PS2 procedure 0x01225DA8.
void EResetProps_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EResetProps) + 15U) & ~15U;
    if (memory)
        ::new (memory) EResetProps();
}

// PC 0x006305E0; PS2 procedure 0x01225E20.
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

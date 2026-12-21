extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../frontend/MemoryCard/MemoryCard.hpp"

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

// Declaration names: PS2 type record 0x011EFE38.


// PC00620930..0062098B.
#pragma optimize("w", on)
EAutoSave::~EAutoSave()
{
    if(MemoryCard::GetInstance()->ShouldDoAutoSave(false))
        MemoryCard::GetInstance()->RequestAutoSave();
}
#pragma optimize("", on)

// PC 0x00620920; PS2 procedure 0x011EFE68.
EAutoSave::EAutoSave()
    : Event(16)
{
}

// PC 0x00620990; PS2 procedure 0x011F0168.
const char* EAutoSave::GetEventName() const
{
    return "EAutoSave";
}

// PC 0x006209A0; PS2 procedure 0x011F02F4.
void EAutoSave_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062AA20; PS2 procedure 0x011F01E0.
void EAutoSave_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EAutoSave) + 15U) & ~15U;
    if (memory)
        ::new (memory) EAutoSave();
}

// PC 0x0062AA50; PS2 procedure 0x011F0258.
int EAutoSave_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EAutoSave) + 15U) & ~15U;
        if (memory)
            ::new (memory) EAutoSave();
    }
    return 0;
}

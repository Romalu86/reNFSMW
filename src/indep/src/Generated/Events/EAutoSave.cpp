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

#pragma optimize("w", on)
EAutoSave::~EAutoSave()
{
    if(MemoryCard::GetInstance()->ShouldDoAutoSave(false))
        MemoryCard::GetInstance()->RequestAutoSave();
}
#pragma optimize("", on)

EAutoSave::EAutoSave()
    : Event(16)
{
}

const char* EAutoSave::GetEventName() const
{
    return "EAutoSave";
}

void EAutoSave_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EAutoSave_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EAutoSave) + 15U) & ~15U;
    if (memory)
        ::new (memory) EAutoSave();
}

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

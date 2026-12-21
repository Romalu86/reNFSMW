extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../interfaces/simentities/IPlayer.h"
#include "../../../bware/inc/bMath.hpp"
void ForceCameraShake(int,bVector3*);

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

// Declaration names: PS2 type record 0x011F3E40.
class ECameraShake : public Event
{
public:
    // Original nested type record 0x011F3E34.
    struct StaticData : public Event::StaticData
    {
    };
    ECameraShake();
    virtual ~ECameraShake();
    virtual const char* GetEventName() const;
};

// PC 006404C0; list guards and shake constants are the PC values.
#pragma optimize("w", on)
ECameraShake::~ECameraShake()
{
    if (static_cast<int>(IPlayer::Count(PLAYER_ALL))<=1 && IPlayer::First(PLAYER_LOCAL)) {
        __declspec(align(16)) bVector3 shake;
        shake.x=0.2f;
        shake.y=0.0f;
        shake.z=0.3f;
        ForceCameraShake(0,&shake);
    }
}
#pragma optimize("", on)

// PC 0x00620F50; PS2 procedure 0x011F3E70.
ECameraShake::ECameraShake()
    : Event(16)
{
}

// PC 0x00620F60; PS2 procedure 0x011F4110.
const char* ECameraShake::GetEventName() const
{
    return "ECameraShake";
}

// PC 0x00620F70; PS2 procedure 0x011F429C.
void ECameraShake_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062B110; PS2 procedure 0x011F4188.
void ECameraShake_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECameraShake) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECameraShake();
}

// PC 0x0062B140; PS2 procedure 0x011F4200.
int ECameraShake_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(ECameraShake) + 15U) & ~15U;
        if (memory)
            ::new (memory) ECameraShake();
    }
    return 0;
}

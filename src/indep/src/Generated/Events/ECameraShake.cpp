extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../interfaces/simentities/IPlayer.h"
#include "../../../bware/inc/bMath.hpp"
void ForceCameraShake(int nPlayer,bVector3* pShake);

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

class ECameraShake : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ECameraShake();
    virtual ~ECameraShake();
    virtual const char* GetEventName() const;
};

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

ECameraShake::ECameraShake()
    : Event(16)
{
}

const char* ECameraShake::GetEventName() const
{
    return "ECameraShake";
}

void ECameraShake_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ECameraShake_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECameraShake) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECameraShake();
}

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

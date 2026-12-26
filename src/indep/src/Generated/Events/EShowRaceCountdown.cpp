#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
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

class EShowRaceCountdown : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EShowRaceCountdown();
    virtual ~EShowRaceCountdown();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EShowRaceCountdown::EShowRaceCountdown()
    : Event(16)
{
}
#pragma optimize("", on)

const char* EShowRaceCountdown::GetEventName() const
{
    return "EShowRaceCountdown";
}

void EShowRaceCountdown_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EShowRaceCountdown_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EShowRaceCountdown) + 15U) & ~15U;
    if (memory)
        ::new (memory) EShowRaceCountdown();
}

int EShowRaceCountdown_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EShowRaceCountdown) + 15U) & ~15U;
        if (memory)
            ::new (memory) EShowRaceCountdown();
    }
    return 0;
}

EShowRaceCountdown::~EShowRaceCountdown()
{
    for (IPlayer** iter = IPlayer::GetList(PLAYER_LOCAL).begin(); iter != IPlayer::GetList(PLAYER_LOCAL).end(); ++iter) {
        IPlayer* player = *iter;
        ICountdown* countdown;
        player->GetHud()->PcQueryInterface<ICountdown>(&countdown);
        if (countdown)
            countdown->BeginCountdown();
    }
}

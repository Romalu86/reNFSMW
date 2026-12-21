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

// Declaration names: PS2 type record 0x0122C0C0.
class EShowRaceCountdown : public Event
{
public:
    // Original nested type record 0x0122C0B4.
    struct StaticData : public Event::StaticData
    {
    };
    EShowRaceCountdown();
    virtual ~EShowRaceCountdown();
    virtual const char* GetEventName() const;
};

// PC 0x00625130; PS2 procedure 0x0122C0F0.
#pragma optimize("w", on)
EShowRaceCountdown::EShowRaceCountdown()
    : Event(16)
{
}
#pragma optimize("", on)

// PC 0x00625140; PS2 procedure 0x0122C60C.
const char* EShowRaceCountdown::GetEventName() const
{
    return "EShowRaceCountdown";
}

// PC 0x00625150; PS2 procedure 0x0122C798.
void EShowRaceCountdown_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00631190; PS2 procedure 0x0122C684.
void EShowRaceCountdown_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EShowRaceCountdown) + 15U) & ~15U;
    if (memory)
        ::new (memory) EShowRaceCountdown();
}

// PC 0x006311C0; PS2 procedure 0x0122C6FC.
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

// R26 complete event executor; native 00631100..0063118B.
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

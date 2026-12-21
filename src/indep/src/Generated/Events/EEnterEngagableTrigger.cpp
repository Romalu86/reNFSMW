#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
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

// Declaration names: PS2 type record 0x011FDA64.
class EEnterEngagableTrigger : public Event
{
public:
    // Original nested type record 0x011FDA58.
    struct StaticData : public Event::StaticData
    {
        GRuntimeInstance* fRaceActivity;
    };
    EEnterEngagableTrigger(GRuntimeInstance* pRaceActivity);
    virtual ~EEnterEngagableTrigger();
    virtual const char* GetEventName() const;
private:
    GRuntimeInstance* fRaceActivity;
};

// PC 0x00621BC0; PS2 procedure 0x011FDA94.
#pragma optimize("w", on)
EEnterEngagableTrigger::EEnterEngagableTrigger(GRuntimeInstance* pRaceActivity)
    : Event(16),
      fRaceActivity(pRaceActivity)
{
}
#pragma optimize("", on)

// PC 0x00621BE0; PS2 procedure 0x011FDDC4.
const char* EEnterEngagableTrigger::GetEventName() const
{
    return "EEnterEngagableTrigger";
}


// PC 0x0062C550; PS2 procedure 0x011FDE3C.
void EEnterEngagableTrigger_MakeEvent_Callback(const void* staticData)
{
    const EEnterEngagableTrigger::StaticData* data = static_cast<const EEnterEngagableTrigger::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEnterEngagableTrigger) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEnterEngagableTrigger(data->fRaceActivity);
}

// PC 0x0062C580; PS2 procedure 0x011FDEB4.
int EEnterEngagableTrigger_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) EEnterEngagableTrigger(reinterpret_cast<GRuntimeInstance*>(const_cast<char*>(lua_tostring(L, 1))));
    }
    return 0;
}

// PC 0x00621BF0; PS2 procedure 0x011FDF50.
void EEnterEngagableTrigger_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EEnterEngagableTrigger::StaticData* data = static_cast<EEnterEngagableTrigger::StaticData*>(staticData);
    new (&data->fRaceActivity) CARP::TagReference(context);
}

// R26 complete event executor; native 006407D0..0064086B.
EEnterEngagableTrigger::~EEnterEngagableTrigger()
{
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    if (player && player->GetHud()) {
        IMenuZoneTrigger* trigger;
        player->GetHud()->PcQueryInterface<IMenuZoneTrigger>(&trigger);
        if (trigger)
            trigger->EnterTrigger(fRaceActivity);
    }
}

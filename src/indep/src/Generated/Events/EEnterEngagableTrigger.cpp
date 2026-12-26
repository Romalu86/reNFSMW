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

class EEnterEngagableTrigger : public Event
{
public:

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

#pragma optimize("w", on)
EEnterEngagableTrigger::EEnterEngagableTrigger(GRuntimeInstance* pRaceActivity)
    : Event(16),
      fRaceActivity(pRaceActivity)
{
}
#pragma optimize("", on)

const char* EEnterEngagableTrigger::GetEventName() const
{
    return "EEnterEngagableTrigger";
}

void EEnterEngagableTrigger_MakeEvent_Callback(const void* staticData)
{
    const EEnterEngagableTrigger::StaticData* data = static_cast<const EEnterEngagableTrigger::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEnterEngagableTrigger) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEnterEngagableTrigger(data->fRaceActivity);
}

int EEnterEngagableTrigger_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) EEnterEngagableTrigger(reinterpret_cast<GRuntimeInstance*>(const_cast<char*>(lua_tostring(luaState, 1))));
    }
    return 0;
}

void EEnterEngagableTrigger_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EEnterEngagableTrigger::StaticData* data = static_cast<EEnterEngagableTrigger::StaticData*>(staticData);
    new (&data->fRaceActivity) CARP::TagReference(context);
}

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

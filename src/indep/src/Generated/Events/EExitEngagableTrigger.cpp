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

class EExitEngagableTrigger : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        GRuntimeInstance* fRaceActivity;
    };
    EExitEngagableTrigger(GRuntimeInstance* pRaceActivity);
    virtual ~EExitEngagableTrigger();
    virtual const char* GetEventName() const;
private:
    GRuntimeInstance* fRaceActivity;
};

#pragma optimize("w", on)
EExitEngagableTrigger::EExitEngagableTrigger(GRuntimeInstance* pRaceActivity)
    : Event(16),
      fRaceActivity(pRaceActivity)
{
}
#pragma optimize("", on)

const char* EExitEngagableTrigger::GetEventName() const
{
    return "EExitEngagableTrigger";
}

void EExitEngagableTrigger_MakeEvent_Callback(const void* staticData)
{
    const EExitEngagableTrigger::StaticData* data = static_cast<const EExitEngagableTrigger::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EExitEngagableTrigger) + 15U) & ~15U;
    if (memory)
        ::new (memory) EExitEngagableTrigger(data->fRaceActivity);
}

int EExitEngagableTrigger_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) EExitEngagableTrigger(reinterpret_cast<GRuntimeInstance*>(const_cast<char*>(lua_tostring(luaState, 1))));
    }
    return 0;
}

void EExitEngagableTrigger_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EExitEngagableTrigger::StaticData* data = static_cast<EExitEngagableTrigger::StaticData*>(staticData);
    new (&data->fRaceActivity) CARP::TagReference(context);
}

EExitEngagableTrigger::~EExitEngagableTrigger()
{
    IPlayer* player = IPlayer::First(PLAYER_LOCAL);
    if (player && player->GetHud()) {
        IMenuZoneTrigger* trigger;
        player->GetHud()->PcQueryInterface<IMenuZoneTrigger>(&trigger);
        if (trigger)
            trigger->ExitTrigger();
    }
}

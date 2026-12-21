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

// Declaration names: PS2 type record 0x011FE028.
class EExitEngagableTrigger : public Event
{
public:
    // Original nested type record 0x011FE01C.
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

// PC 0x00621C40; PS2 procedure 0x011FE058.
#pragma optimize("w", on)
EExitEngagableTrigger::EExitEngagableTrigger(GRuntimeInstance* pRaceActivity)
    : Event(16),
      fRaceActivity(pRaceActivity)
{
}
#pragma optimize("", on)

// PC 0x00621C60; PS2 procedure 0x011FE388.
const char* EExitEngagableTrigger::GetEventName() const
{
    return "EExitEngagableTrigger";
}


// PC 0x0062C5D0; PS2 procedure 0x011FE400.
void EExitEngagableTrigger_MakeEvent_Callback(const void* staticData)
{
    const EExitEngagableTrigger::StaticData* data = static_cast<const EExitEngagableTrigger::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EExitEngagableTrigger) + 15U) & ~15U;
    if (memory)
        ::new (memory) EExitEngagableTrigger(data->fRaceActivity);
}

// PC 0x0062C600; PS2 procedure 0x011FE478.
int EExitEngagableTrigger_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) EExitEngagableTrigger(reinterpret_cast<GRuntimeInstance*>(const_cast<char*>(lua_tostring(L, 1))));
    }
    return 0;
}

// PC 0x00621C70; PS2 procedure 0x011FE514.
void EExitEngagableTrigger_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EExitEngagableTrigger::StaticData* data = static_cast<EExitEngagableTrigger::StaticData*>(staticData);
    new (&data->fRaceActivity) CARP::TagReference(context);
}

// R26 complete event executor; native 00640870..00640907.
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

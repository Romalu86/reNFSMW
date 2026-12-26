#include "../../interfaces/simentities/IPlayer.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../sim/simulation.h"
#include "../../eaxsound/eaxsound.hpp"
#include "../../../bware/inc/bware.hpp"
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

class EReloadHud : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EReloadHud();
    virtual ~EReloadHud();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EReloadHud::EReloadHud()
    : Event(16)
{
}
#pragma optimize("", on)

const char* EReloadHud::GetEventName() const
{
    return "EReloadHud";
}

void EReloadHud_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EReloadHud_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EReloadHud) + 15U) & ~15U;
    if (memory)
        ::new (memory) EReloadHud();
}

int EReloadHud_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EReloadHud) + 15U) & ~15U;
        if (memory)
            ::new (memory) EReloadHud();
    }
    return 0;
}

EReloadHud::~EReloadHud()
{
    for (IPlayer** current=IPlayer::GetList(PLAYER_LOCAL).begin();current!=IPlayer::GetList(PLAYER_LOCAL).end();++current)
    {
        IPlayer* player=*current;
        if (Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN)
        {
            const bool drag=GRaceStatus::Exists() && static_cast<int>(GRaceStatus::Get().GetRaceType())==2;
            const bool challenge=GRaceStatus::Exists() && static_cast<int>(GRaceStatus::Get().GetRaceType())==8;
            if (player==IPlayer::First(PLAYER_LOCAL)) player->SetHud(drag?PHT_DRAG_SPLIT1:PHT_SPLIT1);
            else player->SetHud(drag?PHT_DRAG_SPLIT2:PHT_SPLIT2);
            if (!challenge) g_pEAXSound->QueueNISButtonThrough(bStringHash("IntroNisDDEnd"),0);
        }
        else if (GRaceStatus::Exists())
        {
            const bool challenge=static_cast<int>(GRaceStatus::Get().GetRaceType())==8;
            player->SetHud(static_cast<int>(GRaceStatus::Get().GetRaceType())==2?PHT_DRAG:PHT_STANDARD);
            if (!challenge && GRaceStatus::Get().GetRaceParameters() && static_cast<int>(GRaceStatus::Get().GetRaceType())!=-1)
                g_pEAXSound->QueueNISButtonThrough(bStringHash("RESTART_FAKE"),-1);
        }
        else player->SetHud(PHT_STANDARD);
    }
}

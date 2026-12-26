#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../interfaces/simentities/IPlayer.h"
#include "../../Camera/ICE/ICEManager.hpp"
#include "../../camera/CameraAI.hpp"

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
ECinematicMoment::~ECinematicMoment()
{
    if (static_cast<int>(IPlayer::Count(PLAYER_ALL))<=1 && IPlayer::First(PLAYER_LOCAL)) {
        void (ICEManager::*setCamera)(const char*, const char*) = &ICEManager::SetGenericCameraToPlay;
        (TheICEManager.*setCamera)(fGenericGroupName,fGenericTrackName);
        CameraAI::SetAction(EVIEW_PLAYER1,"CDActionIce");
    }
}
#pragma optimize("", on)

ECinematicMoment::ECinematicMoment(const char* pGenericGroupName, const char* pGenericTrackName, float pEventRadius)
    : Event(32),
      fGenericGroupName(pGenericGroupName),
      fGenericTrackName(pGenericTrackName),
      fEventRadius(pEventRadius)
{
}

const char* ECinematicMoment::GetEventName() const
{
    return "ECinematicMoment";
}

void ECinematicMoment_MakeEvent_Callback(const void* staticData)
{
    const ECinematicMoment::StaticData* data = static_cast<const ECinematicMoment::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECinematicMoment) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECinematicMoment(data->fGenericGroupName, data->fGenericTrackName, data->fEventRadius);
}

int ECinematicMoment_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 3)
    {
        struct Number
        {
            double value;
            explicit Number(lua_Number number) : value(number) {}
            operator float() const { return static_cast<float>(value); }
        };
        new (gCreationPoint) ECinematicMoment(lua_tostring(luaState, 1), lua_tostring(luaState, 2), Number(lua_tonumber(luaState, 3)));
    }
    return 0;
}

void ECinematicMoment_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ECinematicMoment::StaticData* data = static_cast<ECinematicMoment::StaticData*>(staticData);
    new (&data->fGenericGroupName) CARP::TagReference(context);
    new (&data->fGenericTrackName) CARP::TagReference(context);
}

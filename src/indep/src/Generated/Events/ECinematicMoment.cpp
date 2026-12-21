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

// Declaration names: PS2 type record 0x011F5544.


// PC 00640550; independent named ICE header boundary retained.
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

// PC 0x00621120; PS2 procedure 0x011F5574.
ECinematicMoment::ECinematicMoment(const char* pGenericGroupName, const char* pGenericTrackName, float pEventRadius)
    : Event(32),
      fGenericGroupName(pGenericGroupName),
      fGenericTrackName(pGenericTrackName),
      fEventRadius(pEventRadius)
{
}

// PC 0x00621150; PS2 procedure 0x011F57F0.
const char* ECinematicMoment::GetEventName() const
{
    return "ECinematicMoment";
}


// PC 0x0062B430; PS2 procedure 0x011F5868.
void ECinematicMoment_MakeEvent_Callback(const void* staticData)
{
    const ECinematicMoment::StaticData* data = static_cast<const ECinematicMoment::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECinematicMoment) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECinematicMoment(data->fGenericGroupName, data->fGenericTrackName, data->fEventRadius);
}

// PC 0x0062B470; PS2 procedure 0x011F58E0.
int ECinematicMoment_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 3)
    {
        struct Number
        {
            double value;
            explicit Number(lua_Number number) : value(number) {}
            operator float() const { return static_cast<float>(value); }
        };
        new (gCreationPoint) ECinematicMoment(lua_tostring(L, 1), lua_tostring(L, 2), Number(lua_tonumber(L, 3)));
    }
    return 0;
}

// PC 0x00621160; PS2 procedure 0x011F5988.
void ECinematicMoment_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ECinematicMoment::StaticData* data = static_cast<ECinematicMoment::StaticData*>(staticData);
    new (&data->fGenericGroupName) CARP::TagReference(context);
    new (&data->fGenericTrackName) CARP::TagReference(context);
}

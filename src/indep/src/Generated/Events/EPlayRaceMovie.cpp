#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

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

// Declaration names: PS2 type record 0x0121ACCC.
#include "EPlayRaceMovie.h"
#include "../../frontend/menuscreens/ingame/InGameMovieScreen.hpp"
#include "../../frontend/menuscreens/ingame/InGameTutorialScreen.hpp"
#include "../../../bware/inc/bware.hpp"




#pragma optimize("w", on)
EPlayRaceMovie::EPlayRaceMovie(const char* pMovieName) : Event(16)
{
    fMovieName = EventManager::EmbedField(this, pMovieName);
    new (static_cast<int>(sizeof(EFadeScreenOn))) EFadeScreenOn(false);
    if (bStrICmp("drag_tutorial", fMovieName) == 0 ||
        bStrICmp("speedtrap_tutorial", fMovieName) == 0 ||
        bStrICmp("tollbooth_tutorial", fMovieName) == 0 ||
        bStrICmp("pursuit_tutorial", fMovieName) == 0 ||
        bStrICmp("bounty_tutorial", fMovieName) == 0)
        InGameAnyTutorialScreen::LaunchMovie(fMovieName, 0);
    else
        InGameAnyMovieScreen::LaunchMovie(fMovieName);
}
#pragma optimize("", on)

// PC 0x00623D20; PS2 procedure 0x0121AE64.
EPlayRaceMovie::~EPlayRaceMovie()
{
}

// PC 0x00623D30; PS2 procedure 0x0121AEDC.
const char* EPlayRaceMovie::GetEventName() const
{
    return "EPlayRaceMovie";
}


// PC 0x0062F970; PS2 procedure 0x0121AF54.
void EPlayRaceMovie_MakeEvent_Callback(const void* staticData)
{
    const EPlayRaceMovie::StaticData* data = static_cast<const EPlayRaceMovie::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EPlayRaceMovie))) EPlayRaceMovie(data->fMovieName);
}

// PC 0x0062F9C0; PS2 procedure 0x0121AFCC.
int EPlayRaceMovie_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(EPlayRaceMovie))) EPlayRaceMovie(lua_tostring(L, 1));
    }
    return 0;
}

// PC 0x00623D40; PS2 procedure 0x0121B068.
void EPlayRaceMovie_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EPlayRaceMovie::StaticData* data = static_cast<EPlayRaceMovie::StaticData*>(staticData);
    new (&data->fMovieName) CARP::TagReference(context);
}

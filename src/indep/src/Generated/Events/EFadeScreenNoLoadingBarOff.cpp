#include "../../frontend/fenginterfaces/FEngInterface.hpp"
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

class EFadeScreenNoLoadingBarOff : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EFadeScreenNoLoadingBarOff();
    virtual ~EFadeScreenNoLoadingBarOff();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EFadeScreenNoLoadingBarOff::~EFadeScreenNoLoadingBarOff()
{
}
#pragma optimize("", on)

const char* EFadeScreenNoLoadingBarOff::GetEventName() const
{
    return "EFadeScreenNoLoadingBarOff";
}

void EFadeScreenNoLoadingBarOff_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EFadeScreenNoLoadingBarOff_MakeEvent_Callback(const void* staticData )
{
    new (static_cast<int>(sizeof(EFadeScreenNoLoadingBarOff))) EFadeScreenNoLoadingBarOff();
}

int EFadeScreenNoLoadingBarOff_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        new (static_cast<int>(sizeof(EFadeScreenNoLoadingBarOff))) EFadeScreenNoLoadingBarOff();
    }
    return 0;
}

EFadeScreenNoLoadingBarOff::EFadeScreenNoLoadingBarOff()
    : Event(16)
{
    if (cFEng::Get()->IsPackagePushed("FadeScreenNoLoadingBar.fng"))
        cFEng::Get()->PopNoControlPackage("FadeScreenNoLoadingBar.fng");
}

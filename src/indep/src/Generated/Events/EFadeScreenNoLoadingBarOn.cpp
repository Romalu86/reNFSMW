#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/FEManager.hpp"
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

class EFadeScreenNoLoadingBarOn : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EFadeScreenNoLoadingBarOn();
    virtual ~EFadeScreenNoLoadingBarOn();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EFadeScreenNoLoadingBarOn::~EFadeScreenNoLoadingBarOn()
{
}
#pragma optimize("", on)

const char* EFadeScreenNoLoadingBarOn::GetEventName() const
{
    return "EFadeScreenNoLoadingBarOn";
}

void EFadeScreenNoLoadingBarOn_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EFadeScreenNoLoadingBarOn_MakeEvent_Callback(const void* staticData )
{
    new (static_cast<int>(sizeof(EFadeScreenNoLoadingBarOn))) EFadeScreenNoLoadingBarOn();
}

int EFadeScreenNoLoadingBarOn_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        new (static_cast<int>(sizeof(EFadeScreenNoLoadingBarOn))) EFadeScreenNoLoadingBarOn();
    }
    return 0;
}

EFadeScreenNoLoadingBarOn::EFadeScreenNoLoadingBarOn()
    : Event(16)
{
    if (!cFEng::Get()->IsPackagePushed("FadeScreenNoLoadingBar.fng"))
    {
        FEManager::Get()->SuppressControllerError(true);
        cFEng::Get()->PushNoControlPackage("FadeScreenNoLoadingBar.fng",FE_PACKAGE_PRIORITY_SECOND_CLOSEST);
    }
}

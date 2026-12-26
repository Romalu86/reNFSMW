#include "../../Main/Event.h"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
extern const char* const LoadingBootName;
extern unsigned int gPcTrackUnloadFlag;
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

class EShowMarketingScreen : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fShowFor;
    };
    EShowMarketingScreen(int pShowFor);
    virtual ~EShowMarketingScreen();
    virtual const char* GetEventName() const;
private:
    int fShowFor;
};

#pragma optimize("w", on)
EShowMarketingScreen::~EShowMarketingScreen()
{
}
#pragma optimize("", on)

const char* EShowMarketingScreen::GetEventName() const
{
    return "EShowMarketingScreen";
}

void EShowMarketingScreen_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EShowMarketingScreen_MakeEvent_Callback(const void* staticData)
{
    const EShowMarketingScreen::StaticData* data = static_cast<const EShowMarketingScreen::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EShowMarketingScreen))) EShowMarketingScreen(data->fShowFor);
}

int EShowMarketingScreen_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(EShowMarketingScreen))) EShowMarketingScreen(static_cast<int>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

EShowMarketingScreen::EShowMarketingScreen(int pShowFor)
    : Event(16), fShowFor(pShowFor)
{
    gPcTrackUnloadFlag=1;
    if (cFEng::Get()->IsPackageInControl(LoadingBootName)) cFEng::Get()->QueuePackagePop(1);
    if (!cFEng::Get()->IsPackageInControl("Marketing1.fng"))
        cFEng::Get()->QueuePackagePush("Marketing1.fng",fShowFor,0,false);
}

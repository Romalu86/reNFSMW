#include "../../frontend/FEManager.hpp"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"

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

class EShowMessageScreen : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        unsigned int fID;
    };
    EShowMessageScreen(unsigned int pID);
    virtual ~EShowMessageScreen();
    virtual const char* GetEventName() const;
private:
    unsigned int fID;
};

// PC00625090..006250E9.
#pragma optimize("w", on)
EShowMessageScreen::~EShowMessageScreen()
{
    cFEng::Get()->QueuePackagePush("SixDaysLater.fng",static_cast<int>(fID),0,false);
}
#pragma optimize("", on)

const char* EShowMessageScreen::GetEventName() const
{
    return "EShowMessageScreen";
}

void EShowMessageScreen_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

void EShowMessageScreen_MakeEvent_Callback(const void* staticData)
{
    const EShowMessageScreen::StaticData* data = static_cast<const EShowMessageScreen::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EShowMessageScreen))) EShowMessageScreen(data->fID);
}

int EShowMessageScreen_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(EShowMessageScreen))) EShowMessageScreen(static_cast<unsigned int>(lua_tonumber(L, 1)));
    }
    return 0;
}



EShowMessageScreen::EShowMessageScreen(unsigned int pID)
    : Event(16), fID(pID)
{
    FEManager::Get()->SuppressControllerError(true);
}

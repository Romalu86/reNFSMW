#include "../../interfaces/simactivities/INIS.h"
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

class ENISFreeze : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fFreezeAnimation;
    };
    ENISFreeze(int pFreezeAnimation);
    virtual ~ENISFreeze();
    virtual const char* GetEventName() const;
private:
    int fFreezeAnimation;
};

#pragma optimize("w", on)
ENISFreeze::~ENISFreeze()
{
}
#pragma optimize("", on)

const char* ENISFreeze::GetEventName() const
{
    return "ENISFreeze";
}

void ENISFreeze_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISFreeze_MakeEvent_Callback(const void* staticData)
{
    const ENISFreeze::StaticData* data = static_cast<const ENISFreeze::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISFreeze))) ENISFreeze(data->fFreezeAnimation);
}

int ENISFreeze_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(ENISFreeze))) ENISFreeze(static_cast<int>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

ENISFreeze::ENISFreeze(int pFreezeAnimation)
    : Event(16), fFreezeAnimation(pFreezeAnimation)
{
    if (INIS* nis=INIS::Get())
    {
        if (fFreezeAnimation!=0) nis->Pause();
        else nis->UnPause();
    }
}

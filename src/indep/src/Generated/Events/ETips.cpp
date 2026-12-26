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

class ETips : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fPlayerIndex;
        int fTipNum;
    };
    ETips(int pPlayerIndex, int pTipNum);
    virtual ~ETips();
    virtual const char* GetEventName() const;
private:
    int fPlayerIndex;
    int fTipNum;
};

#pragma optimize("w", on)
ETips::ETips(int pPlayerIndex, int pTipNum)
    : Event(16),
      fPlayerIndex(pPlayerIndex),
      fTipNum(pTipNum)
{
}
#pragma optimize("", on)

ETips::~ETips()
{
}

const char* ETips::GetEventName() const
{
    return "ETips";
}

void ETips_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ETips_MakeEvent_Callback(const void* staticData)
{
    const ETips::StaticData* data = static_cast<const ETips::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ETips) + 15U) & ~15U;
    if (memory)
        ::new (memory) ETips(data->fPlayerIndex, data->fTipNum);
}

int ETips_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (gCreationPoint) ETips(static_cast<int>(lua_tonumber(luaState, 1)), static_cast<int>(lua_tonumber(luaState, 2)));
    }
    return 0;
}

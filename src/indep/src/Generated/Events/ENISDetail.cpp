extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../World/Scenery.hpp"
extern SceneryDetailLevel ForceAllSceneryDetailLevels;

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

class ENISDetail : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fSceneryDetail;
    };
    ENISDetail(int pSceneryDetail);
    virtual ~ENISDetail();
    virtual const char* GetEventName() const;
private:
    int fSceneryDetail;
};

#pragma optimize("w", on)
ENISDetail::~ENISDetail()
{
    switch (fSceneryDetail) {
    case -1: ForceAllSceneryDetailLevels = SCENERY_DETAIL_NONE; break;
    default: ForceAllSceneryDetailLevels = SCENERY_DETAIL_NONE; break;
    case 0: ForceAllSceneryDetailLevels = SCENERY_DETAIL_HIGH; break;
    case 1: ForceAllSceneryDetailLevels = SCENERY_DETAIL_MEDIUM; break;
    case 2: ForceAllSceneryDetailLevels = SCENERY_DETAIL_LOW; break;
    case 3: ForceAllSceneryDetailLevels = SCENERY_DETAIL_REFLECTION; break;
    }
}
#pragma optimize("", on)

ENISDetail::ENISDetail(int pSceneryDetail)
    : Event(16),
      fSceneryDetail(pSceneryDetail)
{
}

const char* ENISDetail::GetEventName() const
{
    return "ENISDetail";
}

void ENISDetail_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISDetail_MakeEvent_Callback(const void* staticData)
{
    const ENISDetail::StaticData* data = static_cast<const ENISDetail::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISDetail) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISDetail(data->fSceneryDetail);
}

int ENISDetail_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) ENISDetail(static_cast<int>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

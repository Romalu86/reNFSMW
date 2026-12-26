#include "../../world/Scenery.hpp"
#include "../../misc/gameflow.hpp"
#include "../../../bware/inc/bware.hpp"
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

class ENISWolrdGeometry : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        const char* fSceneryGroupName;
        int fEnable;
    };
    ENISWolrdGeometry(const char* pSceneryGroupName, int pEnable);
    virtual ~ENISWolrdGeometry();
    virtual const char* GetEventName() const;
private:
    const char* fSceneryGroupName;
    int fEnable;
};

#pragma optimize("w", on)
ENISWolrdGeometry::~ENISWolrdGeometry()
{
}
#pragma optimize("", on)

const char* ENISWolrdGeometry::GetEventName() const
{
    return "ENISWolrdGeometry";
}

void ENISWolrdGeometry_MakeEvent_Callback(const void* staticData)
{
    const ENISWolrdGeometry::StaticData* data = static_cast<const ENISWolrdGeometry::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISWolrdGeometry))) ENISWolrdGeometry(data->fSceneryGroupName, data->fEnable);
}

int ENISWolrdGeometry_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (static_cast<int>(sizeof(ENISWolrdGeometry))) ENISWolrdGeometry(lua_tostring(luaState, 1), static_cast<int>(lua_tonumber(luaState, 2)));
    }
    return 0;
}

void ENISWolrdGeometry_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ENISWolrdGeometry::StaticData* data = static_cast<ENISWolrdGeometry::StaticData*>(staticData);
    new (&data->fSceneryGroupName) CARP::TagReference(context);
}

ENISWolrdGeometry::ENISWolrdGeometry(const char* pSceneryGroupName, int pEnable)
    : Event(16), fSceneryGroupName(EventManager::EmbedField(this,pSceneryGroupName)), fEnable(pEnable)
{
    if (fSceneryGroupName && bStrLen(fSceneryGroupName)!=0)
    {
        if (fEnable!=0) EnableBarrierSceneryGroup(fSceneryGroupName,false);
        else DisableSceneryGroup(bStringHash(fSceneryGroupName));
    }
}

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

// Declaration names: PS2 type record 0x0121565C.
class ENISWolrdGeometry : public Event
{
public:
    // Original nested type record 0x01215650.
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

// PC 0x00623890; PS2 procedure 0x0121586C.
#pragma optimize("w", on)
ENISWolrdGeometry::~ENISWolrdGeometry()
{
}
#pragma optimize("", on)

// PC 0x006238A0; PS2 procedure 0x012158E4.
const char* ENISWolrdGeometry::GetEventName() const
{
    return "ENISWolrdGeometry";
}


// PC 0x0062EFD0; PS2 procedure 0x0121595C.
void ENISWolrdGeometry_MakeEvent_Callback(const void* staticData)
{
    const ENISWolrdGeometry::StaticData* data = static_cast<const ENISWolrdGeometry::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISWolrdGeometry))) ENISWolrdGeometry(data->fSceneryGroupName, data->fEnable);
}

// PC 0x0062F030; PS2 procedure 0x012159D4.
int ENISWolrdGeometry_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (static_cast<int>(sizeof(ENISWolrdGeometry))) ENISWolrdGeometry(lua_tostring(L, 1), static_cast<int>(lua_tonumber(L, 2)));
    }
    return 0;
}

// PC 0x006238B0; PS2 procedure 0x01215A70.
void ENISWolrdGeometry_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ENISWolrdGeometry::StaticData* data = static_cast<ENISWolrdGeometry::StaticData*>(staticData);
    new (&data->fSceneryGroupName) CARP::TagReference(context);
}

// Complete original PC operation 0x62ef00; typed C++ control/data/lifetime.
ENISWolrdGeometry::ENISWolrdGeometry(const char* pSceneryGroupName, int pEnable)
    : Event(16), fSceneryGroupName(EventManager::EmbedField(this,pSceneryGroupName)), fEnable(pEnable)
{
    if (fSceneryGroupName && bStrLen(fSceneryGroupName)!=0)
    {
        if (fEnable!=0) EnableBarrierSceneryGroup(fSceneryGroupName,false);
        else DisableSceneryGroup(bStringHash(fSceneryGroupName));
    }
}

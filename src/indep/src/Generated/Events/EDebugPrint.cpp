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

class EDebugPrint : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        const char* fDebugMsg;
    };
    EDebugPrint(const char* pDebugMsg);
    virtual ~EDebugPrint();
    virtual const char* GetEventName() const;
private:
    const char* fDebugMsg;
};

#pragma optimize("w", on)
EDebugPrint::~EDebugPrint()
{
}
#pragma optimize("", on)

const char* EDebugPrint::GetEventName() const
{
    return "EDebugPrint";
}

EDebugPrint::EDebugPrint(const char* pDebugMsg)
    : Event(16),
      fDebugMsg(EventManager::EmbedField(this, pDebugMsg))
{
}

void EDebugPrint_MakeEvent_Callback(const void* staticData)
{
    const EDebugPrint::StaticData* data = static_cast<const EDebugPrint::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EDebugPrint))) EDebugPrint(data->fDebugMsg);
}

int EDebugPrint_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(EDebugPrint))) EDebugPrint(lua_tostring(luaState, 1));
    }
    return 0;
}

void EDebugPrint_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EDebugPrint::StaticData* data = static_cast<EDebugPrint::StaticData*>(staticData);
    new (&data->fDebugMsg) CARP::TagReference(context);
}

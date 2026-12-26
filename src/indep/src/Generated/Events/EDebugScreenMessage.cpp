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

class EDebugScreenMessage : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        const char* fDebugMsg;
        float fDuration;
        int fX;
        int fY;
    };
    EDebugScreenMessage(const char* pDebugMsg, float pDuration, int pX, int pY);
    virtual ~EDebugScreenMessage();
    virtual const char* GetEventName() const;
private:
    const char* fDebugMsg;
    float fDuration;
    int fX;
    int fY;
};

#pragma optimize("w", on)
EDebugScreenMessage::~EDebugScreenMessage()
{
}
#pragma optimize("", on)

const char* EDebugScreenMessage::GetEventName() const
{
    return "EDebugScreenMessage";
}

EDebugScreenMessage::EDebugScreenMessage(const char* pDebugMsg, float pDuration, int pX, int pY)
    : Event(32),
      fDebugMsg(EventManager::EmbedField(this, pDebugMsg)),
      fDuration(pDuration),
      fX(pX),
      fY(pY)
{
}

void EDebugScreenMessage_MakeEvent_Callback(const void* staticData)
{
    const EDebugScreenMessage::StaticData* data = static_cast<const EDebugScreenMessage::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EDebugScreenMessage))) EDebugScreenMessage(data->fDebugMsg, data->fDuration, data->fX, data->fY);
}

int EDebugScreenMessage_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 4)
    {
        new (static_cast<int>(sizeof(EDebugScreenMessage))) EDebugScreenMessage(lua_tostring(luaState, 1), static_cast<float>(lua_tonumber(luaState, 2)), static_cast<int>(lua_tonumber(luaState, 3)), static_cast<int>(lua_tonumber(luaState, 4)));
    }
    return 0;
}

void EDebugScreenMessage_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EDebugScreenMessage::StaticData* data = static_cast<EDebugScreenMessage::StaticData*>(staticData);
    new (&data->fDebugMsg) CARP::TagReference(context);
}

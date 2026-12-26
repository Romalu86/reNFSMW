#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../../bware/inc/bware.hpp"
unsigned int FEHashUpper(const char* text);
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

class ENISOverlayMessage : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        const char* fOverlayName;
        const char* fOverlayMessage;
    };
    ENISOverlayMessage(const char* pOverlayName, const char* pOverlayMessage);
    virtual ~ENISOverlayMessage();
    virtual const char* GetEventName() const;
private:
    const char* fOverlayName;
    const char* fOverlayMessage;
};

#pragma optimize("w", on)
ENISOverlayMessage::~ENISOverlayMessage()
{
}
#pragma optimize("", on)

const char* ENISOverlayMessage::GetEventName() const
{
    return "ENISOverlayMessage";
}

void ENISOverlayMessage_MakeEvent_Callback(const void* staticData)
{
    const ENISOverlayMessage::StaticData* data = static_cast<const ENISOverlayMessage::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISOverlayMessage))) ENISOverlayMessage(data->fOverlayName, data->fOverlayMessage);
}

int ENISOverlayMessage_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (static_cast<int>(sizeof(ENISOverlayMessage))) ENISOverlayMessage(lua_tostring(luaState, 1), lua_tostring(luaState, 2));
    }
    return 0;
}

void ENISOverlayMessage_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ENISOverlayMessage::StaticData* data = static_cast<ENISOverlayMessage::StaticData*>(staticData);
    new (&data->fOverlayName) CARP::TagReference(context);
    new (&data->fOverlayMessage) CARP::TagReference(context);
}

ENISOverlayMessage::ENISOverlayMessage(const char* pOverlayName, const char* pOverlayMessage)
    : Event(16), fOverlayName(pOverlayName), fOverlayMessage(pOverlayMessage)
{
    if (fOverlayName && fOverlayMessage && bStrLen(fOverlayName)!=0 && bStrLen(fOverlayMessage)!=0)
        if (cFEng* frontend=cFEng::Get())
            frontend->QueuePackageMessage(FEHashUpper(fOverlayMessage),fOverlayName,0);
}

#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../../bware/inc/bware.hpp"
unsigned int FEHashUpper(const char*);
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

// Declaration names: PS2 type record 0x012112E8.
class ENISOverlayMessage : public Event
{
public:
    // Original nested type record 0x012112DC.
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

// PC 0x00623120; PS2 procedure 0x012115C4.
#pragma optimize("w", on)
ENISOverlayMessage::~ENISOverlayMessage()
{
}
#pragma optimize("", on)

// PC 0x00623130; PS2 procedure 0x0121163C.
const char* ENISOverlayMessage::GetEventName() const
{
    return "ENISOverlayMessage";
}


// PC 0x0062E4F0; PS2 procedure 0x012116B4.
void ENISOverlayMessage_MakeEvent_Callback(const void* staticData)
{
    const ENISOverlayMessage::StaticData* data = static_cast<const ENISOverlayMessage::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISOverlayMessage))) ENISOverlayMessage(data->fOverlayName, data->fOverlayMessage);
}

// PC 0x0062E550; PS2 procedure 0x0121172C.
int ENISOverlayMessage_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (static_cast<int>(sizeof(ENISOverlayMessage))) ENISOverlayMessage(lua_tostring(L, 1), lua_tostring(L, 2));
    }
    return 0;
}

// PC 0x00623140; PS2 procedure 0x012117C8.
void ENISOverlayMessage_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ENISOverlayMessage::StaticData* data = static_cast<ENISOverlayMessage::StaticData*>(staticData);
    new (&data->fOverlayName) CARP::TagReference(context);
    new (&data->fOverlayMessage) CARP::TagReference(context);
}

// Complete original PC operation 0x623060; typed C++ control/data/lifetime.
ENISOverlayMessage::ENISOverlayMessage(const char* pOverlayName, const char* pOverlayMessage)
    : Event(16), fOverlayName(pOverlayName), fOverlayMessage(pOverlayMessage)
{
    if (fOverlayName && fOverlayMessage && bStrLen(fOverlayName)!=0 && bStrLen(fOverlayMessage)!=0)
        if (cFEng* frontend=cFEng::Get())
            frontend->QueuePackageMessage(FEHashUpper(fOverlayMessage),fOverlayName,0);
}

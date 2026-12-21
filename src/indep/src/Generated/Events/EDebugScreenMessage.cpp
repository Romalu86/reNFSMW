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

// Declaration names: PS2 type record 0x011F7ED8.
class EDebugScreenMessage : public Event
{
public:
    // Original nested type record 0x011F7ECC.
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

// PC 0x00621420; PS2 procedure 0x011F8088.
#pragma optimize("w", on)
EDebugScreenMessage::~EDebugScreenMessage()
{
}
#pragma optimize("", on)

// PC 0x00621430; PS2 procedure 0x011F810C.
const char* EDebugScreenMessage::GetEventName() const
{
    return "EDebugScreenMessage";
}

// A04 additional original constructor
// PC 0x0062B890; PS2 procedure 0x011F7F08.
EDebugScreenMessage::EDebugScreenMessage(const char* pDebugMsg, float pDuration, int pX, int pY)
    : Event(32),
      fDebugMsg(EventManager::EmbedField(this, pDebugMsg)),
      fDuration(pDuration),
      fX(pX),
      fY(pY)
{
}

// PC 0x0062B930; PS2 procedure 0x011F8184.
void EDebugScreenMessage_MakeEvent_Callback(const void* staticData)
{
    const EDebugScreenMessage::StaticData* data = static_cast<const EDebugScreenMessage::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EDebugScreenMessage))) EDebugScreenMessage(data->fDebugMsg, data->fDuration, data->fX, data->fY);
}

// PC 0x0062B990; PS2 procedure 0x011F81FC.
int EDebugScreenMessage_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 4)
    {
        new (static_cast<int>(sizeof(EDebugScreenMessage))) EDebugScreenMessage(lua_tostring(L, 1), static_cast<float>(lua_tonumber(L, 2)), static_cast<int>(lua_tonumber(L, 3)), static_cast<int>(lua_tonumber(L, 4)));
    }
    return 0;
}

// PC 0x00621440; PS2 procedure 0x011F82A4.
void EDebugScreenMessage_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EDebugScreenMessage::StaticData* data = static_cast<EDebugScreenMessage::StaticData*>(staticData);
    new (&data->fDebugMsg) CARP::TagReference(context);
}

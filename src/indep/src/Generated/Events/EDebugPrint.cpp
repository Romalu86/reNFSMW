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

// Declaration names: PS2 type record 0x011F7AB8.
class EDebugPrint : public Event
{
public:
    // Original nested type record 0x011F7AAC.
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

// PC 0x006213B0; PS2 procedure 0x011F7BFC.
#pragma optimize("w", on)
EDebugPrint::~EDebugPrint()
{
}
#pragma optimize("", on)

// PC 0x006213C0; PS2 procedure 0x011F7C74.
const char* EDebugPrint::GetEventName() const
{
    return "EDebugPrint";
}

// A04 additional original constructor
// PC 0x0062B720; PS2 procedure 0x011F7AE8.
EDebugPrint::EDebugPrint(const char* pDebugMsg)
    : Event(16),
      fDebugMsg(EventManager::EmbedField(this, pDebugMsg))
{
}

// PC 0x0062B7B0; PS2 procedure 0x011F7CEC.
void EDebugPrint_MakeEvent_Callback(const void* staticData)
{
    const EDebugPrint::StaticData* data = static_cast<const EDebugPrint::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EDebugPrint))) EDebugPrint(data->fDebugMsg);
}

// PC 0x0062B800; PS2 procedure 0x011F7D64.
int EDebugPrint_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(EDebugPrint))) EDebugPrint(lua_tostring(L, 1));
    }
    return 0;
}

// PC 0x006213D0; PS2 procedure 0x011F7E00.
void EDebugPrint_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EDebugPrint::StaticData* data = static_cast<EDebugPrint::StaticData*>(staticData);
    new (&data->fDebugMsg) CARP::TagReference(context);
}

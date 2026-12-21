#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../world/WTrigger.h"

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

// Declaration names: PS2 type record 0x011FB1E4.
class EEnableTrigger : public Event
{
public:
    // Original nested type record 0x011FB1D8.
    struct StaticData : public Event::StaticData
    {
        CARP::Trigger* fTrigger;
    };
    EEnableTrigger(CARP::Trigger* pTrigger);
    virtual ~EEnableTrigger();
    virtual const char* GetEventName() const;
private:
    CARP::Trigger* fTrigger;
};

// PC00621930..0062194B.
#pragma optimize("w", on)
EEnableTrigger::~EEnableTrigger()
{
    if(fTrigger) static_cast<WTrigger*>(fTrigger)->Enable();
}
#pragma optimize("", on)

// PC 0x00621910; PS2 procedure 0x011FB214.
EEnableTrigger::EEnableTrigger(CARP::Trigger* pTrigger)
    : Event(16),
      fTrigger(pTrigger)
{
}

// PC 0x00621950; PS2 procedure 0x011FB454.
const char* EEnableTrigger::GetEventName() const
{
    return "EEnableTrigger";
}


// PC 0x0062C100; PS2 procedure 0x011FB4CC.
void EEnableTrigger_MakeEvent_Callback(const void* staticData)
{
    const EEnableTrigger::StaticData* data = static_cast<const EEnableTrigger::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEnableTrigger) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEnableTrigger(data->fTrigger);
}

// PC 0x0062C130; PS2 procedure 0x011FB544.
int EEnableTrigger_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) EEnableTrigger(reinterpret_cast<CARP::Trigger*>(const_cast<char*>(lua_tostring(L, 1))));
    }
    return 0;
}

// PC 0x00621960; PS2 procedure 0x011FB5E0.
void EEnableTrigger_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EEnableTrigger::StaticData* data = static_cast<EEnableTrigger::StaticData*>(staticData);
    new (&data->fTrigger) CARP::TagReference(context);
}

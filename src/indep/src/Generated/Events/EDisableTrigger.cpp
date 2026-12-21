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

// Declaration names: PS2 type record 0x011F963C.
class EDisableTrigger : public Event
{
public:
    // Original nested type record 0x011F9630.
    struct StaticData : public Event::StaticData
    {
        CARP::Trigger* fTrigger;
    };
    EDisableTrigger(CARP::Trigger* pTrigger);
    virtual ~EDisableTrigger();
    virtual const char* GetEventName() const;
private:
    CARP::Trigger* fTrigger;
};

// PC00621590..006215AB.
#pragma optimize("w", on)
EDisableTrigger::~EDisableTrigger()
{
    if(fTrigger) static_cast<WTrigger*>(fTrigger)->Disable();
}
#pragma optimize("", on)

// PC 0x00621570; PS2 procedure 0x011F966C.
EDisableTrigger::EDisableTrigger(CARP::Trigger* pTrigger)
    : Event(16),
      fTrigger(pTrigger)
{
}

// PC 0x006215B0; PS2 procedure 0x011F98AC.
const char* EDisableTrigger::GetEventName() const
{
    return "EDisableTrigger";
}


// PC 0x0062BC50; PS2 procedure 0x011F9924.
void EDisableTrigger_MakeEvent_Callback(const void* staticData)
{
    const EDisableTrigger::StaticData* data = static_cast<const EDisableTrigger::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDisableTrigger) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDisableTrigger(data->fTrigger);
}

// PC 0x0062BC80; PS2 procedure 0x011F999C.
int EDisableTrigger_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) EDisableTrigger(reinterpret_cast<CARP::Trigger*>(const_cast<char*>(lua_tostring(L, 1))));
    }
    return 0;
}

// PC 0x006215C0; PS2 procedure 0x011F9A38.
void EDisableTrigger_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EDisableTrigger::StaticData* data = static_cast<EDisableTrigger::StaticData*>(staticData);
    new (&data->fTrigger) CARP::TagReference(context);
}

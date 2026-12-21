#include "../../ecstasy/Emittersystem.h"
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

// Declaration names: PS2 type record 0x01214624.
class ENISStopEffects : public Event
{
public:
    // Original nested type record 0x01214618.
    struct StaticData : public Event::StaticData
    {
    };
    ENISStopEffects();
    virtual ~ENISStopEffects();
    virtual const char* GetEventName() const;
};

// PC 0x00623630; PS2 procedure 0x01214780.
#pragma optimize("w", on)
ENISStopEffects::~ENISStopEffects()
{
}
#pragma optimize("", on)

// PC 0x00623640; PS2 procedure 0x012147F8.
const char* ENISStopEffects::GetEventName() const
{
    return "ENISStopEffects";
}

// PC 0x00623650; PS2 procedure 0x01214984.
void ENISStopEffects_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062EBD0; PS2 procedure 0x01214870.
void ENISStopEffects_MakeEvent_Callback(const void* staticData )
{
    new (static_cast<int>(sizeof(ENISStopEffects))) ENISStopEffects();
}

// PC 0x0062EC20; PS2 procedure 0x012148E8.
int ENISStopEffects_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 0)
    {
        new (static_cast<int>(sizeof(ENISStopEffects))) ENISStopEffects();
    }
    return 0;
}

// Complete original PC operation 0x6235d0; typed C++ control/data/lifetime.
ENISStopEffects::ENISStopEffects()
    : Event(16)
{
    gEmitterSystem.KillEverything();
    gEmitterSystem.RefreshWorldEffects();
}

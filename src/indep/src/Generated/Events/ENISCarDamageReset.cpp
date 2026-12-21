#include "../../interfaces/simables/IDamageable.h"
#include "../../interfaces/simables/ISimable.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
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

// Declaration names: PS2 type record 0x0120A958.
class ENISCarDamageReset : public Event
{
public:
    // Original nested type record 0x0120A94C.
    struct StaticData : public Event::StaticData
    {
    };
    ENISCarDamageReset(unsigned int phSimable);
    virtual ~ENISCarDamageReset();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

// PC 0x00622A70; PS2 procedure 0x0120ADF0.
#pragma optimize("w", on)
ENISCarDamageReset::~ENISCarDamageReset()
{
}
#pragma optimize("", on)

// PC 0x00622A80; PS2 procedure 0x0120AE68.
const char* ENISCarDamageReset::GetEventName() const
{
    return "ENISCarDamageReset";
}

// PC 0x00622A90; PS2 procedure 0x0120AFF4.
void ENISCarDamageReset_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00639410; PS2 procedure 0x0120AEE0.
void ENISCarDamageReset_MakeEvent_Callback(const void* staticData )
{
    new (static_cast<int>(sizeof(ENISCarDamageReset))) ENISCarDamageReset(gEventDynamicData.fhSimable);
}

// PC 0x00639460; PS2 procedure 0x0120AF58.
int ENISCarDamageReset_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 0)
    {
        new (static_cast<int>(sizeof(ENISCarDamageReset))) ENISCarDamageReset(gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x639350; typed C++ control/data/lifetime.
ENISCarDamageReset::ENISCarDamageReset(unsigned int phSimable)
    : Event(16), fhSimable(phSimable)
{
    IDamageable* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<IDamageable>(&control))
                control->ResetDamage();
    }
}

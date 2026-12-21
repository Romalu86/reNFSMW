#include "../../interfaces/simables/INISCarControl.h"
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

// Declaration names: PS2 type record 0x0120A22C.
class ENISBurnout : public Event
{
public:
    // Original nested type record 0x0120A220.
    struct StaticData : public Event::StaticData
    {
        float fSpeed;
    };
    ENISBurnout(float pSpeed, unsigned int phSimable);
    virtual ~ENISBurnout();
    virtual const char* GetEventName() const;
private:
    float fSpeed;
    unsigned int fhSimable;
};

// PC 0x00622A40; PS2 procedure 0x0120A6D0.
#pragma optimize("w", on)
ENISBurnout::~ENISBurnout()
{
}
#pragma optimize("", on)

// PC 0x00622A50; PS2 procedure 0x0120A748.
const char* ENISBurnout::GetEventName() const
{
    return "ENISBurnout";
}

// PC 0x00622A60; PS2 procedure 0x0120A8D4.
void ENISBurnout_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00639260; PS2 procedure 0x0120A7C0.
void ENISBurnout_MakeEvent_Callback(const void* staticData)
{
    const ENISBurnout::StaticData* data = static_cast<const ENISBurnout::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISBurnout))) ENISBurnout(data->fSpeed, gEventDynamicData.fhSimable);
}

// PC 0x006392C0; PS2 procedure 0x0120A838.
int ENISBurnout_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(ENISBurnout))) ENISBurnout(static_cast<float>(lua_tonumber(L, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x639190; typed C++ control/data/lifetime.
ENISBurnout::ENISBurnout(float pSpeed, unsigned int phSimable)
    : Event(16), fSpeed(pSpeed), fhSimable(phSimable)
{
    INISCarControl* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarControl>(&control))
                control->SetBurnout(fSpeed);
    }
}

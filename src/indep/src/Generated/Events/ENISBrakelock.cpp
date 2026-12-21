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

// Declaration names: PS2 type record 0x01209AF4.
class ENISBrakelock : public Event
{
public:
    // Original nested type record 0x01209AE8.
    struct StaticData : public Event::StaticData
    {
        unsigned int fFront;
        unsigned int fRear;
    };
    ENISBrakelock(unsigned int pFront, unsigned int pRear, unsigned int phSimable);
    virtual ~ENISBrakelock();
    virtual const char* GetEventName() const;
private:
    unsigned int fFront;
    unsigned int fRear;
    unsigned int fhSimable;
};

// PC 0x00622A10; PS2 procedure 0x01209FA4.
#pragma optimize("w", on)
ENISBrakelock::~ENISBrakelock()
{
}
#pragma optimize("", on)

// PC 0x00622A20; PS2 procedure 0x0120A01C.
const char* ENISBrakelock::GetEventName() const
{
    return "ENISBrakelock";
}

// PC 0x00622A30; PS2 procedure 0x0120A1A8.
void ENISBrakelock_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00639090; PS2 procedure 0x0120A094.
void ENISBrakelock_MakeEvent_Callback(const void* staticData)
{
    const ENISBrakelock::StaticData* data = static_cast<const ENISBrakelock::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISBrakelock))) ENISBrakelock(data->fFront, data->fRear, gEventDynamicData.fhSimable);
}

// PC 0x006390F0; PS2 procedure 0x0120A10C.
int ENISBrakelock_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (static_cast<int>(sizeof(ENISBrakelock))) ENISBrakelock(static_cast<unsigned int>(lua_tonumber(L, 1)), static_cast<unsigned int>(lua_tonumber(L, 2)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x638fb0; typed C++ control/data/lifetime.
ENISBrakelock::ENISBrakelock(unsigned int pFront, unsigned int pRear, unsigned int phSimable)
    : Event(32), fFront(pFront), fRear(pRear), fhSimable(phSimable)
{
    INISCarControl* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarControl>(&control))
                control->SetBrakeLock(fFront!=0,fRear!=0);
    }
}

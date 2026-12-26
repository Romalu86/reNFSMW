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

class ENISBrakelock : public Event
{
public:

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

#pragma optimize("w", on)
ENISBrakelock::~ENISBrakelock()
{
}
#pragma optimize("", on)

const char* ENISBrakelock::GetEventName() const
{
    return "ENISBrakelock";
}

void ENISBrakelock_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISBrakelock_MakeEvent_Callback(const void* staticData)
{
    const ENISBrakelock::StaticData* data = static_cast<const ENISBrakelock::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISBrakelock))) ENISBrakelock(data->fFront, data->fRear, gEventDynamicData.fhSimable);
}

int ENISBrakelock_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (static_cast<int>(sizeof(ENISBrakelock))) ENISBrakelock(static_cast<unsigned int>(lua_tonumber(luaState, 1)), static_cast<unsigned int>(lua_tonumber(luaState, 2)), gEventDynamicData.fhSimable);
    }
    return 0;
}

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

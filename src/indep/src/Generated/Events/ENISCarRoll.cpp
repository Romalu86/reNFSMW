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

class ENISCarRoll : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fRoll;
        float fTime;
    };
    ENISCarRoll(float pRoll, float pTime, unsigned int phSimable);
    virtual ~ENISCarRoll();
    virtual const char* GetEventName() const;
private:
    float fRoll;
    float fTime;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ENISCarRoll::~ENISCarRoll()
{
}
#pragma optimize("", on)

const char* ENISCarRoll::GetEventName() const
{
    return "ENISCarRoll";
}

void ENISCarRoll_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISCarRoll_MakeEvent_Callback(const void* staticData)
{
    const ENISCarRoll::StaticData* data = static_cast<const ENISCarRoll::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISCarRoll))) ENISCarRoll(data->fRoll, data->fTime, gEventDynamicData.fhSimable);
}

int ENISCarRoll_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (static_cast<int>(sizeof(ENISCarRoll))) ENISCarRoll(static_cast<float>(lua_tonumber(luaState, 1)), static_cast<float>(lua_tonumber(luaState, 2)), gEventDynamicData.fhSimable);
    }
    return 0;
}

ENISCarRoll::ENISCarRoll(float pRoll, float pTime, unsigned int phSimable)
    : Event(32), fRoll(pRoll), fTime(pTime), fhSimable(phSimable)
{
    INISCarControl* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarControl>(&control))
                control->SetAnimRoll(fRoll,fTime);
    }
}

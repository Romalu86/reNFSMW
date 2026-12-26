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

class ENISCarShake : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fShake;
        float fRate;
        float fRamp;
        float fTime;
    };
    ENISCarShake(float pShake, float pRate, float pRamp, float pTime, unsigned int phSimable);
    virtual ~ENISCarShake();
    virtual const char* GetEventName() const;
private:
    float fShake;
    float fRate;
    float fRamp;
    float fTime;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ENISCarShake::~ENISCarShake()
{
}
#pragma optimize("", on)

const char* ENISCarShake::GetEventName() const
{
    return "ENISCarShake";
}

void ENISCarShake_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISCarShake_MakeEvent_Callback(const void* staticData)
{
    const ENISCarShake::StaticData* data = static_cast<const ENISCarShake::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISCarShake))) ENISCarShake(data->fShake, data->fRate, data->fRamp, data->fTime, gEventDynamicData.fhSimable);
}

int ENISCarShake_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 4)
    {
        new (static_cast<int>(sizeof(ENISCarShake))) ENISCarShake(static_cast<float>(lua_tonumber(luaState, 1)), static_cast<float>(lua_tonumber(luaState, 2)), static_cast<float>(lua_tonumber(luaState, 3)), static_cast<float>(lua_tonumber(luaState, 4)), gEventDynamicData.fhSimable);
    }
    return 0;
}

ENISCarShake::ENISCarShake(float pShake, float pRate, float pRamp, float pTime, unsigned int phSimable)
    : Event(32), fShake(pShake), fRate(pRate), fRamp(pRamp), fTime(pTime), fhSimable(phSimable)
{
    INISCarControl* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarControl>(&control))
                control->SetAnimShake(fShake,fRate,fRamp,fTime);
    }
}

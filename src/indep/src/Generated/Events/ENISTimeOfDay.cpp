extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;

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

class ENISTimeOfDay : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fTimeOfDay;
        float fUpdateRate;
        float fSunAzimuth;
        float fTimeOfDayOvercast;
    };
    ENISTimeOfDay(float pTimeOfDay, float pUpdateRate, float pSunAzimuth, float pTimeOfDayOvercast);
    virtual ~ENISTimeOfDay();
    virtual const char* GetEventName() const;
private:
    float fTimeOfDay;
    float fUpdateRate;
    float fSunAzimuth;
    float fTimeOfDayOvercast;
};

#pragma optimize("w", on)
ENISTimeOfDay::ENISTimeOfDay(float pTimeOfDay, float pUpdateRate, float pSunAzimuth, float pTimeOfDayOvercast)
    : Event(32),
      fTimeOfDay(pTimeOfDay),
      fUpdateRate(pUpdateRate),
      fSunAzimuth(pSunAzimuth),
      fTimeOfDayOvercast(pTimeOfDayOvercast)
{
}
#pragma optimize("", on)

ENISTimeOfDay::~ENISTimeOfDay()
{
}

const char* ENISTimeOfDay::GetEventName() const
{
    return "ENISTimeOfDay";
}

void ENISTimeOfDay_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISTimeOfDay_MakeEvent_Callback(const void* staticData)
{
    const ENISTimeOfDay::StaticData* data = static_cast<const ENISTimeOfDay::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISTimeOfDay) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISTimeOfDay(data->fTimeOfDay, data->fUpdateRate, data->fSunAzimuth, data->fTimeOfDayOvercast);
}

int ENISTimeOfDay_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 4)
    {
        new (gCreationPoint) ENISTimeOfDay(static_cast<float>((lua_tonumber(luaState, 1))), static_cast<float>((lua_tonumber(luaState, 2))), static_cast<float>((lua_tonumber(luaState, 3))), static_cast<float>((lua_tonumber(luaState, 4))));
    }
    return 0;
}

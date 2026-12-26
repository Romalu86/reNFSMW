void SetOverRideRainIntensity(float intensity);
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

class ENISRain : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fRainIntensity;
    };
    ENISRain(float pRainIntensity);
    virtual ~ENISRain();
    virtual const char* GetEventName() const;
private:
    float fRainIntensity;
};

#pragma optimize("w", on)
ENISRain::~ENISRain()
{
}
#pragma optimize("", on)

const char* ENISRain::GetEventName() const
{
    return "ENISRain";
}

void ENISRain_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISRain_MakeEvent_Callback(const void* staticData)
{
    const ENISRain::StaticData* data = static_cast<const ENISRain::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISRain))) ENISRain(data->fRainIntensity);
}

int ENISRain_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(ENISRain))) ENISRain(static_cast<float>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

ENISRain::ENISRain(float pRainIntensity)
    : Event(16), fRainIntensity(pRainIntensity)
{
    extern int PrecipitationEnable;
    PrecipitationEnable=1;
    SetOverRideRainIntensity(fRainIntensity);
}

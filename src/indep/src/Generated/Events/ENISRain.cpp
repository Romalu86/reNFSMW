
void SetOverRideRainIntensity(float);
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

// Declaration names: PS2 type record 0x01212458.
class ENISRain : public Event
{
public:
    // Original nested type record 0x0121244C.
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

// PC 0x00623440; PS2 procedure 0x012125E4.
#pragma optimize("w", on)
ENISRain::~ENISRain()
{
}
#pragma optimize("", on)

// PC 0x00623450; PS2 procedure 0x0121265C.
const char* ENISRain::GetEventName() const
{
    return "ENISRain";
}

// PC 0x00623460; PS2 procedure 0x012127E8.
void ENISRain_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062E840; PS2 procedure 0x012126D4.
void ENISRain_MakeEvent_Callback(const void* staticData)
{
    const ENISRain::StaticData* data = static_cast<const ENISRain::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISRain))) ENISRain(data->fRainIntensity);
}

// PC 0x0062E890; PS2 procedure 0x0121274C.
int ENISRain_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(ENISRain))) ENISRain(static_cast<float>(lua_tonumber(L, 1)));
    }
    return 0;
}

// Complete original PC operation 0x6233d0; typed C++ control/data/lifetime.
ENISRain::ENISRain(float pRainIntensity)
    : Event(16), fRainIntensity(pRainIntensity)
{
    extern int PrecipitationEnable;
    PrecipitationEnable=1;
    SetOverRideRainIntensity(fRainIntensity);
}

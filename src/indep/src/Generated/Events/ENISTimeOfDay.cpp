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

// Declaration names: PS2 type record 0x01214A08.
class ENISTimeOfDay : public Event
{
public:
    // Original nested type record 0x012149FC.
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

// PC 0x00623660; PS2 procedure 0x01214A38.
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

// PC 0x00623690; PS2 procedure 0x01214B70.
ENISTimeOfDay::~ENISTimeOfDay()
{
}

// PC 0x006236A0; PS2 procedure 0x01214BE8.
const char* ENISTimeOfDay::GetEventName() const
{
    return "ENISTimeOfDay";
}

// PC 0x006236B0; PS2 procedure 0x01214D80.
void ENISTimeOfDay_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062ECB0; PS2 procedure 0x01214C60.
void ENISTimeOfDay_MakeEvent_Callback(const void* staticData)
{
    const ENISTimeOfDay::StaticData* data = static_cast<const ENISTimeOfDay::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISTimeOfDay) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISTimeOfDay(data->fTimeOfDay, data->fUpdateRate, data->fSunAzimuth, data->fTimeOfDayOvercast);
}

// PC 0x0062ECF0; PS2 procedure 0x01214CD8.
int ENISTimeOfDay_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 4)
    {
        new (gCreationPoint) ENISTimeOfDay(static_cast<float>((lua_tonumber(luaState, 1))), static_cast<float>((lua_tonumber(luaState, 2))), static_cast<float>((lua_tonumber(luaState, 3))), static_cast<float>((lua_tonumber(luaState, 4))));
    }
    return 0;
}

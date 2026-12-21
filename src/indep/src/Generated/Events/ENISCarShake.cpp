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

// Declaration names: PS2 type record 0x0120BEE8.
class ENISCarShake : public Event
{
public:
    // Original nested type record 0x0120BEDC.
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

// PC 0x00622B00; PS2 procedure 0x0120C3B0.
#pragma optimize("w", on)
ENISCarShake::~ENISCarShake()
{
}
#pragma optimize("", on)

// PC 0x00622B10; PS2 procedure 0x0120C428.
const char* ENISCarShake::GetEventName() const
{
    return "ENISCarShake";
}

// PC 0x00622B20; PS2 procedure 0x0120C5C0.
void ENISCarShake_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00639980; PS2 procedure 0x0120C4A0.
void ENISCarShake_MakeEvent_Callback(const void* staticData)
{
    const ENISCarShake::StaticData* data = static_cast<const ENISCarShake::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISCarShake))) ENISCarShake(data->fShake, data->fRate, data->fRamp, data->fTime, gEventDynamicData.fhSimable);
}

// PC 0x006399F0; PS2 procedure 0x0120C518.
int ENISCarShake_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 4)
    {
        new (static_cast<int>(sizeof(ENISCarShake))) ENISCarShake(static_cast<float>(lua_tonumber(L, 1)), static_cast<float>(lua_tonumber(L, 2)), static_cast<float>(lua_tonumber(L, 3)), static_cast<float>(lua_tonumber(L, 4)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x639890; typed C++ control/data/lifetime.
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

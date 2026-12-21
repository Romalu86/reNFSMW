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

// Declaration names: PS2 type record 0x01229D8C.
class ESetSimRate : public Event
{
public:
    // Original nested type record 0x01229D80.
    struct StaticData : public Event::StaticData
    {
        float fSpeed;
        float fTransitionStepSize;
    };
    ESetSimRate(float pSpeed, float pTransitionStepSize);
    virtual ~ESetSimRate();
    virtual const char* GetEventName() const;
private:
    float fSpeed;
    float fTransitionStepSize;
};

// PC 0x00624EC0; PS2 procedure 0x01229DBC.
#pragma optimize("w", on)
ESetSimRate::ESetSimRate(float pSpeed, float pTransitionStepSize)
    : Event(16),
      fSpeed(pSpeed),
      fTransitionStepSize(pTransitionStepSize)
{
}
#pragma optimize("", on)

// PC 0x00624EE0; PS2 procedure 0x01229EDC.
ESetSimRate::~ESetSimRate()
{
}

// PC 0x00624EF0; PS2 procedure 0x01229F54.
const char* ESetSimRate::GetEventName() const
{
    return "ESetSimRate";
}

// PC 0x00624F00; PS2 procedure 0x0122A0E0.
void ESetSimRate_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00630D90; PS2 procedure 0x01229FCC.
void ESetSimRate_MakeEvent_Callback(const void* staticData)
{
    const ESetSimRate::StaticData* data = static_cast<const ESetSimRate::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESetSimRate) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESetSimRate(data->fSpeed, data->fTransitionStepSize);
}

// PC 0x00630DD0; PS2 procedure 0x0122A044.
int ESetSimRate_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (gCreationPoint) ESetSimRate(static_cast<float>((lua_tonumber(luaState, 1))), static_cast<float>((lua_tonumber(luaState, 2))));
    }
    return 0;
}

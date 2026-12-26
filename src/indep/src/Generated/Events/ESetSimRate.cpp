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

class ESetSimRate : public Event
{
public:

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

#pragma optimize("w", on)
ESetSimRate::ESetSimRate(float pSpeed, float pTransitionStepSize)
    : Event(16),
      fSpeed(pSpeed),
      fTransitionStepSize(pTransitionStepSize)
{
}
#pragma optimize("", on)

ESetSimRate::~ESetSimRate()
{
}

const char* ESetSimRate::GetEventName() const
{
    return "ESetSimRate";
}

void ESetSimRate_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ESetSimRate_MakeEvent_Callback(const void* staticData)
{
    const ESetSimRate::StaticData* data = static_cast<const ESetSimRate::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESetSimRate) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESetSimRate(data->fSpeed, data->fTransitionStepSize);
}

int ESetSimRate_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (gCreationPoint) ESetSimRate(static_cast<float>((lua_tonumber(luaState, 1))), static_cast<float>((lua_tonumber(luaState, 2))));
    }
    return 0;
}

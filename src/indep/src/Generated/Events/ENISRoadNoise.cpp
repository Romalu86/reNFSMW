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

class ENISRoadNoise : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fDisableRoadNoise;
    };
    ENISRoadNoise(int pDisableRoadNoise);
    virtual ~ENISRoadNoise();
    virtual const char* GetEventName() const;
private:
    int fDisableRoadNoise;
};

#pragma optimize("w", on)
ENISRoadNoise::~ENISRoadNoise()
{
}
#pragma optimize("", on)

const char* ENISRoadNoise::GetEventName() const
{
    return "ENISRoadNoise";
}

void ENISRoadNoise_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}
extern int Tweak_DisableRoadNoise;

ENISRoadNoise::ENISRoadNoise(int pDisableRoadNoise)
    : Event(16),
      fDisableRoadNoise(pDisableRoadNoise)
{
    Tweak_DisableRoadNoise = pDisableRoadNoise;
}

void ENISRoadNoise_MakeEvent_Callback(const void* staticData)
{
    const ENISRoadNoise::StaticData* data = static_cast<const ENISRoadNoise::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISRoadNoise) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISRoadNoise(data->fDisableRoadNoise);
}

int ENISRoadNoise_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) ENISRoadNoise(static_cast<int>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

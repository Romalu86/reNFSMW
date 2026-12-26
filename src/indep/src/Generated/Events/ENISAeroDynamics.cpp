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

class ENISAeroDynamics : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fAerodynamics;
    };
    ENISAeroDynamics(float pAerodynamics);
    virtual ~ENISAeroDynamics();
    virtual const char* GetEventName() const;
private:
    float fAerodynamics;
};

#pragma optimize("w", on)
ENISAeroDynamics::~ENISAeroDynamics()
{
}
#pragma optimize("", on)

const char* ENISAeroDynamics::GetEventName() const
{
    return "ENISAeroDynamics";
}

void ENISAeroDynamics_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}
extern float gNIS_AeroDynamics;

ENISAeroDynamics::ENISAeroDynamics(float pAerodynamics)
    : Event(16),
      fAerodynamics(pAerodynamics)
{
    gNIS_AeroDynamics = pAerodynamics;
}

void ENISAeroDynamics_MakeEvent_Callback(const void* staticData)
{
    const ENISAeroDynamics::StaticData* data = static_cast<const ENISAeroDynamics::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISAeroDynamics) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISAeroDynamics(data->fAerodynamics);
}

int ENISAeroDynamics_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) ENISAeroDynamics(static_cast<float>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

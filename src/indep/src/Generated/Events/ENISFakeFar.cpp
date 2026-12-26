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

class ENISFakeFar : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fFakeFar;
    };
    ENISFakeFar(float pFakeFar);
    virtual ~ENISFakeFar();
    virtual const char* GetEventName() const;
private:
    float fFakeFar;
};

#pragma optimize("w", on)
ENISFakeFar::ENISFakeFar(float pFakeFar)
    : Event(16),
      fFakeFar(pFakeFar)
{
}
#pragma optimize("", on)

ENISFakeFar::~ENISFakeFar()
{
}

const char* ENISFakeFar::GetEventName() const
{
    return "ENISFakeFar";
}

void ENISFakeFar_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISFakeFar_MakeEvent_Callback(const void* staticData)
{
    const ENISFakeFar::StaticData* data = static_cast<const ENISFakeFar::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISFakeFar) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISFakeFar(data->fFakeFar);
}

int ENISFakeFar_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) ENISFakeFar(static_cast<float>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

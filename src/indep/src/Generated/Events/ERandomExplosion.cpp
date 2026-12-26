extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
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

class ERandomExplosion : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fClass;
        int fType;
    };
    ERandomExplosion(int pClass, int pType, WTrigger* pTrigger);
    virtual ~ERandomExplosion();
    virtual const char* GetEventName() const;
private:
    int fClass;
    int fType;
    WTrigger* fTrigger;
};

#pragma optimize("w", on)
ERandomExplosion::ERandomExplosion(int pClass, int pType, WTrigger* pTrigger)
    : Event(32),
      fClass(pClass),
      fType(pType),
      fTrigger(pTrigger)
{
}
#pragma optimize("", on)

ERandomExplosion::~ERandomExplosion()
{
}

const char* ERandomExplosion::GetEventName() const
{
    return "ERandomExplosion";
}

void ERandomExplosion_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ERandomExplosion_MakeEvent_Callback(const void* staticData)
{
    const ERandomExplosion::StaticData* data = static_cast<const ERandomExplosion::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ERandomExplosion) + 15U) & ~15U;
    if (memory)
        ::new (memory) ERandomExplosion(data->fClass, data->fType, gEventDynamicData.fTrigger);
}

int ERandomExplosion_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (gCreationPoint) ERandomExplosion(static_cast<int>(lua_tonumber(luaState, 1)), static_cast<int>(lua_tonumber(luaState, 2)), gEventDynamicData.fTrigger);
    }
    return 0;
}

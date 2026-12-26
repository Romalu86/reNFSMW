#include "../../interfaces/simables/ISimable.h"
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

class EKillObject : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EKillObject(unsigned int phSimable, unsigned int phModel);
    virtual ~EKillObject();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
    unsigned int fhModel;
};

#pragma optimize("w", on)
EKillObject::EKillObject(unsigned int phSimable, unsigned int phModel)
    : Event(16),
      fhSimable(phSimable),
      fhModel(phModel)
{
}
#pragma optimize("", on)

const char* EKillObject::GetEventName() const
{
    return "EKillObject";
}

void EKillObject_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EKillObject_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EKillObject) + 15U) & ~15U;
    if (memory)
        ::new (memory) EKillObject(gEventDynamicData.fhSimable, gEventDynamicData.fhModel);
}

int EKillObject_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EKillObject) + 15U) & ~15U;
        if (memory)
            ::new (memory) EKillObject(gEventDynamicData.fhSimable, gEventDynamicData.fhModel);
    }
    return 0;
}

EKillObject::~EKillObject()
{
    ISimable* simulation = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (simulation)
        simulation->Kill();
}

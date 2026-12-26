#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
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

class EEnableModeling : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fEnable;
    };
    EEnableModeling(int pEnable, unsigned int phSimable);
    virtual ~EEnableModeling();
    virtual const char* GetEventName() const;
private:
    int fEnable;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
EEnableModeling::EEnableModeling(int pEnable, unsigned int phSimable)
    : Event(16),
      fEnable(pEnable),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EEnableModeling::GetEventName() const
{
    return "EEnableModeling";
}

void EEnableModeling_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EEnableModeling_MakeEvent_Callback(const void* staticData)
{
    const EEnableModeling::StaticData* data = static_cast<const EEnableModeling::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEnableModeling) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEnableModeling(data->fEnable, gEventDynamicData.fhSimable);
}

int EEnableModeling_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) EEnableModeling(static_cast<int>(lua_tonumber(luaState, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

EEnableModeling::~EEnableModeling()
{
    ISimable* isimable = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (isimable) {
        ICollisionBody* collision;
        isimable->PcQueryInterface<ICollisionBody>(&collision);
        if (collision) {
            if (fEnable)
                collision->EnableModeling();
            else
                collision->DisableModeling();
        }
    }
}

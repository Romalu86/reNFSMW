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

class ENISNitro : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        unsigned int fOn;
    };
    ENISNitro(unsigned int pOn, unsigned int phSimable);
    virtual ~ENISNitro();
    virtual const char* GetEventName() const;
private:
    unsigned int fOn;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ENISNitro::~ENISNitro()
{
}
#pragma optimize("", on)

const char* ENISNitro::GetEventName() const
{
    return "ENISNitro";
}

void ENISNitro_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISNitro_MakeEvent_Callback(const void* staticData)
{
    const ENISNitro::StaticData* data = static_cast<const ENISNitro::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISNitro))) ENISNitro(data->fOn, gEventDynamicData.fhSimable);
}

int ENISNitro_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(ENISNitro))) ENISNitro(static_cast<unsigned int>(lua_tonumber(luaState, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

ENISNitro::ENISNitro(unsigned int pOn, unsigned int phSimable)
    : Event(16), fOn(pOn), fhSimable(phSimable)
{
    INISCarEngine* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarEngine>(&control))
            {
                if (fOn==0)
                    control->SetNitro(false);
                else
                    control->SetNitro(true);
            }
    }
}

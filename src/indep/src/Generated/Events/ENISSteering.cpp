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

class ENISSteering : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fDegrees;
        float fBlendWeight;
    };
    ENISSteering(float pDegrees, float pBlendWeight, unsigned int phSimable);
    virtual ~ENISSteering();
    virtual const char* GetEventName() const;
private:
    float fDegrees;
    float fBlendWeight;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ENISSteering::~ENISSteering()
{
}
#pragma optimize("", on)

const char* ENISSteering::GetEventName() const
{
    return "ENISSteering";
}

void ENISSteering_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISSteering_MakeEvent_Callback(const void* staticData)
{
    const ENISSteering::StaticData* data = static_cast<const ENISSteering::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISSteering))) ENISSteering(data->fDegrees, data->fBlendWeight, gEventDynamicData.fhSimable);
}

int ENISSteering_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (static_cast<int>(sizeof(ENISSteering))) ENISSteering(static_cast<float>(lua_tonumber(luaState, 1)), static_cast<float>(lua_tonumber(luaState, 2)), gEventDynamicData.fhSimable);
    }
    return 0;
}

ENISSteering::ENISSteering(float pDegrees, float pBlendWeight, unsigned int phSimable)
    : Event(32), fDegrees(pDegrees), fBlendWeight(pBlendWeight), fhSimable(phSimable)
{
    INISCarControl* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarControl>(&control))
                control->SetSteering(fDegrees*(1.0f/360.0f),fBlendWeight);
    }
}

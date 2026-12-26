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

class ENISConstraint : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fDegrees;
    };
    ENISConstraint(float pDegrees, unsigned int phSimable);
    virtual ~ENISConstraint();
    virtual const char* GetEventName() const;
private:
    float fDegrees;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ENISConstraint::~ENISConstraint()
{
}
#pragma optimize("", on)

const char* ENISConstraint::GetEventName() const
{
    return "ENISConstraint";
}

void ENISConstraint_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISConstraint_MakeEvent_Callback(const void* staticData)
{
    const ENISConstraint::StaticData* data = static_cast<const ENISConstraint::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISConstraint))) ENISConstraint(data->fDegrees, gEventDynamicData.fhSimable);
}

int ENISConstraint_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(ENISConstraint))) ENISConstraint(static_cast<float>(lua_tonumber(luaState, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

ENISConstraint::ENISConstraint(float pDegrees, unsigned int phSimable)
    : Event(16), fDegrees(pDegrees), fhSimable(phSimable)
{
    INISCarControl* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarControl>(&control))
                control->SetConstraintAngle(fDegrees);
    }
}

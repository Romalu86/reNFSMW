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

class ENISBurnout : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fSpeed;
    };
    ENISBurnout(float pSpeed, unsigned int phSimable);
    virtual ~ENISBurnout();
    virtual const char* GetEventName() const;
private:
    float fSpeed;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ENISBurnout::~ENISBurnout()
{
}
#pragma optimize("", on)

const char* ENISBurnout::GetEventName() const
{
    return "ENISBurnout";
}

void ENISBurnout_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISBurnout_MakeEvent_Callback(const void* staticData)
{
    const ENISBurnout::StaticData* data = static_cast<const ENISBurnout::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISBurnout))) ENISBurnout(data->fSpeed, gEventDynamicData.fhSimable);
}

int ENISBurnout_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(ENISBurnout))) ENISBurnout(static_cast<float>(lua_tonumber(luaState, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

ENISBurnout::ENISBurnout(float pSpeed, unsigned int phSimable)
    : Event(16), fSpeed(pSpeed), fhSimable(phSimable)
{
    INISCarControl* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarControl>(&control))
                control->SetBurnout(fSpeed);
    }
}

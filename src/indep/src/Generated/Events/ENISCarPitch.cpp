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

class ENISCarPitch : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fPitch;
        float fTime;
    };
    ENISCarPitch(float pPitch, float pTime, unsigned int phSimable);
    virtual ~ENISCarPitch();
    virtual const char* GetEventName() const;
private:
    float fPitch;
    float fTime;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ENISCarPitch::~ENISCarPitch()
{
}
#pragma optimize("", on)

const char* ENISCarPitch::GetEventName() const
{
    return "ENISCarPitch";
}

void ENISCarPitch_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISCarPitch_MakeEvent_Callback(const void* staticData)
{
    const ENISCarPitch::StaticData* data = static_cast<const ENISCarPitch::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISCarPitch))) ENISCarPitch(data->fPitch, data->fTime, gEventDynamicData.fhSimable);
}

int ENISCarPitch_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (static_cast<int>(sizeof(ENISCarPitch))) ENISCarPitch(static_cast<float>(lua_tonumber(luaState, 1)), static_cast<float>(lua_tonumber(luaState, 2)), gEventDynamicData.fhSimable);
    }
    return 0;
}

ENISCarPitch::ENISCarPitch(float pPitch, float pTime, unsigned int phSimable)
    : Event(32), fPitch(pPitch), fTime(pTime), fhSimable(phSimable)
{
    INISCarControl* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarControl>(&control))
                control->SetAnimPitch(fPitch,fTime);
    }
}

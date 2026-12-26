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

class ENISNeutralRev : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        unsigned int fOn;
        float fThrottle;
        float fSpeed;
    };
    ENISNeutralRev(unsigned int pOn, float pThrottle, float pSpeed, unsigned int phSimable);
    virtual ~ENISNeutralRev();
    virtual const char* GetEventName() const;
private:
    unsigned int fOn;
    float fThrottle;
    float fSpeed;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
ENISNeutralRev::~ENISNeutralRev()
{
}
#pragma optimize("", on)

const char* ENISNeutralRev::GetEventName() const
{
    return "ENISNeutralRev";
}

void ENISNeutralRev_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISNeutralRev_MakeEvent_Callback(const void* staticData)
{
    const ENISNeutralRev::StaticData* data = static_cast<const ENISNeutralRev::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISNeutralRev))) ENISNeutralRev(data->fOn, data->fThrottle, data->fSpeed, gEventDynamicData.fhSimable);
}

int ENISNeutralRev_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 3)
    {
        new (static_cast<int>(sizeof(ENISNeutralRev))) ENISNeutralRev(static_cast<unsigned int>(lua_tonumber(luaState, 1)), static_cast<float>(lua_tonumber(luaState, 2)), static_cast<float>(lua_tonumber(luaState, 3)), gEventDynamicData.fhSimable);
    }
    return 0;
}

ENISNeutralRev::ENISNeutralRev(unsigned int pOn, float pThrottle, float pSpeed, unsigned int phSimable)
    : Event(32), fOn(pOn), fThrottle(pThrottle), fSpeed(pSpeed), fhSimable(phSimable)
{
    INISCarEngine* engine;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarEngine>(&engine))
            {
                if (fOn==0)
                    engine->SetNeutralRev(false,0.0f,0.0f);
                else
                    engine->SetNeutralRev(true,fThrottle,fSpeed);
            }
    }
}

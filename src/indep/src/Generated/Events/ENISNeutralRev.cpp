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

// Declaration names: PS2 type record 0x01210058.
class ENISNeutralRev : public Event
{
public:
    // Original nested type record 0x0121004C.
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

// PC 0x00622F40; PS2 procedure 0x012104FC.
#pragma optimize("w", on)
ENISNeutralRev::~ENISNeutralRev()
{
}
#pragma optimize("", on)

// PC 0x00622F50; PS2 procedure 0x01210574.
const char* ENISNeutralRev::GetEventName() const
{
    return "ENISNeutralRev";
}

// PC 0x00622F60; PS2 procedure 0x0121070C.
void ENISNeutralRev_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0063A030; PS2 procedure 0x012105EC.
void ENISNeutralRev_MakeEvent_Callback(const void* staticData)
{
    const ENISNeutralRev::StaticData* data = static_cast<const ENISNeutralRev::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISNeutralRev))) ENISNeutralRev(data->fOn, data->fThrottle, data->fSpeed, gEventDynamicData.fhSimable);
}

// PC 0x0063A090; PS2 procedure 0x01210664.
int ENISNeutralRev_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 3)
    {
        new (static_cast<int>(sizeof(ENISNeutralRev))) ENISNeutralRev(static_cast<unsigned int>(lua_tonumber(L, 1)), static_cast<float>(lua_tonumber(L, 2)), static_cast<float>(lua_tonumber(L, 3)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x639f20; typed C++ control/data/lifetime.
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

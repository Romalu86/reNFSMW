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

// Declaration names: PS2 type record 0x01210790.
class ENISNitro : public Event
{
public:
    // Original nested type record 0x01210784.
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

// PC 0x00622F70; PS2 procedure 0x01210C1C.
#pragma optimize("w", on)
ENISNitro::~ENISNitro()
{
}
#pragma optimize("", on)

// PC 0x00622F80; PS2 procedure 0x01210C94.
const char* ENISNitro::GetEventName() const
{
    return "ENISNitro";
}

// PC 0x00622F90; PS2 procedure 0x01210E20.
void ENISNitro_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0063A230; PS2 procedure 0x01210D0C.
void ENISNitro_MakeEvent_Callback(const void* staticData)
{
    const ENISNitro::StaticData* data = static_cast<const ENISNitro::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISNitro))) ENISNitro(data->fOn, gEventDynamicData.fhSimable);
}

// PC 0x0063A290; PS2 procedure 0x01210D84.
int ENISNitro_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(ENISNitro))) ENISNitro(static_cast<unsigned int>(lua_tonumber(L, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x63a140; typed C++ control/data/lifetime.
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

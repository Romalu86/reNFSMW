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

// Declaration names: PS2 type record 0x0120B078.
class ENISCarPitch : public Event
{
public:
    // Original nested type record 0x0120B06C.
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

// PC 0x00622AA0; PS2 procedure 0x0120B528.
#pragma optimize("w", on)
ENISCarPitch::~ENISCarPitch()
{
}
#pragma optimize("", on)

// PC 0x00622AB0; PS2 procedure 0x0120B5A0.
const char* ENISCarPitch::GetEventName() const
{
    return "ENISCarPitch";
}

// PC 0x00622AC0; PS2 procedure 0x0120B72C.
void ENISCarPitch_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x006395B0; PS2 procedure 0x0120B618.
void ENISCarPitch_MakeEvent_Callback(const void* staticData)
{
    const ENISCarPitch::StaticData* data = static_cast<const ENISCarPitch::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISCarPitch))) ENISCarPitch(data->fPitch, data->fTime, gEventDynamicData.fhSimable);
}

// PC 0x00639610; PS2 procedure 0x0120B690.
int ENISCarPitch_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (static_cast<int>(sizeof(ENISCarPitch))) ENISCarPitch(static_cast<float>(lua_tonumber(L, 1)), static_cast<float>(lua_tonumber(L, 2)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x6394d0; typed C++ control/data/lifetime.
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

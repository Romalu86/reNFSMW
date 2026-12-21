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

// Declaration names: PS2 type record 0x0120B7B0.
class ENISCarRoll : public Event
{
public:
    // Original nested type record 0x0120B7A4.
    struct StaticData : public Event::StaticData
    {
        float fRoll;
        float fTime;
    };
    ENISCarRoll(float pRoll, float pTime, unsigned int phSimable);
    virtual ~ENISCarRoll();
    virtual const char* GetEventName() const;
private:
    float fRoll;
    float fTime;
    unsigned int fhSimable;
};

// PC 0x00622AD0; PS2 procedure 0x0120BC60.
#pragma optimize("w", on)
ENISCarRoll::~ENISCarRoll()
{
}
#pragma optimize("", on)

// PC 0x00622AE0; PS2 procedure 0x0120BCD8.
const char* ENISCarRoll::GetEventName() const
{
    return "ENISCarRoll";
}

// PC 0x00622AF0; PS2 procedure 0x0120BE64.
void ENISCarRoll_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00639790; PS2 procedure 0x0120BD50.
void ENISCarRoll_MakeEvent_Callback(const void* staticData)
{
    const ENISCarRoll::StaticData* data = static_cast<const ENISCarRoll::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISCarRoll))) ENISCarRoll(data->fRoll, data->fTime, gEventDynamicData.fhSimable);
}

// PC 0x006397F0; PS2 procedure 0x0120BDC8.
int ENISCarRoll_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (static_cast<int>(sizeof(ENISCarRoll))) ENISCarRoll(static_cast<float>(lua_tonumber(L, 1)), static_cast<float>(lua_tonumber(L, 2)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x6396b0; typed C++ control/data/lifetime.
ENISCarRoll::ENISCarRoll(float pRoll, float pTime, unsigned int phSimable)
    : Event(32), fRoll(pRoll), fTime(pTime), fhSimable(phSimable)
{
    INISCarControl* control;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<INISCarControl>(&control))
                control->SetAnimRoll(fRoll,fTime);
    }
}

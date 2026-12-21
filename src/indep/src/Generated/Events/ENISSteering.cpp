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

// Declaration names: PS2 type record 0x01213910.
class ENISSteering : public Event
{
public:
    // Original nested type record 0x01213904.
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

// PC 0x006235A0; PS2 procedure 0x01213E50.
#pragma optimize("w", on)
ENISSteering::~ENISSteering()
{
}
#pragma optimize("", on)

// PC 0x006235B0; PS2 procedure 0x01213EC8.
const char* ENISSteering::GetEventName() const
{
    return "ENISSteering";
}

// PC 0x006235C0; PS2 procedure 0x01214054.
void ENISSteering_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0063A4D0; PS2 procedure 0x01213F40.
void ENISSteering_MakeEvent_Callback(const void* staticData)
{
    const ENISSteering::StaticData* data = static_cast<const ENISSteering::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISSteering))) ENISSteering(data->fDegrees, data->fBlendWeight, gEventDynamicData.fhSimable);
}

// PC 0x0063A530; PS2 procedure 0x01213FB8.
int ENISSteering_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (static_cast<int>(sizeof(ENISSteering))) ENISSteering(static_cast<float>(lua_tonumber(L, 1)), static_cast<float>(lua_tonumber(L, 2)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x63a3f0; typed C++ control/data/lifetime.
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

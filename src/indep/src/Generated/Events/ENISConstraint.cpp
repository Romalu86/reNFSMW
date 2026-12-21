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

// Declaration names: PS2 type record 0x0120C644.
class ENISConstraint : public Event
{
public:
    // Original nested type record 0x0120C638.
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

// PC 0x00622B30; PS2 procedure 0x0120CAE8.
#pragma optimize("w", on)
ENISConstraint::~ENISConstraint()
{
}
#pragma optimize("", on)

// PC 0x00622B40; PS2 procedure 0x0120CB60.
const char* ENISConstraint::GetEventName() const
{
    return "ENISConstraint";
}

// PC 0x00622B50; PS2 procedure 0x0120CCEC.
void ENISConstraint_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00639B80; PS2 procedure 0x0120CBD8.
void ENISConstraint_MakeEvent_Callback(const void* staticData)
{
    const ENISConstraint::StaticData* data = static_cast<const ENISConstraint::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISConstraint))) ENISConstraint(data->fDegrees, gEventDynamicData.fhSimable);
}

// PC 0x00639BE0; PS2 procedure 0x0120CC50.
int ENISConstraint_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(ENISConstraint))) ENISConstraint(static_cast<float>(lua_tonumber(L, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x639ab0; typed C++ control/data/lifetime.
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

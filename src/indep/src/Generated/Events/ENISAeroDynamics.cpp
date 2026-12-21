extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;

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

// Declaration names: PS2 type record 0x012096F8.
class ENISAeroDynamics : public Event
{
public:
    // Original nested type record 0x012096EC.
    struct StaticData : public Event::StaticData
    {
        float fAerodynamics;
    };
    ENISAeroDynamics(float pAerodynamics);
    virtual ~ENISAeroDynamics();
    virtual const char* GetEventName() const;
private:
    float fAerodynamics;
};

// PC 0x006229E0; PS2 procedure 0x0120986C.
#pragma optimize("w", on)
ENISAeroDynamics::~ENISAeroDynamics()
{
}
#pragma optimize("", on)

// PC 0x006229F0; PS2 procedure 0x012098E4.
const char* ENISAeroDynamics::GetEventName() const
{
    return "ENISAeroDynamics";
}

// PC 0x00622A00; PS2 procedure 0x01209A70.
void ENISAeroDynamics_ResolveEvent_Callback(void* data , const UGroup* context )
{
}
extern float gNIS_AeroDynamics; // original global record 0x014E784C; PC 0x00937800
// A04 additional original constructor
// PC 0x006229B0; PS2 procedure 0x01209728.
ENISAeroDynamics::ENISAeroDynamics(float pAerodynamics)
    : Event(16),
      fAerodynamics(pAerodynamics)
{
    gNIS_AeroDynamics = pAerodynamics;
}

// PC 0x0062DA50; PS2 procedure 0x0120995C.
void ENISAeroDynamics_MakeEvent_Callback(const void* staticData)
{
    const ENISAeroDynamics::StaticData* data = static_cast<const ENISAeroDynamics::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISAeroDynamics) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISAeroDynamics(data->fAerodynamics);
}

// PC 0x0062DA90; PS2 procedure 0x012099D4.
int ENISAeroDynamics_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) ENISAeroDynamics(static_cast<float>(lua_tonumber(L, 1)));
    }
    return 0;
}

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

// Declaration names: PS2 type record 0x0120E2C4.
class ENISFakeFar : public Event
{
public:
    // Original nested type record 0x0120E2B8.
    struct StaticData : public Event::StaticData
    {
        float fFakeFar;
    };
    ENISFakeFar(float pFakeFar);
    virtual ~ENISFakeFar();
    virtual const char* GetEventName() const;
private:
    float fFakeFar;
};

// PC 0x00622DC0; PS2 procedure 0x0120E2F4.
#pragma optimize("w", on)
ENISFakeFar::ENISFakeFar(float pFakeFar)
    : Event(16),
      fFakeFar(pFakeFar)
{
}
#pragma optimize("", on)

// PC 0x00622DE0; PS2 procedure 0x0120E408.
ENISFakeFar::~ENISFakeFar()
{
}

// PC 0x00622DF0; PS2 procedure 0x0120E480.
const char* ENISFakeFar::GetEventName() const
{
    return "ENISFakeFar";
}

// PC 0x00622E00; PS2 procedure 0x0120E60C.
void ENISFakeFar_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062DEC0; PS2 procedure 0x0120E4F8.
void ENISFakeFar_MakeEvent_Callback(const void* staticData)
{
    const ENISFakeFar::StaticData* data = static_cast<const ENISFakeFar::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISFakeFar) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISFakeFar(data->fFakeFar);
}

// PC 0x0062DEF0; PS2 procedure 0x0120E570.
int ENISFakeFar_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) ENISFakeFar(static_cast<float>(lua_tonumber(L, 1)));
    }
    return 0;
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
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

// Declaration names: PS2 type record 0x0120D67C.
class ENISDetach : public Event
{
public:
    // Original nested type record 0x0120D670.
    struct StaticData : public Event::StaticData
    {
        float fSpeed;
    };
    ENISDetach(float pSpeed, unsigned int phSimable);
    virtual ~ENISDetach();
    virtual const char* GetEventName() const;
private:
    float fSpeed;
    unsigned int fhSimable;
};

// PC 0x00622CC0; PS2 procedure 0x0120D6AC.
#pragma optimize("w", on)
ENISDetach::ENISDetach(float pSpeed, unsigned int phSimable)
    : Event(16),
      fSpeed(pSpeed),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

// PC 0x00622CE0; PS2 procedure 0x0120DB68.
const char* ENISDetach::GetEventName() const
{
    return "ENISDetach";
}

// PC 0x00622CF0; PS2 procedure 0x0120DCF4.
void ENISDetach_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062DD40; PS2 procedure 0x0120DBE0.
void ENISDetach_MakeEvent_Callback(const void* staticData)
{
    const ENISDetach::StaticData* data = static_cast<const ENISDetach::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISDetach) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISDetach(data->fSpeed, gEventDynamicData.fhSimable);
}

// PC 0x0062DD80; PS2 procedure 0x0120DC58.
int ENISDetach_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        struct Number
        {
            double value;
            explicit Number(lua_Number number) : value(number) {}
            operator float() const { return static_cast<float>(value); }
        };
        struct EventHandle
        {
            unsigned int value;
            explicit EventHandle(unsigned int handle) : value(handle) {}
            operator unsigned int() const { return value; }
        };
        new (gCreationPoint) ENISDetach(Number(lua_tonumber(L, 1)), EventHandle(gEventDynamicData.fhSimable));
    }
    return 0;
}

// R26 complete event executor; native 00639C70..00639CF9.
ENISDetach::~ENISDetach()
{
    ISimable* isimable = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (isimable) {
        IVehicle* vehicle;
        isimable->PcQueryInterface<IVehicle>(&vehicle);
        if (vehicle)
            vehicle->SetAnimating(false);
    }
}

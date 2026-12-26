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

class ENISDetach : public Event
{
public:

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

#pragma optimize("w", on)
ENISDetach::ENISDetach(float pSpeed, unsigned int phSimable)
    : Event(16),
      fSpeed(pSpeed),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* ENISDetach::GetEventName() const
{
    return "ENISDetach";
}

void ENISDetach_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISDetach_MakeEvent_Callback(const void* staticData)
{
    const ENISDetach::StaticData* data = static_cast<const ENISDetach::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISDetach) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISDetach(data->fSpeed, gEventDynamicData.fhSimable);
}

int ENISDetach_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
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
        new (gCreationPoint) ENISDetach(Number(lua_tonumber(luaState, 1)), EventHandle(gEventDynamicData.fhSimable));
    }
    return 0;
}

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

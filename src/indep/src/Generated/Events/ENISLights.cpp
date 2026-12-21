#include "../../interfaces/simables/IVehicle.h"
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

// Declaration names: PS2 type record 0x0120F50C.
class ENISLights : public Event
{
public:
    // Original nested type record 0x0120F500.
    struct StaticData : public Event::StaticData
    {
        unsigned int fCopLights;
        unsigned int fHeadLights;
    };
    ENISLights(unsigned int pCopLights, unsigned int pHeadLights, unsigned int phSimable);
    virtual ~ENISLights();
    virtual const char* GetEventName() const;
private:
    unsigned int fCopLights;
    unsigned int fHeadLights;
    unsigned int fhSimable;
};

// PC 0x00622EB0; PS2 procedure 0x0120FA04.
#pragma optimize("w", on)
ENISLights::~ENISLights()
{
}
#pragma optimize("", on)

// PC 0x00622EC0; PS2 procedure 0x0120FA7C.
const char* ENISLights::GetEventName() const
{
    return "ENISLights";
}

// PC 0x00622ED0; PS2 procedure 0x0120FC08.
void ENISLights_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00639E20; PS2 procedure 0x0120FAF4.
void ENISLights_MakeEvent_Callback(const void* staticData)
{
    const ENISLights::StaticData* data = static_cast<const ENISLights::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISLights))) ENISLights(data->fCopLights, data->fHeadLights, gEventDynamicData.fhSimable);
}

// PC 0x00639E80; PS2 procedure 0x0120FB6C.
int ENISLights_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (static_cast<int>(sizeof(ENISLights))) ENISLights(static_cast<unsigned int>(lua_tonumber(L, 1)), static_cast<unsigned int>(lua_tonumber(L, 2)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// Complete original PC operation 0x639d00; typed C++ control/data/lifetime.
ENISLights::ENISLights(unsigned int pCopLights, unsigned int pHeadLights, unsigned int phSimable)
    : Event(32), fCopLights(pCopLights), fHeadLights(pHeadLights), fhSimable(phSimable)
{
    IVehicle* vehicle;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<IVehicle>(&vehicle))
            {
                const VehicleFX::ID copLights=static_cast<VehicleFX::ID>(0x7000);
                const VehicleFX::ID headLights=static_cast<VehicleFX::ID>(7);
                if (fCopLights==0) vehicle->GlareOff(copLights);
                else vehicle->GlareOn(copLights);
                if (fHeadLights==0) vehicle->GlareOff(headLights);
                else vehicle->GlareOn(headLights);
            }
    }
}

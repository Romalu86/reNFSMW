#include "../../Identifiers/Vehicles.hpp"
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

class ENISLights : public Event
{
public:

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

#pragma optimize("w", on)
ENISLights::~ENISLights()
{
}
#pragma optimize("", on)

const char* ENISLights::GetEventName() const
{
    return "ENISLights";
}

void ENISLights_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISLights_MakeEvent_Callback(const void* staticData)
{
    const ENISLights::StaticData* data = static_cast<const ENISLights::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISLights))) ENISLights(data->fCopLights, data->fHeadLights, gEventDynamicData.fhSimable);
}

int ENISLights_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (static_cast<int>(sizeof(ENISLights))) ENISLights(static_cast<unsigned int>(lua_tonumber(luaState, 1)), static_cast<unsigned int>(lua_tonumber(luaState, 2)), gEventDynamicData.fhSimable);
    }
    return 0;
}

ENISLights::ENISLights(unsigned int pCopLights, unsigned int pHeadLights, unsigned int phSimable)
    : Event(32), fCopLights(pCopLights), fHeadLights(pHeadLights), fhSimable(phSimable)
{
    IVehicle* vehicle;
    if (fhSimable!=0)
    {
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<IVehicle>(&vehicle))
            {
                const VehicleFX::ID copLights=static_cast<VehicleFX::ID>(VEHICLE_LIGHT_MASK_COP_LIGHTS);
                const VehicleFX::ID headLights=static_cast<VehicleFX::ID>(7);
                if (fCopLights==0) vehicle->GlareOff(copLights);
                else vehicle->GlareOn(copLights);
                if (fHeadLights==0) vehicle->GlareOff(headLights);
                else vehicle->GlareOn(headLights);
            }
    }
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IDamageable.h"
#include "../../../bware/inc/bware.hpp"
namespace VehicleFX { ID LookupID(UCrc32 name); }
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../../libs/support/utility/UCrc.h"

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

class EDamageLights : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        UCrc32 fName;
    };
    EDamageLights(UCrc32 pName, unsigned int phSimable);
    virtual ~EDamageLights();
    virtual const char* GetEventName() const;
private:
    UCrc32 fName;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
EDamageLights::EDamageLights(UCrc32 pName, unsigned int phSimable)
    : Event(16),
      fName(pName),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EDamageLights::GetEventName() const
{
    return "EDamageLights";
}

void EDamageLights_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EDamageLights_MakeEvent_Callback(const void* staticData)
{
    const EDamageLights::StaticData* data = static_cast<const EDamageLights::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDamageLights) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDamageLights(data->fName, gEventDynamicData.fhSimable);
}

int EDamageLights_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(EDamageLights))) EDamageLights(UCrc32(lua_tostring(luaState, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

EDamageLights::~EDamageLights()
{
    IDamageableVehicle* damage;
    if (fhSimable)
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
            if (simable->PcQueryInterface<IDamageableVehicle>(&damage))
            {
                const VehicleFX::ID light=VehicleFX::LookupID(fName);
                if (light!=static_cast<VehicleFX::ID>(0)) damage->DamageLight(light,true);
                else bBreak();
            }
}

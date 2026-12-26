#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IResetable.h"
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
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

class ESetPlayerCarReset : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fUseTrigger;
        CARP::Trigger* fTrigger;
    };
    ESetPlayerCarReset(int pUseTrigger, CARP::Trigger* pTrigger);
    virtual ~ESetPlayerCarReset();
    virtual const char* GetEventName() const;
private:
    int fUseTrigger;
    CARP::Trigger* fTrigger;
};

#pragma optimize("w", on)
ESetPlayerCarReset::ESetPlayerCarReset(int pUseTrigger, CARP::Trigger* pTrigger)
    : Event(16),
      fUseTrigger(pUseTrigger),
      fTrigger(pTrigger)
{
}
#pragma optimize("", on)

const char* ESetPlayerCarReset::GetEventName() const
{
    return "ESetPlayerCarReset";
}

void ESetPlayerCarReset_MakeEvent_Callback(const void* staticData)
{
    const ESetPlayerCarReset::StaticData* data = static_cast<const ESetPlayerCarReset::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESetPlayerCarReset) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESetPlayerCarReset(data->fUseTrigger, data->fTrigger);
}

int ESetPlayerCarReset_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (gCreationPoint) ESetPlayerCarReset(static_cast<int>(lua_tonumber(luaState, 1)), reinterpret_cast<CARP::Trigger*>(const_cast<char*>(lua_tostring(luaState, 2))));
    }
    return 0;
}

void ESetPlayerCarReset_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    ESetPlayerCarReset::StaticData* data = static_cast<ESetPlayerCarReset::StaticData*>(staticData);
    new (&data->fTrigger) CARP::TagReference(context);
}

ESetPlayerCarReset::~ESetPlayerCarReset()
{
    IResetable* reset;
    if (IVehicle* vehicle=IVehicle::First(VEHICLE_PLAYERS))
        if (vehicle->PcQueryInterface(&reset))
        {
            ISimable* simable=vehicle->GetSimable();
            if (!fUseTrigger)
            {
                UMath::Matrix4 transform;
                simable->GetTransform(transform);
                const UMath::Vector3& position=reinterpret_cast<const UMath::Vector3&>(transform.v3);
                const UMath::Vector3& direction=reinterpret_cast<const UMath::Vector3&>(transform.v2);
                reset->SetResetPosition(position,direction);
            }
            else if (fTrigger)
            {
                UMath::Vector3 position=reinterpret_cast<const UMath::Vector3&>(fTrigger->fPosRadius);
                position.y+=1.0f;
                const UMath::Vector3 direction=reinterpret_cast<const UMath::Vector3&>(fTrigger->fMatRow2Length);
                reset->SetResetPosition(position,direction);
            }
        }
}

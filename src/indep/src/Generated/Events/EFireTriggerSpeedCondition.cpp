#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../world/WTrigger.h"
#include "../../../libs/support/utility/UVector.h"
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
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

class EFireTriggerSpeedCondition : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        CARP::Trigger* fTrigger;
        float fSpeed;
        int fTriggerIfSpeedBelow;
    };
    EFireTriggerSpeedCondition(CARP::Trigger* pTrigger, float pSpeed, int pTriggerIfSpeedBelow, unsigned int phSimable);
    virtual ~EFireTriggerSpeedCondition();
    virtual const char* GetEventName() const;
private:
    CARP::Trigger* fTrigger;
    float fSpeed;
    int fTriggerIfSpeedBelow;
    unsigned int fhSimable;
};

#pragma optimize("w", on)
EFireTriggerSpeedCondition::EFireTriggerSpeedCondition(CARP::Trigger* pTrigger, float pSpeed, int pTriggerIfSpeedBelow, unsigned int phSimable)
    : Event(32),
      fTrigger(pTrigger),
      fSpeed(pSpeed),
      fTriggerIfSpeedBelow(pTriggerIfSpeedBelow),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EFireTriggerSpeedCondition::GetEventName() const
{
    return "EFireTriggerSpeedCondition";
}

void EFireTriggerSpeedCondition_MakeEvent_Callback(const void* staticData)
{
    const EFireTriggerSpeedCondition::StaticData* data = static_cast<const EFireTriggerSpeedCondition::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EFireTriggerSpeedCondition) + 15U) & ~15U;
    if (memory)
        ::new (memory) EFireTriggerSpeedCondition(data->fTrigger, data->fSpeed, data->fTriggerIfSpeedBelow, gEventDynamicData.fhSimable);
}

int EFireTriggerSpeedCondition_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 3)
    {
        struct Number
        {
            double value;
            explicit Number(lua_Number number) : value(number) {}
            operator float() const { return static_cast<float>(value); }
        };
        struct IntArg
        {
            int value;
            explicit IntArg(int number) : value(number) {}
            operator int() const { return value; }
        };
        struct EventHandle
        {
            unsigned int value;
            explicit EventHandle(unsigned int handle) : value(handle) {}
            operator unsigned int() const { return value; }
        };
        new (gCreationPoint) EFireTriggerSpeedCondition(reinterpret_cast<CARP::Trigger*>(const_cast<char*>(lua_tostring(luaState, 1))), Number(lua_tonumber(luaState, 2)), IntArg(static_cast<int>(lua_tonumber(luaState, 3))), EventHandle(gEventDynamicData.fhSimable));
    }
    return 0;
}

void EFireTriggerSpeedCondition_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EFireTriggerSpeedCondition::StaticData* data = static_cast<EFireTriggerSpeedCondition::StaticData*>(staticData);
    new (&data->fTrigger) CARP::TagReference(context);
}

EFireTriggerSpeedCondition::~EFireTriggerSpeedCondition()
{
    if (fTrigger && fhSimable)
        if (ISimable* simable=ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable)))
        {
            const UMath::Vector3& velocity=simable->GetRigidBody()->GetLinearVelocity();
            const float speed=rsqrt((velocity.x*velocity.x+velocity.y*velocity.y)+velocity.z*velocity.z);
            if (fTriggerIfSpeedBelow ? speed<fSpeed : speed>fSpeed)
                static_cast<WTrigger*>(fTrigger)->FireEvents(reinterpret_cast<HSIMABLE>(fhSimable));
        }
}

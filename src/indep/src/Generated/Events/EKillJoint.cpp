#include "../../interfaces/simables/ISimable.h"
#include "../../Physics/behaviors/RigidBody.h"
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

class EKillJoint : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EKillJoint(unsigned int phSimable);
    virtual ~EKillJoint();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

#pragma optimize("w", on)
EKillJoint::EKillJoint(unsigned int phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

const char* EKillJoint::GetEventName() const
{
    return "EKillJoint";
}

void EKillJoint_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EKillJoint_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EKillJoint) + 15U) & ~15U;
    if (memory)
        ::new (memory) EKillJoint(gEventDynamicData.fhSimable);
}

int EKillJoint_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EKillJoint) + 15U) & ~15U;
        if (memory)
            ::new (memory) EKillJoint(gEventDynamicData.fhSimable);
    }
    return 0;
}

namespace Dynamics { namespace Articulation { void Release(Dynamics::IEntity* rb0); } }

EKillJoint::~EKillJoint()
{
    ISimable* iowner = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (iowner) {
        IDynamicsEntity* entity;
        iowner->PcQueryInterface<IDynamicsEntity>(&entity);
        if (entity)
            Dynamics::Articulation::Release(static_cast<Dynamics::IEntity*>(entity));
    }
}

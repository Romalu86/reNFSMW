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

// Declaration names: PS2 type record 0x012053D8.
class EKillJoint : public Event
{
public:
    // Original nested type record 0x012053CC.
    struct StaticData : public Event::StaticData
    {
    };
    EKillJoint(unsigned int phSimable);
    virtual ~EKillJoint();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
};

// PC 0x00622550; PS2 procedure 0x01205408.
#pragma optimize("w", on)
EKillJoint::EKillJoint(unsigned int phSimable)
    : Event(16),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

// PC 0x00622570; PS2 procedure 0x01205894.
const char* EKillJoint::GetEventName() const
{
    return "EKillJoint";
}

// PC 0x00622580; PS2 procedure 0x01205A20.
void EKillJoint_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062D320; PS2 procedure 0x0120590C.
void EKillJoint_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EKillJoint) + 15U) & ~15U;
    if (memory)
        ::new (memory) EKillJoint(gEventDynamicData.fhSimable);
}

// PC 0x0062D350; PS2 procedure 0x01205984.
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

// Existing native call boundaries; declarations add no definition credit.
namespace Dynamics { namespace Articulation { void Release(Dynamics::IEntity* rb0); } }

// R26 complete event executor; native 00638C90..00638D19.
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

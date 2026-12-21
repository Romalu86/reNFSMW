#include "../../interfaces/simables/ISimable.h"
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

// Declaration names: PS2 type record 0x01205AA4.
class EKillObject : public Event
{
public:
    // Original nested type record 0x01205A98.
    struct StaticData : public Event::StaticData
    {
    };
    EKillObject(unsigned int phSimable, unsigned int phModel);
    virtual ~EKillObject();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
    unsigned int fhModel;
};

// PC 0x00622590; PS2 procedure 0x01205AD4.
#pragma optimize("w", on)
EKillObject::EKillObject(unsigned int phSimable, unsigned int phModel)
    : Event(16),
      fhSimable(phSimable),
      fhModel(phModel)
{
}
#pragma optimize("", on)

// PC 0x006225B0; PS2 procedure 0x01205E70.
const char* EKillObject::GetEventName() const
{
    return "EKillObject";
}

// PC 0x006225C0; PS2 procedure 0x01205FFC.
void EKillObject_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062D390; PS2 procedure 0x01205EE8.
void EKillObject_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EKillObject) + 15U) & ~15U;
    if (memory)
        ::new (memory) EKillObject(gEventDynamicData.fhSimable, gEventDynamicData.fhModel);
}

// PC 0x0062D3D0; PS2 procedure 0x01205F60.
int EKillObject_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EKillObject) + 15U) & ~15U;
        if (memory)
            ::new (memory) EKillObject(gEventDynamicData.fhSimable, gEventDynamicData.fhModel);
    }
    return 0;
}

// R26 complete event executor; actual native destructor 00638D20..00638D93.
EKillObject::~EKillObject()
{
    ISimable* simulation = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (simulation)
        simulation->Kill();
}

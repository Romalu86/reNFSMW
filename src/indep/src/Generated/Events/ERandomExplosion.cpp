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

// Declaration names: PS2 type record 0x01223354.
class ERandomExplosion : public Event
{
public:
    // Original nested type record 0x01223348.
    struct StaticData : public Event::StaticData
    {
        int fClass;
        int fType;
    };
    ERandomExplosion(int pClass, int pType, WTrigger* pTrigger);
    virtual ~ERandomExplosion();
    virtual const char* GetEventName() const;
private:
    int fClass;
    int fType;
    WTrigger* fTrigger;
};

// PC 0x00624540; PS2 procedure 0x01223384.
#pragma optimize("w", on)
ERandomExplosion::ERandomExplosion(int pClass, int pType, WTrigger* pTrigger)
    : Event(32),
      fClass(pClass),
      fType(pType),
      fTrigger(pTrigger)
{
}
#pragma optimize("", on)

// PC 0x00624570; PS2 procedure 0x012234B0.
ERandomExplosion::~ERandomExplosion()
{
}

// PC 0x00624580; PS2 procedure 0x01223528.
const char* ERandomExplosion::GetEventName() const
{
    return "ERandomExplosion";
}

// PC 0x00624590; PS2 procedure 0x012236B4.
void ERandomExplosion_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00630140; PS2 procedure 0x012235A0.
void ERandomExplosion_MakeEvent_Callback(const void* staticData)
{
    const ERandomExplosion::StaticData* data = static_cast<const ERandomExplosion::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ERandomExplosion) + 15U) & ~15U;
    if (memory)
        ::new (memory) ERandomExplosion(data->fClass, data->fType, gEventDynamicData.fTrigger);
}

// PC 0x00630180; PS2 procedure 0x01223618.
int ERandomExplosion_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (gCreationPoint) ERandomExplosion(static_cast<int>(lua_tonumber(L, 1)), static_cast<int>(lua_tonumber(L, 2)), gEventDynamicData.fTrigger);
    }
    return 0;
}

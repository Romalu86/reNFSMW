#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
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

// Declaration names: PS2 type record 0x011FAAC4.
class EEnableModeling : public Event
{
public:
    // Original nested type record 0x011FAAB8.
    struct StaticData : public Event::StaticData
    {
        int fEnable;
    };
    EEnableModeling(int pEnable, unsigned int phSimable);
    virtual ~EEnableModeling();
    virtual const char* GetEventName() const;
private:
    int fEnable;
    unsigned int fhSimable;
};

// PC 0x006218D0; PS2 procedure 0x011FAAF4.
#pragma optimize("w", on)
EEnableModeling::EEnableModeling(int pEnable, unsigned int phSimable)
    : Event(16),
      fEnable(pEnable),
      fhSimable(phSimable)
{
}
#pragma optimize("", on)

// PC 0x006218F0; PS2 procedure 0x011FAFD4.
const char* EEnableModeling::GetEventName() const
{
    return "EEnableModeling";
}

// PC 0x00621900; PS2 procedure 0x011FB160.
void EEnableModeling_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062C030; PS2 procedure 0x011FB04C.
void EEnableModeling_MakeEvent_Callback(const void* staticData)
{
    const EEnableModeling::StaticData* data = static_cast<const EEnableModeling::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EEnableModeling) + 15U) & ~15U;
    if (memory)
        ::new (memory) EEnableModeling(data->fEnable, gEventDynamicData.fhSimable);
}

// PC 0x0062C070; PS2 procedure 0x011FB0C4.
int EEnableModeling_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) EEnableModeling(static_cast<int>(lua_tonumber(L, 1)), gEventDynamicData.fhSimable);
    }
    return 0;
}

// R26 complete event executor; native 00638160..006381F2.
EEnableModeling::~EEnableModeling()
{
    ISimable* isimable = ISimable::FindInstance(reinterpret_cast<HSIMABLE>(fhSimable));
    if (isimable) {
        ICollisionBody* collision;
        isimable->PcQueryInterface<ICollisionBody>(&collision);
        if (collision) {
            if (fEnable)
                collision->EnableModeling();
            else
                collision->DisableModeling();
        }
    }
}

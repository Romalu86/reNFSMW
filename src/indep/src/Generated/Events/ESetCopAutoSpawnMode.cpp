extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../generated/messages/MSetCopAutoSpawnMode.h"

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

// Declaration names: PS2 type record 0x012289AC.
class ESetCopAutoSpawnMode : public Event
{
public:
    // Original nested type record 0x012289A0.
    struct StaticData : public Event::StaticData
    {
        int fAutoSpawn;
    };
    ESetCopAutoSpawnMode(int pAutoSpawn);
    virtual ~ESetCopAutoSpawnMode();
    virtual const char* GetEventName() const;
private:
    int fAutoSpawn;
};

// PC 00624D30; port evaluation precedes the payload read.
#pragma optimize("w", on)
ESetCopAutoSpawnMode::~ESetCopAutoSpawnMode()
{
    const UCrc32 pc_autospawn_port("AICopManager");
    MSetCopAutoSpawnMode(fAutoSpawn!=0).Send(pc_autospawn_port);
}
#pragma optimize("", on)

// PC 0x00624D10; PS2 procedure 0x012289DC.
ESetCopAutoSpawnMode::ESetCopAutoSpawnMode(int pAutoSpawn)
    : Event(16),
      fAutoSpawn(pAutoSpawn)
{
}

// PC 0x00624DD0; PS2 procedure 0x01229030.
const char* ESetCopAutoSpawnMode::GetEventName() const
{
    return "ESetCopAutoSpawnMode";
}

// PC 0x00624DE0; PS2 procedure 0x012291BC.
void ESetCopAutoSpawnMode_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00630B90; PS2 procedure 0x012290A8.
void ESetCopAutoSpawnMode_MakeEvent_Callback(const void* staticData)
{
    const ESetCopAutoSpawnMode::StaticData* data = static_cast<const ESetCopAutoSpawnMode::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESetCopAutoSpawnMode) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESetCopAutoSpawnMode(data->fAutoSpawn);
}

// PC 0x00630BC0; PS2 procedure 0x01229120.
int ESetCopAutoSpawnMode_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) ESetCopAutoSpawnMode(static_cast<int>(lua_tonumber(L, 1)));
    }
    return 0;
}

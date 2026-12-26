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

class ESetCopAutoSpawnMode : public Event
{
public:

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

#pragma optimize("w", on)
ESetCopAutoSpawnMode::~ESetCopAutoSpawnMode()
{
    const UCrc32 pc_autospawn_port("AICopManager");
    MSetCopAutoSpawnMode(fAutoSpawn!=0).Send(pc_autospawn_port);
}
#pragma optimize("", on)

ESetCopAutoSpawnMode::ESetCopAutoSpawnMode(int pAutoSpawn)
    : Event(16),
      fAutoSpawn(pAutoSpawn)
{
}

const char* ESetCopAutoSpawnMode::GetEventName() const
{
    return "ESetCopAutoSpawnMode";
}

void ESetCopAutoSpawnMode_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ESetCopAutoSpawnMode_MakeEvent_Callback(const void* staticData)
{
    const ESetCopAutoSpawnMode::StaticData* data = static_cast<const ESetCopAutoSpawnMode::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESetCopAutoSpawnMode) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESetCopAutoSpawnMode(data->fAutoSpawn);
}

int ESetCopAutoSpawnMode_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) ESetCopAutoSpawnMode(static_cast<int>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

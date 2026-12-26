extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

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

#pragma optimize("w", on)
EWorldMapOn::~EWorldMapOn()
{
}
#pragma optimize("", on)

const char* EWorldMapOn::GetEventName() const
{
    return "EWorldMapOn";
}

void EWorldMapOn_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EWorldMapOn_MakeEvent_Callback(const void* staticData )
{
    new (static_cast<int>(sizeof(EWorldMapOn))) EWorldMapOn();
}

int EWorldMapOn_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        new (static_cast<int>(sizeof(EWorldMapOn))) EWorldMapOn();
    }
    return 0;
}

#include "../../frontend/FEManager.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
int FEngMapJoyportToJoyParam(int joyport);

EWorldMapOn::EWorldMapOn() : Event(16)
{
    if(!FEManager::IsOkayToRequestPauseSimulation(0,true,false)) return;
    int pc_world_map_port=FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
    cFEng::Get()->QueuePackageSwitch("WorldMapMain.fng",0,static_cast<unsigned int>(pc_world_map_port),false);
}

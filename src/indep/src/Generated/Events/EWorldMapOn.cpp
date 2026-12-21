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

// Declaration names: PS2 type record 0x01239C38.


// PC 0x00625B50; PS2 procedure 0x01239F14.
#pragma optimize("w", on)
EWorldMapOn::~EWorldMapOn()
{
}
#pragma optimize("", on)

// PC 0x00625B60; PS2 procedure 0x01239F8C.
const char* EWorldMapOn::GetEventName() const
{
    return "EWorldMapOn";
}

// PC 0x00625B70; PS2 procedure 0x0123A118.
void EWorldMapOn_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00632370; PS2 procedure 0x0123A004.
void EWorldMapOn_MakeEvent_Callback(const void* staticData )
{
    new (static_cast<int>(sizeof(EWorldMapOn))) EWorldMapOn();
}

// PC 0x006323C0; PS2 procedure 0x0123A07C.
int EWorldMapOn_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 0)
    {
        new (static_cast<int>(sizeof(EWorldMapOn))) EWorldMapOn();
    }
    return 0;
}

#include "../../frontend/FEManager.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
int FEngMapJoyportToJoyParam(int joyport);
// PC00625AD0..00625B4D.
EWorldMapOn::EWorldMapOn() : Event(16)
{
    if(!FEManager::IsOkayToRequestPauseSimulation(0,true,false)) return;
    int pc_world_map_port=FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
    cFEng::Get()->QueuePackageSwitch("WorldMapMain.fng",0,static_cast<unsigned int>(pc_world_map_port),false);
}

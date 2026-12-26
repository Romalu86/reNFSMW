#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../sim/simulation.h"
#include "../../camera/CameraAI.hpp"
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../../libs/support/utility/UCrc.h"
class IPlayer;
namespace CARP { struct EventList; }

#pragma optimize("w", on)
EShowRaceOverMessage::EShowRaceOverMessage(IPlayer* pPlayer)
    : Event(16),
      fPlayer(pPlayer)
{
}
#pragma optimize("", on)

const char* EShowRaceOverMessage::GetEventName() const
{
    return "EShowRaceOverMessage";
}

void EShowRaceOverMessage_MakeEvent_Callback(const void* staticData)
{
    const EShowRaceOverMessage::StaticData* data = static_cast<const EShowRaceOverMessage::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EShowRaceOverMessage) + 15U) & ~15U;
    if (memory)
        ::new (memory) EShowRaceOverMessage(data->fPlayer);
}

int EShowRaceOverMessage_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) EShowRaceOverMessage(reinterpret_cast<IPlayer*>(const_cast<char*>(lua_tostring(luaState, 1))));
    }
    return 0;
}

void EShowRaceOverMessage_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EShowRaceOverMessage::StaticData* data = static_cast<EShowRaceOverMessage::StaticData*>(staticData);
    new (&data->fPlayer) CARP::TagReference(context);
}

EShowRaceOverMessage::~EShowRaceOverMessage()
{
    IRaceOverMessage* message;
    if (Sim::Exists())
    {
        if (GRaceStatus::Get().GetRacerInfo(fPlayer->GetSimable())->GetIsTotalled())
            CameraAI::MaybeDoTotaledCam(fPlayer);
        if (fPlayer->GetHud()->PcQueryInterface<IRaceOverMessage>(&message))
            message->RequestRaceOverMessage(fPlayer);
    }
}

#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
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

class EHideRaceOverMessage : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        IPlayer* fPlayer;
    };
    EHideRaceOverMessage(IPlayer* pPlayer);
    virtual ~EHideRaceOverMessage();
    virtual const char* GetEventName() const;
private:
    IPlayer* fPlayer;
};

#pragma optimize("w", on)
EHideRaceOverMessage::~EHideRaceOverMessage()
{
}
#pragma optimize("", on)

const char* EHideRaceOverMessage::GetEventName() const
{
    return "EHideRaceOverMessage";
}

void EHideRaceOverMessage_MakeEvent_Callback(const void* staticData)
{
    const EHideRaceOverMessage::StaticData* data = static_cast<const EHideRaceOverMessage::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EHideRaceOverMessage))) EHideRaceOverMessage(data->fPlayer);
}

int EHideRaceOverMessage_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(EHideRaceOverMessage))) EHideRaceOverMessage(reinterpret_cast<IPlayer*>(const_cast<char*>(lua_tostring(luaState, 1))));
    }
    return 0;
}

void EHideRaceOverMessage_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EHideRaceOverMessage::StaticData* data = static_cast<EHideRaceOverMessage::StaticData*>(staticData);
    new (&data->fPlayer) CARP::TagReference(context);
}

EHideRaceOverMessage::EHideRaceOverMessage(IPlayer* pPlayer)
    : Event(16), fPlayer(pPlayer)
{
    IRaceOverMessage* message;
    if (fPlayer->GetHud()->PcQueryInterface<IRaceOverMessage>(&message))
        message->DismissRaceOverMessage();
}

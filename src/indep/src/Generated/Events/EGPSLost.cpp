#include "../../Identifiers/Events.hpp"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
char* GetTranslatedString(int label_hash);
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

#pragma optimize("w", on)
EGPSLost::EGPSLost()
    : Event(16)
{
}
#pragma optimize("", on)

const char* EGPSLost::GetEventName() const
{
    return "EGPSLost";
}

void EGPSLost_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EGPSLost) + 15U) & ~15U;
    if (memory)
        ::new (memory) EGPSLost();
}

EGPSLost::~EGPSLost()
{
    IGenericMessage* message;
    if (IPlayer::First(PLAYER_LOCAL)->GetHud())
        if (IPlayer::First(PLAYER_LOCAL)->GetHud()->PcQueryInterface<IGenericMessage>(&message))
            message->RequestGenericMessage(GetTranslatedString(GAME_EVENT_TEXT_KEY_GPS_LOST),false,GAME_EVENT_SCRIPT_KEY_GPS_LOST_MESSAGE,0,0,GenericMessage_Priority_1);
}

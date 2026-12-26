#include "../../Identifiers/Events.hpp"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include "../../world/VehicleRenderConn.h"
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

class EPerfectLaunch : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        float fBonus;
    };
    EPerfectLaunch(HSIMABLE__* phSimable, float pBonus);
    virtual ~EPerfectLaunch();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    float fBonus;
};

#pragma optimize("w", on)
EPerfectLaunch::EPerfectLaunch(HSIMABLE__* phSimable, float pBonus)
    : Event(16),
      fhSimable(phSimable),
      fBonus(pBonus)
{
}
#pragma optimize("", on)

const char* EPerfectLaunch::GetEventName() const
{
    return "EPerfectLaunch";
}

void EPerfectLaunch_MakeEvent_Callback(const void* staticData)
{
    const EPerfectLaunch::StaticData* data = static_cast<const EPerfectLaunch::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EPerfectLaunch) + 15U) & ~15U;
    if (memory)
        ::new (memory) EPerfectLaunch(data->fhSimable, data->fBonus);
}

char* GetTranslatedString(int hash);

EPerfectLaunch::~EPerfectLaunch()
{
    ISimable* isimable = ISimable::FindInstance(fhSimable);
    if (isimable && isimable->IsPlayer()) {
        VehicleRenderConn* connection = VehicleRenderConn::Find(isimable->GetWorldID());
        if (connection)
            connection->HandleEvent(VehicleRenderConn::E_PERFECT_LAUNCH);
        IHud* hud = isimable->GetPlayer()->GetHud();
        if (hud) {
            IGenericMessage* message;
            hud->PcQueryInterface<IGenericMessage>(&message);
            if (message)
                message->RequestGenericMessage(GetTranslatedString(static_cast<int>(GAME_EVENT_TEXT_KEY_PERFECT_LAUNCH)),
                    false, GAME_EVENT_SCRIPT_KEY_PERFECT_LAUNCH_MESSAGE, 0, 0, GenericMessage_Priority_3);
        }
    }
}

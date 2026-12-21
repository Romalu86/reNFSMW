#include "../../Main/Event.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/IRBVehicle.h"
#include "../../eaxsound/eaxsound.hpp"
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

class EPursuitBreaker : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fBegin;
    };
    EPursuitBreaker(int pBegin);
    virtual ~EPursuitBreaker();
    virtual const char* GetEventName() const;
private:
    int fBegin;
};

#pragma optimize("w", on)
EPursuitBreaker::~EPursuitBreaker()
{
}
#pragma optimize("", on)

const char* EPursuitBreaker::GetEventName() const
{
    return "EPursuitBreaker";
}

void EPursuitBreaker_MakeEvent_Callback(const void* staticData)
{
    const EPursuitBreaker::StaticData* data = static_cast<const EPursuitBreaker::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EPursuitBreaker))) EPursuitBreaker(data->fBegin);
}


unsigned char PursuitBreakerSoundModeOverrideActive;
int PursuitBreakerPreviousSoundMode=5;
float PursuitBreakerCollisionMassScale=2.0f;



#pragma optimize("s", on)
EPursuitBreaker::EPursuitBreaker(int pBegin)
    : Event(16), fBegin(pBegin)
{
    const bool begin=fBegin!=0;
    if (begin==(PursuitBreakerSoundModeOverrideActive!=0)) return;
    PursuitBreakerSoundModeOverrideActive=begin;
    if (begin)
    {
        PursuitBreakerPreviousSoundMode=g_pEAXSound->GetSndGameMode();
        g_pEAXSound->SetSndGameMode(SND_PURSUITBREAKER);
    }
    else g_pEAXSound->SetSndGameMode(static_cast<eSndGameMode>(PursuitBreakerPreviousSoundMode));
    if (IPlayer* player=IPlayer::First(PLAYER_LOCAL))
    {
        if (IHud* hud=player->GetHud()) hud->FadeAll(!begin);
        if (ISimable* simable=player->GetSimable())
            if (IRBVehicle* vehicle=simable->PcQueryInterface<IRBVehicle>())
                vehicle->SetCollisionMass(begin?simable->GetRigidBody()->GetMass()*PursuitBreakerCollisionMassScale:0.0f);
    }
}
#pragma optimize("", on)

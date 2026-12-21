#include "../../Gameplay/GRaceStatus.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include "../../../bware/inc/bware.hpp"
char* GetLocalizedString(unsigned int);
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

class EKnockoutRacer : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        GRacerInfo* fRacer;
    };
    EKnockoutRacer(GRacerInfo* pRacer);
    virtual ~EKnockoutRacer();
    virtual const char* GetEventName() const;
private:
    GRacerInfo* fRacer;
};

#pragma optimize("w", on)
EKnockoutRacer::EKnockoutRacer(GRacerInfo* pRacer)
    : Event(16),
      fRacer(pRacer)
{
}
#pragma optimize("", on)

const char* EKnockoutRacer::GetEventName() const
{
    return "EKnockoutRacer";
}

void EKnockoutRacer_MakeEvent_Callback(const void* staticData)
{
    const EKnockoutRacer::StaticData* data = static_cast<const EKnockoutRacer::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EKnockoutRacer) + 15U) & ~15U;
    if (memory)
        ::new (memory) EKnockoutRacer(data->fRacer);
}



EKnockoutRacer::~EKnockoutRacer()
{
    IGenericMessage* message;
    if (!GRaceStatus::Get().GetWinningPlayerInfo())
    {
        char format[64];
        char description[64];
        bSNPrintf(format,64,"%s",GetLocalizedString(0xC83F7261u));
        bSNPrintf(description,64,format,fRacer->GetName());
        for (IPlayer* player=IPlayer::First(PLAYER_ALL);player;player=player->Next(PLAYER_ALL))
        {
            ISimable* simable=player->GetSimable();
            if (simable!=fRacer->GetSimable())
                if (player->GetHud()->PcQueryInterface<IGenericMessage>(&message))
                    message->RequestGenericMessage(description,false,0x8AB83EDBu,0,0,GenericMessage_Priority_1);
        }
    }
}

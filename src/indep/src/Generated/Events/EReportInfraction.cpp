#include "../../Identifiers/Gameplay.hpp"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include "../../../bware/inc/bware.hpp"
#include "../../generated/messages/MMiscSound.h"
char* GetLocalizedString(unsigned int string_label);
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../Gameplay/GInfractionManager.h"
class EReportInfraction : public Event
{
public:
    struct StaticData : public Event::StaticData { GInfractionManager::InfractionType fInfraction; };
    EReportInfraction(GInfractionManager::InfractionType pInfraction);
    virtual ~EReportInfraction();
    virtual const char* GetEventName() const;
private:
    GInfractionManager::InfractionType fInfraction;
};

const char* EReportInfraction::GetEventName() const { return "EReportInfraction"; }

#pragma optimize("w", on)
EReportInfraction::EReportInfraction(GInfractionManager::InfractionType pInfraction)
    : Event(16),fInfraction(pInfraction)
{
}
#pragma optimize("", on)

void EReportInfraction_MakeEvent_Callback(const void* staticData)
{
    const EReportInfraction::StaticData* data=static_cast<const EReportInfraction::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EReportInfraction) + 15U) & ~15U;
    if (memory)
        ::new (memory) EReportInfraction(data->fInfraction);
}

EReportInfraction::~EReportInfraction()
{
    if (IPlayer* player=IPlayer::First(PLAYER_LOCAL))
    {
        unsigned int textKey=0;
        switch (fInfraction)
        {
        case GInfractionManager::kInfraction_Speeding: textKey=INFRACTION_TEXT_KEY_SPEEDING;break;
        case GInfractionManager::kInfraction_Racing: textKey=INFRACTION_TEXT_KEY_RACING;break;
        case GInfractionManager::kInfraction_Reckless: textKey=INFRACTION_TEXT_KEY_RECKLESS;break;
        case GInfractionManager::kInfraction_Assault: textKey=INFRACTION_TEXT_KEY_ASSAULT;break;
        case GInfractionManager::kInfraction_HitAndRun: textKey=INFRACTION_TEXT_KEY_HIT_AND_RUN;break;
        case GInfractionManager::kInfraction_Damage: textKey=INFRACTION_TEXT_KEY_DAMAGE;break;
        case GInfractionManager::kInfraction_Resist: textKey=INFRACTION_TEXT_KEY_RESIST;break;
        case GInfractionManager::kInfraction_OffRoad: textKey=INFRACTION_TEXT_KEY_OFF_ROAD;break;
        }
        char description[128];
        bSNPrintf(description,128,"%s",GetLocalizedString(textKey));
        if (IInfractions* infractions=player->GetHud()->PcQueryInterface<IInfractions>())
            infractions->RequestInfraction(description);
        MMiscSound(static_cast<int>(fInfraction)).Send(UCrc32("Infraction"));
    }
}

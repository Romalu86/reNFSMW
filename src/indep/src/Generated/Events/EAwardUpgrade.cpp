#include "../../Main/Event.h"
#include "../attribsys/classes/gameplay.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../frontend/careers/UnlockSystem.hpp"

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

class EAwardUpgrade : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        unsigned int fUpgradeKey;
    };
    EAwardUpgrade(unsigned int pUpgradeKey);
    virtual ~EAwardUpgrade();
    virtual const char* GetEventName() const;
private:
    unsigned int fUpgradeKey;
};

#pragma optimize("w", on)
EAwardUpgrade::EAwardUpgrade(unsigned int pUpgradeKey)
    : Event(16), fUpgradeKey(pUpgradeKey)
{
    Attrib::Gen::gameplay pc_upgrade_attributes(fUpgradeKey, 0, 0);
    const char* pc_upgrade_type = pc_upgrade_attributes.UpgradeType();
    const char* pc_marker_type = pc_upgrade_attributes.RewardMarkerType();
    if (pc_upgrade_type)
        AwardUnlockUpgrade(pc_upgrade_attributes);
    else if (pc_marker_type)
        TheFEMarkerManager.AwardMarker(pc_upgrade_attributes,
            !GRaceStatus::Exists() ||
            !GRaceStatus::Get().GetRaceParameters()->GetIsMarkerRace());
}
#pragma optimize("", on)

EAwardUpgrade::~EAwardUpgrade()
{
}

const char* EAwardUpgrade::GetEventName() const
{
    return "EAwardUpgrade";
}

void EAwardUpgrade_MakeEvent_Callback(const void* staticData)
{
    const EAwardUpgrade::StaticData* data = static_cast<const EAwardUpgrade::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EAwardUpgrade))) EAwardUpgrade(data->fUpgradeKey);
}

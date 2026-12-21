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

// Declaration names: PS2 type record 0x011F03D8.
class EAwardUpgrade : public Event
{
public:
    // Original nested type record 0x011F03CC.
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

// PC 0062AA90..0062ABA3. The native award occurs during construction.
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

// PC 0x006209B0; PS2 procedure 0x011F051C.
EAwardUpgrade::~EAwardUpgrade()
{
}

// PC 0x006209C0; PS2 procedure 0x011F0AC8.
const char* EAwardUpgrade::GetEventName() const
{
    return "EAwardUpgrade";
}


// PC 0x0062ABE0; PS2 procedure 0x011F0B40.
void EAwardUpgrade_MakeEvent_Callback(const void* staticData)
{
    const EAwardUpgrade::StaticData* data = static_cast<const EAwardUpgrade::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EAwardUpgrade))) EAwardUpgrade(data->fUpgradeKey);
}

#include "../Identifiers/Gameplay.hpp"
#include "../world/Damagezones.h"

#pragma data_seg(push, ".data$X14")
static UCrc32 DZImpactStimulus[7]={UCrc32(DAMAGE_STIMULUS_IMPACT_LEVEL0),UCrc32(DAMAGE_STIMULUS_IMPACT_LEVEL1),UCrc32(DAMAGE_STIMULUS_IMPACT_LEVEL2),UCrc32(DAMAGE_STIMULUS_IMPACT_LEVEL3),UCrc32(DAMAGE_STIMULUS_IMPACT_LEVEL4),UCrc32(DAMAGE_STIMULUS_IMPACT_LEVEL5),UCrc32(DAMAGE_STIMULUS_IMPACT_LEVEL6)};
#pragma data_seg(pop)

static UCrc32 DZDamageStimulus[7]={UCrc32(DAMAGE_STIMULUS_DAMAGE_LEVEL0),UCrc32(DAMAGE_STIMULUS_DAMAGE_LEVEL1),UCrc32(DAMAGE_STIMULUS_DAMAGE_LEVEL2),UCrc32(DAMAGE_STIMULUS_DAMAGE_LEVEL3),UCrc32(DAMAGE_STIMULUS_DAMAGE_LEVEL4),UCrc32(DAMAGE_STIMULUS_DAMAGE_LEVEL5),UCrc32(DAMAGE_STIMULUS_DAMAGE_LEVEL6)};
static Attrib::StringKey DZSystemName[10]={
    "DZ_FRONT","DZ_REAR","DZ_LEFT","DZ_RIGHT","DZ_LFRONT",
    "DZ_RFRONT","DZ_LREAR","DZ_RREAR","DZ_TOP","DZ_BOTTOM"
};

Attrib::StringKey DamageZone::GetSystemName(ID id)
{
    return DZSystemName[id];
}

UCrc32 DamageZone::GetDamageStimulus(unsigned int level)
{
    return DZDamageStimulus[level];
}

UCrc32 DamageZone::GetImpactStimulus(unsigned int index) { return DZImpactStimulus[index]; }

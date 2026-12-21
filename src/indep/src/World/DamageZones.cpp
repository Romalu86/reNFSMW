#include "../world/Damagezones.h"

// Original static raw019AE634; native seven-element table905D28.
#pragma data_seg(push, ".data$X14")
static UCrc32 DZImpactStimulus[7]={UCrc32(0x4867478Bu),UCrc32(0xC6C065C5u),UCrc32(0x5B5EEF00u),UCrc32(0xA0021482u),UCrc32(0x8F96F68Bu),UCrc32(0x5BD74B1Bu),UCrc32(0x89B3FB50u)};
#pragma data_seg(pop)

// Original static raw019AE640/64C. Constants and dynamic initialization
// strings come from PC905D0C and88D770..88D943 respectively.
static UCrc32 DZDamageStimulus[7]={UCrc32(0x5E6906CDu),UCrc32(0xD26DA825u),UCrc32(0xC2E881EFu),UCrc32(0x69F4A3BAu),UCrc32(0x72F7C774u),UCrc32(0x79C5AA6Au),UCrc32(0x95D2A082u)};
static Attrib::StringKey DZSystemName[10]={
    "DZ_FRONT","DZ_REAR","DZ_LEFT","DZ_RIGHT","DZ_LFRONT",
    "DZ_RFRONT","DZ_LREAR","DZ_RREAR","DZ_TOP","DZ_BOTTOM"
};

// PC 00768BB0 | PS2 GetSystemName__10DamageZoneQ210DamageZone2ID
Attrib::StringKey DamageZone::GetSystemName(ID id)
{
    return DZSystemName[id];
}

// PC 00768BE0 | PS2 GetDamageStimulus__10DamageZoneUi
UCrc32 DamageZone::GetDamageStimulus(unsigned int level)
{
    return DZDamageStimulus[level];
}


UCrc32 DamageZone::GetImpactStimulus(unsigned int index) { return DZImpactStimulus[index]; }

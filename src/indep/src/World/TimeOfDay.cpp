#include "../../bware/inc/bware.hpp"
// Original source owner: indep/src/World/TimeOfDay.cpp.
// Enum declaration: PS2 FDR31 record0198D628. Algorithms/strings are from PC.
enum eTimeOfDay
{
    eTOD_ERROR=-1,eTOD_MIDDAY=0,eTOD_SUNSET=1,eTOD_NUM_TIMES_OF_DAY=2
};
// Original global declaration0198D7B4; named PS2 reference00377F90;
// PC GetCurrentTimeOfDay reads009B3920.
eTimeOfDay gTheTimeOfDay=eTOD_MIDDAY;

// Shared native runtime object storage, also consumed by Sun.cpp. Its full
// PC-only class is still incomplete; this function accesses only its proved
// float time field. No object allocation or fabricated padding is introduced.
extern unsigned char* pcTimeOfDayState;

void SetTimeOfDay(float time)
{
    *reinterpret_cast<float*>(pcTimeOfDayState + 8) = time;
}

// PC 00768C20 | PS2 GetTimeOfDayString__F10eTimeOfDay
const char* GetTimeOfDayString(eTimeOfDay tod)
{
    if(tod==eTOD_SUNSET)return "Sunset";
    if(tod==eTOD_MIDDAY)return "Midday";
    return "THIS_IS_NOT_A_TIME_OF_DAY";
}
// PC 00768C40 | PS2 GetTimeOfDaySuffix__F10eTimeOfDay
const char* GetTimeOfDaySuffix(eTimeOfDay tod)
{
    if(tod==eTOD_SUNSET)return "_Sunset";
    if(tod==eTOD_MIDDAY)return "";
    return "THIS_IS_NOT_A_TIME_OF_DAY_SUFFIX";
}
// PC 00768CA0 | PS2 GetCurrentTimeOfDay__Fv
eTimeOfDay GetCurrentTimeOfDay() { return gTheTimeOfDay; }
// PC 00768CB0 | PS2 SetCurrentTimeOfDay__F10eTimeOfDay
void SetCurrentTimeOfDay(eTimeOfDay tod) { gTheTimeOfDay=tod; }

// R25 original storage bindings; identifier spellings provisional.
// PC 008F86E8: observed static storage and original initial bytes 01000000.
#pragma data_seg(".data$082")
int PcTimeOfDayTickEnabled = 1; // Native008F86E8,32-bit nonzero test.
#pragma data_seg()
// PC 009B3924: observed static storage and original initial bytes 00000000.
eTimeOfDay PcTimeOfDayRequested = static_cast<eTimeOfDay>(0); // Native009B3924,32-bit value.

// Native00768CD0..00768CEC, existing F18781 body retained. Its earlier
// TickOverTimeOfday name was disproved by the complete MainLoop native call.
void ApplyRequestedTimeOfDay()
{
    if (PcTimeOfDayTickEnabled && gTheTimeOfDay!=PcTimeOfDayRequested)
        gTheTimeOfDay=PcTimeOfDayRequested;
}

// R26 complete native00768C60..00768C91; original spelling remains provisional.
bool PcUsesTimeOfDayFileSuffix(const char* platform)
{
    if (bStrICmp(platform, "PSX2") == 0 || bStrICmp(platform, "XBOX") == 0) return true;
    return false;
}

// Native00768CC0 is exactly RET and is called by MainLoop00663EC1. The
// original PS2 MainLoop call003481E8 resolves to TickOverTimeOfday__Fv.
void TickOverTimeOfday()
{
}

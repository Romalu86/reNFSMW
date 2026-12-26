#include "../../bware/inc/bware.hpp"

enum eTimeOfDay
{
    eTOD_ERROR=-1,eTOD_MIDDAY=0,eTOD_SUNSET=1,eTOD_NUM_TIMES_OF_DAY=2
};

eTimeOfDay gTheTimeOfDay=eTOD_MIDDAY;

extern unsigned char* pcTimeOfDayState;

void SetTimeOfDay(float time)
{
    *reinterpret_cast<float*>(pcTimeOfDayState + 8) = time;
}

const char* GetTimeOfDayString(eTimeOfDay tod)
{
    if(tod==eTOD_SUNSET)return "Sunset";
    if(tod==eTOD_MIDDAY)return "Midday";
    return "THIS_IS_NOT_A_TIME_OF_DAY";
}

const char* GetTimeOfDaySuffix(eTimeOfDay tod)
{
    if(tod==eTOD_SUNSET)return "_Sunset";
    if(tod==eTOD_MIDDAY)return "";
    return "THIS_IS_NOT_A_TIME_OF_DAY_SUFFIX";
}

eTimeOfDay GetCurrentTimeOfDay() { return gTheTimeOfDay; }

void SetCurrentTimeOfDay(eTimeOfDay tod) { gTheTimeOfDay=tod; }

#pragma data_seg(".data$082")
int PcTimeOfDayTickEnabled = 1;
#pragma data_seg()

eTimeOfDay PcTimeOfDayRequested = static_cast<eTimeOfDay>(0);

void ApplyRequestedTimeOfDay()
{
    if (PcTimeOfDayTickEnabled && gTheTimeOfDay!=PcTimeOfDayRequested)
        gTheTimeOfDay=PcTimeOfDayRequested;
}

bool PcUsesTimeOfDayFileSuffix(const char* platform)
{
    if (bStrICmp(platform, "PSX2") == 0 || bStrICmp(platform, "XBOX") == 0) return true;
    return false;
}

void TickOverTimeOfday()
{
}

#include "../../bware/inc/bware.hpp"

void GetGameVersionNumberString(char* buffer,int bufsize )
{
    char temp[100]={0};
    bSPrintf(temp,"%d.%d",1,3);
    bStrCpy(buffer,temp);
}

// PC 008F8694. Temporary storage name/placement: R24_CONT_CORE_T0063.
int gPcVersionBuild = 194010;

// PC 0064BB20..0064BB6C. Original name and owner are unproved;
// temporary function name/placement: R24_CONT_CORE_T0062.
void PcGetLongGameVersionNumberString(char* buffer, int bufsize )
{
    char temp[100] = {0};
    bSPrintf(temp, "%d.%d.%d", 1, 3, gPcVersionBuild);
    bStrCpy(buffer, temp);
}

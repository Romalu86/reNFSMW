#include "../../bware/inc/bware.hpp"

void GetGameVersionNumberString(char* buffer,int bufsize )
{
    char temp[100]={0};
    bSPrintf(temp,"%d.%d",1,3);
    bStrCpy(buffer,temp);
}

int gPcVersionBuild = 194010;

void PcGetLongGameVersionNumberString(char* buffer, int bufsize )
{
    char versionText[100] = {0};
    bSPrintf(versionText, "%d.%d.%d", 1, 3, gPcVersionBuild);
    bStrCpy(buffer, versionText);
}

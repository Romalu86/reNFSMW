#include "uiRapSheetPD.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int);

uiRapSheetPD::uiRapSheetPD(ScreenConstructorData* sd) : MenuScreen(sd),pursuit_number(sd->Arg)
{
    Setup();
}

void uiRapSheetPD::NotificationMessage(unsigned int msg, FEObject* pobj , unsigned int param1 , unsigned int param2 )
{
    if (msg==0xE1FDE1D1u) cFEng::Get()->QueuePackageSwitch("RapSheetTEP.fng",0,0,false);
}

void uiRapSheetPD::Setup()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    const TopEvadedPursuitDetail& pursuit=prof->GetHighScores()->GetTopEvadedPursuitScores(static_cast<unsigned short>(pursuit_number));
    FEPrintf(GetPackageName(),0x1232703Au,GetLocalizedString(0xE21D083Cu),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),0xEB406FECu,GetLocalizedString(0x6031106Eu),prof->GetProfileName());
    FEPrintf(GetPackageName(),0xD91934E7u,GetLocalizedString(0xA656CD29u),pursuit.PursuitName);
    char time_str[16]; Timer(pursuit.Length).PrintToString(time_str,0);
    FEPrintf(GetPackageName(),0x9068C46Du,"%s",time_str);
    FEPrintf(GetPackageName(),0x9068C46Eu,"%$d",pursuit.NumCops);
    FEPrintf(GetPackageName(),0x9068C46Fu,"%$d",pursuit.NumCopsDamaged);
    FEPrintf(GetPackageName(),0x9068C470u,"%$d",pursuit.NumCopsDestroyed);
    FEPrintf(GetPackageName(),0x9068C471u,"%$d",pursuit.NumRoadblocksDodged);
    FEPrintf(GetPackageName(),0x9068C472u,"%$d",pursuit.NumSpikeStripsDodged);
    FEPrintf(GetPackageName(),0x9068C473u,"%$d",pursuit.TotalCostToState);
    FEPrintf(GetPackageName(),0x9068C474u,"%$d",pursuit.NumInfractions);
    FEPrintf(GetPackageName(),0x9068C475u,"%$d",pursuit.NumHelicopters);
    FEPrintf(GetPackageName(),0x9D81523Du,"%$d",pursuit.Bounty);
}

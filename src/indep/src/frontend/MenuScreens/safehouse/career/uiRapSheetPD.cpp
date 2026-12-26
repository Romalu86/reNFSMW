#include "../../../../Identifiers/Menus.hpp"
#include "uiRapSheetPD.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int string_label);

uiRapSheetPD::uiRapSheetPD(ScreenConstructorData* sd) : MenuScreen(sd),pursuit_number(sd->Arg)
{
    Setup();
}

void uiRapSheetPD::NotificationMessage(unsigned int msg, FEObject* pobj , unsigned int param1 , unsigned int param2 )
{
    if (msg==FE_KEY_EXIT_COMPLETE) cFEng::Get()->QueuePackageSwitch("RapSheetTEP.fng",0,0,false);
}

void uiRapSheetPD::Setup()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    const TopEvadedPursuitDetail& pursuit=prof->GetHighScores()->GetTopEvadedPursuitScores(static_cast<unsigned short>(pursuit_number));
    FEPrintf(GetPackageName(),FE_RAP_SHEET_CASE_FILE,GetLocalizedString(FE_TEXT_CASE_FILE),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),FE_KEY_PLAYER_NAME,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_NAME),prof->GetProfileName());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_PURSUIT_ID,GetLocalizedString(FE_TEXT_PURSUIT_ID),pursuit.PursuitName);
    char time_str[16]; Timer(pursuit.Length).PrintToString(time_str,0);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_PURSUIT_TIME,"%s",time_str);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_COPS_INVOLVED,"%$d",pursuit.NumCops);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_COPS_DAMAGED,"%$d",pursuit.NumCopsDamaged);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_COPS_DESTROYED,"%$d",pursuit.NumCopsDestroyed);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_ROADBLOCKS_DODGED,"%$d",pursuit.NumRoadblocksDodged);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_STRIPS_DODGED,"%$d",pursuit.NumSpikeStripsDodged);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_PURSUIT_COST,"%$d",pursuit.TotalCostToState);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_INFRACTIONS,"%$d",pursuit.NumInfractions);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_HELICOPTERS,"%$d",pursuit.NumHelicopters);
    FEPrintf(GetPackageName(),FE_RAP_SHEET_PURSUIT_BOUNTY,"%$d",pursuit.Bounty);
}

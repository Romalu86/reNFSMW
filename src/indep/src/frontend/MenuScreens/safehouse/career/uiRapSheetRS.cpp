#include "../../../../Identifiers/Menus.hpp"
#include "uiRapSheetRS.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int string_label);
#include "../../../../generated/attribsys/classes/frontend.h"

uiRapSheetRS::uiRapSheetRS(ScreenConstructorData* sd) : MenuScreen(sd)
{
    RefreshHeader();
}

void uiRapSheetRS::NotificationMessage(unsigned int msg, FEObject* pobj , unsigned int param1 , unsigned int param2 )
{
    if (msg==FE_KEY_EXIT_COMPLETE) cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);
}

void uiRapSheetRS::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    HighScoresDatabase* scores=prof->GetHighScores();
    FEPrintf(GetPackageName(),FE_RAP_SHEET_CASE_FILE,GetLocalizedString(FE_TEXT_CASE_FILE),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_NAME,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_NAME),prof->GetProfileName());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_BOUNTY,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_BOUNTY),stable->GetTotalBounty());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_COST,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_COST_TO_STATE),scores->GetCareerPursuitScore(PD_COST_TO_STATE));
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_IMPOUNDED,GetLocalizedString(FE_TEXT_CARS_IMPOUNDED),stable->GetNumImpoundedCars());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_UNSERVED,GetLocalizedString(FE_TEXT_UNSERVED),stable->GetTotalNumInfractions(true));
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_SERVED,GetLocalizedString(FE_TEXT_SERVED),stable->GetTotalNumInfractions(false));
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_EVADED,GetLocalizedString(FE_TEXT_TIMES_EVADED),stable->GetTotalEvadedPursuits());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_BUSTED,GetLocalizedString(FE_TEXT_TIMES_BUSTED),stable->GetTotalBustedPursuits());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_DUE,GetLocalizedString(FE_TEXT_RAP_SHEET_RS_FINES_DUE),stable->GetTotalFines(true));
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_PAID,GetLocalizedString(FE_TEXT_FINES_PAID),stable->GetTotalFines(false));
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_DAMAGED,GetLocalizedString(FE_TEXT_DAMAGED),scores->GetCareerPursuitScore(PD_COPS_DAMAGED));
    FEPrintf(GetPackageName(),FE_RAP_SHEET_SUMMARY_DESTROYED,GetLocalizedString(FE_TEXT_IMMOBILIZED),scores->GetCareerPursuitScore(PD_COPS_DESTROYED));
    Attrib::Gen::frontend rapsheetSummaryString(Attrib::StringToKey("rapsheet_summary_strings"),0,0);
    if (rapsheetSummaryString.IsValid()) {
        unsigned int level=rapsheetSummaryString.Num_WarningLevel();
        unsigned int warning_val=stable->GetTotalNumInfractions(true);
        warning_val+=stable->GetTotalNumInfractions(false);
        for (unsigned int i=0;i<rapsheetSummaryString.Num_WarningLevel();++i) {
            if (warning_val<=rapsheetSummaryString.WarningLevel(i)) { level=i;break; }
        }
        if (!level) level=1;
        FEngSetLanguageHash(GetPackageName(),FE_RAP_SHEET_REPORT_SUMMARY,FEngHashString("RAP_SUMMARY_%.2d",level));
    }
}

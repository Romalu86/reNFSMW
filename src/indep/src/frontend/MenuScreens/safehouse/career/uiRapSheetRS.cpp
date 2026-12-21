#include "uiRapSheetRS.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int);
#include "../../../../generated/attribsys/classes/frontend.h"

uiRapSheetRS::uiRapSheetRS(ScreenConstructorData* sd) : MenuScreen(sd)
{
    RefreshHeader();
}

void uiRapSheetRS::NotificationMessage(unsigned int msg, FEObject* pobj , unsigned int param1 , unsigned int param2 )
{
    if (msg==0xE1FDE1D1u) cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);
}

void uiRapSheetRS::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    HighScoresDatabase* scores=prof->GetHighScores();
    FEPrintf(GetPackageName(),0x1232703Au,GetLocalizedString(0xE21D083Cu),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),0xB259EEA7u,GetLocalizedString(0x6031106Eu),prof->GetProfileName());
    FEPrintf(GetPackageName(),0xB259EEA8u,GetLocalizedString(0x364E4525u),stable->GetTotalBounty());
    FEPrintf(GetPackageName(),0xB259EEA9u,GetLocalizedString(0xA355FEDDu),scores->GetCareerPursuitScore(PD_COST_TO_STATE));
    FEPrintf(GetPackageName(),0xB259EEAAu,GetLocalizedString(0xB1E58DB1u),stable->GetNumImpoundedCars());
    FEPrintf(GetPackageName(),0x6EB5AC50u,GetLocalizedString(0x091CB790u),stable->GetTotalNumInfractions(true));
    FEPrintf(GetPackageName(),0x6EB5AC51u,GetLocalizedString(0x1903C44Du),stable->GetTotalNumInfractions(false));
    FEPrintf(GetPackageName(),0xD919049Fu,GetLocalizedString(0x3598476Fu),stable->GetTotalEvadedPursuits());
    FEPrintf(GetPackageName(),0xD91904A0u,GetLocalizedString(0x2E90D7EDu),stable->GetTotalBustedPursuits());
    FEPrintf(GetPackageName(),0xD01E18C5u,GetLocalizedString(0x82A67697u),stable->GetTotalFines(true));
    FEPrintf(GetPackageName(),0xD01E18C6u,GetLocalizedString(0xD77B89B7u),stable->GetTotalFines(false));
    FEPrintf(GetPackageName(),0xD7E5D0CCu,GetLocalizedString(0x50EC3763u),scores->GetCareerPursuitScore(PD_COPS_DAMAGED));
    FEPrintf(GetPackageName(),0xD7E5D0CDu,GetLocalizedString(0xE8DB4BF3u),scores->GetCareerPursuitScore(PD_COPS_DESTROYED));
    Attrib::Gen::frontend rapsheetSummaryString(Attrib::StringToKey("rapsheet_summary_strings"),0,0);
    if (rapsheetSummaryString.IsValid()) {
        unsigned int level=rapsheetSummaryString.Num_WarningLevel();
        unsigned int warning_val=stable->GetTotalNumInfractions(true);
        warning_val+=stable->GetTotalNumInfractions(false);
        for (unsigned int i=0;i<rapsheetSummaryString.Num_WarningLevel();++i) {
            if (warning_val<=rapsheetSummaryString.WarningLevel(i)) { level=i;break; }
        }
        if (!level) level=1;
        FEngSetLanguageHash(GetPackageName(),0x90211462u,FEngHashString("RAP_SUMMARY_%.2d",level));
    }
}

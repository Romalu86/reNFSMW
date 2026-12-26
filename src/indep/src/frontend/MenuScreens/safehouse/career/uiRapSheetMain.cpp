#include "../../../../Identifiers/Menus.hpp"
#include "uiRapSheetMain.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int string_label);

uiRapSheetMain::uiRapSheetMain(ScreenConstructorData* sd) : UIWidgetMenu(sd),button_pressed(0),focusedButtonHash_(0)
{
    RefreshHeader();
}

void uiRapSheetMain::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1 , unsigned int param2 )
{
    switch(msg) {
    case FE_KEY_BUTTON_PRESSED:button_pressed=pobj->NameHash;break;
    case FE_RAP_SHEET_UPDATE_RECORD: {
        FEPackage* package=FEPackageManager::Get()->FindPackage(GetPackageName());
        FEObject* button=package?package->GetCurrentButton():0;
        button_pressed=button->NameHash;
        break;
    }
    case FE_KEY_INIT_COMPLETE: {
        unsigned char button=FEngGetLastButton(GetPackageName()); if (!button) button=1;
        FEngSetCurrentButton(GetPackageName(),FEngHashString("BUTTON_%d",button)); break;
    }
    case FE_KEY_HANDLE_MOUSE_OBJECT:
        if (focusedButtonHash_!=pobj->NameHash) FEngSetCurrentButton(GetPackageName(),pobj->NameHash);
        else cFEng::Get()->SendPackageNotification(FE_KEY_BUTTON_PRESSED,GetPackageName(),pobj);
        break;
    case FE_KEY_BUTTON_HIGHLIGHT:focusedButtonHash_=pobj->NameHash;break;
    case FE_KEY_EXIT_COMPLETE: {
        unsigned char button=1;
        switch(button_pressed) {
        case FE_KEY_MARKER_BUTTON1:cFEng::Get()->QueuePackageSwitch("RapSheetRS.fng",0,0,false);break;
        case FE_KEY_MARKER_BUTTON2:cFEng::Get()->QueuePackageSwitch("RapSheetVD.fng",0,0,false);button=2;break;
        case FE_KEY_MARKER_BUTTON3:cFEng::Get()->QueuePackageSwitch("RapSheetUS.fng",0,0,false);button=3;break;
        case FE_KEY_MARKER_BUTTON4:cFEng::Get()->QueuePackageSwitch("RapSheetCTS.fng",0,0,false);button=4;break;
        case FE_KEY_MARKER_BUTTON5:cFEng::Get()->QueuePackageSwitch("RapSheetTEP.fng",0,0,false);button=5;break;
        case FE_KEY_MARKER_BUTTON6:cFEng::Get()->QueuePackageSwitch("RapSheetRankings.fng",0,0,false);button=6;break;
        default:cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);FEDatabase->ClearGameMode(eFE_GAME_MODE_RAP_SHEET);break;
        }
        FEngSetLastButton(GetPackageName(),button);break;
    }
    }
}

void uiRapSheetMain::RefreshHeader()
{
    UserProfile* prof=FEDatabase->GetUserProfile(0);
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    HighScoresDatabase* scores=prof->GetHighScores();
    FEPrintf(GetPackageName(),FE_RAP_SHEET_CASE_FILE,GetLocalizedString(FE_TEXT_CASE_FILE),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_NAME,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_NAME),prof->GetProfileName());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_BOUNTY,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_BOUNTY),stable->GetTotalBounty());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_COST_SUMMARY,GetLocalizedString(FE_TEXT_RAP_SHEET_CTS_COST_TO_STATE),scores->GetCareerPursuitScore(PD_COST_TO_STATE));
    FEPrintf(GetPackageName(),FE_RAP_SHEET_IMPOUNDED_CARS,GetLocalizedString(FE_TEXT_CARS_IMPOUNDED),stable->GetNumImpoundedCars());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_FINES_DUE,GetLocalizedString(FE_TEXT_FINES_DUE),stable->GetTotalFines(true));
    FEPrintf(GetPackageName(),FE_RAP_SHEET_PURSUITS_EVADED,GetLocalizedString(FE_TEXT_PURSUITS_EVADED),stable->GetTotalEvadedPursuits());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_BUSTED,GetLocalizedString(FE_TEXT_BUSTED),stable->GetTotalBustedPursuits());
    FEPrintf(GetPackageName(),FE_RAP_SHEET_CARS_MONITORED,GetLocalizedString(FE_TEXT_CARS_MONITORED),stable->GetNumCareerCarsWithARecord());
}

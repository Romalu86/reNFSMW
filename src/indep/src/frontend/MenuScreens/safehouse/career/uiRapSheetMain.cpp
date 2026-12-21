#include "uiRapSheetMain.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int);

uiRapSheetMain::uiRapSheetMain(ScreenConstructorData* sd) : UIWidgetMenu(sd),button_pressed(0),focusedButtonHash_(0)
{
    RefreshHeader();
}

void uiRapSheetMain::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1 , unsigned int param2 )
{
    switch(msg) {
    case 0x0C407210u:button_pressed=pobj->NameHash;break;
    case 0x08B84A5Cu: {
        FEPackage* package=FEPackageManager::Get()->FindPackage(GetPackageName());
        FEObject* button=package?package->GetCurrentButton():0;
        button_pressed=button->NameHash;
        break;
    }
    case 0x35F8620Bu: {
        unsigned char button=FEngGetLastButton(GetPackageName()); if (!button) button=1;
        FEngSetCurrentButton(GetPackageName(),FEngHashString("BUTTON_%d",button)); break;
    }
    case 0x7EABCA56u:
        if (focusedButtonHash_!=pobj->NameHash) FEngSetCurrentButton(GetPackageName(),pobj->NameHash);
        else cFEng::Get()->SendPackageNotification(0x0C407210u,GetPackageName(),pobj);
        break;
    case 0xABC08912u:focusedButtonHash_=pobj->NameHash;break;
    case 0xE1FDE1D1u: {
        unsigned char button=1;
        switch(button_pressed) {
        case 0xCDA0A66Bu:cFEng::Get()->QueuePackageSwitch("RapSheetRS.fng",0,0,false);break;
        case 0xCDA0A66Cu:cFEng::Get()->QueuePackageSwitch("RapSheetVD.fng",0,0,false);button=2;break;
        case 0xCDA0A66Du:cFEng::Get()->QueuePackageSwitch("RapSheetUS.fng",0,0,false);button=3;break;
        case 0xCDA0A66Eu:cFEng::Get()->QueuePackageSwitch("RapSheetCTS.fng",0,0,false);button=4;break;
        case 0xCDA0A66Fu:cFEng::Get()->QueuePackageSwitch("RapSheetTEP.fng",0,0,false);button=5;break;
        case 0xCDA0A670u:cFEng::Get()->QueuePackageSwitch("RapSheetRankings.fng",0,0,false);button=6;break;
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
    FEPrintf(GetPackageName(),0x1232703Au,GetLocalizedString(0xE21D083Cu),prof->GetCareer()->GetCaseFileName());
    FEPrintf(GetPackageName(),0xE3DA78E7u,GetLocalizedString(0x6031106Eu),prof->GetProfileName());
    FEPrintf(GetPackageName(),0xE3DA78E8u,GetLocalizedString(0x364E4525u),stable->GetTotalBounty());
    FEPrintf(GetPackageName(),0xE3DA78E9u,GetLocalizedString(0xA355FEDDu),scores->GetCareerPursuitScore(PD_COST_TO_STATE));
    FEPrintf(GetPackageName(),0xE3DA78EAu,GetLocalizedString(0xB1E58DB1u),stable->GetNumImpoundedCars());
    FEPrintf(GetPackageName(),0xE3DA78EBu,GetLocalizedString(0x79FB7D16u),stable->GetTotalFines(true));
    FEPrintf(GetPackageName(),0xE3DA78ECu,GetLocalizedString(0x463B461Bu),stable->GetTotalEvadedPursuits());
    FEPrintf(GetPackageName(),0xE3DA78EDu,GetLocalizedString(0xC5094459u),stable->GetTotalBustedPursuits());
    FEPrintf(GetPackageName(),0xE3DA78EEu,GetLocalizedString(0x6DEE0C7Au),stable->GetNumCareerCarsWithARecord());
}

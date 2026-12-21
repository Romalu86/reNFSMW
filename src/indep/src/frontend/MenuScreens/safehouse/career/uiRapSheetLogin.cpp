#include "uiRapSheetLogin.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int);
#include "../../../../eaxsound/EAXSound.hpp"

uiRapSheetLogin::uiRapSheetLogin(ScreenConstructorData* sd) : MenuScreen(sd),screen(sd->Arg),returnToMainMenu(false)
{
    Setup();
}

void uiRapSheetLogin::Setup()
{
    if (screen==2) FEPrintf(GetPackageName(),0x03CC94D6u,"> %s",FEDatabase->GetUserProfile(0)->GetProfileName());
}

void uiRapSheetLogin::NotificationMessage(unsigned int msg, FEObject* pobj , unsigned int param1 , unsigned int param2 )
{
    switch(msg) {
    case 0x7EABCA56u: case 0x406415E3u:
        if (screen==0) g_pEAXSound->StopUISoundFX(static_cast<eMenuSoundTriggers>(0x67));
        else if (screen==2) g_pEAXSound->StopUISoundFX(static_cast<eMenuSoundTriggers>(0x68));
        screen=3; break;
    case 0x911AB364u:returnToMainMenu=true;break;
    case 0xE1FDE1D1u:
        if (returnToMainMenu) { cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false); FEDatabase->ClearGameMode(eFE_GAME_MODE_RAP_SHEET); }
        else if (screen==2 || screen==3) cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);
        else cFEng::Get()->QueuePackageSwitch("RapSheetLogin2.fng",2,0,false);
        break;
    }
}

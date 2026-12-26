#include "../../../../Identifiers/FrontEnd.hpp"
#include "../../../../Identifiers/MenuObjects.hpp"
#include "uiRapSheetLogin.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEList.h"
char* GetLocalizedString(unsigned int string_label);
#include "../../../../eaxsound/EAXSound.hpp"

uiRapSheetLogin::uiRapSheetLogin(ScreenConstructorData* sd) : MenuScreen(sd),screen(sd->Arg),returnToMainMenu(false)
{
    Setup();
}

void uiRapSheetLogin::Setup()
{
    if (screen==2) FEPrintf(GetPackageName(),FE_RAP_SHEET_LOGIN_NAME,"> %s",FEDatabase->GetUserProfile(0)->GetProfileName());
}

void uiRapSheetLogin::NotificationMessage(unsigned int msg, FEObject* pobj , unsigned int param1 , unsigned int param2 )
{
    switch(msg) {
    case FE_KEY_HANDLE_MOUSE_OBJECT: case FE_MSG_PAD_ACCEPT:
        if (screen==0) g_pEAXSound->StopUISoundFX(static_cast<eMenuSoundTriggers>(UISND_RAPSHEET_LOGIN));
        else if (screen==2) g_pEAXSound->StopUISoundFX(static_cast<eMenuSoundTriggers>(UISND_RAPSHEET_LOGIN2));
        screen=3; break;
    case FE_KEY_PAD_BACK:returnToMainMenu=true;break;
    case FE_KEY_EXIT_COMPLETE:
        if (returnToMainMenu) { cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false); FEDatabase->ClearGameMode(eFE_GAME_MODE_RAP_SHEET); }
        else if (screen==2 || screen==3) cFEng::Get()->QueuePackageSwitch("RapSheetMain.fng",0,0,false);
        else cFEng::Get()->QueuePackageSwitch("RapSheetLogin2.fng",2,0,false);
        break;
    }
}

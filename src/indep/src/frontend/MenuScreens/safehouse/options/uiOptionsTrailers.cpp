#include "../../../../Identifiers/Menus.hpp"
#include "../../../database/FEDatabase.hpp"
#include "uiOptionsTrailers.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../FEPackageData.hpp"

UIOptionsTrailers::UIOptionsTrailers(ScreenConstructorData* sd):IconScrollerMenu(sd)
{ Setup(); }

void UIOptionsTrailers::Setup()
{
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    GarageMainScreen::GetInstance()->CancelCameraPush();
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_GROUP,FE_TEXT_TRAILERS);
    RefreshHeader();
}

void UIOptionsTrailers::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    if (msg != FE_KEY_BUTTON_PRESSED_INT)
        IconScrollerMenu::NotificationMessage(msg, pobj, param1, param2);
    switch (msg)
    {
    case FE_KEY_PAD_BACK_NATIVE:
        StorePrevNotification(msg, pobj, param1, param2);
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN_INT, GetPackageName(), 0);
        break;
    case FE_KEY_BUTTON_PRESSED_INT:
        FEngEnqueuePackageMessage(cFEng::Get(), FE_MSG_EMPTY_KEYBOARD_TEXT_NATIVE,0,0);
        Options.GetCurrentOption()->React(GetPackageName(), msg, pobj, param1, param2);
        break;
    case dialog_message_yes_NATIVE:
        Options.GetCurrentOption()->React(GetPackageName(), msg, pobj, param1, param2);
        break;
    case FE_KEY_EXIT_COMPLETE_NATIVE:
        if (PrevButtonMessage == FE_KEY_PAD_BACK_NATIVE)
        {
            FEDatabase->ClearGameMode(static_cast<eFEGameModes>(FE_GAME_MODE_TRAILERS));
            FEDatabase->GetOptionsSettings()->CurrentCategory = static_cast<eOptionsCategory>(-1);
            cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng", 0, 0, false);
        }
        break;
    }
}

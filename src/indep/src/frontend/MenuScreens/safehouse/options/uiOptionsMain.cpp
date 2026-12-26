#include "../../../../Identifiers/InterfaceValues.hpp"
#include "../../../../Identifiers/InterfaceLimits.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "uiOptionsMain.hpp"
#include "uiOptionWidgets.hpp"
#include "../../../FEPackageData.hpp"
UIOptionsMain::UIOptionsMain(ScreenConstructorData* data)
: IconScrollerMenu(data),mCalledFromPauseMenu(data->Arg!=0)
{
    if (mCalledFromPauseMenu) { Options.SetIdleColor(FE_OPTIONS_AMBER_IDLE_COLOR); Options.SetFadeColor(FE_OPTIONS_AMBER_FADE_COLOR); }
    else { Options.SetIdleColor(FE_OPTIONS_WHITE_IDLE_COLOR); Options.SetFadeColor(FE_OPTIONS_WHITE_FADE_COLOR); }
    Setup();
}
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "../../../../Main/Event.h"
extern int IsMemcardEnabled;
extern const char* const gOnlineMainMenu;




void UIOptionsMain::Setup()
{
    AddOption(::new (__FILE__,__LINE__) OMAudio(FE_TEXTURE_OPTIONS_ICON_AUDIO,FE_TEXT_AUDIO,0));
    AddOption(::new (__FILE__,__LINE__) OMVideo(FE_TEXTURE_OPTIONS_ICON_DISPLAY,FE_TEXT_VIDEO,0));
    AddOption(::new (__FILE__,__LINE__) OMGameplay(FE_KEY_GAMEPLAY_SETTINGS_ICON,FE_TEXT_GAMEPLAY,0));
    AddOption(::new (__FILE__,__LINE__) OMPlayer(FE_KEY_PLAYER_SETTINGS_ICON,FE_TEXT_PLAYER,0));
    AddOption(::new (__FILE__,__LINE__) OMController(FE_TEXTURE_OPTIONS_ICON_CONTROLS,FE_TEXT_CONTROLS,0));
    if (FEDatabase->IsOnlineMode()) AddOption(::new (__FILE__,__LINE__) OMOnline(FE_TEXTURE_ONLINE_ICON_OPTIONS,FE_KEY_OL_OPTIONS,0));
    if (!mCalledFromPauseMenu) {
        if (!FEDatabase->IsOnlineMode()) {
            AddOption(::new (__FILE__,__LINE__) OMEATrax(FE_TEXTURE_OPTIONS_ICON_EA_TRAX,FE_TEXT_EA_TRAX,0));
            AddOption(::new ("OMCredits", 0) OMCredits(FE_TEXTURE_OPTIONS_ICON_CREDITS,FE_TEXT_CREDITS,0));
        }
    }
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    if (!mCalledFromPauseMenu) {
        FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_GROUP,FE_KEY_TITLE_OPTIONS);
    } else {
        FEngSetLanguageHash(GetPackageName(),FE_KEY_MENU_TITLE,FE_TEXT_OPTIONS_MENU);
    }
    RefreshHeader();
}


void UIOptionsMain::ExitOptions(const char* nextPackage)
{
    if(FEDatabase->IsOptionsDirty() && IsMemcardEnabled)
        MemcardEnter(GetPackageName(),nextPackage,FE_CARD_OPERATION_SAVE_OPTIONS,0,0,0,0);
    else cFEng::Get()->QueuePackageSwitch(nextPackage,0,0,false);
}


void UIOptionsMain::NotificationMessage(unsigned int msg,FEObject* pobj,
                                       unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg)
    {
    case FE_KEY_PAD_BACK:
        FEDatabase->ClearGameMode(eFE_GAME_MODE_OPTIONS);
        StorePrevNotification(msg,pobj,param1,param2);
        if (mCalledFromPauseMenu)
            FEngSetScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
        else if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
            cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,GetPackageName(),0);
        return;
    case FE_KEY_BUTTON_PRESSED:
        if (!FEngIsScriptRunning(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD))
        {
            StorePrevNotification(msg,pobj,param1,param2);
            FEngSetScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
        }
        return;
    case FE_MSG_PAD_START:
        FEDatabase->ClearGameMode(eFE_GAME_MODE_OPTIONS);
        StorePrevNotification(msg,pobj,param1,param2);
        FEngApplyScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
        return;
    case FE_KEY_EXIT_COMPLETE:
        if (PrevButtonMessage==FE_MSG_PAD_START)
            new EUnPause();
        else if (PrevButtonMessage==FE_KEY_PAD_BACK)
        {
            if (mCalledFromPauseMenu)
                cFEng::Get()->QueuePackageSwitch("Pause_Main.fng",0,0,false);
            else if (!FEDatabase->IsLANMode() && !FEDatabase->IsOnlineMode())
                ExitOptions("MainMenu.fng");
            else
                ExitOptions(gOnlineMainMenu);
        }
        else if (PrevButtonMessage==FE_KEY_BUTTON_PRESSED)
        {
            switch (FEDatabase->GetOptionsSettings()->CurrentCategory)
            {
            case OC_VIDEO:
                if (mCalledFromPauseMenu && !FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
                    cFEng::Get()->QueuePackageSwitch("Pause_PCDisplayOptions.fng",1,0,false);
                else
                    cFEng::Get()->QueuePackageSwitch("OptionsPCDisplay.fng",0,0,false);
                break;
            case OC_AUDIO:
            case OC_GAMEPLAY:
            case OC_PLAYER:
            case OC_ONLINE:
                if (mCalledFromPauseMenu && !FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
                    cFEng::Get()->QueuePackageSwitch("Pause_Options.fng",1,0,false);
                else
                    cFEng::Get()->QueuePackageSwitch("Options.fng",0,0,false);
                break;
            case OC_CREDITS:
                cFEng::Get()->QueuePackageSwitch("Credits.fng",0,0,false);
                break;
            case OC_TRAILERS:
                FEDatabase->SetGameMode(static_cast<eFEGameModes>(FE_GAME_MODE_TRAILERS));
                cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);
                break;
            case OC_CONTROLS:
                if (mCalledFromPauseMenu)
                    cFEng::Get()->QueuePackageSwitch("Pause_PC_Controller.fng",mCalledFromPauseMenu,0,false);
                else
                    cFEng::Get()->QueuePackageSwitch("Options_PC_Controller.fng",0,0,false);
                break;
            case OC_EATRAX:
                cFEng::Get()->QueuePackageSwitch("EA_Trax_Jukebox.fng",0,0,false);
                break;
            default:
                break;
            }
        }
        return;
    default:
        return;
    }
}

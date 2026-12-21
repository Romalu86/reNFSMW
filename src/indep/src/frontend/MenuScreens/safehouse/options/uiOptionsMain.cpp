#include "uiOptionsMain.hpp"
#include "uiOptionWidgets.hpp"
#include "../../../FEPackageData.hpp"

// PC 00545250 | PS2 __13UIOptionsMainP21ScreenConstructorData
UIOptionsMain::UIOptionsMain(ScreenConstructorData* data)
: IconScrollerMenu(data),mCalledFromPauseMenu(data->Arg!=0)
{
    if (mCalledFromPauseMenu) { Options.SetIdleColor(0xFFFFAE40u); Options.SetFadeColor(0x00FFAE40u); }
    else { Options.SetIdleColor(0xFFFFFFFFu); Options.SetFadeColor(0x00FFFFFFu); }
    Setup();
}

#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "../../../../Main/Event.h"
extern int IsMemcardEnabled;
extern const char* const gOnlineMainMenu;

// Original CPP-local declaration, identical to Generated/Events/EUnPause.cpp.


void UIOptionsMain::Setup()
{
    AddOption(::new (__FILE__,__LINE__) OMAudio(0xF37AF144u,0xE76CD783u,0));
    AddOption(::new (__FILE__,__LINE__) OMVideo(0x8A006328u,0xE8E24508u,0));
    AddOption(::new (__FILE__,__LINE__) OMGameplay(0x4DF98FB2u,0xD0CF6EE1u,0));
    AddOption(::new (__FILE__,__LINE__) OMPlayer(0xD708EFEFu,0xF760EABEu,0));
    AddOption(::new (__FILE__,__LINE__) OMController(0xA04A7B26u,0x04DC6DB5u,0));
    if (FEDatabase->IsOnlineMode()) AddOption(::new (__FILE__,__LINE__) OMOnline(0x5A5E5137u,0x7D347E05u,0));
    if (!mCalledFromPauseMenu) {
        if (!FEDatabase->IsOnlineMode()) {
            AddOption(::new (__FILE__,__LINE__) OMEATrax(0xC52CCBF6u,0xDCFB6B36u,0));
            AddOption(::new ("OMCredits", 0) OMCredits(0x51009E20u,0x0905101Fu,0));
        }
    }
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    if (!mCalledFromPauseMenu) {
        FEngSetLanguageHash(GetPackageName(),0xB71B576Du,0x4ECA678Cu);
    } else {
        FEngSetLanguageHash(GetPackageName(),0x863404B5u,0x1D7BB6C9u);
    }
    RefreshHeader();
}


void UIOptionsMain::ExitOptions(const char* target)
{
    if(FEDatabase->IsOptionsDirty() && IsMemcardEnabled)
        MemcardEnter(GetPackageName(),target,0x400B3u,0,0,0,0);
    else cFEng::Get()->QueuePackageSwitch(target,0,0,false);
}

// PC 00545310. The base receives every message before the derived handling.
void UIOptionsMain::NotificationMessage(unsigned int msg,FEObject* pobj,
                                       unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg)
    {
    case 0x911AB364u:
        FEDatabase->ClearGameMode(eFE_GAME_MODE_OPTIONS);
        StorePrevNotification(msg,pobj,param1,param2);
        if (mCalledFromPauseMenu)
            FEngSetScript(GetPackageName(),0x47FF4E7Cu,0xDE6EFF34u,true);
        else if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
            cFEng::Get()->SendPackageNotification(0x587C018Bu,GetPackageName(),0);
        return;
    case 0x0C407210u:
        if (!FEngIsScriptRunning(GetPackageName(),0x47FF4E7Cu,0xDE6EFF34u))
        {
            StorePrevNotification(msg,pobj,param1,param2);
            FEngSetScript(GetPackageName(),0x47FF4E7Cu,0xDE6EFF34u,true);
        }
        return;
    case 0xB5AF2461u:
        FEDatabase->ClearGameMode(eFE_GAME_MODE_OPTIONS);
        StorePrevNotification(msg,pobj,param1,param2);
        FEngApplyScript(GetPackageName(),0x47FF4E7Cu,0xDE6EFF34u,true);
        return;
    case 0xE1FDE1D1u:
        if (PrevButtonMessage==0xB5AF2461u)
            new EUnPause();
        else if (PrevButtonMessage==0x911AB364u)
        {
            if (mCalledFromPauseMenu)
                cFEng::Get()->QueuePackageSwitch("Pause_Main.fng",0,0,false);
            else if (!FEDatabase->IsLANMode() && !FEDatabase->IsOnlineMode())
                ExitOptions("MainMenu.fng");
            else
                ExitOptions(gOnlineMainMenu);
        }
        else if (PrevButtonMessage==0x0C407210u)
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
                FEDatabase->SetGameMode(static_cast<eFEGameModes>(0x800));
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

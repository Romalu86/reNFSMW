#include "../../../Identifiers/InterfaceValues.hpp"
#include "../../../Identifiers/Menus.hpp"
#include "uiMain.hpp"
#include "../../FEPackageData.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../FEManager.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../Memcard/uiMemcardInterface.hpp"
extern int IsMemcardEnabled;
int FEngMapJoyParamToJoyport(int feng_param);
class MainCareer : public IconOption
{ public: MainCareer(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~MainCareer() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class Challenge : public IconOption
{ public: Challenge(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~Challenge() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class MainQuickRace : public IconOption
{ public: MainQuickRace(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~MainQuickRace() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class MainOnline : public IconOption
{ public: MainOnline(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~MainOnline() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class MainCustomize : public IconOption
{ public: MainCustomize(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~MainCustomize() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class MainProfileManager : public IconOption
{ public: MainProfileManager(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~MainProfileManager() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class MainOptions : public IconOption
{ public: MainOptions(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~MainOptions() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
MainCareer::MainCareer(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{  }
Challenge::Challenge(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

MainQuickRace::MainQuickRace(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{  }

MainOnline::MainOnline(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{  }

MainCustomize::MainCustomize(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{  }

MainProfileManager::MainProfileManager(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{  }

MainOptions::MainOptions(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{  }

MainCareer::~MainCareer()
{

}

Challenge::~Challenge()
{

}

MainQuickRace::~MainQuickRace()
{

}

MainOnline::~MainOnline()
{

}

MainCustomize::~MainCustomize()
{

}

MainProfileManager::~MainProfileManager()
{

}

MainOptions::~MainOptions()
{

}

void MainQuickRace::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->SetGameMode(eFE_GAME_MODE_QUICK_RACE);
}

void MainCustomize::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->SetGameMode(eFE_GAME_MODE_CUSTOMIZE);
}

void MainProfileManager::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->SetGameMode(eFE_GAME_MODE_PROFILE_MANAGER);
}

void MainOptions::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) FEDatabase->SetGameMode(eFE_GAME_MODE_OPTIONS);
}

void MainCareer::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) {
        if (IsMemcardEnabled) FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER_MANAGER);
        else FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER);
    }
}

void Challenge::React(const char* pkg_name, unsigned int data, FEObject* obj, unsigned int param1 , unsigned int param2 )
{
    if (data!=FE_KEY_BUTTON_PRESSED) return;
    if (FEDatabase->bProfileLoaded || !IsMemcardEnabled)
    {
        FEDatabase->SetGameMode(eFE_GAME_MODE_CHALLENGE); SetReactImmediately(false);
        cFEng::Get()->SendPackageNotification(FE_KEY_BUTTON_PRESSED,pkg_name,obj);
    }
    else MemcardEnter("MainMenu.fng","ChallengeSeries.fng",FE_CARD_OPERATION_CREATE_CHALLENGE_PROFILE,0,0,0,0);
}

void MainOnline::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1, unsigned int param2 )
{
    if (data!=FE_KEY_BUTTON_PRESSED) return;
    FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(FEngMapJoyParamToJoyport(param1)));
    FEManager::Get()->AllowControllerError(true); FEDatabase->SetGameMode(eFE_GAME_MODE_ONLINE);
}


#include "../../../../bware/inc/bware.hpp"
#include "../../../online/NetworkCore.hpp"
#include "online/uiOnlineLogin.hpp"
#include "../../MemoryCard/MemoryCard.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "FEPkg_GarageMain.hpp"
void AllocOnlineMemoryPool();
void FreeOnlineMemoryPool();
int GetMikeMannBuild();
enum eLanguages;
eLanguages GetCurrentLanguage();
unsigned int pcOnlineErrorDialogHandle;
unsigned int pcOnlineErrorStringHash;
unsigned char pcOnlineErrorPauseRequestSent, pcOnlineErrorDialogVisible;
extern bool UnlockAllThings;


class PcMainLanOption : public IconOption
{
public:
    PcMainLanOption(unsigned int texture,unsigned int name,unsigned int description);

    void React(const char* package,unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
};
PcMainLanOption::PcMainLanOption(unsigned int texture,unsigned int name,unsigned int description)
    : IconOption(texture,name,description) {}
void PcMainLanOption::React(const char* package ,unsigned int message,FEObject* object ,unsigned int param1,unsigned int param2 )
{
    if (message==FE_KEY_BUTTON_PRESSED) {
        FEDatabase->SetGameMode(eFE_GAME_MODE_LAN);
        AllocOnlineMemoryPool();
        const int port=FEngMapJoyParamToJoyport(param1);
        FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(port));
    }
}

UIMain::UIMain(ScreenConstructorData* sd) : IconScrollerMenu(sd),m_bStatsShowing(false)
{
    NetworkCore::Instance().Destroy();
    FreeOnlineMemoryPool();
    OnlineLoginScreenManager::CommitSuicide();
    FEManager* frontendManager=FEManager::Get();
    pcOnlineErrorDialogHandle=0;
    pcOnlineErrorPauseRequestSent=0;
    pcOnlineErrorStringHash=0;
    pcOnlineErrorDialogVisible=0;
    frontendManager->AllowControllerError(false);
    Setup();
}

void UIMain::Setup()
{
    FEDatabase->ResetGameMode();
    FEDatabase->SetPlayersJoystickPort(0,-1);
    if (GetMikeMannBuild()) {
        AddOption(::new (__FILE__,__LINE__) Challenge(FE_KEY_CHALLENGE_SERIES_ICON,FE_TEXT_CHALLENGE_SERIES,0));
        AddOption(::new (__FILE__,__LINE__) MainQuickRace(FE_TEXTURE_MAIN_ICON_QUICK_RACE,FE_KEY_MAIN_QUICK_RACE,0));
        AddOption(::new (__FILE__,__LINE__) MainCustomize(FE_TEXTURE_MAIN_ICON_CUSTOMIZE_CAR,FE_KEY_MAIN_CUSTOMIZE,0));
        AddOption(::new (__FILE__,__LINE__) MainOptions(FE_TEXTURE_MAIN_ICON_OPTIONS,FE_KEY_MAIN_OPTIONS,0));
        UnlockAllThings=true;
    } else {
        AddOption(::new (__FILE__,__LINE__) MainCareer(FE_TEXTURE_MAIN_ICON_CAREER,FE_KEY_MAIN_CAREER,0));
        AddOption(::new (__FILE__,__LINE__) Challenge(FE_KEY_CHALLENGE_SERIES_ICON,FE_TEXT_CHALLENGE_SERIES,0));
        AddOption(::new (__FILE__,__LINE__) MainQuickRace(FE_TEXTURE_MAIN_ICON_QUICK_RACE,FE_KEY_MAIN_QUICK_RACE,0));
        AddOption(::new (__FILE__,__LINE__) MainCustomize(FE_TEXTURE_MAIN_ICON_CUSTOMIZE_CAR,FE_KEY_MAIN_CUSTOMIZE,0));
        AddOption(::new (__FILE__,__LINE__) PcMainLanOption(FE_TEXTURE_MAIN_ICON_LAN,FE_KEY_MAIN_LAN,0));
        AddOption(::new (__FILE__,__LINE__) MainOnline(FE_TEXTURE_MAIN_ICON_GO_ONLINE,FE_KEY_MAIN_ONLINE,0));
        if (IsMemcardEnabled)
            AddOption(::new (__FILE__,__LINE__) MainProfileManager(FE_KEY_PROFILE_MANAGER_ICON,FE_TEXT_ALIAS_MANAGER,0));
        AddOption(::new ("MainOptions", 0) MainOptions(FE_TEXTURE_MAIN_ICON_OPTIONS,FE_KEY_MAIN_OPTIONS,0));
    }
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_GROUP,FE_KEY_MAIN_MENU);
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    RefreshHeader();
    PcRefreshStats();
}

void UIMain::PcRefreshStats()
{
    if (FEDatabase->bProfileLoaded) {
        const GameCompletionStats stats=FEDatabase->GetGameCompletionStats();
        const char* percent="%";
        const int language=static_cast<int>(GetCurrentLanguage());
        if (language==7 || language==13 || language==1 || language==2 || language==6) percent=" %";
        FEPrintf(GetPackageName(),FEHashUpper("GAME_COMPLETED_DATA"),"%d%s",static_cast<int>(stats.m_nOverall),percent);
        FEPrintf(GetPackageName(),FEHashUpper("CAREER_COMPLETED_DATA"),"%d%s",static_cast<int>(stats.m_nCareer),percent);
        FEngSetInvisible(GetPackageName(),FEHashUpper("RAP_SHEET_ITEMS_DATA_1"));
        FEPrintf(GetPackageName(),FEHashUpper("RAP_SHEET_ITEMS_DATA_2"),"%d%s",static_cast<int>(stats.m_nRapSheetRankings),percent);
        FEPrintf(GetPackageName(),FEHashUpper("CHALLENGE_SERIES_DATA_1"),"%d/%d",static_cast<int>(stats.m_nCompletedChallengeRaces),static_cast<int>(stats.m_nTotalChallengeRaces));
        FEPrintf(GetPackageName(),FEHashUpper("CHALLENGE_SERIES_DATA_2"),"%d%s",static_cast<int>(stats.m_nChallenge),percent);
        FEPrintf(GetPackageName(),FE_REP_SHEET_BOUNTY_VALUE,"%s",FEDatabase->CurrentUserProfiles[0]->GetProfileName());
        FEngSetVisible(GetPackageName(),FEHashUpper("NAME_GROUP"));
        FEngSetVisible(GetPackageName(),FEHashUpper("GAME STATS GROUP"));
    } else {
        FEngSetInvisible(GetPackageName(),FEHashUpper("NAME_GROUP"));
        FEngSetInvisible(GetPackageName(),FEHashUpper("GAME STATS GROUP"));
    }
}

void UIMain::NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg) {
    case FE_MSG_PAD_BUTTON5:
        if (FEDatabase->bProfileLoaded) {
            cFEng::Get()->SendPackageNotification(FEHashUpper(m_bStatsShowing?"GAMESTATS_LEAVE":"GAMESTATS_APPEAR"),GetPackageName(),0);
            m_bStatsShowing=!m_bStatsShowing;
        }
        return;
    case dialog_message_no: cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false); return;
    case FE_MSG_UPDATE_GARAGE_CAMERA: GarageMainScreen::GetInstance()->UpdateCurrentCameraView(false); return;
    case FE_MSG_MEMORY_CARD_LIST_REFRESH: AllocOnlineMemoryPool(); OnlineLoginScreenManager::EnterFront(GetPackageName()); return;
    case dialog_message_yes: MemoryCard::GetInstance()->SetAutoSaveEnabled(false); return;
    case FE_KEY_EXIT_COMPLETE:
        if (PrevButtonMessage==FE_KEY_BUTTON_PRESSED) {
            if (FEDatabase->IsCareerMode() || FEDatabase->IsCareerManagerMode() || FEDatabase->IsQuickRaceMode() || FEDatabase->IsOptionsMode())
                cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);
            else if (FEDatabase->IsProfileManagerMode()) cFEng::Get()->QueuePackageSwitch("MC_ProfileManager.fng",0,0,false);
            else if (FEDatabase->IsChallengeMode()) cFEng::Get()->QueuePackageSwitch("ChallengeSeries.fng",0,0,false);
            else if (FEDatabase->IsLANMode()) cFEng::Get()->QueuePackageSwitch("UI_PC_LAN_ServerSelect.fng",0,0,false);
            else if (FEDatabase->IsOnlineMode()) cFEng::Get()->SendGameNotification(dialog_message_yes,GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
            else if (FEDatabase->IsCustomizeMode()) cFEng::Get()->QueuePackageSwitch("MyCarsManager.fng",0,0,false);
        }
        return;
    default: return;
    }
}

#include "../../../world/OnlineManager.hpp"
#include "../../../misc/GameFlow.hpp"
#include "../../../Main/Event.h"
#include "../../../online/LobbyLogin.hpp"
#include "../../../online/WebOffer.hpp"
#include "../../FEPackageManager.hpp"
#include <cstdarg>
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;
class feDialogScreen;
class DialogInterface {
private:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
public:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowDialog(feDialogConfig* conf);
    static void DismissDialog(int handle); static feDialogScreen* FindDialogBox(int handle);
    static bool SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8);
    static void SetBlurbIsUTF8(); static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};



class FadeScreen : public MenuScreen
{
public:
    FadeScreen(ScreenConstructorData* sd);~FadeScreen() ;
    void NotificationMessage(unsigned int Message,FEObject* obj,unsigned int param1,unsigned int param2) ;
    static bool IsFadeScreenOn();
};
extern MenuScreen* currentOnlineMenu_;
extern unsigned char pcOnlineErrorPending;
extern const char* gOL_EA_TERMS;



static unsigned int GetOnlineConnectionErrorHash()
{
    const int status=NetworkCore::Instance().GetConnectionStatusPC();
    if (status==3)
        return FE_TEXT_XBOX_LIVE_CONCURRENT_LOGIN;
    if (status==1 || !NetworkCore::Instance().IsOnline())
        return FEDatabase->IsLANMode()?FE_TEXT_LAN_SERVER_DISCONNECTED:FE_TEXT_ISP_LOST_CHECK_ADAPTER;
    if (!TheOnlineManager.IsOnlineRace() && !TheGameFlowManager.IsInGame())
        return FEDatabase->IsLANMode()?FE_TEXT_LAN_SERVER_DISCONNECTED:FE_TEXT_EA_CONNECTION_LOST_CHECK_CABLE;
    if (TheOnlineManager.GetState()!=OLS_DISCONNECTED)
    {
        if (FEDatabase->IsLANMode())
            return TheOnlineManager.IsServer()?FE_TEXT_PEER_CONNECTION_LOST:FE_TEXT_HOST_DISCONNECTED;
        return TheOnlineManager.IsServer()?FE_TEXT_PEER_CONNECTION_LOST:FE_TEXT_RACE_HOST_UNAVAILABLE;
    }
    return TheOnlineManager.IsServer()?FE_TEXT_RACE_TOO_FEW_PLAYERS:FE_TEXT_RACE_SERVER_DISCONNECTED;
}




bool ShowOnlineConnectionError(unsigned int messageHash)
{
    if (LobbyLogin::Instance().IsStarted()==true || pcOnlineErrorDialogHandle!=0 ||
        pcOnlineErrorDialogVisible==1)
        return true;
    FEDatabase->GetOnlineSettings()->SelectedConnectingScreen=0;
    cFEng* engine=cFEng::Get();
    if (engine->IsPackagePushed("ControllerUnplugged.fng") ||
        TheGameFlowManager.GetState()==GAMEFLOW_STATE_LOADING_REGION || TheGameFlowManager.GetState()==GAMEFLOW_STATE_LOADING_TRACK ||
        TheGameFlowManager.GetState()==GAMEFLOW_STATE_LOADING_FRONTEND || FadeScreen::IsFadeScreenOn() ||
        engine->IsPackagePushed("Loading.fng") || engine->IsPackagePushed("WS_Loading.fng"))
    {
        pcOnlineErrorPending=1;
        return false;
    }
    if (TheGameFlowManager.IsInGame() && !engine->IsPackagePushed("Pause_Main.fng") &&
        !engine->IsPackagePushed("PostRace_Results.fng"))
    {
        pcOnlineErrorPending=1;
        if (!pcOnlineErrorPauseRequestSent && FEManager::IsOkayToRequestPauseSimulation(0,true,false)==true)
        {
            new EPause(0,0,0);
            pcOnlineErrorPauseRequestSent=1;
        }
        return false;
    }
    if (!currentOnlineMenu_)
    {
        pcOnlineErrorPending=1;
        return false;
    }
    MenuScreen* webOffer=FEPackageManager::Get()->FindScreen(gOL_EA_TERMS);
    if (webOffer)
        reinterpret_cast<CWebOffer*>(reinterpret_cast<unsigned char*>(webOffer)+WEB_OFFER_START_OFFER_OFFSET)->Shutdown();
    unsigned int text=pcOnlineErrorStringHash;
    if (!text)
    {
        text=messageHash?messageHash:GetOnlineConnectionErrorHash();
        pcOnlineErrorStringHash=text;
    }
    pcOnlineErrorPending=0;
    pcOnlineErrorDialogVisible=1;
    if (TheGameFlowManager.IsInGame())
        pcOnlineErrorDialogHandle=static_cast<unsigned int>(DialogInterface::ShowOneButton(
            currentOnlineMenu_->GetPackageName(),"InGameDialog.fng",dialog_alert,
            text_hash_ok,FE_MSG_RACE_RESULTS_UNBLOCKED,FE_MSG_RACE_RESULTS_UNBLOCKED,text));
    else
        pcOnlineErrorDialogHandle=static_cast<unsigned int>(DialogInterface::ShowOneButton(
            currentOnlineMenu_->GetPackageName(),"",static_cast<eDialogTitle>(4),
            text_hash_ok,FE_MSG_FEMSG_EXIT_ONLINE_MODE,FE_MSG_FEMSG_EXIT_ONLINE_MODE,text));
    return true;
}

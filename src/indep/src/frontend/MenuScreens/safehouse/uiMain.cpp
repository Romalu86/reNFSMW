#include "uiMain.hpp"
#include "../../FEPackageData.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../FEManager.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../Memcard/uiMemcardInterface.hpp"
extern int IsMemcardEnabled;
int FEngMapJoyParamToJoyport(int);
class MainCareer : public IconOption
{ public: MainCareer(unsigned int,unsigned int,unsigned int); ~MainCareer() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class Challenge : public IconOption
{ public: Challenge(unsigned int,unsigned int,unsigned int); ~Challenge() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class MainQuickRace : public IconOption
{ public: MainQuickRace(unsigned int,unsigned int,unsigned int); ~MainQuickRace() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class MainOnline : public IconOption
{ public: MainOnline(unsigned int,unsigned int,unsigned int); ~MainOnline() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class MainCustomize : public IconOption
{ public: MainCustomize(unsigned int,unsigned int,unsigned int); ~MainCustomize() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class MainProfileManager : public IconOption
{ public: MainProfileManager(unsigned int,unsigned int,unsigned int); ~MainProfileManager() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class MainOptions : public IconOption
{ public: MainOptions(unsigned int,unsigned int,unsigned int); ~MainOptions() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };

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
    if (data==0x0C407210u) FEDatabase->SetGameMode(eFE_GAME_MODE_QUICK_RACE);
}

void MainCustomize::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) FEDatabase->SetGameMode(eFE_GAME_MODE_CUSTOMIZE);
}

void MainProfileManager::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) FEDatabase->SetGameMode(eFE_GAME_MODE_PROFILE_MANAGER);
}

void MainOptions::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) FEDatabase->SetGameMode(eFE_GAME_MODE_OPTIONS);
}

void MainCareer::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) {
        if (IsMemcardEnabled) FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER_MANAGER);
        else FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER);
    }
}

void Challenge::React(const char* pkg_name, unsigned int data, FEObject* obj, unsigned int param1 , unsigned int param2 )
{
    if (data!=0x0C407210u) return;
    if (FEDatabase->bProfileLoaded || !IsMemcardEnabled)
    {
        FEDatabase->SetGameMode(eFE_GAME_MODE_CHALLENGE); SetReactImmediately(false);
        cFEng::Get()->SendPackageNotification(0x0C407210u,pkg_name,obj);
    }
    else MemcardEnter("MainMenu.fng","ChallengeSeries.fng",0x10063u,0,0,0,0);
}

void MainOnline::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1, unsigned int param2 )
{
    if (data!=0x0C407210u) return;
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
unsigned int pcRaceResultsBlockState;
unsigned int pcMainMenuOnlineState;
unsigned char pcMainMenuOnlineFlagA, pcMainMenuOnlineFlagB;
extern bool UnlockAllThings;

// PC-only menu item: complete IconOption geometry; the implicit destructor adds0.
class PcMainLanOption : public IconOption
{
public:
    PcMainLanOption(unsigned int texture,unsigned int name,unsigned int description);
    
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
PcMainLanOption::PcMainLanOption(unsigned int texture,unsigned int name,unsigned int description)
    : IconOption(texture,name,description) {}
void PcMainLanOption::React(const char* package ,unsigned int message,FEObject* object ,unsigned int param1,unsigned int param2 )
{
    if (message==0x0C407210u) {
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
    FEManager* manager=FEManager::Get();
    pcRaceResultsBlockState=0;
    pcMainMenuOnlineFlagA=0;
    pcMainMenuOnlineState=0;
    pcMainMenuOnlineFlagB=0;
    manager->AllowControllerError(false);
    Setup();
}

void UIMain::Setup()
{
    FEDatabase->ResetGameMode();
    FEDatabase->SetPlayersJoystickPort(0,-1);
    if (GetMikeMannBuild()) {
        AddOption(::new (__FILE__,__LINE__) Challenge(0x9A962438u,0xCC8CB746u,0));
        AddOption(::new (__FILE__,__LINE__) MainQuickRace(0x4E6FBB02u,0x54020A7Au,0));
        AddOption(::new (__FILE__,__LINE__) MainCustomize(0xB0C46023u,0x1AFD5BE6u,0));
        AddOption(::new (__FILE__,__LINE__) MainOptions(0x3058FE37u,0x19A8C0AFu,0));
        UnlockAllThings=true;
    } else {
        AddOption(::new (__FILE__,__LINE__) MainCareer(0x03704F3Du,0x5815A2B5u,0));
        AddOption(::new (__FILE__,__LINE__) Challenge(0x9A962438u,0xCC8CB746u,0));
        AddOption(::new (__FILE__,__LINE__) MainQuickRace(0x4E6FBB02u,0x54020A7Au,0));
        AddOption(::new (__FILE__,__LINE__) MainCustomize(0xB0C46023u,0x1AFD5BE6u,0));
        AddOption(::new (__FILE__,__LINE__) PcMainLanOption(0xD13A2E66u,0xD6DB74DEu,0));
        AddOption(::new (__FILE__,__LINE__) MainOnline(0x771849A5u,0x74FB90A8u,0));
        if (IsMemcardEnabled)
            AddOption(::new (__FILE__,__LINE__) MainProfileManager(0x6B303856u,0xBCB18F38u,0));
        AddOption(::new ("MainOptions", 0) MainOptions(0x3058FE37u,0x19A8C0AFu,0));
    }
    FEngSetLanguageHash(GetPackageName(),0xB71B576Du,0xB24AAE58u);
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
        FEPrintf(GetPackageName(),0xB514E2D8u,"%s",FEDatabase->CurrentUserProfiles[0]->GetProfileName());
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
    case 0xC519BFC4u:
        if (FEDatabase->bProfileLoaded) {
            cFEng::Get()->SendPackageNotification(FEHashUpper(m_bStatsShowing?"GAMESTATS_LEAVE":"GAMESTATS_APPEAR"),GetPackageName(),0);
            m_bStatsShowing=!m_bStatsShowing;
        }
        return;
    case 0x34DC1BCFu: cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false); return;
    case 0x1265ECE9u: GarageMainScreen::GetInstance()->UpdateCurrentCameraView(false); return;
    case 0xC6C6B68Fu: AllocOnlineMemoryPool(); OnlineLoginScreenManager::EnterFront(GetPackageName()); return;
    case 0xD05FC3A3u: MemoryCard::GetInstance()->SetAutoSaveEnabled(false); return;
    case 0xE1FDE1D1u:
        if (PrevButtonMessage==0x0C407210u) {
            if (FEDatabase->IsCareerMode() || FEDatabase->IsCareerManagerMode() || FEDatabase->IsQuickRaceMode() || FEDatabase->IsOptionsMode())
                cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);
            else if (FEDatabase->IsProfileManagerMode()) cFEng::Get()->QueuePackageSwitch("MC_ProfileManager.fng",0,0,false);
            else if (FEDatabase->IsChallengeMode()) cFEng::Get()->QueuePackageSwitch("ChallengeSeries.fng",0,0,false);
            else if (FEDatabase->IsLANMode()) cFEng::Get()->QueuePackageSwitch("UI_PC_LAN_ServerSelect.fng",0,0,false);
            else if (FEDatabase->IsOnlineMode()) cFEng::Get()->SendGameNotification(0xD05FC3A3u,GetPackageName(),0xFFu);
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


// Same complete class declaration as the existing FeFadeScreen.cpp owner.
class FadeScreen : public MenuScreen
{
public:
    FadeScreen(ScreenConstructorData*);~FadeScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static bool IsFadeScreenOn();
};
extern MenuScreen* currentOnlineMenu_;
extern unsigned char pcRaceResultsBlockFlag;
extern const char* gOL_EA_TERMS;

// Complete PC00512520..00512608. Every return is a language hash, not a
// pointer. Original spelling of this PC-only helper remains unconfirmed.
static unsigned int GetOnlineConnectionErrorHash()
{
    const int status=NetworkCore::Instance().GetConnectionStatusPC();
    if (status==3)
        return 0x64953698u;
    if (status==1 || !NetworkCore::Instance().IsOnline())
        return FEDatabase->IsLANMode()?0xA2717C2Au:0xEF6E7CDBu;
    if (!TheOnlineManager.IsOnlineRace() && !TheGameFlowManager.IsInGame())
        return FEDatabase->IsLANMode()?0xA2717C2Au:0x2177C024u;
    if (TheOnlineManager.GetState()!=OLS_DISCONNECTED)
    {
        if (FEDatabase->IsLANMode())
            return TheOnlineManager.IsServer()?0x17AAEF8Bu:0xEF7CEE30u;
        return TheOnlineManager.IsServer()?0x17AAEF8Bu:0x1754F68Au;
    }
    return TheOnlineManager.IsServer()?0xDE126E0Bu:0xF68289C6u;
}

// Complete PC00549460..00549697, including deferred pause and the existing
// single dialog/state cells. This is a separate native operation from the
// original ExitOnlineMode and is not named by analogy with that function.
bool ShowOnlineConnectionError(unsigned int messageHash)
{
    if (LobbyLogin::Instance().IsStarted()==true || pcRaceResultsBlockState!=0 ||
        pcMainMenuOnlineFlagB==1)
        return true;
    FEDatabase->GetOnlineSettings()->SelectedConnectingScreen=0;
    cFEng* engine=cFEng::Get();
    const GameFlowState state=TheGameFlowManager.GetState();
    if (engine->IsPackagePushed("ControllerUnplugged.fng") ||
        state==GAMEFLOW_STATE_LOADING_REGION || state==GAMEFLOW_STATE_LOADING_TRACK ||
        state==GAMEFLOW_STATE_LOADING_FRONTEND || FadeScreen::IsFadeScreenOn() ||
        engine->IsPackagePushed("Loading.fng") || engine->IsPackagePushed("WS_Loading.fng"))
    {
        pcRaceResultsBlockFlag=1;
        return false;
    }
    if (TheGameFlowManager.IsInGame() && !engine->IsPackagePushed("Pause_Main.fng") &&
        !engine->IsPackagePushed("PostRace_Results.fng"))
    {
        pcRaceResultsBlockFlag=1;
        if (!pcMainMenuOnlineFlagA && FEManager::IsOkayToRequestPauseSimulation(0,true,false))
        {
            new EPause(0,0,0);
            pcMainMenuOnlineFlagA=1;
        }
        return false;
    }
    if (!currentOnlineMenu_)
    {
        pcRaceResultsBlockFlag=1;
        return false;
    }
    MenuScreen* webOffer=FEPackageManager::Get()->FindScreen(gOL_EA_TERMS);
    if (webOffer)
        reinterpret_cast<CWebOffer*>(reinterpret_cast<unsigned char*>(webOffer)+0x2C)->Shutdown();
    unsigned int text=pcMainMenuOnlineState;
    if (!text)
    {
        text=messageHash?messageHash:GetOnlineConnectionErrorHash();
        pcMainMenuOnlineState=text;
    }
    pcRaceResultsBlockFlag=0;
    pcMainMenuOnlineFlagB=1;
    if (TheGameFlowManager.IsInGame())
        pcRaceResultsBlockState=static_cast<unsigned int>(DialogInterface::ShowOneButton(
            currentOnlineMenu_->GetPackageName(),"InGameDialog.fng",dialog_alert,
            0x417B2601u,0x12B277AAu,0x12B277AAu,text));
    else
        pcRaceResultsBlockState=static_cast<unsigned int>(DialogInterface::ShowOneButton(
            currentOnlineMenu_->GetPackageName(),"",static_cast<eDialogTitle>(4),
            0x417B2601u,0xA94D69F2u,0xA94D69F2u,text));
    return true;
}

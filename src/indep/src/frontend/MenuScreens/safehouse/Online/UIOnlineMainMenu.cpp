#include "../../../../Identifiers/Menus.hpp"
#include "OnlineMenuScreens.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../FEManager.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../FEPackageManager.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../online/LobbyCore.hpp"
#include "../../../../online/WebOfferUG2.hpp"
#include <cstdarg>

#pragma bss_seg(".bss$205")
bool EnterRankingsMenu;
#pragma bss_seg(MW_ZERO_SECTION)
extern const char* const gOnlineMainMenu;
void ExitOnlineMode(const char* currentPackageName);
extern "C" const char* TagFieldFind(const char* record,const char* name);
extern "C" int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);

enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
class DialogInterface
{
public:
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,
        unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};

class MMOnlineNews : public IconOption
{
public:
    MMOnlineNews(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineNews()  {}
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class MMOnlineTOS : public IconOption
{
public:
    MMOnlineTOS(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineTOS()  {}
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class MMOnlineQuickRace : public IconOption
{
public:
    MMOnlineQuickRace(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineQuickRace()  {}
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class MMOnlineOptiMatch : public IconOption
{
public:
    MMOnlineOptiMatch(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineOptiMatch()  {}
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class MMOnlineCreateGame : public IconOption
{
public:
    MMOnlineCreateGame(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineCreateGame()  {}
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class MMOnlineSelectCar : public IconOption
{
public:
    MMOnlineSelectCar(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineSelectCar()  {}
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class MMOnlineRankingSubMenu : public IconOption
{
public:
    MMOnlineRankingSubMenu(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineRankingSubMenu()  {}
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};

void MMOnlineNews::React(const char* pkg_name,unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    FEngFindScreen(gOnlineMainMenu);
    if(message!=FE_KEY_BUTTON_PRESSED) return;
    const char* config=LobbyCore::Instance().GetServerConfig();
    char url[256];url[0]=0;
    if(config) TagFieldGetString(TagFieldFind(config,"NEWS_URL"),url,255,"");
    CUIWebOfferStart::MakeURLScript(url,FE_TEXT_DOWNLOADING_NEWS,0,FE_TEXT_FAILED_DOWNLOAD_NEWS,text_hash_ok_INT);
    CUIWebOfferStart::SetNextPackages(gOnlineMainMenu,gOnlineMainMenu);
    cFEng::Get()->QueuePackageSwitch("UI_OL_WebOffer2.fng",0,0,false);
}
void MMOnlineTOS::React(const char* pkg_name,unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    FEngFindScreen(gOnlineMainMenu);
    if(message!=FE_KEY_BUTTON_PRESSED) return;
    const char* config=LobbyCore::Instance().GetServerConfig();
    char url[256];url[0]=0;
    if(config) TagFieldGetString(TagFieldFind(config,"TOSA_URL"),url,255,"");
    CUIWebOfferStart::MakeURLScript(url,FE_KEY_TEXT_DOWNLOADING_TERMS_CONDITIONS,0,FE_KEY_TEXT_TERMS_DOWNLOAD_FAILED,text_hash_ok_INT);
    CUIWebOfferStart::SetNextPackages(gOnlineMainMenu,gOnlineMainMenu);
    cFEng::Get()->QueuePackageSwitch("UI_OL_WebOffer2.fng",0,0,false);
}
void MMOnlineQuickRace::React(const char* pkg_name,unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if(message==FE_KEY_BUTTON_PRESSED) cFEng::Get()->QueuePackageSwitch("OL_Quickrace_Main.fng",0,0,false);
}
void MMOnlineOptiMatch::React(const char* pkg_name,unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if(message==FE_KEY_BUTTON_PRESSED) cFEng::Get()->QueuePackageSwitch("UI_OLX_OptiMatch_Filters.fng",0,0,false);
}
void MMOnlineCreateGame::React(const char* pkg_name,unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if(message==FE_KEY_BUTTON_PRESSED)
    {
        FEDatabase->GetOnlineSettings()->GameDetails=eHOSTING;
        FEDatabase->SetGameMode(eFE_GAME_MODE_MODE_SELECT);
        cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng",0,0,false);
    }
}
void MMOnlineSelectCar::React(const char* pkg_name,unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if(message==FE_KEY_BUTTON_PRESSED) cFEng::Get()->QueuePackageSwitch("Car_Select.fng",0,0,false);
}
void MMOnlineRankingSubMenu::React(const char* pkg_name,unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if(message==FE_KEY_BUTTON_PRESSED)
    {
        EnterRankingsMenu=true;
        cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng",0,0,false);
    }
}

UIOnlineMainMenu::UIOnlineMainMenu(ScreenConstructorData* data)
    : IconScrollerMenu(data),m_exitingOnline(false),m_dialogHandle(0)
{
    FEManager::mInstance->AllowControllerError(true);
    FEPrintf(GetPackageName(),FE_KEY_ICON_TITLE," ");
    if (FEDatabase->IsLANMode()) FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_GROUP,FE_TEXT_LAN_MAIN_MENU);
    else FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_GROUP,FE_TEXT_ONLINE_MAIN_MENU);
    Setup();
}
void UIOnlineMainMenu::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if(!m_dialogHandle && !FEngPackageIsPushed(cFEng::Get(), "OL_EAMessenger.fng"))
        IconScrollerMenu::NotificationMessage(message,object,param1,param2);
    switch(message)
    {
    case dialog_message_no:
        m_dialogHandle=0;
    case FE_GAME_ROOM_ENABLE_INPUT:
        Options.SetReactToInput(true);
        break;
    case FE_LOGIN_PREVIOUS_SCREEN:
        if(FEDatabase->IsLANMode()) cFEng::Get()->SendPackageNotification(dialog_message_yes,GetPackageName(),0);
        break;
    case FE_KEY_PAD_BACK:
        {
            if (FEDatabase->IsLANMode()) {
                if (FEDatabase->GetOnlineSettings()->IsUserHostingLANServer)
                    m_dialogHandle=DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
                    FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,dialog_message_yes,dialog_message_no,dialog_message_no,first_dialog_button1,FE_TEXT_CONFIRM_STOP_LAN_SERVER);
                else
                    m_dialogHandle=DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
                    FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,dialog_message_yes,dialog_message_no,dialog_message_no,first_dialog_button1,FE_TEXT_CONFIRM_EXIT_LAN);
            } else {
                m_dialogHandle=DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
                    FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,dialog_message_yes,dialog_message_no,dialog_message_no,first_dialog_button2,FE_TEXT_CONFIRM_EXIT_WITH_UNREAD_MESSAGES);
            }
            DialogInterface::SetDismissedByAnotherDialogMsg(dialog_message_no);
        }
        break;
    case FE_KEY_INPUT_NOTIFICATION: return;
    case dialog_message_yes:
        m_dialogHandle=0;
        ExitOnlineMode(GetPackageName());
        m_exitingOnline=true;
        break;
    default:break;
    }
}
void UIOnlineMainMenu::Setup()
{
    AddOption(::new ("MMOnlineQuickRace",0) MMOnlineQuickRace(FE_TEXTURE_ONLINE_ICON_QUICK_JOIN,FE_KEY_MAIN_QUICK_RACE,0));
    AddOption(::new ("MMOnlineOptiMatch",0) MMOnlineOptiMatch(FE_TEXTURE_ONLINE_ICON_OPTIMATCH,FE_TEXT_SESSION_MATCH,0));
    AddOption(::new ("MMOnlineCreateGame",0) MMOnlineCreateGame(FE_TEXTURE_ONLINE_ICON_CREATE_NEW,FE_TEXT_CREATE_GAME,0));
    AddOption(::new ("MMOnlineSelectCar",0) MMOnlineSelectCar(FE_TEXTURE_ONLINE_ICON_CAR_SELECT,FE_TEXT_SELECT_CAR,0));
    if(!FEDatabase->IsLANMode())
        AddOption(::new ("MMOnlineRankingSubMenu",0) MMOnlineRankingSubMenu(FE_TEXTURE_ONLINE_ICON_RANKINGS,FE_TEXT_RANKINGS,0));
    if(!FEDatabase->IsLANMode())
    {
        AddOption(::new ("MMOnlineNews",0) MMOnlineNews(FE_TEXTURE_ONLINE_ICON_NEWS,FE_TEXT_NEWS,0));
        AddOption(::new ("MMOnlineTOS",0) MMOnlineTOS(FE_TEXTURE_ONLINE_ICON_TERMS,FE_TEXT_EA_ONLINE_TERMS_CONDITIONS,0));
    }
    const int previous=FEDatabase->GetOnlineSettings()->defaultOnlineMode_;
    if(previous!=1) {
        int initial=0;
        if(previous==0) initial=5;
        SetInitialOption(initial);
    } else SetInitialOption(FEngGetLastButton(GetPackageName()));
    FEDatabase->GetOnlineSettings()->defaultOnlineMode_=1;
    RefreshHeader();
    if(Options.GetCurrentIndex()==1)
        FEngApplyScript(GetPackageName(),FE_GAME_ROOM_MATCH_SECONDARY,FE_KEY_STATIC,true);
}

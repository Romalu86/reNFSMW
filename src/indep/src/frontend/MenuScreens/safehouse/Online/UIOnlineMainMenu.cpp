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
void ExitOnlineMode(const char*);
extern "C" const char* TagFieldFind(const char*,const char*);
extern "C" int TagFieldGetString(const char*,char*,int,const char*);

enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
class DialogInterface
{
public:
    static int ShowTwoButtons(const char*,const char*,eDialogTitle,unsigned int,unsigned int,
        unsigned int,unsigned int,unsigned int,eDialogFirstButtons,unsigned int,...);
    static void SetDismissedByAnotherDialogMsg(unsigned int);
};

class MMOnlineNews : public IconOption
{
public:
    MMOnlineNews(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineNews()  {}
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class MMOnlineTOS : public IconOption
{
public:
    MMOnlineTOS(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineTOS()  {}
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class MMOnlineQuickRace : public IconOption
{
public:
    MMOnlineQuickRace(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineQuickRace()  {}
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class MMOnlineOptiMatch : public IconOption
{
public:
    MMOnlineOptiMatch(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineOptiMatch()  {}
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class MMOnlineCreateGame : public IconOption
{
public:
    MMOnlineCreateGame(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineCreateGame()  {}
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class MMOnlineSelectCar : public IconOption
{
public:
    MMOnlineSelectCar(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineSelectCar()  {}
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class MMOnlineRankingSubMenu : public IconOption
{
public:
    MMOnlineRankingSubMenu(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineRankingSubMenu()  {}
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};

void MMOnlineNews::React(const char*,unsigned int message,FEObject*,unsigned int,unsigned int)
{
    FEngFindScreen(gOnlineMainMenu);
    if(message!=0x0C407210u) return;
    const char* config=LobbyCore::Instance().GetServerConfig();
    char url[256];url[0]=0;
    if(config) TagFieldGetString(TagFieldFind(config,"NEWS_URL"),url,255,"");
    CUIWebOfferStart::MakeURLScript(url,0x783F8D11,0,0x3EFE5317,0x417B2601);
    CUIWebOfferStart::SetNextPackages(gOnlineMainMenu,gOnlineMainMenu);
    cFEng::Get()->QueuePackageSwitch("UI_OL_WebOffer2.fng",0,0,false);
}
void MMOnlineTOS::React(const char*,unsigned int message,FEObject*,unsigned int,unsigned int)
{
    FEngFindScreen(gOnlineMainMenu);
    if(message!=0x0C407210u) return;
    const char* config=LobbyCore::Instance().GetServerConfig();
    char url[256];url[0]=0;
    if(config) TagFieldGetString(TagFieldFind(config,"TOSA_URL"),url,255,"");
    CUIWebOfferStart::MakeURLScript(url,0x780207CA,0,0x9016A670,0x417B2601);
    CUIWebOfferStart::SetNextPackages(gOnlineMainMenu,gOnlineMainMenu);
    cFEng::Get()->QueuePackageSwitch("UI_OL_WebOffer2.fng",0,0,false);
}
void MMOnlineQuickRace::React(const char*,unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0x0C407210u) cFEng::Get()->QueuePackageSwitch("OL_Quickrace_Main.fng",0,0,false);
}
void MMOnlineOptiMatch::React(const char*,unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0x0C407210u) cFEng::Get()->QueuePackageSwitch("UI_OLX_OptiMatch_Filters.fng",0,0,false);
}
void MMOnlineCreateGame::React(const char*,unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0x0C407210u)
    {
        FEDatabase->GetOnlineSettings()->GameDetails=eHOSTING;
        FEDatabase->SetGameMode(eFE_GAME_MODE_MODE_SELECT);
        cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng",0,0,false);
    }
}
void MMOnlineSelectCar::React(const char*,unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0x0C407210u) cFEng::Get()->QueuePackageSwitch("Car_Select.fng",0,0,false);
}
void MMOnlineRankingSubMenu::React(const char*,unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0x0C407210u)
    {
        EnterRankingsMenu=true;
        cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng",0,0,false);
    }
}

UIOnlineMainMenu::UIOnlineMainMenu(ScreenConstructorData* data)
    : IconScrollerMenu(data),m_exitingOnline(false),m_dialogHandle(0)
{
    FEManager::mInstance->AllowControllerError(true);
    FEPrintf(GetPackageName(),0x5E7B09C9u," ");
    if (FEDatabase->IsLANMode()) FEngSetLanguageHash(GetPackageName(),0xB71B576Du,0x03F6F2BFu);
    else FEngSetLanguageHash(GetPackageName(),0xB71B576Du,0xCA38D55Fu);
    Setup();
}
void UIOnlineMainMenu::NotificationMessage(unsigned int message,FEObject* object,unsigned int p1,unsigned int p2)
{
    if(!m_dialogHandle && !FEngPackageIsPushed(cFEng::Get(), "OL_EAMessenger.fng"))
        IconScrollerMenu::NotificationMessage(message,object,p1,p2);
    switch(message)
    {
    case 0x34DC1BCFu:
        m_dialogHandle=0;
    case 0x6481273Eu:
        Options.SetReactToInput(true);
        break;
    case 0x904ACA43u:
        if(FEDatabase->IsLANMode()) cFEng::Get()->SendPackageNotification(0xD05FC3A3u,GetPackageName(),0);
        break;
    case 0x911AB364u:
        {
            if (FEDatabase->IsLANMode()) {
                if (FEDatabase->GetOnlineSettings()->IsUserHostingLANServer)
                    m_dialogHandle=DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
                    0x70E01038u,0x417B25E4u,0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,first_dialog_button1,0x309B91BAu);
                else
                    m_dialogHandle=DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
                    0x70E01038u,0x417B25E4u,0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,first_dialog_button1,0xC2E59520u);
            } else {
                m_dialogHandle=DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,
                    0x70E01038u,0x417B25E4u,0xD05FC3A3u,0x34DC1BCFu,0x34DC1BCFu,first_dialog_button2,0xD5D46FDFu);
            }
            DialogInterface::SetDismissedByAnotherDialogMsg(0x34DC1BCFu);
        }
        break;
    case 0xC98356BAu: return;
    case 0xD05FC3A3u:
        m_dialogHandle=0;
        ExitOnlineMode(GetPackageName());
        m_exitingOnline=true;
        break;
    default:break;
    }
}
void UIOnlineMainMenu::Setup()
{
    AddOption(::new ("MMOnlineQuickRace",0) MMOnlineQuickRace(0x23D40757u,0x54020A7Au,0));
    AddOption(::new ("MMOnlineOptiMatch",0) MMOnlineOptiMatch(0x6B0C3634u,0x98DCE70Cu,0));
    AddOption(::new ("MMOnlineCreateGame",0) MMOnlineCreateGame(0x56026748u,0x972DD7EDu,0));
    AddOption(::new ("MMOnlineSelectCar",0) MMOnlineSelectCar(0x9C0A19E0u,0xC0BEDF15u,0));
    if(!FEDatabase->IsLANMode())
        AddOption(::new ("MMOnlineRankingSubMenu",0) MMOnlineRankingSubMenu(0xDA665928u,0x8106D26Au,0));
    if(!FEDatabase->IsLANMode())
    {
        AddOption(::new ("MMOnlineNews",0) MMOnlineNews(0x114F5968u,0x4815FDBDu,0));
        AddOption(::new ("MMOnlineTOS",0) MMOnlineTOS(0x3BA703B6u,0x25C9AFE9u,0));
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
        FEngApplyScript(GetPackageName(),0x444969FEu,0x7AB70D67u,true);
}

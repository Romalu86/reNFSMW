#include "../../../../Identifiers/Menus.hpp"
#include "OnlineMenuScreens.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"

class MMOnlineRanking : public IconOption
{
public:
    MMOnlineRanking(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineRanking()  {}
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class MMOnlineRankingPersonal : public IconOption
{
public:
    MMOnlineRankingPersonal(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineRankingPersonal()  {}
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class MMOnlineRankingsLeaderboard : public IconOption
{
public:
    MMOnlineRankingsLeaderboard(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineRankingsLeaderboard()  {}
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};

void MMOnlineRanking::React(const char* pkg_name,unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if(message==FE_KEY_BUTTON_PRESSED)
        cFEng::Get()->QueuePackageSwitch("OL_Rankings.fng",0,0,false);
}
void MMOnlineRankingPersonal::React(const char* pkg_name,unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if(message==FE_KEY_BUTTON_PRESSED)
    {
        bShowPersonalStatsForOtherPlayer=false;
        cFEng::Get()->QueuePackageSwitch("OL_Rankings_Personal.fng",0,0,false);
    }
}
void MMOnlineRankingsLeaderboard::React(const char* pkg_name,unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if(message==FE_KEY_BUTTON_PRESSED)
        cFEng::Get()->QueuePackageSwitch("OL_Rankings_Leaderboard.fng",0,0,false);
}

StatsMainMenu::StatsMainMenu(ScreenConstructorData* data) : IconScrollerMenu(data)
{
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_GROUP,FE_TEXT_RANKINGS_LOWER);
    Setup();
    EnterRankingsMenu=false;
}
void StatsMainMenu::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if(!FEngPackageIsPushed(cFEng::Get(), "OL_EAMessenger.fng"))
        IconScrollerMenu::NotificationMessage(message,object,param1,param2);
    switch(message) {
    case FE_GAME_ROOM_ENABLE_INPUT: Options.SetReactToInput(true); break;
    case FE_KEY_PAD_BACK: cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng",0,0,false); break;
    }
}
void StatsMainMenu::Setup()
{
    AddOption(::new ("MMOnlineRanking",0) MMOnlineRanking(FE_TEXTURE_MAIN_ICON_TOP15,FE_TEXT_STATS_MAIN_MENU_BLACKLIST15,0));
    AddOption(::new ("MMOnlineRankingPersonal",0) MMOnlineRankingPersonal(FE_GAME_ROOM_PERSONAL_STATS,FE_KEY_OL_PERSONAL_STATS,0));
    AddOption(::new ("MMOnlineRankingsLeaderboard",0) MMOnlineRankingsLeaderboard(FE_TEXTURE_ONLINE_ICON_LEADER,FE_TEXT_LEADERBOARD,0));
    if(FEDatabase->GetOnlineSettings()->defaultOnlineMode_==0)
        SetInitialOption(FEngGetLastButton(GetPackageName()));
    else
    {
        FEDatabase->GetOnlineSettings()->defaultOnlineMode_=0;
        SetInitialOption(0);
    }
    RefreshHeader();
    if(Options.GetCurrentIndex()==1)
        FEngApplyScript(GetPackageName(),FE_GAME_ROOM_MATCH_SECONDARY,FE_KEY_STATIC,true);
}

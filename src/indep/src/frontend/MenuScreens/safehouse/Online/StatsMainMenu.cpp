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
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class MMOnlineRankingPersonal : public IconOption
{
public:
    MMOnlineRankingPersonal(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineRankingPersonal()  {}
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class MMOnlineRankingsLeaderboard : public IconOption
{
public:
    MMOnlineRankingsLeaderboard(unsigned int image,unsigned int name,unsigned int desc) : IconOption(image,name,desc) {}
    ~MMOnlineRankingsLeaderboard()  {}
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};

void MMOnlineRanking::React(const char*,unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0x0C407210u)
        cFEng::Get()->QueuePackageSwitch("OL_Rankings.fng",0,0,false);
}
void MMOnlineRankingPersonal::React(const char*,unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0x0C407210u)
    {
        bShowPersonalStatsForOtherPlayer=false;
        cFEng::Get()->QueuePackageSwitch("OL_Rankings_Personal.fng",0,0,false);
    }
}
void MMOnlineRankingsLeaderboard::React(const char*,unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0x0C407210u)
        cFEng::Get()->QueuePackageSwitch("OL_Rankings_Leaderboard.fng",0,0,false);
}

StatsMainMenu::StatsMainMenu(ScreenConstructorData* data) : IconScrollerMenu(data)
{
    FEngSetLanguageHash(GetPackageName(),0xB71B576Du,0xC5E9F93Au);
    Setup();
    EnterRankingsMenu=false;
}
void StatsMainMenu::NotificationMessage(unsigned int message,FEObject* object,unsigned int p1,unsigned int p2)
{
    if(!FEngPackageIsPushed(cFEng::Get(), "OL_EAMessenger.fng"))
        IconScrollerMenu::NotificationMessage(message,object,p1,p2);
    switch(message) {
    case 0x6481273Eu: Options.SetReactToInput(true); break;
    case 0x911AB364u: cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng",0,0,false); break;
    }
}
void StatsMainMenu::Setup()
{
    AddOption(::new ("MMOnlineRanking",0) MMOnlineRanking(0x2C14AC23u,0xD314729Fu,0));
    AddOption(::new ("MMOnlineRankingPersonal",0) MMOnlineRankingPersonal(0xA2515EBDu,0xE5F757CBu,0));
    AddOption(::new ("MMOnlineRankingsLeaderboard",0) MMOnlineRankingsLeaderboard(0x9DD4BB38u,0xC93FBFB5u,0));
    if(FEDatabase->GetOnlineSettings()->defaultOnlineMode_==0)
        SetInitialOption(FEngGetLastButton(GetPackageName()));
    else
    {
        FEDatabase->GetOnlineSettings()->defaultOnlineMode_=0;
        SetInitialOption(0);
    }
    RefreshHeader();
    if(Options.GetCurrentIndex()==1)
        FEngApplyScript(GetPackageName(),0x444969FEu,0x7AB70D67u,true);
}

#include "uiQRMainMenu.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../FEPackageData.hpp"
int GetMikeMannBuild();
int QRMode=0;
static void _SetQRMode(int);
class QuickPlay : public IconOption {
public:
    QuickPlay(unsigned int,unsigned int,unsigned int);
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};
class CustomRace : public IconOption {
public:
    CustomRace(unsigned int,unsigned int,unsigned int);
    void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ;
};


UIQRMainMenu::UIQRMainMenu(ScreenConstructorData* data):IconScrollerMenu(data) { Setup();RefreshHeader(); }


void UIQRMainMenu::RefreshHeader()
{
    IconScrollerMenu::RefreshHeader();
    FEngSetLanguageHash(GetPackageName(),0x03C458C1u,0xCDF0CC03u);
    FEngSetLanguageHash(GetPackageName(),0xB5C74226u,0xCDF0CC03u);
}


void UIQRMainMenu::NotificationMessage(unsigned int msg,FEObject* object,unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,object,param1,param2);
    if(msg!=0xE1FDE1D1u) return;
    switch (PrevButtonMessage) {
    case 0x911AB364u:
        cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
        return;
    case 0x0C407210u:
        break;
    default:
        return;
    }
    FEDatabase->iNumPlayers=1;
    switch(QRMode) {
    case 0:cFEng::Get()->QueuePackageSwitch("Quick_Race_Brief.fng",0,0,false);break;
    case 1:
        FEDatabase->SetGameMode(eFE_GAME_MODE_MODE_SELECT);
        cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);break;
    case 2:
        FEDatabase->SetGameMode(eFE_GAME_MODE_MODE_SELECT);FEDatabase->iNumPlayers=2;
        cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);break;
    default:break;
    }
}


void QuickPlay::React(const char*,unsigned int data,FEObject*,unsigned int,unsigned int) { if(data==0x0C407210u) _SetQRMode(0); }


void CustomRace::React(const char*,unsigned int data,FEObject*,unsigned int,unsigned int) { if(data==0x0C407210u) _SetQRMode(1); }


static void _SetQRMode(int mode) { QRMode=mode; }


QuickPlay::QuickPlay(unsigned int texture,unsigned int name,unsigned int description):IconOption(texture,name,description) {}


CustomRace::CustomRace(unsigned int texture,unsigned int name,unsigned int description):IconOption(texture,name,description) {}

void UIQRMainMenu::Setup()
{
    if (!GetMikeMannBuild())
        AddOption(::new (__FILE__, __LINE__) QuickPlay(0xE6313967u, 0xB5E8F82Fu, 0));
    AddOption(::new ("CustomRace", 0) CustomRace(0x2A49B5E2u, 0x25BBD4C3u, 0));
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    FEDatabase->RefreshCurrentRide();
}

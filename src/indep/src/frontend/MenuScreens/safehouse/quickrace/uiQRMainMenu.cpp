#include "../../../../Identifiers/Menus.hpp"
#include "uiQRMainMenu.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../FEPackageData.hpp"
int GetMikeMannBuild();
int QRMode=0;
static void _SetQRMode(int mode);
class QuickPlay : public IconOption {
public:
    QuickPlay(unsigned int texture,unsigned int name,unsigned int description);
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};
class CustomRace : public IconOption {
public:
    CustomRace(unsigned int texture,unsigned int name,unsigned int description);
    void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ;
};

UIQRMainMenu::UIQRMainMenu(ScreenConstructorData* data):IconScrollerMenu(data) { Setup();RefreshHeader(); }


void UIQRMainMenu::RefreshHeader()
{
    IconScrollerMenu::RefreshHeader();
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE,FE_KEY_TITLE_QR);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_SHADOW,FE_KEY_TITLE_QR);
}


void UIQRMainMenu::NotificationMessage(unsigned int msg,FEObject* object,unsigned int param1,unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,object,param1,param2);
    if(msg!=FE_KEY_EXIT_COMPLETE) return;
    switch (PrevButtonMessage) {
    case FE_KEY_PAD_BACK:
        cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
        return;
    case FE_KEY_BUTTON_PRESSED:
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


void QuickPlay::React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) { if(data==FE_KEY_BUTTON_PRESSED) _SetQRMode(0); }


void CustomRace::React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) { if(data==FE_KEY_BUTTON_PRESSED) _SetQRMode(1); }


static void _SetQRMode(int mode) { QRMode=mode; }


QuickPlay::QuickPlay(unsigned int texture,unsigned int name,unsigned int description):IconOption(texture,name,description) {}


CustomRace::CustomRace(unsigned int texture,unsigned int name,unsigned int description):IconOption(texture,name,description) {}

void UIQRMainMenu::Setup()
{
    if (!GetMikeMannBuild())
        AddOption(::new (__FILE__, __LINE__) QuickPlay(FE_TEXTURE_MODE_ICON_QUICK_SELECT, FE_TEXT_QUICK_PLAY, 0));
    AddOption(::new ("CustomRace", 0) CustomRace(FE_TEXTURE_MODE_ICON_QUICK_RACE, FE_TEXT_CUSTOM_RACE, 0));
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    FEDatabase->RefreshCurrentRide();
}

#include "../../../../Identifiers/Menus.hpp"
#include <cstddef>
#include "uiQRModeSelect.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
extern const char* const gOnlineMainMenu;
int GetMikeMannBuild();
unsigned char FEngGetLastButton(const char* pkg_name);


class MSOption : public IconOption
{
public:
    MSOption(unsigned int texture, unsigned int name, GRace::Type type);
    void React(const char* pkg_name, unsigned int data, FEObject* obj,
               unsigned int param1, unsigned int param2) ;
    GRace::Type raceType;
};



MSOption::MSOption(unsigned int texture,unsigned int name,GRace::Type type)
    : IconOption(texture,name,0),raceType(type)
{


}


void MSOption::React(const char* pkg_name , unsigned int data, FEObject* obj ,
                     unsigned int param1 , unsigned int param2 )
{
    if (data == FE_KEY_BUTTON_PRESSED)
    {
        if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
        {
            FEDatabase->RaceMode = raceType;
            return;
        }
        FEDatabase->GetOnlineSettings()->RaceMode = raceType;
        FEDatabase->RaceMode = raceType;
    }
}


UIQRModeSelect::UIQRModeSelect(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    Setup();
    RefreshHeader();
}


void UIQRModeSelect::Setup()
{
    if (GetMikeMannBuild() != 0)
    {
        AddOption(::new (__FILE__, __LINE__) MSOption(FE_ICON_CIRCUIT, FE_TEXT_CIRCUIT, static_cast<GRace::Type>(1)));
        if (GetMikeMannBuild() == 1)
        {
            AddOption(::new (__FILE__, __LINE__) MSOption(FE_ICON_SPRINT, FE_TEXT_SPRINT, static_cast<GRace::Type>(0)));
            AddOption(::new (__FILE__, __LINE__) MSOption(FE_ICON_DRAG, FE_TEXT_DRAG, static_cast<GRace::Type>(2)));
            AddOption(::new (__FILE__, __LINE__) MSOption(FE_KEY_MILESTONE_TOLLBOOTH, FE_TEXT_TOLLBOOTH, static_cast<GRace::Type>(4)));
        }
    }
    else
    {
        AddOption(::new (__FILE__, __LINE__) MSOption(FE_ICON_CIRCUIT, FE_TEXT_CIRCUIT, static_cast<GRace::Type>(1)));
        AddOption(::new (__FILE__, __LINE__) MSOption(FE_ICON_SPRINT, FE_TEXT_SPRINT, static_cast<GRace::Type>(0)));
        AddOption(::new (__FILE__, __LINE__) MSOption(FE_ICON_DRAG, FE_TEXT_DRAG, static_cast<GRace::Type>(2)));
        if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
        {
            if (!FEDatabase->IsSplitScreenMode())
                AddOption(::new (__FILE__, __LINE__) MSOption(FE_ICON_KNOCKOUT, FE_TEXT_LAP_KNOCKOUT, static_cast<GRace::Type>(3)));
            AddOption(::new ("MSOption", 0) MSOption(FE_ICON_SPEED_TRAP, FE_TEXT_SPEEDTRAP, static_cast<GRace::Type>(5)));
        }
    }
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    cFEng::Get()->QueuePackageMessage(FE_KEY_MODE_SELECT, GetPackageName(), 0);
}


void UIQRModeSelect::RefreshHeader()
{
    IconScrollerMenu::RefreshHeader();
    unsigned int hash = FE_TEXT_CUSTOM_RACE_MODE_SELECT;
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
        hash = FE_TEXT_MODE_SELECT;
    else if (FEDatabase->IsSplitScreenMode())
        hash = FE_TEXT_SPLIT_SCREEN_MODE_SELECT;
    FEngSetLanguageHash(GetPackageName(), FE_KEY_TITLE_GROUP, hash);
}


void UIQRModeSelect::NotificationMessage(unsigned int msg, FEObject* pobj,
                                        unsigned int param1, unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg, pobj, param1, param2);
    switch (msg)
    {
    case FE_KEY_PAD_BACK:
        if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
            cFEng::Get()->QueuePackageMessage(FE_KEY_LEAVE_SCREEN, GetPackageName(), 0);
        break;
    case FE_KEY_EXIT_COMPLETE:
        switch (PrevButtonMessage)
        {
        case FE_KEY_BUTTON_PRESSED:
            cFEng::Get()->QueuePackageSwitch("Track_Select.fng", 0, 0, false);
            break;
        case FE_KEY_PAD_BACK:
            FEDatabase->ClearGameMode(eFE_GAME_MODE_MODE_SELECT);
            if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
                cFEng::Get()->QueuePackageSwitch(gOnlineMainMenu, 0, 0, false);
            else
                cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng", 0, 0, false);
            break;
        }
        break;
    }
}

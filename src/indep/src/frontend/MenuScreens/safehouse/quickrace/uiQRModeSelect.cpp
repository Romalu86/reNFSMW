#include <cstddef>
#include "uiQRModeSelect.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"

extern const char* const gOnlineMainMenu;
int GetMikeMannBuild();
unsigned char FEngGetLastButton(const char*);

// Original CPP-local class. Native IconOption prefix is 0x4C, then raceType.
class MSOption : public IconOption
{
public:
    MSOption(unsigned int, unsigned int, GRace::Type);
    void React(const char* pkg_name, unsigned int data, FEObject* obj,
               unsigned int param1, unsigned int param2) ;
    GRace::Type raceType;
};

// Complete original constructor007AA880..007AA8A9. The original source
// class/type is known, but its automatic constructor receives no authored credit.
MSOption::MSOption(unsigned int texture,unsigned int name,GRace::Type type)
    : IconOption(texture,name,0),raceType(type)
{
    static_assert(sizeof(MSOption)==0x50,"Native mode-option allocation");
    static_assert(offsetof(MSOption,raceType)==0x4C,"Native mode-option field");
}

// PC 007AA8B0. The native online/LAN write is absent from the upstream hint.
void MSOption::React(const char* pkg_name , unsigned int data, FEObject* obj ,
                     unsigned int param1 , unsigned int param2 )
{
    if (data == 0x0C407210u)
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

// PC 007BA4A0.
UIQRModeSelect::UIQRModeSelect(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    Setup();
    RefreshHeader();
}

// PC 007AA900. The two build queries are separate native calls.
void UIQRModeSelect::Setup()
{
    if (GetMikeMannBuild() != 0)
    {
        AddOption(::new (__FILE__, __LINE__) MSOption(0xE9638D3Eu, 0x034FA2C1u, static_cast<GRace::Type>(1)));
        if (GetMikeMannBuild() == 1)
        {
            AddOption(::new (__FILE__, __LINE__) MSOption(0x2521E5EBu, 0xB94FD70Eu, static_cast<GRace::Type>(0)));
            AddOption(::new (__FILE__, __LINE__) MSOption(0xAAAB31E9u, 0x6F547E4Cu, static_cast<GRace::Type>(2)));
            AddOption(::new (__FILE__, __LINE__) MSOption(0x1A091045u, 0xA15E4505u, static_cast<GRace::Type>(4)));
        }
    }
    else
    {
        AddOption(::new (__FILE__, __LINE__) MSOption(0xE9638D3Eu, 0x034FA2C1u, static_cast<GRace::Type>(1)));
        AddOption(::new (__FILE__, __LINE__) MSOption(0x2521E5EBu, 0xB94FD70Eu, static_cast<GRace::Type>(0)));
        AddOption(::new (__FILE__, __LINE__) MSOption(0xAAAB31E9u, 0x6F547E4Cu, static_cast<GRace::Type>(2)));
        if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
        {
            if (!FEDatabase->IsSplitScreenMode())
                AddOption(::new (__FILE__, __LINE__) MSOption(0x3A015595u, 0x4930F5FCu, static_cast<GRace::Type>(3)));
            AddOption(::new ("MSOption", 0) MSOption(0x66C9A7B6u, 0xEE1EDC76u, static_cast<GRace::Type>(5)));
        }
    }
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    cFEng::Get()->QueuePackageMessage(0x21828323u, GetPackageName(), 0);
}

// PC 007A2F20.
void UIQRModeSelect::RefreshHeader()
{
    IconScrollerMenu::RefreshHeader();
    unsigned int hash = 0x1F203817u;
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
        hash = 0x6703B807u;
    else if (FEDatabase->IsSplitScreenMode())
        hash = 0x43C825EDu;
    FEngSetLanguageHash(GetPackageName(), 0xB71B576Du, hash);
}

// PC 007A2F80.
void UIQRModeSelect::NotificationMessage(unsigned int msg, FEObject* pobj,
                                        unsigned int param1, unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg, pobj, param1, param2);
    switch (msg)
    {
    case 0x911AB364u:
        if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
            cFEng::Get()->QueuePackageMessage(0x587C018Bu, GetPackageName(), 0);
        break;
    case 0xE1FDE1D1u:
        switch (PrevButtonMessage)
        {
        case 0x0C407210u:
            cFEng::Get()->QueuePackageSwitch("Track_Select.fng", 0, 0, false);
            break;
        case 0x911AB364u:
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

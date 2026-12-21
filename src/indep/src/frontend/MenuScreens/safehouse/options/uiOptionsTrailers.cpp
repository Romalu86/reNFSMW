#include "../../../database/FEDatabase.hpp"
#include "uiOptionsTrailers.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../FEPackageData.hpp"


UIOptionsTrailers::UIOptionsTrailers(ScreenConstructorData* sd):IconScrollerMenu(sd)
{ Setup(); }


void UIOptionsTrailers::Setup()
{
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    GarageMainScreen::GetInstance()->CancelCameraPush();
    FEngSetLanguageHash(GetPackageName(),0xB71B576Du,0xB65A46D8u);
    RefreshHeader();
}

// PC 0052A440; base dispatch excludes only the button-pressed event.
void UIOptionsTrailers::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    if (msg != 0x0C407210)
        IconScrollerMenu::NotificationMessage(msg, pobj, param1, param2);
    switch (msg)
    {
    case 0x911AB364:
        StorePrevNotification(msg, pobj, param1, param2);
        cFEng::Get()->SendPackageNotification(0x587C018B, GetPackageName(), 0);
        break;
    case 0x0C407210:
        FEngEnqueuePackageMessage(cFEng::Get(), 0x8CB81F09,0,0);
        Options.GetCurrentOption()->React(GetPackageName(), msg, pobj, param1, param2);
        break;
    case 0xD05FC3A3:
        Options.GetCurrentOption()->React(GetPackageName(), msg, pobj, param1, param2);
        break;
    case 0xE1FDE1D1:
        if (PrevButtonMessage == 0x911AB364)
        {
            FEDatabase->ClearGameMode(static_cast<eFEGameModes>(0x800));
            FEDatabase->GetOptionsSettings()->CurrentCategory = static_cast<eOptionsCategory>(-1);
            cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng", 0, 0, false);
        }
        break;
    }
}

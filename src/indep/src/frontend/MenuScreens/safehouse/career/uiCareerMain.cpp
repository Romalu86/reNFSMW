#include "../../../../Identifiers/Menus.hpp"
#include "../../../../../tools/attribsys/runtime/attribsys.h"
#include "uiCareerMain.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../FEManager.hpp"
#include "../../../FEPackageData.hpp"
#include "../../../../feng/FEScript.h"
#include <new>
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../Memcard/uiMemcardInterface.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../../Gameplay/GRaceDatabase.h"
#include <cstdarg>
namespace GRace {

}
extern int IsMemcardEnabled;
extern bool SkipDDayRaces;
extern int iCurrentViewBin;
int FEngMapJoyParamToJoyport(int feng_param);
char* GetLocalizedString(unsigned int string_label);
enum eLanguages;
eLanguages GetCurrentLanguage();
#include "../../../RaceStarter.hpp"
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig; class feDialogScreen;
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
class CResumeFreeRoam : public IconOption
{ public: CResumeFreeRoam(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~CResumeFreeRoam() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class CCarSelect : public IconOption
{ public: CCarSelect(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~CCarSelect() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class CRapSheet : public IconOption
{ public: CRapSheet(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~CRapSheet() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class CTop15 : public IconOption
{ public: CTop15(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~CTop15() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class CSave : public IconOption
{ public: CSave(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~CSave() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };

CResumeFreeRoam::CResumeFreeRoam(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

CCarSelect::CCarSelect(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{  }

CRapSheet::CRapSheet(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{  }

CTop15::CTop15(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{  }

CSave::CSave(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

template <class T>
static T* CreateCribOption(unsigned int image, unsigned int name)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(image, name, 0); }
    catch (...) { ::operator delete[](memory); throw; }
}

void uiCareerCrib::Setup()
{
    AddOption(::new ("CResumeFreeRoam",0) CResumeFreeRoam(FE_TEXTURE_INGAME_ICON_RESUME_RACE, FE_TEXT_RESUME_FREE_ROAM,0));
    AddOption(::new ("CTop15",0) CTop15(FE_TEXTURE_MAIN_ICON_TOP15, FE_TEXT_BLACKLIST15,0));
    AddOption(::new ("CCarSelect",0) CCarSelect(FE_TEXTURE_MAIN_ICON_CAR_SELECT, FE_TEXT_CAR_SELECT,0));
    if (FEDatabase->GetCareerSettings()->HasRapSheet())
        AddOption(::new ("CRapSheet",0) CRapSheet(FE_TEXTURE_MAIN_ICON_RAP_SHEET, FE_KEY_MAIN_RAP_SHEET,0));
    if (IsMemcardEnabled) AddOption(::new ("CSave",0) CSave(FE_TEXTURE_GENERIC_ICON_SAVE, FE_KEY_SAVE,0));
    SetInitialOption(FEngGetLastButton(GetPackageName()));
    FEngSetLanguageHash(GetPackageName(), FE_KEY_TITLE, FE_KEY_TITLE_SAFEHOUSE);
    FEngSetLanguageHash(GetPackageName(), FE_KEY_TITLE_SHADOW, FE_KEY_TITLE_SAFEHOUSE);
    const char* percent = "%";
    int language = static_cast<int>(GetCurrentLanguage());
    if (language == 7 || language == 13 || language == 1 || language == 2 || language == 6) percent = " %";
    const char* package=GetPackageName();
    unsigned int show = FEHashUpper("SHOW");
    FEObject* feObject = FEngResolvePackageObject(package, FEHashUpper("PLAYER_MASTER"));
    if (feObject)
    {
        FEScript* script = feObject->FindScript(show);
        if (script)
        {
            feObject->SetScript(script, false);
            script->CurTime = 0;
        }
    }
    FEPrintf(GetPackageName(), FEHashUpper("CAREER_DATA"), "%d%s", FEDatabase->GetGameCompletionStats().m_nCareer, percent);
    FEPrintf(GetPackageName(), FEHashUpper("BOUNTY_DATA"), "%$d", FEDatabase->GetPlayerCarStable(0)->GetTotalBounty());
    FEPrintf(GetPackageName(), FEHashUpper("CASH_DATA"), "%$d", FEDatabase->GetCareerSettings()->GetCash());
    RefreshHeader();
    FEDatabase->RefreshCurrentRide();
}

CResumeFreeRoam::~CResumeFreeRoam()
{

}

CCarSelect::~CCarSelect()
{

}

CRapSheet::~CRapSheet()
{

}

CTop15::~CTop15()
{

}

CSave::~CSave()
{

}

void CResumeFreeRoam::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1, unsigned int param2 )
{
    if (data!=FE_KEY_BUTTON_PRESSED) return;
    FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(FEngMapJoyParamToJoyport(param1)));
    DialogInterface::ShowTwoButtons(pkg_name,"",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,dialog_message_yes,dialog_message_no,dialog_message_no,first_dialog_button2,GetLocalizedString(FE_TEXT_CONFIRM_LEAVE_SAFE_HOUSE));
}

void CCarSelect::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) { cFEng::Get()->QueuePackageSwitch("Car_Select.fng",0,0,false); }
}

void CRapSheet::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) { FEDatabase->SetGameMode(eFE_GAME_MODE_RAP_SHEET); cFEng::Get()->QueuePackageSwitch("RapSheetLogin.fng",0,0,false); }
}

void CTop15::React(const char* pkg_name , unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) { iCurrentViewBin=FEDatabase->GetCareerSettings()->CurrentBin; cFEng::Get()->QueuePackageSwitch("SafehouseReputationOverview.fng",0,0,false); }
}

void CSave::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) MemcardEnter(pkg_name,pkg_name,FE_CARD_OPERATION_SAVE_PROFILE,0,0,0,0);
}

uiCareerCrib::uiCareerCrib(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    Setup();
}

void uiCareerCrib::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    IconScrollerMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg)
    {
    case FE_MSG_UPDATE_GARAGE_CAMERA:GarageMainScreen::GetInstance()->UpdateCurrentCameraView(false);break;
    case FE_KEY_EXIT_COMPLETE:
        if (PrevButtonMessage==FE_KEY_PAD_BACK)
        {
            FEManager::Get()->SetGarageType(GARAGETYPE_MAIN_FE); FEDatabase->ClearGameMode(eFE_GAME_MODE_CAREER);
            if (IsMemcardEnabled) { FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER_MANAGER); cFEng::Get()->QueuePackageSwitch(GetPackageName(),0,0,false); }
            else cFEng::Get()->QueuePackageSwitch("MainMenu.fng",0,0,false);
        }
        break;
    case dialog_message_yes:
        if (!SkipDDayRaces && !GRaceDatabase::Get().CheckRaceScoreFlags(GRaceDatabase::Get().GetRaceFromHash(Attrib::StringHash32("16.2.1"))->GetEventHash(),GRaceDatabase::kCompleted_ContextCareer))
        {
            const char* firstDDayRace=SkipDDayRaces?"16.2.1":GRaceDatabase::Get().GetNextDDayRace();
            GRaceParameters* parms=GRaceDatabase::Get().GetRaceFromHash(Attrib::StringHash32(firstDDayRace));
            GRaceCustom* race=GRaceDatabase::Get().AllocCustomRace(parms);
            GRaceDatabase::Get().SetStartupRace(race,GRace::kRaceContext_Career); GRaceDatabase::Get().FreeCustomRace(race);
        }
        RaceStarter::StartCareerFreeRoam(); FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER); break;
    }
}

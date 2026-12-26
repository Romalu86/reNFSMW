#include "../../../Identifiers/InterfaceLimits.hpp"
#include "../../../Identifiers/Events.hpp"
#include "../../../Identifiers/Menus.hpp"
#include "uiPause.hpp"
#include "CustomTuning.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../FEPackageData.hpp"
#include "../../../Gameplay/GRaceStatus.h"
#include <cstdarg>
#include <new>
#include "../../../Sim/Simulation.h"
#include "../../../feng/FEScript.h"
#include "../../../feng/FEObject.h"
#include "../../../Main/Event.h"
#include "../../../Generated/Messages/MNotifyRaceAbandoned.h"
#include "../../MemoryCard/MemoryCard.hpp"
namespace GRace {

enum Type {
    kRaceType_None=-1,kRaceType_P2P=0,kRaceType_Circuit=1,kRaceType_Drag=2,
    kRaceType_Knockout=3,kRaceType_Tollbooth=4,kRaceType_SpeedTrap=5,kRaceType_Checkpoint=6,
    kRaceType_CashGrab=7,kRaceType_Challenge=8,kRaceType_JumpToSpeedTrap=9,
    kRaceType_JumpToMilestone=10,kRaceType_NumTypes=11
};
}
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
class pm_ResumeRace : public IconOption
{ public: pm_ResumeRace(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~pm_ResumeRace() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class pm_ResumeFreeRoam : public IconOption
{ public: pm_ResumeFreeRoam(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~pm_ResumeFreeRoam() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class pm_RestartRace : public IconOption
{ public: pm_RestartRace(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~pm_RestartRace() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class pm_SwitchToOptions : public IconOption
{ public: pm_SwitchToOptions(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~pm_SwitchToOptions() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class pm_SwitchToTuning : public IconOption
{ public: pm_SwitchToTuning(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash,bool unlocked); ~pm_SwitchToTuning() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class pm_QuitMainMenu : public IconOption
{ public: pm_QuitMainMenu(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~pm_QuitMainMenu() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class pm_QuitQuickRace : public IconOption
{ public: pm_QuitQuickRace(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~pm_QuitQuickRace() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class pm_QuitRaceToFreeRoam : public IconOption
{ public: pm_QuitRaceToFreeRoam(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~pm_QuitRaceToFreeRoam() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };
class pm_QuitRaceToFE : public IconOption
{ public: pm_QuitRaceToFE(unsigned int tex_hash,unsigned int name_hash,unsigned int desc_hash); ~pm_QuitRaceToFE() ; void React(const char* pkg_name,unsigned int data,FEObject* obj,unsigned int param1,unsigned int param2) ; };

#pragma bss_seg(".bss$191")
unsigned int PauseMenu::mSelectionHash;
#pragma bss_seg(MW_ZERO_SECTION)

pm_ResumeRace::pm_ResumeRace(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

pm_ResumeFreeRoam::pm_ResumeFreeRoam(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

pm_RestartRace::pm_RestartRace(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

pm_SwitchToOptions::pm_SwitchToOptions(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

pm_SwitchToTuning::pm_SwitchToTuning(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash, bool unlocked) : IconOption(tex_hash,name_hash,desc_hash)
{ Locked=!unlocked; SetReactImmediately(true); }

pm_QuitMainMenu::pm_QuitMainMenu(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

pm_QuitQuickRace::pm_QuitQuickRace(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

pm_QuitRaceToFreeRoam::pm_QuitRaceToFreeRoam(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

pm_QuitRaceToFE::pm_QuitRaceToFE(unsigned int tex_hash, unsigned int name_hash, unsigned int desc_hash) : IconOption(tex_hash,name_hash,desc_hash)
{ SetReactImmediately(true); }

pm_ResumeRace::~pm_ResumeRace()
{

}

pm_ResumeFreeRoam::~pm_ResumeFreeRoam()
{

}

pm_RestartRace::~pm_RestartRace()
{

}

pm_SwitchToOptions::~pm_SwitchToOptions()
{

}

pm_SwitchToTuning::~pm_SwitchToTuning()
{

}

pm_QuitMainMenu::~pm_QuitMainMenu()
{

}

pm_QuitQuickRace::~pm_QuitQuickRace()
{

}

pm_QuitRaceToFreeRoam::~pm_QuitRaceToFreeRoam()
{

}

pm_QuitRaceToFE::~pm_QuitRaceToFE()
{

}

void pm_ResumeRace::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) { PauseMenu::SetSelectionHash(FE_PAUSE_RESUME_SELECTION); FEngApplyScript(pkg_name,FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true); }
}

void pm_ResumeFreeRoam::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) { PauseMenu::SetSelectionHash(FE_PAUSE_RESUME_SELECTION); FEngApplyScript(pkg_name,FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true); }
}

void pm_SwitchToOptions::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED) { PauseMenu::SetSelectionHash(FE_PAUSE_OPTIONS_SELECTION); FEngApplyScript(pkg_name,FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true); }
}

void pm_RestartRace::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED)
    {
        PauseMenu::SetSelectionHash(FE_PAUSE_RESTART_SELECTION);
        DialogInterface::ShowTwoButtons(pkg_name,"InGameDialog.fng",dialog_alert,text_hash_ok,text_hash_cancel,FE_MSG_ACCEPT_POST_RACE_QUIT,FE_KEY_DISMISS_CONFIRMATION,FE_KEY_DISMISS_CONFIRMATION,first_dialog_button2,FE_TEXT_CONFIRM_RESTART_RACE);
    }
}

void pm_QuitMainMenu::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED)
    {
        PauseMenu::SetSelectionHash(FE_PAUSE_QUIT_TO_MENU_SELECTION);
        DialogInterface::ShowTwoButtons(pkg_name,"InGameDialog.fng",dialog_alert,text_hash_ok,text_hash_cancel,FE_PAUSE_CONFIRM_QUIT_TO_MENU,FE_KEY_DISMISS_CONFIRMATION,FE_KEY_DISMISS_CONFIRMATION,first_dialog_button2,FE_TEXT_CONFIRM_QUIT_TO_MAIN_MENU);
    }
}

void pm_QuitQuickRace::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED)
    {
        PauseMenu::SetSelectionHash(FE_PAUSE_QUIT_TO_MENU_SELECTION);
        DialogInterface::ShowTwoButtons(pkg_name,"InGameDialog.fng",dialog_alert,text_hash_ok,text_hash_cancel,FE_PAUSE_QUIT_TO_MENU_MESSAGE,FE_KEY_DISMISS_CONFIRMATION,FE_KEY_DISMISS_CONFIRMATION,first_dialog_button2,FE_TEXT_CONFIRM_QUIT_TO_QUICK_RACE);
    }
}

void pm_QuitRaceToFreeRoam::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED)
    {
        PauseMenu::SetSelectionHash(FE_PAUSE_FREE_ROAM_SELECTION);
        DialogInterface::ShowTwoButtons(pkg_name,"InGameDialog.fng",dialog_alert,text_hash_ok,text_hash_cancel,FE_PAUSE_CONFIRM_FREE_ROAM,FE_KEY_DISMISS_CONFIRMATION,FE_KEY_DISMISS_CONFIRMATION,first_dialog_button2,FE_TEXT_CONFIRM_QUIT_TO_FREE_ROAM);
    }
}

void pm_SwitchToTuning::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==FE_KEY_BUTTON_PRESSED)
    {
        PauseMenu::SetSelectionHash(FE_PAUSE_TUNING_SELECTION);
        if (Locked) DialogInterface::ShowOneButton(pkg_name,"InGameDialog.fng",dialog_alert,text_hash_ok,FE_KEY_DISMISS_CONFIRMATION,FE_KEY_DISMISS_CONFIRMATION,FE_TEXT_REQUIRE_TUNABLE_PARTS);
        else FEngApplyScript(pkg_name,FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
    }
}

PauseMenu::PauseMenu(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    mCalledFromPostRace=sd->Arg!=0;
    Options.SetIdleColor(FE_OPTIONS_AMBER_IDLE_COLOR); Options.SetFadeColor(FE_OPTIONS_AMBER_FADE_COLOR);
    FEDatabase->GetOptionsSettings()->CurrentCategory=OC_AUDIO; Setup();
}

PauseMenu::~PauseMenu()
{

}

eMenuSoundTriggers PauseMenu::NotifySoundMessage(unsigned int msg, eMenuSoundTriggers maybe)
{
    if (msg == FE_MSG_DISMISS_DIALOG && mCalledFromPostRace)
        return static_cast<eMenuSoundTriggers>(-1);
    return maybe;
}

void PauseMenu::Setup()
{
    if (mCalledFromPostRace)
        FEngSetLanguageHash(GetPackageName(),FE_KEY_MENU_TITLE,FE_TEXT_RESTART_MENU);
    else
        FEngSetLanguageHash(GetPackageName(),FE_KEY_MENU_TITLE,FE_TEXT_PAUSE_MENU);
    if (GRaceStatus::Get().GetRaceContext()==GRace::kRaceContext_Online) SetupOnlineOptions(); else SetupOptions();
    SetInitialOption(FEngGetLastButton(GetPackageName())); RefreshHeader();
}

bool PauseMenu::IsTuningAvailable()
{
    bool avail=false;
    unsigned int player_car=FEDatabase->IsCareerMode()?FEDatabase->GetCareerSettings()->GetCurrentCar():FEDatabase->GetQuickRaceSettings(GRace::kRaceType_NumTypes)->GetSelectedCar(0);
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    FECarRecord* record=stable->GetCarRecordByHandle(player_car);
    FECustomizationRecord* custom=stable->GetCustomizationRecordByHandle(record->Customization);
    if (custom) for (int i=0;i<Physics::Tunings::MAX_TUNINGS;++i) avail=avail|CustomTuningScreen::IsTuningAvailable(stable,record,static_cast<Physics::Tunings::Path>(i));
    return avail;
}

#include "FEPkg_PostRace.hpp"
#include "../../database/OnlineDB.hpp"
#include "../../../../bware/inc/bware.hpp"

void pm_QuitRaceToFE::React(const char* pkg_name,unsigned int data,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if(data!=FE_KEY_BUTTON_PRESSED_INT)return;
    PauseMenu::SetSelectionHash(FE_PAUSE_QUIT_TO_MENU_SELECTION_NATIVE);
    unsigned int quitMessageHash;
    GRace::Context context=GRaceStatus::Get().GetRaceContext();
    if(context==GRace::kRaceContext_Online) {
        bool lan=FEDatabase->IsLANMode();
        if(FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING)
            quitMessageHash=lan?FE_TEXT_CONFIRM_HOST_QUIT_RACE:FE_TEXT_CONFIRM_PLAYER_QUIT_RACE;
        else quitMessageHash=lan?FE_TEXT_CONFIRM_QUIT_GAME:FE_TEXT_CONFIRM_LEAVE_RACE_WITH_LOSS;
    }
    else if(context==GRace::kRaceContext_QuickRace)quitMessageHash=FE_TEXT_CONFIRM_QUIT_TO_QUICK_RACE_INT;
    else if(FEDatabase->GetCareerSettings()->CurrentBin>15 || FEDatabase->IsFinalEpicChase())quitMessageHash=FE_TEXT_CONFIRM_QUIT_TO_CAREER;
    else if(GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing)quitMessageHash=FE_TEXT_CONFIRM_LEAVE_RACE_FOR_SAFE_HOUSE;
    else quitMessageHash=PostRacePursuitScreen::GetPursuitData().mPursuitIsActive?FE_TEXT_CONFIRM_LEAVE_PURSUIT_FOR_SAFE_HOUSE:FE_TEXT_CONFIRM_SAFE_HOUSE;
    DialogInterface::ShowTwoButtons(pkg_name,"InGameDialog.fng",dialog_alert,text_hash_ok,text_hash_cancel,FE_MSG_CONFIRM_LEAVE_PURSUIT,FE_KEY_DISMISS_CONFIRMATION,FE_KEY_DISMISS_CONFIRMATION,first_dialog_button2,quitMessageHash);
}

void PauseMenu::SetupOnlineOptions()
{
    AddOption(::new ("pm_QuitRaceToFE",0) pm_QuitRaceToFE(FE_KEY_QUIT_RACE_OPTION_INT,FE_TEXT_QUIT_RACE,0));
}

template<class T>
static T* CreatePauseOption(unsigned int image,unsigned int name)
{

    void* memory=::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(image,name,0); }
    catch (...) { ::operator delete[](memory);throw; }
}

static pm_SwitchToTuning* CreatePauseTuningOption(unsigned int image,unsigned int name,PauseMenu* menu,bool (PauseMenu::*available)())
{

    void* memory=::operator new[](sizeof(pm_SwitchToTuning));
    if (!memory) return 0;
    try { return ::new(memory) pm_SwitchToTuning(image,name,0,(menu->*available)()); }
    catch (...) { ::operator delete[](memory);throw; }
}

#pragma inline_depth(0)
void PauseMenu::SetupOptions()
{
    if (mCalledFromPostRace)
        FEngSetInvisible(FEngResolvePackageObject(GetPackageName(),FE_KEY_RESULTS_OFFLINE_CONTROLS));
    if (mCalledFromPostRace)
    {
        FEObject* feObject=FEngResolvePackageObject(GetPackageName(),FE_KEY_PAUSE_SCREEN_PANEL);
        if (feObject)
        {
            FEScript* script=feObject->FindScript(bStringHash("DISABLE"));
            if (script)
            {
                feObject->SetScript(script,false);
                script->CurTime=0;
            }
        }
    }
    if (mCalledFromPostRace)
    {
        if (GRaceStatus::Get().GetRaceContext()==GRace::kRaceContext_Career)
        {
            if (FEDatabase->GetCareerSettings()->CurrentBin<=15 && !FEDatabase->IsFinalEpicChase())
            {
                AddOption(CreatePauseOption<pm_RestartRace>(FE_KEY_RESTART_ICON,FE_TEXT_RESTART));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_JUMP_SAFE_HOUSE));
                AddOption(CreatePauseOption<pm_QuitRaceToFreeRoam>(FE_KEY_FREE_ROAM_ICON,FE_TEXT_QUIT_FREE_ROAM));
            }
            else
            {
                AddOption(CreatePauseOption<pm_RestartRace>(FE_KEY_RESTART_ICON,FE_TEXT_RESTART));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_QUIT_CAREER_MAIN_MENU));
            }
        }
        else
        {
            AddOption(CreatePauseOption<pm_RestartRace>(FE_KEY_RESTART_ICON,FE_TEXT_RESTART));
            GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
            if (race && race->GetIsChallengeSeriesRace())
                AddOption(CreatePauseOption<pm_QuitMainMenu>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_QUIT_MAIN_MENU));
            else AddOption(CreatePauseOption<pm_QuitQuickRace>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_QUIT_QUICK_RACE_MENU));
        }
        return;
    }
    if (GRaceStatus::Get().GetRaceContext()==GRace::kRaceContext_Career)
    {
        if (GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming)
        {
            if (FEDatabase->GetCareerSettings()->CurrentBin>15)
            {
                AddOption(CreatePauseOption<pm_ResumeFreeRoam>(FE_TEXTURE_INGAME_ICON_RESUME_RACE,FE_TEXT_RESUME_FREE_ROAM));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_QUIT_CAREER_MAIN_MENU));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(FE_KEY_SETTINGS_ICON,FE_KEY_PAUSE_OPTIONS));
            }
            else if (FEDatabase->IsFinalEpicChase())
            {
                AddOption(CreatePauseOption<pm_ResumeFreeRoam>(FE_TEXTURE_INGAME_ICON_RESUME_RACE,FE_TEXT_RESUME_FREE_ROAM));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_QUIT_CAREER_MAIN_MENU));
                AddOption(CreatePauseTuningOption(FE_KEY_TUNING_ICON,FE_KEY_PAUSE_PERFORMANCE_TUNING,this,&PauseMenu::IsTuningAvailable));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(FE_KEY_SETTINGS_ICON,FE_KEY_PAUSE_OPTIONS));
            }
            else if (PostRacePursuitScreen::GetPursuitData().mPursuitIsActive)
            {
                AddOption(CreatePauseOption<pm_ResumeFreeRoam>(FE_TEXTURE_INGAME_ICON_RESUME_RACE,FE_TEXT_RESUME_FREE_ROAM));
                AddOption(CreatePauseTuningOption(FE_KEY_TUNING_ICON,FE_KEY_PAUSE_PERFORMANCE_TUNING,this,&PauseMenu::IsTuningAvailable));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(FE_KEY_SETTINGS_ICON,FE_KEY_PAUSE_OPTIONS));
            }
            else
            {
                AddOption(CreatePauseOption<pm_ResumeFreeRoam>(FE_TEXTURE_INGAME_ICON_RESUME_RACE,FE_TEXT_RESUME_FREE_ROAM));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_JUMP_SAFE_HOUSE));
                AddOption(CreatePauseTuningOption(FE_KEY_TUNING_ICON,FE_KEY_PAUSE_PERFORMANCE_TUNING,this,&PauseMenu::IsTuningAvailable));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(FE_KEY_SETTINGS_ICON,FE_KEY_PAUSE_OPTIONS));
            }
        }
        else
        {
            GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
            const bool restricted=race && race->PcUsesArrestSpeechCellCallRule();
            if (FEDatabase->GetCareerSettings()->CurrentBin>15)
            {
                AddOption(CreatePauseOption<pm_ResumeRace>(FE_TEXTURE_INGAME_ICON_RESUME_RACE,FE_TEXT_RESUME_RACE));
                AddOption(CreatePauseOption<pm_RestartRace>(FE_KEY_RESTART_ICON,FE_TEXT_RESTART));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_QUIT_CAREER_MAIN_MENU));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(FE_KEY_SETTINGS_ICON,FE_KEY_PAUSE_OPTIONS));
            }
            else if (FEDatabase->IsFinalEpicChase() || restricted)
            {
                AddOption(CreatePauseOption<pm_ResumeRace>(FE_TEXTURE_INGAME_ICON_RESUME_RACE,FE_TEXT_RESUME_RACE));
                AddOption(CreatePauseOption<pm_RestartRace>(FE_KEY_RESTART_ICON,FE_TEXT_RESTART));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_QUIT_CAREER_MAIN_MENU));
                AddOption(CreatePauseTuningOption(FE_KEY_TUNING_ICON,FE_KEY_PAUSE_PERFORMANCE_TUNING,this,&PauseMenu::IsTuningAvailable));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(FE_KEY_SETTINGS_ICON,FE_KEY_PAUSE_OPTIONS));
            }
            else
            {
                AddOption(CreatePauseOption<pm_ResumeRace>(FE_TEXTURE_INGAME_ICON_RESUME_RACE,FE_TEXT_RESUME_RACE));
                AddOption(CreatePauseOption<pm_RestartRace>(FE_KEY_RESTART_ICON,FE_TEXT_RESTART));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_JUMP_SAFE_HOUSE));
                AddOption(CreatePauseOption<pm_QuitRaceToFreeRoam>(FE_KEY_FREE_ROAM_ICON,FE_TEXT_QUIT_FREE_ROAM));
                AddOption(CreatePauseTuningOption(FE_KEY_TUNING_ICON,FE_KEY_PAUSE_PERFORMANCE_TUNING,this,&PauseMenu::IsTuningAvailable));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(FE_KEY_SETTINGS_ICON,FE_KEY_PAUSE_OPTIONS));
            }
        }
        return;
    }
    if (Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN)
    {
        AddOption(CreatePauseOption<pm_ResumeRace>(FE_TEXTURE_INGAME_ICON_RESUME_RACE,FE_TEXT_RESUME_RACE));
        AddOption(CreatePauseOption<pm_RestartRace>(FE_KEY_RESTART_ICON,FE_TEXT_RESTART));
        AddOption(CreatePauseOption<pm_QuitQuickRace>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_QUIT_QUICK_RACE_MENU));
        AddOption(CreatePauseOption<pm_SwitchToOptions>(FE_KEY_SETTINGS_ICON,FE_KEY_PAUSE_OPTIONS));
    }
    else
    {
        AddOption(CreatePauseOption<pm_ResumeRace>(FE_TEXTURE_INGAME_ICON_RESUME_RACE,FE_TEXT_RESUME_RACE));
        AddOption(CreatePauseOption<pm_RestartRace>(FE_KEY_RESTART_ICON,FE_TEXT_RESTART));
        GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
        if (race && race->GetIsChallengeSeriesRace())
            AddOption(CreatePauseOption<pm_QuitMainMenu>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_QUIT_MAIN_MENU));
        else AddOption(CreatePauseOption<pm_QuitQuickRace>(FE_KEY_QUIT_RACE_OPTION,FE_TEXT_QUIT_QUICK_RACE_MENU));
        if (!GRaceStatus::IsTollboothRace() && (!race || !race->GetIsChallengeSeriesRace()))
            AddOption(CreatePauseTuningOption(FE_KEY_TUNING_ICON,FE_KEY_PAUSE_PERFORMANCE_TUNING,this,&PauseMenu::IsTuningAvailable));
        AddOption(CreatePauseOption<pm_SwitchToOptions>(FE_KEY_SETTINGS_ICON,FE_KEY_PAUSE_OPTIONS));
    }
}
#pragma inline_depth()

extern unsigned char pcOnlineErrorPending;
bool ShowOnlineConnectionError(unsigned int messageHash);

void PauseMenu::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if (message==FE_KEY_PAD_BACK && mCalledFromPostRace) return;
    IconScrollerMenu::NotificationMessage(message,object,param1,param2);
    switch (message)
    {
    case FE_TEXT_CONFIRM_QUIT_DEMO:
    case FE_PAUSE_QUIT_TO_MENU_MESSAGE:
    case FE_MSG_CONFIRM_LEAVE_PURSUIT:
    case FE_PAUSE_CONFIRM_FREE_ROAM:
    case FE_PAUSE_CONFIRM_QUIT_TO_MENU:
    case FE_MSG_ACCEPT_POST_RACE_QUIT:
        {
            FEObject* master=FEngResolvePackageObject(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET);
            if (master)
            {
                FEScript* script=master->FindScript(FE_KEY_FORWARD);
                if (script)
                {
                    master->SetScript(script,false);
                    script->CurTime=0;
                }
            }
        }
        return;
    case FE_KEY_INIT_COMPLETE:
        if (pcOnlineErrorPending==1) ShowOnlineConnectionError(0);
        return;
    case FE_KEY_PAD_BACK:
        if (!mCalledFromPostRace)
        {
            {
                FEObject* master=FEngResolvePackageObject(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET);
                if (master)
                {
                    FEScript* script=master->FindScript(FE_KEY_FORWARD);
                    if (script)
                    {
                        master->SetScript(script,false);
                        script->CurTime=0;
                    }
                }
            }
            StorePrevNotification(message,object,param1,param2);
        }
        return;
    case FE_MSG_PAD_START:
        if (!mCalledFromPostRace)
        {
            mSelectionHash=FE_PAUSE_RESUME_SELECTION;
            FEngSetScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
        }
        return;
    case FE_KEY_DISMISS_CONFIRMATION:
        Options.StartFadeIn();
        cFEng::Get()->SendPackageNotification(FE_MSG_POST_RACE_ACTION,GetPackageName(),MsgTarget_PackageAndContents);
        return;
    case FE_KEY_EXIT_COMPLETE:
        if (PrevButtonMessage==FE_KEY_PAD_BACK)
        {
            new EUnPause();
            return;
        }
        switch (mSelectionHash)
        {
        case FE_PAUSE_OPTIONS_SELECTION:
            FEDatabase->SetGameMode(eFE_GAME_MODE_OPTIONS);
            cFEng::Get()->QueuePackageSwitch("Pause_Main.fng",1,0,false);
            return;
        case FE_MSG_QUIT_DEMO:
            new EQuitDemo(DEMO_DISC_ENDREASON_PLAYABLE_QUIT);
            return;
        case FE_PAUSE_TUNING_SELECTION:
            cFEng::Get()->QueuePackageSwitch("Pause_Performance_Tuning.fng",0,0,false);
            return;
        case FE_MSG_ABANDON_RACE:
            if (GRaceStatus::Exists()) GRaceStatus::Get().RaceAbandoned();
            new EQuitToFE(GARAGETYPE_MAIN_FE,"MainMenu.fng");
            return;
        case FE_PAUSE_FREE_ROAM_SELECTION:
            new EUnPause();
            if (GRaceStatus::Exists()) GRaceStatus::Get().RaceAbandoned();
            MNotifyRaceAbandoned().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
            return;
        case FE_PAUSE_RESUME_SELECTION:
            new EUnPause();
            return;
        case FE_PAUSE_RESTART_SELECTION:
            if (GRaceStatus::Exists())
            {
                GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
                if (race && race->GetIsDDayRace()) MemoryCard::GetInstance()->skipNextAutoSave_=true;
            }
            new ERestartRace();
            new EUnPause();
            return;
        case FE_PAUSE_QUIT_TO_MENU_SELECTION:
        {
            if (GRaceStatus::Exists()) GRaceStatus::Get().RaceAbandoned();
            const eGarageType garage=GRaceStatus::Get().GetRaceContext()==GRace::kRaceContext_Career
                ?GARAGETYPE_CAREER_SAFEHOUSE:GARAGETYPE_MAIN_FE;
            new EQuitToFE(garage,0);
            return;
        }
        default:
            return;
        }
    default:
        return;
    }
}

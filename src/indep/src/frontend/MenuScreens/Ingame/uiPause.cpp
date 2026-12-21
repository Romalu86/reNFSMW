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
// Original enums FDR13/0x00ECA9B0 and0x00ECA9BC; shared headers forward declare both : int.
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
{ public: pm_ResumeRace(unsigned int,unsigned int,unsigned int); ~pm_ResumeRace() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class pm_ResumeFreeRoam : public IconOption
{ public: pm_ResumeFreeRoam(unsigned int,unsigned int,unsigned int); ~pm_ResumeFreeRoam() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class pm_RestartRace : public IconOption
{ public: pm_RestartRace(unsigned int,unsigned int,unsigned int); ~pm_RestartRace() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class pm_SwitchToOptions : public IconOption
{ public: pm_SwitchToOptions(unsigned int,unsigned int,unsigned int); ~pm_SwitchToOptions() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class pm_SwitchToTuning : public IconOption
{ public: pm_SwitchToTuning(unsigned int,unsigned int,unsigned int,bool); ~pm_SwitchToTuning() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class pm_QuitMainMenu : public IconOption
{ public: pm_QuitMainMenu(unsigned int,unsigned int,unsigned int); ~pm_QuitMainMenu() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class pm_QuitQuickRace : public IconOption
{ public: pm_QuitQuickRace(unsigned int,unsigned int,unsigned int); ~pm_QuitQuickRace() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class pm_QuitRaceToFreeRoam : public IconOption
{ public: pm_QuitRaceToFreeRoam(unsigned int,unsigned int,unsigned int); ~pm_QuitRaceToFreeRoam() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };
class pm_QuitRaceToFE : public IconOption
{ public: pm_QuitRaceToFE(unsigned int,unsigned int,unsigned int); ~pm_QuitRaceToFE() ; void React(const char*,unsigned int,FEObject*,unsigned int,unsigned int) ; };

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
    if (data==0x0C407210u) { PauseMenu::SetSelectionHash(0xFDAE152Fu); FEngApplyScript(pkg_name,0x47FF4E7Cu,0xDE6EFF34u,true); }
}

void pm_ResumeFreeRoam::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) { PauseMenu::SetSelectionHash(0xFDAE152Fu); FEngApplyScript(pkg_name,0x47FF4E7Cu,0xDE6EFF34u,true); }
}

void pm_SwitchToOptions::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u) { PauseMenu::SetSelectionHash(0x33195CF0u); FEngApplyScript(pkg_name,0x47FF4E7Cu,0xDE6EFF34u,true); }
}

void pm_RestartRace::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u)
    {
        PauseMenu::SetSelectionHash(0xFBDF2EE3u);
        DialogInterface::ShowTwoButtons(pkg_name,"InGameDialog.fng",dialog_alert,0x417B2601u,0x1A294DADu,0xE1A57D51u,0xB4623F67u,0xB4623F67u,first_dialog_button2,0x4D3399A8u);
    }
}

void pm_QuitMainMenu::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u)
    {
        PauseMenu::SetSelectionHash(0xE5C9C609u);
        DialogInterface::ShowTwoButtons(pkg_name,"InGameDialog.fng",dialog_alert,0x417B2601u,0x1A294DADu,0xC9BFD1C3u,0xB4623F67u,0xB4623F67u,first_dialog_button2,0xA2E9B449u);
    }
}

void pm_QuitQuickRace::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u)
    {
        PauseMenu::SetSelectionHash(0xE5C9C609u);
        DialogInterface::ShowTwoButtons(pkg_name,"InGameDialog.fng",dialog_alert,0x417B2601u,0x1A294DADu,0x30F32A49u,0xB4623F67u,0xB4623F67u,first_dialog_button2,0x1DB1CDE5u);
    }
}

void pm_QuitRaceToFreeRoam::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u)
    {
        PauseMenu::SetSelectionHash(0xCDD2635Au);
        DialogInterface::ShowTwoButtons(pkg_name,"InGameDialog.fng",dialog_alert,0x417B2601u,0x1A294DADu,0x451E768Eu,0xB4623F67u,0xB4623F67u,first_dialog_button2,0x9887EB98u);
    }
}

void pm_SwitchToTuning::React(const char* pkg_name, unsigned int data, FEObject* obj , unsigned int param1 , unsigned int param2 )
{
    if (data==0x0C407210u)
    {
        PauseMenu::SetSelectionHash(0x78F1C035u);
        if (Locked) DialogInterface::ShowOneButton(pkg_name,"InGameDialog.fng",dialog_alert,0x417B2601u,0xB4623F67u,0xB4623F67u,0xA7EE8554u);
        else FEngApplyScript(pkg_name,0x47FF4E7Cu,0xDE6EFF34u,true);
    }
}

PauseMenu::PauseMenu(ScreenConstructorData* sd) : IconScrollerMenu(sd)
{
    mCalledFromPostRace=sd->Arg!=0;
    Options.SetIdleColor(0xFFFFAE40u); Options.SetFadeColor(0x00FFAE40u);
    FEDatabase->GetOptionsSettings()->CurrentCategory=OC_AUDIO; Setup();
}

PauseMenu::~PauseMenu()
{

}

eMenuSoundTriggers PauseMenu::NotifySoundMessage(unsigned int msg, eMenuSoundTriggers maybe)
{
    if (msg == 0x480C9A58u && mCalledFromPostRace)
        return static_cast<eMenuSoundTriggers>(-1);
    return maybe;
}

void PauseMenu::Setup()
{
    if (mCalledFromPostRace)
        FEngSetLanguageHash(GetPackageName(),0x863404B5u,0x376EB982u);
    else
        FEngSetLanguageHash(GetPackageName(),0x863404B5u,0x6C839FBEu);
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
    if(data!=0x0C407210)return;
    PauseMenu::SetSelectionHash(0xE5C9C609);
    unsigned int quitMessageHash;
    GRace::Context context=GRaceStatus::Get().GetRaceContext();
    if(context==GRace::kRaceContext_Online) {
        bool lan=FEDatabase->IsLANMode();
        if(FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING)
            quitMessageHash=lan?0xEF409FB0u:0xC0D1FAF6u;
        else quitMessageHash=lan?0x743EEB51u:0x73DBC497u;
    }
    else if(context==GRace::kRaceContext_QuickRace)quitMessageHash=0x1DB1CDE5;
    else if(FEDatabase->GetCareerSettings()->CurrentBin>15 || FEDatabase->IsFinalEpicChase())quitMessageHash=0xECD92696;
    else if(GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing)quitMessageHash=0xCDE4CAE8;
    else quitMessageHash=PostRacePursuitScreen::GetPursuitData().mPursuitIsActive?0x15A1B5A9u:0x6925D0BEu;
    DialogInterface::ShowTwoButtons(pkg_name,"InGameDialog.fng",dialog_alert,0x417B2601u,0x1A294DADu,0x43DA9FD0u,0xB4623F67u,0xB4623F67u,first_dialog_button2,quitMessageHash);
}

void PauseMenu::SetupOnlineOptions()
{
    AddOption(::new ("pm_QuitRaceToFE",0) pm_QuitRaceToFE(0x4C9E34E6,0xF95320B8,0));
}


template<class T>
static T* CreatePauseOption(unsigned int image,unsigned int name)
{
    static_assert(sizeof(T)==76,"Pause option fields");
    void* memory=::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(image,name,0); }
    catch (...) { ::operator delete[](memory);throw; }
}

static pm_SwitchToTuning* CreatePauseTuningOption(unsigned int image,unsigned int name,PauseMenu* menu,bool (PauseMenu::*available)())
{
    static_assert(sizeof(pm_SwitchToTuning)==76,"Pause tuning option fields");
    void* memory=::operator new[](sizeof(pm_SwitchToTuning));
    if (!memory) return 0;
    try { return ::new(memory) pm_SwitchToTuning(image,name,0,(menu->*available)()); }
    catch (...) { ::operator delete[](memory);throw; }
}

#pragma inline_depth(0)
void PauseMenu::SetupOptions()
{
    if (mCalledFromPostRace)
        FEngSetInvisible(FEngResolvePackageObject(GetPackageName(),0x812A09D4u));
    if (mCalledFromPostRace)
    {
        FEObject* object=FEngResolvePackageObject(GetPackageName(),0x523250E9u);
        if (object)
        {
            FEScript* script=object->FindScript(bStringHash("DISABLE"));
            if (script)
            {
                object->SetScript(script,false);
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
                AddOption(CreatePauseOption<pm_RestartRace>(0xB295A6B6u,0xF893AFA1u));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(0x4C9E34E6u,0x3C14C420u));
                AddOption(CreatePauseOption<pm_QuitRaceToFreeRoam>(0x56FFBD2Cu,0x9DC599B0u));
            }
            else
            {
                AddOption(CreatePauseOption<pm_RestartRace>(0xB295A6B6u,0xF893AFA1u));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(0x4C9E34E6u,0x690E9B7Cu));
            }
        }
        else
        {
            AddOption(CreatePauseOption<pm_RestartRace>(0xB295A6B6u,0xF893AFA1u));
            GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
            if (race && race->GetIsChallengeSeriesRace())
                AddOption(CreatePauseOption<pm_QuitMainMenu>(0x4C9E34E6u,0xE950B7AFu));
            else AddOption(CreatePauseOption<pm_QuitQuickRace>(0x4C9E34E6u,0x4349998Bu));
        }
        return;
    }
    if (GRaceStatus::Get().GetRaceContext()==GRace::kRaceContext_Career)
    {
        if (GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming)
        {
            if (FEDatabase->GetCareerSettings()->CurrentBin>15)
            {
                AddOption(CreatePauseOption<pm_ResumeFreeRoam>(0x12BB5EA2u,0x01BD185Cu));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(0x4C9E34E6u,0x690E9B7Cu));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(0x520DE4E3u,0x2B5A03A8u));
            }
            else if (FEDatabase->IsFinalEpicChase())
            {
                AddOption(CreatePauseOption<pm_ResumeFreeRoam>(0x12BB5EA2u,0x01BD185Cu));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(0x4C9E34E6u,0x690E9B7Cu));
                AddOption(CreatePauseTuningOption(0x483238FDu,0x6A3672A2u,this,&PauseMenu::IsTuningAvailable));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(0x520DE4E3u,0x2B5A03A8u));
            }
            else if (PostRacePursuitScreen::GetPursuitData().mPursuitIsActive)
            {
                AddOption(CreatePauseOption<pm_ResumeFreeRoam>(0x12BB5EA2u,0x01BD185Cu));
                AddOption(CreatePauseTuningOption(0x483238FDu,0x6A3672A2u,this,&PauseMenu::IsTuningAvailable));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(0x520DE4E3u,0x2B5A03A8u));
            }
            else
            {
                AddOption(CreatePauseOption<pm_ResumeFreeRoam>(0x12BB5EA2u,0x01BD185Cu));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(0x4C9E34E6u,0x3C14C420u));
                AddOption(CreatePauseTuningOption(0x483238FDu,0x6A3672A2u,this,&PauseMenu::IsTuningAvailable));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(0x520DE4E3u,0x2B5A03A8u));
            }
        }
        else
        {
            GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
            const bool restricted=race && race->PcUsesArrestSpeechCellCallRule();
            if (FEDatabase->GetCareerSettings()->CurrentBin>15)
            {
                AddOption(CreatePauseOption<pm_ResumeRace>(0x12BB5EA2u,0xDED357E7u));
                AddOption(CreatePauseOption<pm_RestartRace>(0xB295A6B6u,0xF893AFA1u));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(0x4C9E34E6u,0x690E9B7Cu));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(0x520DE4E3u,0x2B5A03A8u));
            }
            else if (FEDatabase->IsFinalEpicChase() || restricted)
            {
                AddOption(CreatePauseOption<pm_ResumeRace>(0x12BB5EA2u,0xDED357E7u));
                AddOption(CreatePauseOption<pm_RestartRace>(0xB295A6B6u,0xF893AFA1u));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(0x4C9E34E6u,0x690E9B7Cu));
                AddOption(CreatePauseTuningOption(0x483238FDu,0x6A3672A2u,this,&PauseMenu::IsTuningAvailable));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(0x520DE4E3u,0x2B5A03A8u));
            }
            else
            {
                AddOption(CreatePauseOption<pm_ResumeRace>(0x12BB5EA2u,0xDED357E7u));
                AddOption(CreatePauseOption<pm_RestartRace>(0xB295A6B6u,0xF893AFA1u));
                AddOption(CreatePauseOption<pm_QuitRaceToFE>(0x4C9E34E6u,0x3C14C420u));
                AddOption(CreatePauseOption<pm_QuitRaceToFreeRoam>(0x56FFBD2Cu,0x9DC599B0u));
                AddOption(CreatePauseTuningOption(0x483238FDu,0x6A3672A2u,this,&PauseMenu::IsTuningAvailable));
                AddOption(CreatePauseOption<pm_SwitchToOptions>(0x520DE4E3u,0x2B5A03A8u));
            }
        }
        return;
    }
    if (Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN)
    {
        AddOption(CreatePauseOption<pm_ResumeRace>(0x12BB5EA2u,0xDED357E7u));
        AddOption(CreatePauseOption<pm_RestartRace>(0xB295A6B6u,0xF893AFA1u));
        AddOption(CreatePauseOption<pm_QuitQuickRace>(0x4C9E34E6u,0x4349998Bu));
        AddOption(CreatePauseOption<pm_SwitchToOptions>(0x520DE4E3u,0x2B5A03A8u));
    }
    else
    {
        AddOption(CreatePauseOption<pm_ResumeRace>(0x12BB5EA2u,0xDED357E7u));
        AddOption(CreatePauseOption<pm_RestartRace>(0xB295A6B6u,0xF893AFA1u));
        GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
        if (race && race->GetIsChallengeSeriesRace())
            AddOption(CreatePauseOption<pm_QuitMainMenu>(0x4C9E34E6u,0xE950B7AFu));
        else AddOption(CreatePauseOption<pm_QuitQuickRace>(0x4C9E34E6u,0x4349998Bu));
        if (!GRaceStatus::IsTollboothRace() && (!race || !race->GetIsChallengeSeriesRace()))
            AddOption(CreatePauseTuningOption(0x483238FDu,0x6A3672A2u,this,&PauseMenu::IsTuningAvailable));
        AddOption(CreatePauseOption<pm_SwitchToOptions>(0x520DE4E3u,0x2B5A03A8u));
    }
}
#pragma inline_depth()

extern unsigned char pcRaceResultsBlockFlag;
bool ShowOnlineConnectionError(unsigned int);

void PauseMenu::NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2)
{
    if (message==0x911AB364u && mCalledFromPostRace) return;
    IconScrollerMenu::NotificationMessage(message,object,param1,param2);
    switch (message)
    {
    case 0x30EB8F53u:
    case 0x30F32A49u:
    case 0x43DA9FD0u:
    case 0x451E768Eu:
    case 0xC9BFD1C3u:
    case 0xE1A57D51u:
        {
            FEObject* master=FEngResolvePackageObject(GetPackageName(),0x47FF4E7Cu);
            if (master)
            {
                FEScript* script=master->FindScript(0xDE6EFF34u);
                if (script)
                {
                    master->SetScript(script,false);
                    script->CurTime=0;
                }
            }
        }
        return;
    case 0x35F8620Bu:
        if (pcRaceResultsBlockFlag==1) ShowOnlineConnectionError(0);
        return;
    case 0x911AB364u:
        if (!mCalledFromPostRace)
        {
            {
                FEObject* master=FEngResolvePackageObject(GetPackageName(),0x47FF4E7Cu);
                if (master)
                {
                    FEScript* script=master->FindScript(0xDE6EFF34u);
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
    case 0xB5AF2461u:
        if (!mCalledFromPostRace)
        {
            mSelectionHash=0xFDAE152Fu;
            FEngSetScript(GetPackageName(),0x47FF4E7Cu,0xDE6EFF34u,true);
        }
        return;
    case 0xB4623F67u:
        Options.StartFadeIn();
        cFEng::Get()->SendPackageNotification(0xC6341FF6u,GetPackageName(),MsgTarget_PackageAndContents);
        return;
    case 0xE1FDE1D1u:
        if (PrevButtonMessage==0x911AB364u)
        {
            new EUnPause();
            return;
        }
        switch (mSelectionHash)
        {
        case 0x33195CF0u:
            FEDatabase->SetGameMode(eFE_GAME_MODE_OPTIONS);
            cFEng::Get()->QueuePackageSwitch("Pause_Main.fng",1,0,false);
            return;
        case 0x0506202Du:
            new EQuitDemo(DEMO_DISC_ENDREASON_PLAYABLE_QUIT);
            return;
        case 0x78F1C035u:
            cFEng::Get()->QueuePackageSwitch("Pause_Performance_Tuning.fng",0,0,false);
            return;
        case 0x85162CB0u:
            if (GRaceStatus::Exists()) GRaceStatus::Get().RaceAbandoned();
            new EQuitToFE(GARAGETYPE_MAIN_FE,"MainMenu.fng");
            return;
        case 0xCDD2635Au:
            new EUnPause();
            if (GRaceStatus::Exists()) GRaceStatus::Get().RaceAbandoned();
            MNotifyRaceAbandoned().Post(UCrc32(0x20D60DBFu));
            return;
        case 0xFDAE152Fu:
            new EUnPause();
            return;
        case 0xFBDF2EE3u:
            if (GRaceStatus::Exists())
            {
                GRaceParameters* race=GRaceStatus::Get().GetRaceParameters();
                if (race && race->GetIsDDayRace()) MemoryCard::GetInstance()->skipNextAutoSave_=true;
            }
            new ERestartRace();
            new EUnPause();
            return;
        case 0xE5C9C609u:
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

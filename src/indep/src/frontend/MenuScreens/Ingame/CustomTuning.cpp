#include "CustomTuning.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../../world/CarInfo.hpp"
#include "../../../Generated/AttribSys/classes/pvehicle.h"
#include "../../../Physics/PhysicsInfo.hpp"
#include "../../../Main/Event.h"
#include "../../../../bware/inc/bware.hpp"
#include <cstdarg>
#include <new>
char* GetLocalizedString(unsigned int);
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


TuningSlider::TuningSlider(Physics::Tunings::Path path, unsigned int title, unsigned int help_blurb, bool active) : FEToggleWidget(true),Title(title),HelpBlurb(help_blurb),bActive(active),TuningPath(path)
{
    Update(0);
}

#pragma optimize("s", on)
#pragma inline_depth(1)
void TuningSlider::Act(const char* parent_pkg , unsigned int data)
{
    if (!bActive) return;
    if (data==0xB5971BF1u) Current=Increment+Current;
    else if (data==0x9120409Eu) Current=Current-Increment;
    float bounded=Current>Min?Current:Min; Current=bounded<Max?bounded:Max;
    Negative.SetValue((Max+Min)*0.5f+Min-Current); Positive.SetValue(Current); Update(data); Draw();
}
#pragma inline_depth()
#pragma optimize("", on)

void TuningSlider::CheckMouse(const char* parent_pkg , float mouse_x , float mouse_y )
{

}

void TuningSlider::Draw()
{
    FEngSetLanguageHash(GetTitleObject(),Title);
    FEPrintf(GetDataObject(),"%2.1f",((Current-Min)/(Max-Min))*10.0f);
    if (bActive) { FEngSetScript(GetTitleObject(),0x7AB5521Au,true); FEngSetScript(sliderGroup_,0x001744B3u,true); }
    else { FEngSetScript(GetTitleObject(),0x00163C76u,true); FEngSetScript(sliderGroup_,0x00163C76u,true); }
    Negative.Draw(); Positive.Draw();
}

void TuningSlider::Position()
{

}

void TuningSlider::SetFocus(const char* parent_pkg)
{
    FEngSetCurrentButton(parent_pkg,GetTitleObject()->NameHash);
    if (bActive) { FEngSetScript(GetTitleObject(),0x7AB5521Au,true); FEngSetScript(sliderGroup_,0x001744B3u,true); }
}

void TuningSlider::UnsetFocus()
{
    if (bActive) { FEngSetScript(GetTitleObject(),0x7AB5521Au,true); FEngSetScript(sliderGroup_,0x001744B3u,true); }
    else { FEngSetScript(GetTitleObject(),0x00163C76u,true); FEngSetScript(sliderGroup_,0x00163C76u,true); }
}

void TuningSlider::InitSliderObjects(const char* pkg_name, const char* name)
{
    char sztemp[32]; bSNPrintf(sztemp,32,"LEFT_%s",name); Negative.InitObjects(pkg_name,sztemp);
    bSNPrintf(sztemp,32,"RIGHT_%s",name); Positive.InitObjects(pkg_name,sztemp);
}

void TuningSlider::SetSliderValues(float min, float max, float inc, float cur)
{
    Min=min; Max=max; Increment=inc; Current=cur;
    float middle=(min+max)*0.5f;
    Negative.InitValues(min,middle,0.0f,middle+min-cur,-82.0f);
    Positive.InitValues((Max+Min)*0.5f,Max,0.0f,Current,82.0f);
}

void CustomTuningScreen::DrawSettingName(unsigned int tuning_type)
{
    switch (tuning_type)
    {
    case 0:FEngSetLanguageHash(GetPackageName(),0x05CDDED4u,0x40230063u);break;
    case 1:FEngSetLanguageHash(GetPackageName(),0x05CDDED4u,0x40230064u);break;
    case 2:FEngSetLanguageHash(GetPackageName(),0x05CDDED4u,0x40230065u);break;
    }
}

unsigned int CustomTuningScreen::GetNameForPath(Physics::Tunings::Path path, bool turbo)
{
    switch (path)
    {
    case Physics::Tunings::STEERING:return 0xC56C5B36u;
    case Physics::Tunings::HANDLING:return 0xFCEEBE1Au;
    case Physics::Tunings::BRAKES:return 0x2EE2A74Du;
    case Physics::Tunings::RIDEHEIGHT:return 0xCF6215D1u;
    case Physics::Tunings::AERODYNAMICS:return 0x7196ACB4u;
    case Physics::Tunings::NOS:return 0x934FCFA9u;
    case Physics::Tunings::INDUCTION:return turbo?0x86945521u:0xE3A932E0u;
    default:return 0;
    }
}

unsigned int CustomTuningScreen::GetHelpForPath(Physics::Tunings::Path path, bool active, bool turbo)
{
    if (active)
    {
        switch (static_cast<int>(path))
        {
        case Physics::Tunings::STEERING:return 0x4A1F18BEu;
        case Physics::Tunings::HANDLING:return 0x81A17BA2u;
        case Physics::Tunings::BRAKES:return 0x473862D5u;
        case Physics::Tunings::RIDEHEIGHT:return 0xD6C24659u;
        case Physics::Tunings::AERODYNAMICS:return 0x64FCEE3Cu;
        case Physics::Tunings::NOS:return 0xB65CFC31u;
        case Physics::Tunings::INDUCTION:return turbo?0xB5DCBFA9u:0xD70F7468u;
        }
    }
    else
    {
        switch (static_cast<int>(path))
        {
        case Physics::Tunings::STEERING:return 0x221D7E85u;
        case Physics::Tunings::HANDLING:return 0x18C12069u;
        case Physics::Tunings::BRAKES:return 0xC213A6DCu;
        case Physics::Tunings::RIDEHEIGHT:return 0xB6D02C60u;
        case Physics::Tunings::AERODYNAMICS:return 0xC6A99483u;
        case Physics::Tunings::NOS:return 0xB8124038u;
        case Physics::Tunings::INDUCTION:return turbo?0xB7D6F7B0u:0xE3F577AFu;
        }
    }
    return 0;
}

void CustomTuningScreen::SetSlidersForType()
{
    DrawSettingName(CurrentTuningType);
    const Physics::Tunings* tunings=TempTuningRecord.GetTunings(CurrentTuningType);
    for (FEWidget* widget=Options.GetHead();widget!=Options.EndOfList();widget=widget->GetNext())
    {
        TuningSlider* slider=static_cast<TuningSlider*>(widget);
        float lower_limit=Physics::Tunings::LowerLimit(slider->TuningPath);
        float upper_limit=Physics::Tunings::UpperLimit(slider->TuningPath);
        float inc=(upper_limit-lower_limit)*0.1f;
        slider->SetSliderValues(lower_limit,upper_limit,inc,tunings->Value[slider->TuningPath]); slider->Draw();
    }
}

#pragma inline_depth(0)
void CustomTuningScreen::Setup()
{
    const unsigned int handle = FEDatabase->IsCareerMode()
        ? FEDatabase->GetCareerSettings()->CurrentCar
        : FEDatabase->GetQuickRaceSettings(FEDatabase->RaceMode)->SelectedCar[0];
    FEPlayerCarDB* stable = FEDatabase->GetPlayerCarStable(0);
    FECarRecord* record = stable->GetCarRecordByHandle(handle);
    TuningRecord = stable->GetCustomizationRecordByHandle(record->Customization);
    if (TuningRecord)
    {
        TempTuningRecord = *TuningRecord;
        CurrentTuningType = TuningRecord->ActiveTuning;
    }
    AddTuningSlider(stable, record, Physics::Tunings::STEERING, false);
    AddTuningSlider(stable, record, Physics::Tunings::HANDLING, false);
    AddTuningSlider(stable, record, Physics::Tunings::BRAKES, false);
    AddTuningSlider(stable, record, Physics::Tunings::RIDEHEIGHT, false);
    AddTuningSlider(stable, record, Physics::Tunings::AERODYNAMICS, false);
    AddTuningSlider(stable, record, Physics::Tunings::NOS, false);
    Attrib::Gen::pvehicle vehicle(record->VehicleKey, 0, 0);
    Physics::Upgrades::SetLevel(vehicle, Physics::Upgrades::PUT_INDUCTION, 1);
    AddTuningSlider(stable, record, Physics::Tunings::INDUCTION,
        Physics::Info::InductionType(vehicle) == Physics::Info::INDUCTION_TURBO_CHARGER);
    SetSlidersForType();
    SetInitialOption(1);
}
#pragma inline_depth()

void CustomTuningScreen::HideHelpBlurb()
{
    cFEng::Get()->QueuePackageMessage(0x950AD1C2u,GetPackageName(),0);
    pCurrentOption->SetFocus(GetPackageName());
    if (HelpTextScroller) { delete HelpTextScroller; HelpTextScroller=0; }
    HelpVisible=false;
}

bool CustomTuningScreen::IsTuningAvailable(FEPlayerCarDB* stable, FECarRecord* record, Physics::Tunings::Path path)
{
    if (!record) return false;
    FECustomizationRecord* custom_record=stable->GetCustomizationRecordByHandle(record->Customization);
    if (!custom_record) return false;
    switch (path)
    {
    case Physics::Tunings::STEERING: case Physics::Tunings::HANDLING: case Physics::Tunings::RIDEHEIGHT:
        return custom_record->GetInstalledPhysics()->Part[Physics::Upgrades::PUT_CHASSIS]>0;
    case Physics::Tunings::BRAKES:return custom_record->GetInstalledPhysics()->Part[Physics::Upgrades::PUT_BRAKES]>0;
    case Physics::Tunings::NOS:return custom_record->GetInstalledPhysics()->Part[Physics::Upgrades::PUT_NOS]>0;
    case Physics::Tunings::INDUCTION:return custom_record->GetInstalledPhysics()->Part[Physics::Upgrades::PUT_INDUCTION]>0;
    case Physics::Tunings::AERODYNAMICS:
    {
        RideInfo info; stable->BuildRideForPlayer(record->Handle,0,&info); info.SetStockParts();
        CarPart* stock_part=info.GetPart(44); CarPart* part=custom_record->GetInstalledPart(record->GetType(),44);
        if (part && part!=stock_part) return true;
        stock_part=info.GetPart(23); part=custom_record->GetInstalledPart(record->GetType(),23);
        if (part && part!=stock_part) return true;
        return false;
    }
    default:return false;
    }
}

void CustomTuningScreen::NotificationMessage(unsigned int msg, FEObject* pobj, unsigned int param1, unsigned int param2)
{
    if (HelpVisible) HelpTextScroller->HandleNotificationMessage(msg);
    if (msg==0x35F8620Bu)
        for (FEWidget* widget=Options.GetHead();widget!=Options.EndOfList();widget=widget->GetNext()) widget->UnsetFocus();
    if (!HelpVisible || (msg!=0x9120409Eu && msg!=0xB5971BF1u && msg!=0x72619778u && msg!=0x911C0A4Bu))
        UIWidgetMenu::NotificationMessage(msg,pobj,param1,param2);
    switch (msg)
    {
    case 0xB5AF2461u:
        if (HelpVisible) break;
        ExitWithStart=true;
        // Native start message falls through to the accept operation.
        
    case 0x406415E3u:
        if (!HelpVisible) { StoreSettings(); cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0); }
        break;
    case 0x9120409Eu:case 0xB5971BF1u:
        if (!HelpVisible)
        {
            TuningSlider* slider=static_cast<TuningSlider*>(pCurrentOption);
            TempTuningRecord.SetTuning(slider->TuningPath,static_cast<eCustomTuningType>(CurrentTuningType),slider->Current);
        }
        break;
    case 0x5073EF13u: ScrollTypes(eSD_PREV); break;
    case 0xD9FEEC59u: ScrollTypes(eSD_NEXT); break;
    case 0xC519BFC4u: if (HelpVisible) HideHelpBlurb(); else ShowHelpBlurb(); break;
    case 0x911AB364u:
        if (HelpVisible) HideHelpBlurb();
        else if (SettingsDidNotChange()) cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0);
        else DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",dialog_alert,0x70E01038u,0x417B25E4u,0x775DBA97u,0x34DC1BCFu,0x34DC1BCFu,first_dialog_button2,GetLocalizedString(0xE9CB802Fu));
        break;
    case 0x775DBA97u:cFEng::Get()->QueuePackageMessage(0x587C018Bu,GetPackageName(),0);break;
    case 0xE1FDE1D1u:if (ExitWithStart) new EUnPause; else cFEng::Get()->QueuePackageSwitch("Pause_Main.fng",0,0,false);break;
    }
}

#include "../../FEngFont.hpp"
#include <cmath>

// PC 005A8FE0: original allocation and complete native field initialization.
CustomTuningScreen::CustomTuningScreen(ScreenConstructorData* data)
    : UIWidgetMenu(data), HelpTextScroller(0), HelpScrollBar(0),
      TuningRecord(0), TempTuningRecord(), CurrentTuningType(0),
      HelpVisible(false), ExitWithStart(false)
{
    HelpScrollBar = ::new ("Tuning FEScrollBar", 0) FEScrollBar(GetPackageName(), "Scrollbar", true, true, false);
    bHasScrollBar = false;
    iMaxWidgetsOnScreen = 8;
    Setup();
}

// PC 00594090: the control is deliberately used without an allocation fallback.
unsigned int CustomTuningScreen::AddTuningSlider(FEPlayerCarDB* stable, FECarRecord* record,
    Physics::Tunings::Path path, bool turbo)
{
    const bool active = IsTuningAvailable(stable, record, path);
    TuningSlider* slider = ::new ("TuningSlider", 0)
        TuningSlider(path, GetNameForPath(path, turbo), GetHelpForPath(path, active, turbo), active);
    slider->SetTitleObject(GetCurrentFEString(pTitleName));
    slider->SetDataObject(GetCurrentFEString(pDataName));
    slider->SetBacking(GetCurrentFEObject(pBackingName));
    char sztemp[64];
    FEngSNPrintf(sztemp, 64, "%s%d", pSliderName, iIndexToAdd);
    slider->InitSliderObjects(GetPackageName(), sztemp);
    FEngSNPrintf(sztemp, 64, "%sGROUP%d", pSliderName, iIndexToAdd);
    slider->sliderGroup_ = FEngFindObject(GetPackageName(), FEngHashString(sztemp));
    slider->SetLeftImage(GetCurrentFEImage(pLeftArrowName));
    slider->SetRightImage(GetCurrentFEImage(pRightArrowName));
    Options.AddTail(slider);
    ++iIndexToAdd;
    const long double nextY = static_cast<long double>(vWidgetSpacing.y) + vWidgetSize.y + vLastWidgetPos.y;
    vLastWidgetPos.y = static_cast<float>(nextY);
    vDataPos.y = static_cast<float>(nextY);
    float x, y, width, height;
    FEngGetTopLeft(slider->GetRightImage(), x, y);
    FEngGetSize(slider->GetRightImage(), width, height);
    // Native x87 retains the addition before subtracting the original x.
    slider->SetWidth(static_cast<float>(std::fabs(static_cast<long double>(width) + x - x)));
    return iIndexToAdd - 1;
}

// PC 005A61E0: text creation and text hash assignment only occur on first entry.
void CustomTuningScreen::ShowHelpBlurb()
{
    TuningSlider* slider = static_cast<TuningSlider*>(pCurrentOption);
    cFEng::Get()->QueuePackageMessage(0x89D332A9u, GetPackageName(), 0);
    pCurrentOption->UnsetFocus();
    if (!HelpTextScroller)
    {
        FEString* pString = FEngFindString(GetPackageName(), FEHashUpper("HELP_TEXT_LINE1"));
        HelpTextScroller = new CTextScroller;
        FEngFont* font = FindFont(pString->UserParam);
        HelpTextScroller->Initialise(this, static_cast<int>(pString->MaxWidth), 7,
            const_cast<char*>("HELP_TEXT_LINE%d"), font);
        HelpTextScroller->UseScrollBar(HelpScrollBar);
        HelpTextScroller->SetTextHash(slider->HelpBlurb);
    }
    HelpVisible = true;
}

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(CustomTuningScreen) == 0x2D0, "CustomTuningScreen native allocation geometry");
static_assert(sizeof(TuningSlider) == 0xF8, "TuningSlider native allocation geometry");
#endif

// Original complete declaration is shared with the existing generated owner.
// No event implementation or second event storage is introduced here.
class ETuneVehicle : public Event
{
public:
    struct StaticData : public Event::StaticData {
        unsigned int fPlayer;
        const Physics::Tunings* fTunings;
    };
    ETuneVehicle(unsigned int,const Physics::Tunings*);
    virtual ~ETuneVehicle();
    virtual const char* GetEventName() const;
private:
    unsigned int fPlayer;
    const Physics::Tunings* fTunings;
};

// Original own procedure002BD1E8; inlined PC005A99EC..005A9A10 and
// 005A9BAF..005A9BDD. Other direction values leave the setting untouched.
void CustomTuningScreen::ScrollTypes(eScrollDir direction)
{
    if (HelpVisible) return;
    int next=CurrentTuningType;
    if (direction==eSD_NEXT) { ++next; if (next>2) next=0; }
    else if (direction==eSD_PREV) { --next; if (next<0) next=2; }
    if (next!=CurrentTuningType) { CurrentTuningType=next; SetSlidersForType(); }
}

// Whole PC00576170..005762B8. Six raw words then one x87 float per row;
// the final field uses a numeric conversion rather than another raw word copy.
void CustomTuningScreen::StoreSettings()
{
    static_assert(sizeof(FECustomizationRecord)==0x198 && sizeof(ETuneVehicle)==16,"Native tuning record/event extents");
    static_assert(offsetof(FECustomizationRecord,Tunings)==0x138 && offsetof(FECustomizationRecord,ActiveTuning)==0x18C,"Native tuning members");
    static_assert(offsetof(CustomTuningScreen,TuningRecord)==0x12C && offsetof(CustomTuningScreen,TempTuningRecord)==0x130 && offsetof(CustomTuningScreen,CurrentTuningType)==0x2C8,"Native tuning screen members");
    for (unsigned int type=0;type<3;++type) {
        float* destination=TuningRecord->Tunings[type].Value;
        const float* source=TempTuningRecord.Tunings[type].Value;
        std::memcpy(destination,source,6*sizeof(float));
        // A visible widening/narrowing conversion keeps the original numeric
        // load/store of the seventh field distinct from the six raw copies.
        volatile double value=source[6];
        destination[6]=static_cast<float>(value);
    }
    TuningRecord->ActiveTuning=static_cast<eCustomTuningType>(CurrentTuningType);
    void* memory=Event::operator new(sizeof(ETuneVehicle));
    if (memory) {
        try { ::new(memory) ETuneVehicle(0,TuningRecord->GetTunings()); }
        catch (...) { Event::operator delete(memory,sizeof(ETuneVehicle)); throw; }
    }
}

// Whole PC005762C0..00576340. Unordered comparisons report a change.
bool CustomTuningScreen::SettingsDidNotChange()
{
    for (unsigned int type=0;type<3;++type)
        for (unsigned int path=0;path<7;++path)
            if (TempTuningRecord.Tunings[type].Value[path]!=TuningRecord->Tunings[type].Value[path]) return false;
    return CurrentTuningType==TuningRecord->ActiveTuning;
}

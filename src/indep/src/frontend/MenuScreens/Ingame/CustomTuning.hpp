#pragma once
#include "../common/feUIWidgetMenu.hpp"
#include "../Common/Slider.hpp"
#include "../../database/VehicleDB.hpp"
class TuningSlider : public FEToggleWidget
{
public:
    TuningSlider(Physics::Tunings::Path path,unsigned int title,unsigned int help_blurb,bool active); ~TuningSlider() ;
    void Act(const char* parent_pkg,unsigned int data) ; void CheckMouse(const char* parent_pkg,float mouse_x,float mouse_y) ;
    void Draw() ; void Position() ; void SetFocus(const char* parent_pkg) ; void UnsetFocus() ;
    void InitSliderObjects(const char* pkg_name,const char* name); void SetSliderValues(float minimum,float maximum,float inc,float cur);

    FEObject* sliderGroup_;
    cSlider Negative,Positive; unsigned int Title,HelpBlurb;
    float Min,Max,Current,Increment; bool bActive; Physics::Tunings::Path TuningPath;
};
class CustomTuningScreen : public UIWidgetMenu
{
public:
    CustomTuningScreen(ScreenConstructorData* sd); ~CustomTuningScreen() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    static bool IsTuningAvailable(FEPlayerCarDB* stable,FECarRecord* record,Physics::Tunings::Path path);
protected:
    void ScrollTypes(eScrollDir dir); void DrawSettingName(unsigned int tuning_type);
    unsigned int GetNameForPath(Physics::Tunings::Path path,bool turbo);
    unsigned int GetHelpForPath(Physics::Tunings::Path path,bool active,bool turbo);
    unsigned int AddTuningSlider(FEPlayerCarDB* stable,FECarRecord* record,Physics::Tunings::Path path,bool turbo);
    void Setup() ; void SetSlidersForType(); void ShowHelpBlurb(); void HideHelpBlurb();
    void StoreSettings(); bool SettingsDidNotChange();
    CTextScroller* HelpTextScroller; FEScrollBar* HelpScrollBar;
    FECustomizationRecord* TuningRecord; FECustomizationRecord TempTuningRecord;
    int CurrentTuningType; bool HelpVisible,ExitWithStart;
};

inline TuningSlider::~TuningSlider()
{

}

inline CustomTuningScreen::~CustomTuningScreen()
{
    if (HelpScrollBar) delete HelpScrollBar;
}

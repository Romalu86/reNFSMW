#pragma once
#include "../common/feUIWidgetMenu.hpp"
#include "../Common/Slider.hpp"
#include "../../database/VehicleDB.hpp"
class TuningSlider : public FEToggleWidget
{
public:
    TuningSlider(Physics::Tunings::Path,unsigned int,unsigned int,bool); ~TuningSlider() ;
    void Act(const char*,unsigned int) ; void CheckMouse(const char*,float,float) ;
    void Draw() ; void Position() ; void SetFocus(const char*) ; void UnsetFocus() ;
    void InitSliderObjects(const char*,const char*); void SetSliderValues(float,float,float,float);
    // Temporary original-name-unconfirmed PC member, native+0x5C.
    FEObject* sliderGroup_;
    cSlider Negative,Positive; unsigned int Title,HelpBlurb;
    float Min,Max,Current,Increment; bool bActive; Physics::Tunings::Path TuningPath;
};
class CustomTuningScreen : public UIWidgetMenu
{
public:
    CustomTuningScreen(ScreenConstructorData*); ~CustomTuningScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static bool IsTuningAvailable(FEPlayerCarDB*,FECarRecord*,Physics::Tunings::Path);
protected:
    void ScrollTypes(eScrollDir); void DrawSettingName(unsigned int);
    unsigned int GetNameForPath(Physics::Tunings::Path,bool);
    unsigned int GetHelpForPath(Physics::Tunings::Path,bool,bool);
    unsigned int AddTuningSlider(FEPlayerCarDB*,FECarRecord*,Physics::Tunings::Path,bool);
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

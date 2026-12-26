#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeSpeedBreakerMeter.hpp"

extern const float SpeedBreakerLowThreshold;

void SpeedBreakerMeter::SetPursuitLevel(float pursuitLevel)
{ if (mPursuitLevel!=pursuitLevel) { mPursuitLevelChanged=true; mPursuitLevel=pursuitLevel; } }

SpeedBreakerMeter::SpeedBreakerMeter(UTL::COM::Object* pOutter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,HUD_FEATURE_SPEED_BREAKER),ISpeedBreakerMeter(pOutter),mPursuitLevel(0.0f),
      mPursuitLevelChanged(true),mSpeedBreakerBarOriginalWidth(0.0f)
{
    RegisterGroup(FEHashUpper("Speedbreaker_Meter_Group"));
    mpSpeedBreakerMeterIcon=FEngFindObject(GetPackageName(),FEHashUpper("SPEEDBREAKER_METER_ICON_GROUP"));
    mpSpeedBreakerMeterBar=RegisterMultiImage(FEHashUpper("Speedbreaker_Meter_Multi_Image"));
    mpSpeedBreakerGroup=RegisterGroup(FE_KEY_SPEED_BREAKER_GROUP);
    mpSpeedBreakerBar=FEngFindObject(GetPackageName(),FE_KEY_SPEED_BREAKER_BAR);
    if (mpSpeedBreakerBar) mSpeedBreakerBarOriginalWidth=mpSpeedBreakerBar->GetObjData()->Size.x;
}

#include "../../../bware/inc/bware.hpp"

void SpeedBreakerMeter::Update(IPlayer* player)
{
    if (!mPursuitLevelChanged) return;
    mPursuitLevelChanged = false;
    if (mpSpeedBreakerMeterBar && mpSpeedBreakerBar)
    {
        float angle = 175.0f;
        if (!bStrICmp(GetPackageName(), "HUD_Drag.fng")) angle = -48.0f;
        const double normalized = mPursuitLevel;
        const float level = (float)normalized;
        const float delta = -angle;
        const float rotation = static_cast<float>(delta * level) + angle;
        FEngSetMultiImageRot(mpSpeedBreakerMeterBar, rotation);
        if (FEngIsScriptSet(mpSpeedBreakerGroup, FE_KEY_FADEIN_UINT))
        {
            const float left = PcGetFEObjectLeft(mpSpeedBreakerBar);
            PcSetFEObjectWidth(mpSpeedBreakerBar, level * mSpeedBreakerBarOriginalWidth);
            PcSetFEObjectLeft(mpSpeedBreakerBar, left);
            if (level <= SpeedBreakerLowThreshold)
            {
                if (!FEngIsScriptSet(mpSpeedBreakerBar, FE_KEY_ALERT))
                    FEngSetScript(mpSpeedBreakerBar, FE_KEY_ALERT, true);
            }
            else if (!FEngIsScriptSet(mpSpeedBreakerBar, FE_KEY_REGULAR))
                FEngSetScript(mpSpeedBreakerBar, FE_KEY_REGULAR, true);
        }
    }
    if (mpSpeedBreakerMeterIcon)
    {
        if (mPursuitLevel > 0.0f)
            FEngSetScript(mpSpeedBreakerMeterIcon, FE_KEY_ACTIVATE, true);
        else
            FEngSetScript(mpSpeedBreakerMeterIcon, FE_KEY_INIT, true);
    }
}

extern __declspec(selectany) const float SpeedBreakerLowThreshold = 0.30f;

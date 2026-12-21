#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeSpeedBreakerMeter.hpp"

extern const float SpeedBreakerLowThreshold;

// PC 005685C0 | PS2 SetPursuitLevel__17SpeedBreakerMeterf
void SpeedBreakerMeter::SetPursuitLevel(float level)
{ if (mPursuitLevel!=level) { mPursuitLevelChanged=true; mPursuitLevel=level; } }


SpeedBreakerMeter::SpeedBreakerMeter(UTL::COM::Object* pOutter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,0x40000ULL),ISpeedBreakerMeter(pOutter),mPursuitLevel(0.0f),
      mPursuitLevelChanged(true),mSpeedBreakerBarOriginalWidth(0.0f)
{
    RegisterGroup(FEHashUpper("Speedbreaker_Meter_Group"));
    mpSpeedBreakerMeterIcon=FEngFindObject(GetPackageName(),FEHashUpper("SPEEDBREAKER_METER_ICON_GROUP"));
    mpSpeedBreakerMeterBar=RegisterMultiImage(FEHashUpper("Speedbreaker_Meter_Multi_Image"));
    mpSpeedBreakerGroup=RegisterGroup(0x82D60021u);
    mpSpeedBreakerBar=FEngFindObject(GetPackageName(),0x1FDAF669u);
    if (mpSpeedBreakerBar) mSpeedBreakerBarOriginalWidth=mpSpeedBreakerBar->GetObjData()->Size.x;
}

#include "../../../bware/inc/bware.hpp"
// PC 00568460
void SpeedBreakerMeter::Update(IPlayer*)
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
        if (FEngIsScriptSet(mpSpeedBreakerGroup, 0x5B0D9106u))
        {
            const float left = PcGetFEObjectLeft(mpSpeedBreakerBar);
            PcSetFEObjectWidth(mpSpeedBreakerBar, level * mSpeedBreakerBarOriginalWidth);
            PcSetFEObjectLeft(mpSpeedBreakerBar, left);
            if (level <= SpeedBreakerLowThreshold)
            {
                if (!FEngIsScriptSet(mpSpeedBreakerBar, 0x026DED57u))
                    FEngSetScript(mpSpeedBreakerBar, 0x026DED57u, true);
            }
            else if (!FEngIsScriptSet(mpSpeedBreakerBar, 0x620E4851u))
                FEngSetScript(mpSpeedBreakerBar, 0x620E4851u, true);
        }
    }
    if (mpSpeedBreakerMeterIcon)
    {
        if (mPursuitLevel > 0.0f)
            FEngSetScript(mpSpeedBreakerMeterIcon, 0x77031C70u, true);
        else
            FEngSetScript(mpSpeedBreakerMeterIcon, 0x001744B3u, true);
    }
}

extern __declspec(selectany) const float SpeedBreakerLowThreshold = 0.30f;

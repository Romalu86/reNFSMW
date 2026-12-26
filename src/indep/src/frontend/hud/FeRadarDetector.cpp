#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeRadarDetector.hpp"
#include "../Database/FEDatabase.hpp"
#include "../../ecstasy/Ecstasy.hpp"
#include "../../Generated/Messages/MMiscSound.h"

float RadarDetector::mStaticRange;

RadarDetector::RadarDetector(UTL::COM::Object* pOutter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,HUD_FEATURE_RADAR_DETECTOR),IRadarDetector(pOutter),mRange(0.0f),mDirection(0.0f),
      pcRadarTargetType(static_cast<IRadarDetector::RadarTarget>(0)),mCurrLedAmountShowing(0.3f),
      mInPursuit(false),mIsCoolingDown(false),mTimeCycleStarted()
{
    mpDataRadarDetectorGroup=RegisterGroup(FE_KEY_RADAR_DETECTOR_GROUP);
    mpDataRadarDetectorLightsLeft=FEngFindObject(pkg_name,FE_KEY_RADAR_LIGHTS_LEFT);
    mpDataRadarDetectorLightsRight=FEngFindObject(pkg_name,FE_KEY_RADAR_LIGHTS_RIGHT);
    mpDataRadarDetectorArrow=FEngFindObject(pkg_name,FEHashUpper("Radar_DirectionArrow"));
    pcRadarIcon=FEngFindObject(pkg_name,FEHashUpper("Radar_Icon"));
    mpDataRadarDetectorBacking=RegisterObject(FE_KEY_RADAR_BACKING);
    mpDataRadarDetectorBackingWithMirror=RegisterObject(FE_KEY_RADAR_BACKING_WITH_MIRROR);
}

void RadarDetector::Update(IPlayer* player)
{
    struct ScriptUpdate { static void Apply(FEObject* object, unsigned int script) {
        if (!FEngIsScriptSet(object, script)) FEngSetScript(object, script, true);
    } };
    if (eGetCurrentViewMode() == EVIEWMODE_ONE_RVM && FEDatabase->GetGameplaySettings()->RearviewOn)
    {
        ScriptUpdate::Apply(mpDataRadarDetectorBacking, FE_KEY_HIDE);
        ScriptUpdate::Apply(mpDataRadarDetectorGroup, mInPursuit && !mIsCoolingDown ? FE_KEY_HIDE : FE_KEY_INIT);
        ScriptUpdate::Apply(mpDataRadarDetectorBackingWithMirror, FE_KEY_APPEAR);
    }
    else
    {
        ScriptUpdate::Apply(mpDataRadarDetectorBackingWithMirror, FE_KEY_HIDE);
        if (mInPursuit && !mIsCoolingDown)
        {
            if (FEngIsScriptSet(mpDataRadarDetectorBacking, FE_KEY_INIT))
                FEngSetScript(mpDataRadarDetectorBacking, FE_KEY_HIDE, true);
            else if (!FEngIsScriptSet(mpDataRadarDetectorBacking, FE_KEY_LEAVE) &&
                     !FEngIsScriptSet(mpDataRadarDetectorBacking, FE_KEY_HIDE))
                FEngSetScript(mpDataRadarDetectorBacking, FE_KEY_LEAVE, true);
            if (FEngIsScriptSet(mpDataRadarDetectorGroup, FE_KEY_INIT))
                FEngSetScript(mpDataRadarDetectorGroup, FE_KEY_HIDE, true);
            else if (!FEngIsScriptSet(mpDataRadarDetectorGroup, FE_KEY_LEAVE) &&
                     !FEngIsScriptSet(mpDataRadarDetectorBacking, FE_KEY_HIDE))
                FEngSetScript(mpDataRadarDetectorGroup, FE_KEY_LEAVE, true);
        }
        else
        {
            ScriptUpdate::Apply(mpDataRadarDetectorBacking, FE_KEY_APPEAR);
            ScriptUpdate::Apply(mpDataRadarDetectorGroup, FE_KEY_APPEAR);
        }
    }
    if (mRange > 0.0f && (!mInPursuit || mIsCoolingDown))
    {
        float cycleRange = mRange > 0.1f ? mRange : 0.1f;
        if (!mTimeCycleStarted.IsSet()) mTimeCycleStarted = WorldTimer;
        mCurrLedAmountShowing += 0.1f;
        if (mCurrLedAmountShowing > 1.0f) mCurrLedAmountShowing = 1.0f;
        if (cycleRange * 1.5f < (WorldTimer - mTimeCycleStarted).GetSeconds())
        {
            mTimeCycleStarted = WorldTimer;
            mCurrLedAmountShowing = 0.3f;
            MMiscSound(0).Send(UCrc32("Snd"));
        }
        FEVector2 uv(mCurrLedAmountShowing, 1.0f);
        FEngSetMultiImageBottomRightUVs(static_cast<FEMultiImage*>(mpDataRadarDetectorLightsLeft), uv, 0);
        FEngSetMultiImageBottomRightUVs(static_cast<FEMultiImage*>(mpDataRadarDetectorLightsRight), uv, 0);
        FEngSetRotationZ(mpDataRadarDetectorArrow, mDirection * 57.2957763671875f);
        unsigned int script = pcRadarTargetType == static_cast<IRadarDetector::RadarTarget>(2) ?
            FE_KEY_SPEEDTRAP : FE_KEY_INIT;
        ScriptUpdate::Apply(mpDataRadarDetectorArrow, script);
        ScriptUpdate::Apply(pcRadarIcon, script);
        ScriptUpdate::Apply(mpDataRadarDetectorLightsLeft, script);
        ScriptUpdate::Apply(mpDataRadarDetectorLightsRight, script);
    }
    else
    {
        if (mTimeCycleStarted.IsSet()) mTimeCycleStarted.UnSet();
        FEVector2 uv(0.0f, 1.0f);
        FEngSetMultiImageBottomRightUVs(static_cast<FEMultiImage*>(mpDataRadarDetectorLightsLeft), uv, 0);
        FEngSetMultiImageBottomRightUVs(static_cast<FEMultiImage*>(mpDataRadarDetectorLightsRight), uv, 0);
        ScriptUpdate::Apply(mpDataRadarDetectorArrow, FE_KEY_HIDE);
        ScriptUpdate::Apply(pcRadarIcon, FE_KEY_INIT);
    }
}

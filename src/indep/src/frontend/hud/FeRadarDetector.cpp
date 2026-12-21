#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeRadarDetector.hpp"
#include "../Database/FEDatabase.hpp"
#include "../../ecstasy/Ecstasy.hpp"
#include "../../Generated/Messages/MMiscSound.h"

// Original static identity; PC 0091CEF8 is zero-filled image storage.
float RadarDetector::mStaticRange;


RadarDetector::RadarDetector(UTL::COM::Object* pOutter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,0x200000ULL),IRadarDetector(pOutter),mRange(0.0f),mDirection(0.0f),
      pcRadarTargetType(static_cast<IRadarDetector::RadarTarget>(0)),mCurrLedAmountShowing(0.3f),
      mInPursuit(false),mIsCoolingDown(false),mTimeCycleStarted()
{
    mpDataRadarDetectorGroup=RegisterGroup(0x062743F5u);
    mpDataRadarDetectorLightsLeft=FEngFindObject(pkg_name,0x69AA01E7u);
    mpDataRadarDetectorLightsRight=FEngFindObject(pkg_name,0x9F59065Au);
    mpDataRadarDetectorArrow=FEngFindObject(pkg_name,FEHashUpper("Radar_DirectionArrow"));
    pcRadarIcon=FEngFindObject(pkg_name,FEHashUpper("Radar_Icon"));
    mpDataRadarDetectorBacking=RegisterObject(0x839E7D77u);
    mpDataRadarDetectorBackingWithMirror=RegisterObject(0x9EE06631u);
}

void RadarDetector::Update(IPlayer*)
{
    struct ScriptUpdate { static void Apply(FEObject* object, unsigned int script) {
        if (!FEngIsScriptSet(object, script)) FEngSetScript(object, script, true);
    } };
    if (eGetCurrentViewMode() == EVIEWMODE_ONE_RVM && FEDatabase->GetGameplaySettings()->RearviewOn)
    {
        ScriptUpdate::Apply(mpDataRadarDetectorBacking, 0x0016A259u);
        ScriptUpdate::Apply(mpDataRadarDetectorGroup, mInPursuit && !mIsCoolingDown ? 0x0016A259u : 0x001744B3u);
        ScriptUpdate::Apply(mpDataRadarDetectorBackingWithMirror, 0x5079C8F8u);
    }
    else
    {
        ScriptUpdate::Apply(mpDataRadarDetectorBackingWithMirror, 0x0016A259u);
        if (mInPursuit && !mIsCoolingDown)
        {
            if (FEngIsScriptSet(mpDataRadarDetectorBacking, 0x001744B3u))
                FEngSetScript(mpDataRadarDetectorBacking, 0x0016A259u, true);
            else if (!FEngIsScriptSet(mpDataRadarDetectorBacking, 0x033113ACu) &&
                     !FEngIsScriptSet(mpDataRadarDetectorBacking, 0x0016A259u))
                FEngSetScript(mpDataRadarDetectorBacking, 0x033113ACu, true);
            if (FEngIsScriptSet(mpDataRadarDetectorGroup, 0x001744B3u))
                FEngSetScript(mpDataRadarDetectorGroup, 0x0016A259u, true);
            else if (!FEngIsScriptSet(mpDataRadarDetectorGroup, 0x033113ACu) &&
                     !FEngIsScriptSet(mpDataRadarDetectorBacking, 0x0016A259u))
                FEngSetScript(mpDataRadarDetectorGroup, 0x033113ACu, true);
        }
        else
        {
            ScriptUpdate::Apply(mpDataRadarDetectorBacking, 0x5079C8F8u);
            ScriptUpdate::Apply(mpDataRadarDetectorGroup, 0x5079C8F8u);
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
            0xFA44E387u : 0x001744B3u;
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
        ScriptUpdate::Apply(mpDataRadarDetectorArrow, 0x0016A259u);
        ScriptUpdate::Apply(pcRadarIcon, 0x001744B3u);
    }
}

#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeHeatMeter.hpp"

HeatMeter::HeatMeter(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_HEAT_METER_GROUP), IHeatMeter(owner), mHeatChanged(true), mPursuitHeat(0.0f), mVehicleHeat(0.0f) {
    RegisterGroup(FE_KEY_HEAT_METER_GROUP);
    mpDataHeatMultiplier=FEngFindObject(GetPackageName(),FE_KEY_HEAT_MULTIPLIER);
    mpDataHeatMeterIcon=FEngFindObject(GetPackageName(),FE_KEY_HEAT_ICON);
    mpHeatMeterBar=RegisterMultiImage(FE_KEY_HEAT_BAR);
    mpHeatMeterBar2=RegisterMultiImage(FE_KEY_HEAT_BAR_SECONDARY);
}

void HeatMeter::Update(IPlayer* player )
{
    float heat=mVehicleHeat;
    mHeatChanged=false;
    if (mPursuitHeat>0.0f) heat=mPursuitHeat;
    int multiplier=static_cast<int>(heat);
    float fraction=heat-static_cast<float>(multiplier);
    float first=fraction>0.5f ? 0.5f : fraction;
    FEngSetMultiImageRot(mpHeatMeterBar,175.0f-(first+first)*175.0f);
    float second=fraction>0.5f ? fraction-0.5f : 0.0f;
    FEngSetMultiImageRot(mpHeatMeterBar2,175.0f-(second+second)*175.0f);
    if (heat>=1.0f) {
        unsigned int script=fraction<0.5f ? FE_KEY_HEAT_FIRST_HALF : FE_KEY_INIT;
        if (!FEngIsScriptSet(mpDataHeatMultiplier,script)) FEngSetScript(mpDataHeatMultiplier,script,true);
        FEPrintf(GetPackageName(),FE_KEY_HEAT_MULTIPLIER,"x%d",multiplier);
        FEngSetVisible(mpDataHeatMultiplier);
    } else FEngSetInvisible(mpDataHeatMultiplier);
    unsigned int script=heat>0.0f ? (fraction>0.75f ? FE_KEY_WARNING : FE_KEY_ACTIVATE) : FE_KEY_INIT;
    if (!FEngIsScriptSet(mpDataHeatMeterIcon,script)) FEngSetScript(mpDataHeatMeterIcon,script,true);
}

void HeatMeter::SetVehicleHeat(float heat)
{ if (mVehicleHeat!=heat) { mHeatChanged=true; mVehicleHeat=heat; } }

void HeatMeter::SetPursuitHeat(float heat)
{ if (mPursuitHeat!=heat) { mHeatChanged=true; mPursuitHeat=heat; } }

#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeHeatMeter.hpp"

// PC 0059CEC0 | PS2 __9HeatMeterPQ33UTL3COM6ObjectPCci
HeatMeter::HeatMeter(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x40004000ULL), IHeatMeter(owner), mHeatChanged(true), mPursuitHeat(0.0f), mVehicleHeat(0.0f) {
    RegisterGroup(0xC46A80A9u);
    mpDataHeatMultiplier=FEngFindObject(GetPackageName(),0x7F91DA62u);
    mpDataHeatMeterIcon=FEngFindObject(GetPackageName(),0x6F85ED55u);
    mpHeatMeterBar=RegisterMultiImage(0x862824C9u);
    mpHeatMeterBar2=RegisterMultiImage(0x4B2CBE1Bu);
}

// PC 005666A0 | PS2 Update__9HeatMeterP7IPlayer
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
        unsigned int script=fraction<0.5f ? 0x41E1FEDCu : 0x001744B3u;
        if (!FEngIsScriptSet(mpDataHeatMultiplier,script)) FEngSetScript(mpDataHeatMultiplier,script,true);
        FEPrintf(GetPackageName(),0x7F91DA62u,"x%d",multiplier);
        FEngSetVisible(mpDataHeatMultiplier);
    } else FEngSetInvisible(mpDataHeatMultiplier);
    unsigned int script=heat>0.0f ? (fraction>0.75f ? 0xDA600155u : 0x77031C70u) : 0x001744B3u;
    if (!FEngIsScriptSet(mpDataHeatMeterIcon,script)) FEngSetScript(mpDataHeatMeterIcon,script,true);
}

// PC 005668B0 | PS2 SetVehicleHeat__9HeatMeterf
void HeatMeter::SetVehicleHeat(float heat)
{ if (mVehicleHeat!=heat) { mHeatChanged=true; mVehicleHeat=heat; } }

// PC 005668D0 | PS2 SetPursuitHeat__9HeatMeterf
void HeatMeter::SetPursuitHeat(float heat)
{ if (mPursuitHeat!=heat) { mHeatChanged=true; mPursuitHeat=heat; } }

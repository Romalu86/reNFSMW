#include "../../Identifiers/InterfaceValues.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../../Identifiers/Vehicles.hpp"
#include "FEPkg_Hud.hpp"
#include "../../Sim/Simulation.h"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeTachometer.hpp"

char Tachometer::GetLetterForGear(GearID gear)
{
    if (gear==2) return '1';
    if (gear==3) return '2';
    if (gear==4) return '3';
    if (gear==5) return '4';
    if (gear==6) return '5';
    if (gear==7) return '6';
    if (gear==8) return '7';
    if (gear==9) return '8';
    return gear==0 ? 'R' : 'N';
}

static float CalcAngleForRPM(float rpm,float redline)
{
    long double factor=static_cast<long double>(rpm)/FEngHud::ChooseMaxRpmTextureNumber(redline);
    if (factor<0.0f) factor=0.0f;
    else if (factor>1.0f) factor=1.0f;
    long double angle=factor*228.0f+66.0f;
    if (angle>360.0f) angle-=360.0f;
    if (angle<0.0f) angle=360.0f-angle;
    return static_cast<float>(angle);
}

Tachometer::Tachometer(UTL::COM::Object* pOutter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,2ULL),ITachometer(pOutter),PerfectShiftDetectedTimer(),MissedShiftTimer(),
      mRpm(0.0f),mRedline(0.0f),mMaxRpm(0.0f),mGear(static_cast<GearID>(1)),mIsShifting(false),
      mShiftPotential(static_cast<ShiftPotential>(0)),pcNeedleColorInverted(false)
{
    RegisterGroup(FEHashUpper("GaugeCluster"));
    TachNeedle=FEngFindObject(pkg_name,FEHashUpper("3rdPersonNeedle"));
    pRedline=FEngFindObject(pkg_name,FEHashUpper("RPM_REDLINE"));
    pShiftIndicator=FEngFindObject(pkg_name,FEHashUpper("Shift_light"));
    pRPM_bar=FEngFindObject(pkg_name,FEHashUpper("TAC_Lines_7500"));
    pGearString=static_cast<FEString*>(FEngFindObject(pkg_name,FEHashUpper("3rdPersonGear")));
    RegisterGroup(FE_KEY_TACHOMETER_GROUP);
    PerfectShiftDetectedTimer.ResetLow(); MissedShiftTimer.ResetLow();
    mOriginalNeedleWidth=TachNeedle->GetObjData()->Size.x;
}

void Tachometer::Update(IPlayer* player )
{
    if (Sim::GetUserMode()==static_cast<Sim::eUserMode>(1)) {
        float x,y; FEngGetTopLeft(TachNeedle,x,y);
        float normalizedRev=static_cast<float>((static_cast<float>(mRpm)/mMaxRpm)*mOriginalNeedleWidth);
        FEngGetSize(TachNeedle,x,y); FEngSetSize(TachNeedle,normalizedRev,y);
        FEngGetTopLeft(TachNeedle,x,y); FEngSetTopLeft(TachNeedle,x,y);
        FEngSetScript(TachNeedle,mRpm>=mRedline?FE_KEY_REDLINE:FE_KEY_INIT,true);
    } else FEngSetRotationZ(TachNeedle,CalcAngleForRPM(mRpm,mMaxRpm));
    if (pGearString) {
        FEPrintf(pGearString,"%c",GetLetterForGear(mGear));
        if (Sim::GetUserMode()!=static_cast<Sim::eUserMode>(1)) {
            FEColor colourGearNormal(0xFF000000u),colourGearChanging(0x88000000u);
            FEngSetColor(pGearString,static_cast<unsigned int>(mIsShifting?colourGearChanging:colourGearNormal));
        }
    }
    if (mShiftPotential>=static_cast<ShiftPotential>(2)) {
        if (!FEngIsScriptSet(pShiftIndicator,PAINT_COLOR_KEY_GREEN)) FEngSetScript(pShiftIndicator,PAINT_COLOR_KEY_GREEN,true);
    } else if (!FEngIsScriptSet(pShiftIndicator,FE_KEY_INIT)) FEngSetScript(pShiftIndicator,FE_KEY_INIT,true);
    if (mInPerfectLaunchRange) {
        if (!pcNeedleColorInverted) {
            pcNeedleColorInverted=true;
            FEngSetColor(TachNeedle,(~static_cast<unsigned int>(FEngGetObjectColor(TachNeedle)))|FE_COLOR_OPAQUE_ALPHA);
        }
    } else if (pcNeedleColorInverted) {
        pcNeedleColorInverted=false;
        FEngSetColor(TachNeedle,(~static_cast<unsigned int>(FEngGetObjectColor(TachNeedle)))|FE_COLOR_OPAQUE_ALPHA);
    }
}

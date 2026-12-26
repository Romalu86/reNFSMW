#include "../../Identifiers/InterfaceValues.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "FeTachometer.hpp"
#include "../../Sim/Simulation.h"
#include "FEPkg_Hud.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeTachometerDrag.hpp"

float DragTachometer::CalcAngleForRPMDrag(float rpm, float redline)
{
    float fraction=rpm/FEngHud::ChooseMaxRpmTextureNumber(redline);
    if (fraction<0.0f) fraction=0.0f;
    else if (fraction>1.0f) fraction=1.0f;
    return fraction*87.5f-43.0f;
}

DragTachometer::DragTachometer(UTL::COM::Object* pOutter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,2ULL),ITachometer(pOutter),ITachometerDrag(pOutter),
      mRpm(0.0f),mRedline(0.0f),mMaxRpm(0.0f),mGear(static_cast<GearID>(1)),
      mGearShifting(false),pcNeedleColorInverted(false)
{
    RegisterImage(FEHashUpper("RPM_fill"));
    RegisterImage(FEHashUpper("Drag_Turbo_Backing"));
    RegisterImage(FEHashUpper("Drag_Turbo_Lines"));
    RegisterImage(FEHashUpper("3rdPersonSpeedUnits"));
    RegisterImage(FEHashUpper("SPEED_BACKING"));
    RegisterGroup(FEHashUpper("RPM"));
    pTachLines=RegisterImage(FEHashUpper("TAC_Lines_7500"));
    pRedline=RegisterMultiImage(FEHashUpper("RPM_Redline"));
    TachNeedle=RegisterImage(FEHashUpper("3rdPersonNeedle"));
    pGearString=RegisterString(FEHashUpper("3rdPersonGear"));
    pcOriginalNeedleWidth=TachNeedle->GetObjData()->Size.x;
    float x,y; FEngGetTopLeft(TachNeedle,x,y); pcOriginalNeedleLeft=x;
}

void DragTachometer::Update(IPlayer* player )
{
    if (Sim::GetUserMode()==static_cast<Sim::eUserMode>(1)) {
        float width=static_cast<float>((static_cast<float>(mRpm)/mMaxRpm)*pcOriginalNeedleWidth);
        float x,y; FEngGetSize(TachNeedle,x,y); FEngSetSize(TachNeedle,width,y);
        float left=pcOriginalNeedleLeft;
        FEngGetTopLeft(TachNeedle,x,y); FEngSetTopLeft(TachNeedle,left,y);
        FEngSetScript(TachNeedle,mRpm>=mRedline?FE_KEY_REDLINE:FE_KEY_INIT,true);
    } else FEngSetRotationZ(TachNeedle,CalcAngleForRPMDrag(mRpm,mMaxRpm));
    if (pGearString) {
        FEColor colourGearNormal(0xFFFFFFFFu),colourGearChanging(0x88FFFFFFu);
        FEPrintf(pGearString,"%c",Tachometer::GetLetterForGear(mGear));
        FEngSetColor(pGearString,static_cast<unsigned int>(mGearShifting?colourGearChanging:colourGearNormal));
    }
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

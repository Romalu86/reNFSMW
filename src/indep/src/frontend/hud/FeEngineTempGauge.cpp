#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeEngineTempGauge.hpp"

// Original global: FDR13 00EDD5E0; PC 008F3C40.
float warningPulseMinRpm=0.5f;

// PC 0059E620 | PS2 __15EngineTempGaugePQ33UTL3COM6ObjectPCci
EngineTempGauge::EngineTempGauge(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x40ULL), IEngineTempGauge(owner), mEngineTemp(0.0f), mEngineTempChanged(true) {
    RegisterGroup(FEHashUpper("Engine_Heat_Meter_Group"));
    mpWarningLight=FEngFindObject(GetPackageName(),FEHashUpper("ENGINE_HEAT_ICON_GROUP"));
    mpEngineTempGaugeBar=RegisterMultiImage(FEHashUpper("ENGINE_METER"));
}

// PC 005685E0 | PS2 Update__15EngineTempGaugeP7IPlayer
void EngineTempGauge::Update(IPlayer* player )
{
    if (!mEngineTempChanged) return;
    mEngineTempChanged=false;
    if (mpEngineTempGaugeBar) {
        FEngSetMultiImageRot(mpEngineTempGaugeBar,mEngineTemp*26.5f-26.5f);
        if (mEngineTemp>warningPulseMinRpm) {
            if (!FEngIsScriptSet(mpEngineTempGaugeBar,FEHashUpper("OVERHEAT_PULSE")))
                FEngSetScript(mpEngineTempGaugeBar,FEHashUpper("OVERHEAT_PULSE"),true);
        } else if (!FEngIsScriptSet(mpEngineTempGaugeBar,FEHashUpper("INIT")))
            FEngSetScript(mpEngineTempGaugeBar,FEHashUpper("INIT"),true);
    }
    if (mpWarningLight) {
        if (mEngineTemp>warningPulseMinRpm) {
            if (!FEngIsScriptSet(mpWarningLight,FEHashUpper("OVERHEAT_PULSE")))
                FEngSetScript(mpWarningLight,FEHashUpper("OVERHEAT_PULSE"),true);
        } else if (mEngineTemp>0.1f) {
            if (!FEngIsScriptSet(mpWarningLight,FEHashUpper("ACTIVATE")))
                FEngSetScript(mpWarningLight,FEHashUpper("ACTIVATE"),true);
        } else if (!FEngIsScriptSet(mpWarningLight,FEHashUpper("INIT")))
            FEngSetScript(mpWarningLight,FEHashUpper("INIT"),true);
    }
}

// PC 00568780 | PS2 SetEngineTemp__15EngineTempGaugef
void EngineTempGauge::SetEngineTemp(float temperature)
{ if (mEngineTemp!=temperature) { mEngineTempChanged=true; mEngineTemp=temperature; } }

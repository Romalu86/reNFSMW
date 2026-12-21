#include "../../Gameplay/GRaceStatus.h"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeTurboMeter.hpp"

// PC 005A0380 | PS2 __10TurboMeterPQ33UTL3COM6ObjectPCci
TurboMeter::TurboMeter(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x80020000ULL), ITurbometer(owner), mUpdated(true), mInductionPsi(0.0f) {
    pTurboGroup=RegisterGroup(FEHashUpper("TURBO_GROUP"));
    pTurboNeedle=FEngFindObject(GetPackageName(),FEHashUpper("3rdperson_TurboDial"));
    pTurboDialLines=FEngFindObject(GetPackageName(),FEHashUpper("TURBO_LINES"));
}

// PC 00568EC0 | PS2 CalcNeedleAngle__10TurboMeterfff
float TurboMeter::CalcNeedleAngle(float psi, float minimum, float maximum)
{
    const float fraction = (psi-(-20.0f))*0.025f;
    return -(fraction*(maximum-minimum)+minimum);
}

// PC 00568EF0 | PS2 SetInductionPsi__10TurboMeterf
void TurboMeter::SetInductionPsi(float psi)
{ if (mInductionPsi!=psi) { mInductionPsi=psi; mUpdated=true; } }

// PC 0057BB40 | PS2 Update__10TurboMeterP7IPlayer
void TurboMeter::Update(IPlayer* player )
{
    if (!mUpdated) return;
    mUpdated=false;
    float angle;
    if (GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->GetRaceType()==2)
        angle=CalcNeedleAngle(mInductionPsi,200.0f,270.0f);
    else angle=CalcNeedleAngle(mInductionPsi,-45.0f,45.0f);
    FEngSetRotationZ(pTurboNeedle,angle);
}

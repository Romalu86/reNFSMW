#include "../../Identifiers/FrontEnd.hpp"
#include "../../Gameplay/GRaceStatus.h"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeTurboMeter.hpp"

TurboMeter::TurboMeter(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_TURBO_METER_GROUP), ITurbometer(owner), mUpdated(true), mInductionPsi(0.0f) {
    pTurboGroup=RegisterGroup(FEHashUpper("TURBO_GROUP"));
    pTurboNeedle=FEngFindObject(GetPackageName(),FEHashUpper("3rdperson_TurboDial"));
    pTurboDialLines=FEngFindObject(GetPackageName(),FEHashUpper("TURBO_LINES"));
}

float TurboMeter::CalcNeedleAngle(float psi, float min_angle, float max_angle)
{
    const float fraction = (psi-(-20.0f))*0.025f;
    return -(fraction*(max_angle-min_angle)+min_angle);
}

void TurboMeter::SetInductionPsi(float psi)
{ if (mInductionPsi!=psi) { mInductionPsi=psi; mUpdated=true; } }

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

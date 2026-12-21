#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class TurboMeter : public HudElement, public ITurbometer {
    bool mUpdated; float mInductionPsi;
    FEGroup* pTurboGroup; FEObject* pTurboDialLines; FEObject* pTurboNeedle;
    float CalcNeedleAngle(float,float,float);
public:
    TurboMeter(UTL::COM::Object*, const char*, int);
    virtual ~TurboMeter();
    void Update(IPlayer*) ;
    void SetInductionPsi(float) ;
};

// PC 005A04A0 | PS2 _$_10TurboMeter
inline TurboMeter::~TurboMeter()
{}

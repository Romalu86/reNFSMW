#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class EngineTempGauge : public HudElement, public IEngineTempGauge {
    float mEngineTemp;
    bool mEngineTempChanged;
    FEObject* mpWarningLight;
    FEMultiImage* mpEngineTempGaugeBar;
public:
    EngineTempGauge(UTL::COM::Object*, const char*, int);
    virtual ~EngineTempGauge();
    void Update(IPlayer*) ;
    void SetEngineTemp(float) ;
};

// PC 0059E760 | PS2 _$_15EngineTempGauge
inline EngineTempGauge::~EngineTempGauge()
{}

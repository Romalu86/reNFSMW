#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class EngineTempGauge : public HudElement, public IEngineTempGauge {
    float mEngineTemp;
    bool mEngineTempChanged;
    FEObject* mpWarningLight;
    FEMultiImage* mpEngineTempGaugeBar;
public:
    EngineTempGauge(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~EngineTempGauge();
    void Update(IPlayer* player) ;
    void SetEngineTemp(float temp) ;
};

inline EngineTempGauge::~EngineTempGauge()
{}

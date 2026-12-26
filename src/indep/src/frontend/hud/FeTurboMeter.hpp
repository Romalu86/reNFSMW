#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class TurboMeter : public HudElement, public ITurbometer {
    bool mUpdated; float mInductionPsi;
    FEGroup* pTurboGroup; FEObject* pTurboDialLines; FEObject* pTurboNeedle;
    float CalcNeedleAngle(float psi,float min_angle,float max_angle);
public:
    TurboMeter(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~TurboMeter();
    void Update(IPlayer* player) ;
    void SetInductionPsi(float psi) ;
};

inline TurboMeter::~TurboMeter()
{}

#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class HeatMeter : public HudElement, public IHeatMeter {
    bool mHeatChanged;
    float mPursuitHeat, mVehicleHeat;
    FEObject* mpDataHeatMultiplier;
    FEObject* mpDataHeatMeterIcon;
    FEObject* mpDataHeatMeterIconWarning;
    FEMultiImage* mpHeatMeterBar;
    FEMultiImage* mpHeatMeterBar2;
public:
    HeatMeter(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~HeatMeter();
    void Update(IPlayer* player) ;
    void SetVehicleHeat(float heat) ;
    void SetPursuitHeat(float heat) ;
};

inline HeatMeter::~HeatMeter()
{}

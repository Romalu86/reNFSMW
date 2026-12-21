#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class HeatMeter : public HudElement, public IHeatMeter {
    bool mHeatChanged;
    float mPursuitHeat, mVehicleHeat;
    FEObject* mpDataHeatMultiplier;
    FEObject* mpDataHeatMeterIcon;
    FEObject* mpDataHeatMeterIconWarning;
    FEMultiImage* mpHeatMeterBar;
    FEMultiImage* mpHeatMeterBar2;
public:
    HeatMeter(UTL::COM::Object*, const char*, int);
    virtual ~HeatMeter();
    void Update(IPlayer*) ;
    void SetVehicleHeat(float) ;
    void SetPursuitHeat(float) ;
};

// PC 0059D030 | PS2 _$_9HeatMeter
inline HeatMeter::~HeatMeter()
{}

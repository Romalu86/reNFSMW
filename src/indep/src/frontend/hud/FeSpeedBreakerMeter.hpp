#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class SpeedBreakerMeter : public HudElement, public ISpeedBreakerMeter {
    float mPursuitLevel;
    bool mPursuitLevelChanged;
    FEObject* mpSpeedBreakerMeterIcon;
    FEMultiImage* mpSpeedBreakerMeterBar;
    FEGroup* mpSpeedBreakerGroup;
    FEObject* mpSpeedBreakerBar;
    float mSpeedBreakerBarOriginalWidth;
public:
    SpeedBreakerMeter(UTL::COM::Object*, const char*, int);
    virtual ~SpeedBreakerMeter();
    void Update(IPlayer*) ;
    void SetPursuitLevel(float) ;
};

// PC 0059E590 | PS2 _$_17SpeedBreakerMeter
inline SpeedBreakerMeter::~SpeedBreakerMeter()
{}

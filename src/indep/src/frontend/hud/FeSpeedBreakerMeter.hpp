#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class SpeedBreakerMeter : public HudElement, public ISpeedBreakerMeter {
    float mPursuitLevel;
    bool mPursuitLevelChanged;
    FEObject* mpSpeedBreakerMeterIcon;
    FEMultiImage* mpSpeedBreakerMeterBar;
    FEGroup* mpSpeedBreakerGroup;
    FEObject* mpSpeedBreakerBar;
    float mSpeedBreakerBarOriginalWidth;
public:
    SpeedBreakerMeter(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~SpeedBreakerMeter();
    void Update(IPlayer* player) ;
    void SetPursuitLevel(float pursuitLevel) ;
};

inline SpeedBreakerMeter::~SpeedBreakerMeter()
{}

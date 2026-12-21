#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class Speedometer : public HudElement, public ISpeedometer {
    FEString* mpSpeedDigit1;
    FEString* mpSpeedDigit2;
    FEString* mpSpeedDigit3;
    FEString* SpeedUnits;
    float mSpeed;
public:
    Speedometer(UTL::COM::Object*, const char*, int);
    virtual ~Speedometer();
    void Update(IPlayer*) ;
    void SetSpeed(float) ;
};

// PC 0059E940 | PS2 _$_11Speedometer
inline Speedometer::~Speedometer()
{}

// PC 0059E900 | PS2 SetSpeed__11Speedometerf
inline void Speedometer::SetSpeed(float speed)
{ mSpeed=speed; }

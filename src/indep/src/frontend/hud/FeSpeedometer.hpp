#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class Speedometer : public HudElement, public ISpeedometer {
    FEString* mpSpeedDigit1;
    FEString* mpSpeedDigit2;
    FEString* mpSpeedDigit3;
    FEString* SpeedUnits;
    float mSpeed;
public:
    Speedometer(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~Speedometer();
    void Update(IPlayer* player) ;
    void SetSpeed(float mps) ;
};

inline Speedometer::~Speedometer()
{}

inline void Speedometer::SetSpeed(float mps)
{ mSpeed=mps; }

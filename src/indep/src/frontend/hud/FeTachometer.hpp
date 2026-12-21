#include "../../misc/Timer.hpp"
#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class Tachometer : public HudElement, public ITachometer {
    Timer PerfectShiftDetectedTimer, MissedShiftTimer;
    FEObject* TachNeedle; FEObject* pRPM_bar; FEString* pGearString;
    FEObject* pShiftIndicator; FEObject* pRedline;
    float mRpm, mRedline, mMaxRpm;
    GearID mGear;
    bool mIsShifting, mInPerfectLaunchRange;
    ShiftPotential mShiftPotential;
    bool pcNeedleColorInverted; // Native +6C; temporary spelling, not PS2 saved color.
    float mOriginalNeedleWidth;
public:
    Tachometer(UTL::COM::Object*, const char*, int);
    virtual ~Tachometer();
    void Update(IPlayer*) ;
    void SetRpm(float) ; void SetRevLimiter(float,float) ;
    void SetShifting(bool) ; void SetInPerfectLaunchRange(bool) ;
    void SetGear(GearID,ShiftPotential,bool) ;
    static char GetLetterForGear(GearID);
};

// PC 0059EBE0 | PS2 _$_10Tachometer
inline Tachometer::~Tachometer()
{}

// PC 0059EB30 | PS2 SetRpm__10Tachometerf
inline void Tachometer::SetRpm(float value)
{ mRpm=value; }

// PC 0059EB60 | PS2 SetShifting__10Tachometerb
inline void Tachometer::SetShifting(bool value)
{ mIsShifting=value; }

// PC 0059EB70 | PS2 SetInPerfectLaunchRange__10Tachometerb
inline void Tachometer::SetInPerfectLaunchRange(bool value)
{ mInPerfectLaunchRange=value; }

// PC 0059EB40 | PS2 SetRevLimiter__10Tachometerff
inline void Tachometer::SetRevLimiter(float redline, float maxRpm)
{ mRedline=redline; mMaxRpm=maxRpm; }

// PC 0059EB80 | PS2 SetGear__10Tachometer6GearID14ShiftPotentialb
inline void Tachometer::SetGear(GearID gear, ShiftPotential potential, bool manual)
{
    if (gear != mGear) { mGear=gear; mShiftPotential=static_cast<ShiftPotential>(0); }
    else mShiftPotential=manual ? potential : static_cast<ShiftPotential>(0);
}

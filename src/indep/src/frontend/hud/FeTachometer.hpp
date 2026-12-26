#include "../../misc/Timer.hpp"
#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class Tachometer : public HudElement, public ITachometer {
    Timer PerfectShiftDetectedTimer, MissedShiftTimer;
    FEObject* TachNeedle; FEObject* pRPM_bar; FEString* pGearString;
    FEObject* pShiftIndicator; FEObject* pRedline;
    float mRpm, mRedline, mMaxRpm;
    GearID mGear;
    bool mIsShifting, mInPerfectLaunchRange;
    ShiftPotential mShiftPotential;
    bool pcNeedleColorInverted;
    float mOriginalNeedleWidth;
public:
    Tachometer(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~Tachometer();
    void Update(IPlayer* player) ;
    void SetRpm(float rpm) ; void SetRevLimiter(float redline,float maxrpm) ;
    void SetShifting(bool shifting) ; void SetInPerfectLaunchRange(bool inRange) ;
    void SetGear(GearID gear,ShiftPotential potential,bool hasGoodEnoughTraction) ;
    static char GetLetterForGear(GearID gear);
};

inline Tachometer::~Tachometer()
{}

inline void Tachometer::SetRpm(float rpm)
{ mRpm=rpm; }

inline void Tachometer::SetShifting(bool shifting)
{ mIsShifting=shifting; }

inline void Tachometer::SetInPerfectLaunchRange(bool inRange)
{ mInPerfectLaunchRange=inRange; }

inline void Tachometer::SetRevLimiter(float redline, float maxRpm)
{ mRedline=redline; mMaxRpm=maxRpm; }

inline void Tachometer::SetGear(GearID gear, ShiftPotential potential, bool hasGoodEnoughTraction)
{
    if (gear != mGear) { mGear=gear; mShiftPotential=static_cast<ShiftPotential>(0); }
    else mShiftPotential=hasGoodEnoughTraction ? potential : static_cast<ShiftPotential>(0);
}

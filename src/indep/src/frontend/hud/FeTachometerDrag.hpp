#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class DragTachometer : public HudElement, public ITachometer, public ITachometerDrag {
    FEImage* TachNeedle; FEImage* Needle; FEMultiImage* pRedline;
    FEImage* pTachLines; FEString* pGearString;
    float mRpm, mRedline, mMaxRpm;
    GearID mGear;
    bool mGearShifting, mInPerfectLaunchRange;
    bool pcNeedleColorInverted; // Native +66; temporary spelling in R23 database.
    float pcOriginalNeedleWidth,pcOriginalNeedleLeft; // Native +68,+6C.
    float CalcAngleForRPMDrag(float,float);

public:
    DragTachometer(UTL::COM::Object*, const char*, int);
    virtual ~DragTachometer();
    void Update(IPlayer*) ;
    void SetRpm(float) ; void SetRevLimiter(float,float) ;
    void SetGear(GearID,ShiftPotential,bool) ;
    void SetInPerfectLaunchRange(bool) ; void SetShifting(bool) ;
};

// PC 005A12D0 | PS2 _$_14DragTachometer
inline DragTachometer::~DragTachometer()
{}

// PC 005A1230 | PS2 SetRpm__14DragTachometerf
inline void DragTachometer::SetRpm(float value)
{ mRpm=value; }

// PC 005A1280 | PS2 SetShifting__14DragTachometerb
inline void DragTachometer::SetShifting(bool value)
{ mGearShifting=value; }

// PC 005A1270 | PS2 SetInPerfectLaunchRange__14DragTachometerb
inline void DragTachometer::SetInPerfectLaunchRange(bool value)
{ mInPerfectLaunchRange=value; }

// PC 005A1240 | PS2 SetRevLimiter__14DragTachometerff
inline void DragTachometer::SetRevLimiter(float redline, float maxRpm)
{ mRedline=redline; mMaxRpm=maxRpm; }

// PC 005A1260 | PS2 SetGear__14DragTachometer6GearID14ShiftPotentialb
inline void DragTachometer::SetGear(GearID gear, ShiftPotential potential , bool manual )
{ if (gear != mGear) mGear=gear; }

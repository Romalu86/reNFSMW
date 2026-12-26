#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class DragTachometer : public HudElement, public ITachometer, public ITachometerDrag {
    FEImage* TachNeedle; FEImage* Needle; FEMultiImage* pRedline;
    FEImage* pTachLines; FEString* pGearString;
    float mRpm, mRedline, mMaxRpm;
    GearID mGear;
    bool mGearShifting, mInPerfectLaunchRange;
    bool pcNeedleColorInverted;
    float pcOriginalNeedleWidth,pcOriginalNeedleLeft;
    float CalcAngleForRPMDrag(float rpm,float redline);

public:
    DragTachometer(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~DragTachometer();
    void Update(IPlayer* player) ;
    void SetRpm(float rpm) ; void SetRevLimiter(float redline,float maxrpm) ;
    void SetGear(GearID gear,ShiftPotential potential,bool hasGoodEnoughTraction) ;
    void SetInPerfectLaunchRange(bool inRange) ; void SetShifting(bool shifting) ;
};

inline DragTachometer::~DragTachometer()
{}

inline void DragTachometer::SetRpm(float rpm)
{ mRpm=rpm; }

inline void DragTachometer::SetShifting(bool shifting)
{ mGearShifting=shifting; }

inline void DragTachometer::SetInPerfectLaunchRange(bool inRange)
{ mInPerfectLaunchRange=inRange; }

inline void DragTachometer::SetRevLimiter(float redline, float maxRpm)
{ mRedline=redline; mMaxRpm=maxRpm; }

inline void DragTachometer::SetGear(GearID gear, ShiftPotential potential , bool hasGoodEnoughTraction )
{ if (gear != mGear) mGear=gear; }

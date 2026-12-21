#include "../../misc/Timer.hpp"
#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class RadarDetector : public HudElement, public IRadarDetector {
    FEGroup* mpDataRadarDetectorGroup;
    FEObject* mpDataRadarDetectorLightsLeft;
    FEObject* mpDataRadarDetectorLightsRight;
    FEObject* mpDataRadarDetectorArrow;
    FEObject* pcRadarIcon; // Native +48; temporary spelling in R23 name database.
    FEObject* mpDataRadarDetectorBacking;
    FEObject* mpDataRadarDetectorBackingWithMirror;
    float mRange, mDirection;
    IRadarDetector::RadarTarget pcRadarTargetType; // Native +5C; temporary spelling.
    float mCurrLedAmountShowing;
    bool mInPursuit, mIsCoolingDown;
    Timer mTimeCycleStarted;

public:
    static float mStaticRange;
    RadarDetector(UTL::COM::Object*, const char*, int);
    virtual ~RadarDetector();
    void Update(IPlayer*) ;
    void SetTarget(IRadarDetector::RadarTarget,float,float) ;
    void SetInPursuit(bool) ; void SetIsCoolingDown(bool) ;
};

// PC 0059CE30 | PS2 _$_13RadarDetector
inline RadarDetector::~RadarDetector()
{}

// PC 0059CDE0 | PS2 SetInPursuit__13RadarDetectorb
inline void RadarDetector::SetInPursuit(bool inPursuit)
{ mInPursuit=inPursuit; }

// PC 0059CDF0 | PS2 SetIsCoolingDown__13RadarDetectorb
inline void RadarDetector::SetIsCoolingDown(bool coolingDown)
{ mIsCoolingDown=coolingDown; }


inline void RadarDetector::SetTarget(IRadarDetector::RadarTarget targetType,float range,float direction)
{
    mRange=range; mDirection=direction; pcRadarTargetType=targetType; mStaticRange=range;
}

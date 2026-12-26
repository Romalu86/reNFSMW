#include "../../misc/Timer.hpp"
#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class RadarDetector : public HudElement, public IRadarDetector {
    FEGroup* mpDataRadarDetectorGroup;
    FEObject* mpDataRadarDetectorLightsLeft;
    FEObject* mpDataRadarDetectorLightsRight;
    FEObject* mpDataRadarDetectorArrow;
    FEObject* pcRadarIcon;
    FEObject* mpDataRadarDetectorBacking;
    FEObject* mpDataRadarDetectorBackingWithMirror;
    float mRange, mDirection;
    IRadarDetector::RadarTarget pcRadarTargetType;
    float mCurrLedAmountShowing;
    bool mInPursuit, mIsCoolingDown;
    Timer mTimeCycleStarted;

public:
    static float mStaticRange;
    RadarDetector(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~RadarDetector();
    void Update(IPlayer* player) ;
    void SetTarget(IRadarDetector::RadarTarget targetType,float range,float direction) ;
    void SetInPursuit(bool inPursuit) ; void SetIsCoolingDown(bool isCoolingDown) ;
};

inline RadarDetector::~RadarDetector()
{}

inline void RadarDetector::SetInPursuit(bool inPursuit)
{ mInPursuit=inPursuit; }

inline void RadarDetector::SetIsCoolingDown(bool isCoolingDown)
{ mIsCoolingDown=isCoolingDown; }

inline void RadarDetector::SetTarget(IRadarDetector::RadarTarget targetType,float range,float direction)
{
    mRange=range; mDirection=direction; pcRadarTargetType=targetType; mStaticRange=range;
}

#include "../../misc/Timer.hpp"
#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class TimeExtension : public HudElement, public ITimeExtension {
    bool mShowingCountdown; float mPlayerLapTime, mTimeToShow;
    int mScriptHash; Timer mTimerTimeExtension, mTimerNextTollbooth;
public:
    TimeExtension(UTL::COM::Object*, const char*, int);
    virtual ~TimeExtension();
    void Update(IPlayer*) ;
    void SetPlayerLapTime(float) ; void RequestTimeExtensionMessage(IPlayer*,float) ;
};

// PC 005A0140 | PS2 _$_13TimeExtension
inline TimeExtension::~TimeExtension()
{}

// PC 005A0100 | PS2 SetPlayerLapTime__13TimeExtensionf
inline void TimeExtension::SetPlayerLapTime(float time)
{ mPlayerLapTime=time; }

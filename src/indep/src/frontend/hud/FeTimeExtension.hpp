#include "../../misc/Timer.hpp"
#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class TimeExtension : public HudElement, public ITimeExtension {
    bool mShowingCountdown; float mPlayerLapTime, mTimeToShow;
    int mScriptHash; Timer mTimerTimeExtension, mTimerNextTollbooth;
public:
    TimeExtension(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~TimeExtension();
    void Update(IPlayer* player) ;
    void SetPlayerLapTime(float playerLapTime) ; void RequestTimeExtensionMessage(IPlayer* iplayer,float timeToShow) ;
};

inline TimeExtension::~TimeExtension()
{}

inline void TimeExtension::SetPlayerLapTime(float time)
{ mPlayerLapTime=time; }

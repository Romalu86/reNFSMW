#include "../../misc/Timer.hpp"
#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
enum eRaceCountdownNumber { RACE_COUNTDOWN_NUMBER_NONE=-1, RACE_COUNTDOWN_NUMBER_GO=0,
 RACE_COUNTDOWN_NUMBER_1=1, RACE_COUNTDOWN_NUMBER_2=2, RACE_COUNTDOWN_NUMBER_3=3, RACE_COUNTDOWN_NUMBER_4=4 };

class Countdown : public HudElement, public ICountdown {
    FEGroup* pMessageGroup; FEString* pMessage; FEString* pMessageShadow;
    eRaceCountdownNumber mCountdown; Timer mSecondTimer;
public:
    Countdown(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~Countdown();
    void Update(IPlayer* player) ;
    void BeginCountdown() ; bool IsActive() ; float GetSecondsBeforeRaceStart() ;
};

inline Countdown::~Countdown()
{}

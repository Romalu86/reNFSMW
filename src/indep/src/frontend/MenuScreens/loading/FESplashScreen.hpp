#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../../misc/Timer.hpp"
class SplashScreen : public MenuScreen
{
public:
    SplashScreen(ScreenConstructorData*);~SplashScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
    Timer CalculateLastJoyEventTime();bool bAllowContinue;
private: Timer CopyrightNotice,SplashStartedTimer;
};


inline eMenuSoundTriggers SplashScreen::NotifySoundMessage(unsigned int msg ,eMenuSoundTriggers maybe)
{ return bAllowContinue?maybe:static_cast<eMenuSoundTriggers>(-1); }

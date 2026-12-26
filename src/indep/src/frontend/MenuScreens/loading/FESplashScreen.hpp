#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../../misc/Timer.hpp"
class SplashScreen : public MenuScreen
{
public:
    SplashScreen(ScreenConstructorData* sd);~SplashScreen() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    eMenuSoundTriggers NotifySoundMessage(unsigned int msg,eMenuSoundTriggers maybe) ;
    Timer CalculateLastJoyEventTime();bool bAllowContinue;
private: Timer CopyrightNotice,SplashStartedTimer;
};

inline eMenuSoundTriggers SplashScreen::NotifySoundMessage(unsigned int msg ,eMenuSoundTriggers maybe)
{ return bAllowContinue?maybe:static_cast<eMenuSoundTriggers>(-1); }

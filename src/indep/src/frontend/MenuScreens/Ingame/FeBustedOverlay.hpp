#pragma once
#include "../common/FEMenuScreen.hpp"
class BustedOverlayScreen : public MenuScreen
{
public:
    BustedOverlayScreen(ScreenConstructorData*);~BustedOverlayScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
};


inline void BustedOverlayScreen::NotificationMessage(unsigned int msg ,FEObject* obj ,unsigned int param1 ,unsigned int param2 ) {}

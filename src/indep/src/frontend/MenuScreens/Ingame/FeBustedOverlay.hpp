#pragma once
#include "../common/FEMenuScreen.hpp"
class BustedOverlayScreen : public MenuScreen
{
public:
    BustedOverlayScreen(ScreenConstructorData* sd);~BustedOverlayScreen() ;
    void NotificationMessage(unsigned int Message,FEObject* pObject,unsigned int Param1,unsigned int Param2) ;
};

inline void BustedOverlayScreen::NotificationMessage(unsigned int Message ,FEObject* obj ,unsigned int param1 ,unsigned int param2 ) {}

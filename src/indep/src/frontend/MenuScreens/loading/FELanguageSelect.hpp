#pragma once
#include "../common/FEIconScrollerMenu.hpp"
#include "../../../misc/Timer.hpp"
class LanguageSelectScreen : public IconScrollerMenu
{
public:
    LanguageSelectScreen(ScreenConstructorData*);~LanguageSelectScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void Setup() ;
private: Timer StartedTimer;
};


inline void LanguageSelectScreen::Setup() {}

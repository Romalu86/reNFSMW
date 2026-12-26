#pragma once
#include "../common/FEIconScrollerMenu.hpp"
#include "../../../misc/Timer.hpp"
class LanguageSelectScreen : public IconScrollerMenu
{
public:
    LanguageSelectScreen(ScreenConstructorData* sd);~LanguageSelectScreen() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    void Setup() ;
private: Timer StartedTimer;
};

inline void LanguageSelectScreen::Setup() {}

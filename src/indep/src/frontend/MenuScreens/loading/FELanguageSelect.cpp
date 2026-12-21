#include "FELanguageSelect.hpp"


LanguageSelectScreen::LanguageSelectScreen(ScreenConstructorData* sd):IconScrollerMenu(sd),StartedTimer()
{ SetInitialOption(0);IconScrollerMenu::RefreshHeader();StartedTimer=RealTimer; }


LanguageSelectScreen::~LanguageSelectScreen() {}


void LanguageSelectScreen::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{ IconScrollerMenu::NotificationMessage(msg,obj,param1,param2); }

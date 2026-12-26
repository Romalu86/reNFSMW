#pragma once
#include "../common/FEMenuScreen.hpp"

class MovieScreen : public MenuScreen
{
public:
    MovieScreen(ScreenConstructorData* sd);~MovieScreen() ;
    void NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2) ;
private: bool bByPassable;SubTitler mSubtitler;
};

inline MovieScreen::~MovieScreen()
{

}

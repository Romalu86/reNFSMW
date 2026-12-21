#pragma once
#include "../common/FEMenuScreen.hpp"
// Original SubTitler CPP declaration precedes this header in the consumer.
class MovieScreen : public MenuScreen
{
public:
    MovieScreen(ScreenConstructorData*);~MovieScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: bool bByPassable;SubTitler mSubtitler;
};

inline MovieScreen::~MovieScreen()
{

}

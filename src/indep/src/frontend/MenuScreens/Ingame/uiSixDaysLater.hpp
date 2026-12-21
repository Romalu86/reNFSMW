#pragma once
#include "../common/FEMenuScreen.hpp"
class FEString;
class SixDaysLater : public MenuScreen
{
public:
    SixDaysLater(ScreenConstructorData*);~SixDaysLater() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: FEString* mpDataMainString;int mStringMode;
};

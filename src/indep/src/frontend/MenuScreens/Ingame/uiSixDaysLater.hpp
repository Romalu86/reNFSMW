#pragma once
#include "../common/FEMenuScreen.hpp"
class FEString;
class SixDaysLater : public MenuScreen
{
public:
    SixDaysLater(ScreenConstructorData* sd);~SixDaysLater() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private: FEString* mpDataMainString;int mStringMode;
};

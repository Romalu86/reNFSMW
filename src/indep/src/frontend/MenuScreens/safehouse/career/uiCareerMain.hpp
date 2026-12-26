#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
class uiCareerCrib : public IconScrollerMenu
{
public: uiCareerCrib(ScreenConstructorData* sd); ~uiCareerCrib() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private: void Setup() ;
};

inline uiCareerCrib::~uiCareerCrib()
{

}

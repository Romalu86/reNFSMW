#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
class uiCareerCrib : public IconScrollerMenu
{
public: uiCareerCrib(ScreenConstructorData*); ~uiCareerCrib() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: void Setup() ;
};

inline uiCareerCrib::~uiCareerCrib()
{

}

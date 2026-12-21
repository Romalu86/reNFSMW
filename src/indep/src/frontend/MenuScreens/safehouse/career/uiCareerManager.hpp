#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
class uiCareerManager : public IconScrollerMenu
{
public:
    uiCareerManager(ScreenConstructorData*); ~uiCareerManager() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    void Setup() ;
};

inline uiCareerManager::~uiCareerManager()
{

}

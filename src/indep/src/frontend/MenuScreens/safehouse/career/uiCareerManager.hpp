#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
class uiCareerManager : public IconScrollerMenu
{
public:
    uiCareerManager(ScreenConstructorData* sd); ~uiCareerManager() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
    void Setup() ;
};

inline uiCareerManager::~uiCareerManager()
{

}

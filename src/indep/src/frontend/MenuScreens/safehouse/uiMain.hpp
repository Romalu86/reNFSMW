#pragma once
#include "../common/FEIconScrollerMenu.hpp"
class UIMain : public IconScrollerMenu
{
public: UIMain(ScreenConstructorData*); ~UIMain() ; void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private: void Setup() ; void PcRefreshStats(); bool m_bStatsShowing;
};

inline UIMain::~UIMain()
{

}

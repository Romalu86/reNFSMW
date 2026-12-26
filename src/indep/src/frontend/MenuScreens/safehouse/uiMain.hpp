#pragma once
#include "../common/FEIconScrollerMenu.hpp"
class UIMain : public IconScrollerMenu
{
public: UIMain(ScreenConstructorData* sd); ~UIMain() ; void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private: void Setup() ; void PcRefreshStats(); bool m_bStatsShowing;
};

inline UIMain::~UIMain()
{

}

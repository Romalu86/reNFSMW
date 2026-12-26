#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
#include <new>

class StatsMainMenu : public IconScrollerMenu
{
public:
    StatsMainMenu(ScreenConstructorData* sd);
    ~StatsMainMenu()  {}
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
private:
    void Setup() ;
    int m_dialogHandle;
};
class UIOnlineMainMenu : public IconScrollerMenu
{
public:
    UIOnlineMainMenu(ScreenConstructorData* sd);
    ~UIOnlineMainMenu()  {}
    void NotificationMessage(unsigned int message,FEObject* object,unsigned int param1,unsigned int param2) ;
private:
    void Setup() ;
    bool m_exitingOnline;
    int m_dialogHandle;
};
extern bool EnterRankingsMenu;
extern bool bShowPersonalStatsForOtherPlayer;
extern bool bShowPersonalStatsForOtherPlayerOverlay;

template<class T> T* AllocateOnlineMenuItem(unsigned int image,unsigned int name)
{

    void* memory=::operator new[](sizeof(T));
    if(!memory) return 0;
    try { return ::new (memory) T(image,name,0); }
    catch(...) { ::operator delete[](memory);throw; }
}
template<class T> MenuScreen* AllocateOnlineMenuScreen(ScreenConstructorData* data)
{
    void* memory=::operator new[](sizeof(T));
    if(!memory) return 0;
    try { return ::new (memory) T(data); }
    catch(...) { ::operator delete[](memory);throw; }
}

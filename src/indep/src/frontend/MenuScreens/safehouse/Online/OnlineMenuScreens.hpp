#pragma once
#include "../../common/FEIconScrollerMenu.hpp"
#include <new>

// Original CPP-local classes shared here by their factory consumer. This header
// path is provisional; the class and member names are present in PS2 Debug.
class StatsMainMenu : public IconScrollerMenu
{
public:
    StatsMainMenu(ScreenConstructorData*);
    ~StatsMainMenu()  {}
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void Setup() ;
    int m_dialogHandle;
};
class UIOnlineMainMenu : public IconScrollerMenu
{
public:
    UIOnlineMainMenu(ScreenConstructorData*);
    ~UIOnlineMainMenu()  {}
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    void Setup() ;
    bool m_exitingOnline;
    int m_dialogHandle;
};
extern bool EnterRankingsMenu;
extern bool bShowPersonalStatsForOtherPlayer;
extern bool bShowPersonalStatsForOtherPlayerOverlay;

// Original allocation guards from the menu Setup callers. Automatic constructors
// and this shared allocation expression carry no additional author-function count.
template<class T> T* AllocateOnlineMenuItem(unsigned int image,unsigned int name)
{
    static_assert(sizeof(T)==76,"Native online icon option allocation");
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
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(StatsMainMenu)==332,"Native statistics screen allocation");
static_assert(sizeof(UIOnlineMainMenu)==336,"Native online menu allocation");
#endif

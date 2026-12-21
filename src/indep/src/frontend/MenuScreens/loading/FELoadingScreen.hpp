#pragma once
#include "../common/FEMenuScreen.hpp"
#include <cstddef>
// Original complete PC44-byte class: no additional instance fields.
class LoadingScreen : public MenuScreen
{
public:
    enum LoadingScreenTypes;
    static void* operator new(std::size_t); static void* operator new(std::size_t,char*,int);
    static void* operator new(std::size_t,char*);
    static void operator delete(void*); static void operator delete(void*,char*);
    LoadingScreen(ScreenConstructorData*); ~LoadingScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static void InitLoadingScreen(); static void CloseLoadingScreen();
private:
    static void* mLoadingScreenPtr;
};

inline void LoadingScreen::NotificationMessage(unsigned int msg ,FEObject* obj ,unsigned int p1 ,unsigned int p2 )
{

}

// Native deleting destructor ignores its delete flag; CloseLoading*Screen
// owns the separate reserved allocation. Original header delete scopes are empty.
inline void LoadingScreen::operator delete(void*) {}
inline void LoadingScreen::operator delete(void*,char*) {}

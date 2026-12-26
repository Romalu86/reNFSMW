#pragma once
#include "../common/FEMenuScreen.hpp"
#include <cstddef>

class LoadingScreen : public MenuScreen
{
public:
    enum LoadingScreenTypes;
    static void* operator new(std::size_t size); static void* operator new(std::size_t size,char* allocationName,int sourceLine);
    static void* operator new(std::size_t size,char* allocationName);
    static void operator delete(void* memory); static void operator delete(void* memory,char* allocationName);
    LoadingScreen(ScreenConstructorData* sd); ~LoadingScreen() ;
    void NotificationMessage(unsigned int Message,FEObject* pObject,unsigned int Param1,unsigned int Param2) ;
    static void InitLoadingScreen(); static void CloseLoadingScreen();
private:
    static void* mLoadingScreenPtr;
};

inline void LoadingScreen::NotificationMessage(unsigned int Message ,FEObject* obj ,unsigned int Param1 ,unsigned int Param2 )
{

}

inline void LoadingScreen::operator delete(void* memory) {}
inline void LoadingScreen::operator delete(void* memory,char* allocationName) {}
